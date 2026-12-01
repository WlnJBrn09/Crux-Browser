// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/crux_adblock_internals_ui.h"

#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "base/byte_size.h"
#include "base/check.h"
#include "base/check_op.h"
#include "base/functional/bind.h"
#include "base/process/process.h"
#include "base/strings/string_number_conversions.h"
#include "base/values.h"
#include "crux/browser/crux_browser_process.h"
#include "crux/browser/ui/webui/crux_webui_source.h"
#include "crux/components/crux_adblock/adblock_internals/resources/grit/crux_adblock_internals_generated_map.h"
#include "crux/components/crux_shields/core/browser/ad_block_service.h"
#include "components/grit/crux_components_resources.h"
#include "content/public/browser/web_ui.h"
#include "content/public/browser/web_ui_controller.h"
#include "content/public/browser/web_ui_data_source.h"
#include "content/public/browser/web_ui_message_handler.h"
#include "services/resource_coordinator/public/cpp/memory_instrumentation/memory_instrumentation.h"

namespace {

// See chrome/browser/metrics/process_memory_metrics_emitter.cc.
struct MemoryMetric {
  // The root dump name that represents the required metric.
  const char* const dump_name;
  // The type of metric that is measured, usually size in bytes or object count.
  const char* const metric;
} const kCollectedMemoryMetrics[] = {
    {"malloc", "size"},
};

// Class acting as a controller of the crux://adblock-internals WebUI.
class CruxAdblockInternalsMessageHandler
    : public content::WebUIMessageHandler {
 public:
  CruxAdblockInternalsMessageHandler() = default;
  ~CruxAdblockInternalsMessageHandler() override = default;

 private:
  // WebUIMessageHandler implementation.
  void RegisterMessages() override {
    web_ui()->RegisterMessageCallback(
        "crux_adblock_internals.getDebugInfo",
        base::BindRepeating(&CruxAdblockInternalsMessageHandler::GetDebugInfo,
                            base::Unretained(this)));
    web_ui()->RegisterMessageCallback(
        "crux_adblock_internals.discardRegex",
        base::BindRepeating(&CruxAdblockInternalsMessageHandler::DiscardRegex,
                            base::Unretained(this)));
    web_ui()->RegisterMessageCallback(
        "crux_adblock_internals.setDebugMode",
        base::BindRepeating(&CruxAdblockInternalsMessageHandler::SetDebugMode,
                            base::Unretained(this)));
    web_ui()->RegisterMessageCallback(
        "crux_adblock_internals.dropDATCache",
        base::BindRepeating(&CruxAdblockInternalsMessageHandler::DropDATCache,
                            base::Unretained(this)));
  }

  void GetDebugInfo(const base::ListValue& args) {
    CHECK_EQ(1U, args.size());
    const auto& callback_id = args[0].GetString();
    AllowJavascript();
    auto* instrumentation =
        memory_instrumentation::MemoryInstrumentation::GetInstance();

    std::vector<std::string> mad_list;
    for (const auto& metric : kCollectedMemoryMetrics) {
      mad_list.push_back(metric.dump_name);
    }
    instrumentation->RequestGlobalDumpForPid(
        base::Process::Current().Pid(), mad_list,
        base::BindOnce(&CruxAdblockInternalsMessageHandler::OnGetMemoryDump,
                       weak_ptr_factory_.GetWeakPtr(), callback_id));
  }

  void OnGetMemoryDump(
      const std::string& callback_id,
      memory_instrumentation::mojom::RequestOutcome outcome,
      std::unique_ptr<memory_instrumentation::GlobalMemoryDump> dump) {
    if (outcome != memory_instrumentation::mojom::RequestOutcome::kSuccess) {
      RejectJavascriptCallback(base::Value(callback_id),
                               base::Value("failed to get dump"));
    }

    base::DictValue mem_info;
    CHECK(!dump->process_dumps().empty());
    const auto& pmd = dump->process_dumps().front();
    for (const auto& metric : kCollectedMemoryMetrics) {
      std::optional<uint64_t> value =
          pmd.GetMetric(metric.dump_name, metric.metric);

      if (value) {
        mem_info.Set(
            std::string(metric.dump_name) + "/" + metric.metric + "_kb",
            base::NumberToString(base::ByteSize(*value).InKiB()));
      }
    }

    mem_info.Set("private_footprint_kb",
                 static_cast<int>(pmd.os_dump().private_footprint_kb));

    g_crux_browser_process->ad_block_service()->GetDebugInfoAsync(
        base::BindOnce(&CruxAdblockInternalsMessageHandler::OnGetDebugInfo,
                       weak_ptr_factory_.GetWeakPtr(), callback_id,
                       std::move(mem_info)));
  }

  void DiscardRegex(const base::ListValue& args) {
    CHECK_EQ(1U, args.size());
    uint64_t regex_id = 0U;
    if (!base::StringToUint64(args[0].GetString(), &regex_id)) {
      return;
    }
    g_crux_browser_process->ad_block_service()->DiscardRegex(regex_id);
  }

  void SetDebugMode(const base::ListValue& args) {
    CHECK_EQ(1U, args.size());
    const bool debug_mode = args[0].GetBool();
    g_crux_browser_process->ad_block_service()->SetDebugMode(debug_mode);
    g_crux_browser_process->ad_block_service()->DropDATCache();
  }

  void DropDATCache(const base::ListValue& args) {
    CHECK_EQ(0U, args.size());
    g_crux_browser_process->ad_block_service()->DropDATCache();
  }

  void OnGetDebugInfo(const std::string& callback_id,
                      base::DictValue mem_info,
                      std::pair<base::DictValue, base::DictValue> debug_info) {
    if (!IsJavascriptAllowed()) {
      return;
    }
    base::DictValue result;
    result.Set("default_engine", std::move(debug_info.first));
    result.Set("additional_engine", std::move(debug_info.second));
    result.Set("memory", std::move(mem_info));
    result.Set("debug_mode",
               g_crux_browser_process->ad_block_service()->IsDebugMode());
    ResolveJavascriptCallback(base::Value(callback_id), result);
  }

  base::WeakPtrFactory<CruxAdblockInternalsMessageHandler> weak_ptr_factory_{
      this};
};

}  // namespace

CruxAdblockInternalsUI::CruxAdblockInternalsUI(content::WebUI* web_ui)
    : content::WebUIController(web_ui) {
  CreateAndAddWebUIDataSource(web_ui, kAdblockInternalsHost,
                              kCruxAdblockInternalsGenerated,
                              IDR_CRUX_ADBLOCK_INTERNALS_HTML);

  web_ui->AddMessageHandler(
      std::make_unique<CruxAdblockInternalsMessageHandler>());
}

CruxAdblockInternalsUI::~CruxAdblockInternalsUI() = default;
