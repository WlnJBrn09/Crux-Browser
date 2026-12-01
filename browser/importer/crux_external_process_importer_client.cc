/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/importer/crux_external_process_importer_client.h"

#include <utility>

#include "base/functional/bind.h"
#include "crux/browser/importer/crux_in_process_importer_bridge.h"
#include "chrome/grit/generated_resources.h"
#include "content/public/browser/service_process_host.h"

bool ShouldUseCruxImporter(user_data_importer::ImporterType type) {
  switch (type) {
    case user_data_importer::TYPE_CHROME:
    case user_data_importer::TYPE_EDGE_CHROMIUM:
    case user_data_importer::TYPE_VIVALDI:
    case user_data_importer::TYPE_OPERA:
    case user_data_importer::TYPE_YANDEX:
    case user_data_importer::TYPE_WHALE:
    case user_data_importer::TYPE_CRUX:
      return true;
    default:
      return false;
  }
}

template <>
inline sandbox::mojom::Sandbox
content::GetServiceSandboxType<crux::mojom::ProfileImport>() {
  return sandbox::mojom::Sandbox::kNoSandbox;
}

CruxExternalProcessImporterClient::CruxExternalProcessImporterClient(
    base::WeakPtr<ExternalProcessImporterHost> importer_host,
    const user_data_importer::SourceProfile& source_profile,
    uint16_t items,
    InProcessImporterBridge* bridge)
    : ExternalProcessImporterClient(importer_host,
                                    source_profile,
                                    items,
                                    bridge) {}

CruxExternalProcessImporterClient::
    ~CruxExternalProcessImporterClient() = default;

void CruxExternalProcessImporterClient::Start() {
  if (!ShouldUseCruxImporter(source_profile_.importer_type)) {
    ExternalProcessImporterClient::Start();
    return;
  }

  AddRef();  // balanced in Cleanup.

  auto options = content::ServiceProcessHost::Options()
                     .WithDisplayName(IDS_UTILITY_PROCESS_PROFILE_IMPORTER_NAME)
                     .Pass();
  content::ServiceProcessHost::Launch(
      crux_profile_import_.BindNewPipeAndPassReceiver(), std::move(options));

  crux_profile_import_.set_disconnect_handler(
      base::BindOnce(&ExternalProcessImporterClient::OnProcessCrashed, this));

  base::flat_map<uint32_t, std::string> localized_strings;
  crux_profile_import_->StartImport(
      source_profile_, items_, localized_strings,
      receiver_.BindNewPipeAndPassRemote(),
      crux_receiver_.BindNewPipeAndPassRemote());
}

void CruxExternalProcessImporterClient::Cancel() {
  if (!ShouldUseCruxImporter(source_profile_.importer_type)) {
    ExternalProcessImporterClient::Cancel();
    return;
  }

  if (cancelled_)
    return;

  cancelled_ = true;
  crux_profile_import_->CancelImport();
  CloseMojoHandles();
  Release();
}

void CruxExternalProcessImporterClient::CloseMojoHandles() {
  if (!ShouldUseCruxImporter(source_profile_.importer_type)) {
    ExternalProcessImporterClient::CloseMojoHandles();
    return;
  }

  crux_profile_import_.reset();
  crux_receiver_.reset();
  receiver_.reset();
}

void CruxExternalProcessImporterClient::OnImportItemFinished(
    user_data_importer::ImportItem import_item) {
  if (!ShouldUseCruxImporter(source_profile_.importer_type)) {
    ExternalProcessImporterClient::OnImportItemFinished(import_item);
    return;
  }

  if (cancelled_)
    return;

  bridge_->NotifyItemEnded(import_item);
  crux_profile_import_->ReportImportItemFinished(import_item);
}

void CruxExternalProcessImporterClient::OnCreditCardImportReady(
    const std::u16string& name_on_card,
    const std::u16string& expiration_month,
    const std::u16string& expiration_year,
    const std::u16string& decrypted_card_number,
    const std::string& origin) {
  if (cancelled_)
    return;

  static_cast<CruxInProcessImporterBridge*>(
      bridge_.get())->SetCreditCard(name_on_card,
                                    expiration_month,
                                    expiration_year,
                                    decrypted_card_number,
                                    origin);
}
