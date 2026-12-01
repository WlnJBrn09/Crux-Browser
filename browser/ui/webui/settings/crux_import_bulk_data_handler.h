/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_IMPORT_BULK_DATA_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_IMPORT_BULK_DATA_HANDLER_H_

#include <memory>
#include <optional>

#include "base/containers/flat_set.h"
#include "base/functional/callback.h"
#include "base/memory/weak_ptr.h"
#include "crux/browser/ui/webui/settings/crux_import_data_handler.h"
#include "crux/browser/ui/webui/settings/crux_importer_observer.h"
#include "build/build_config.h"

namespace settings {

// This class handles bulk requests to import multiple profiles to
// new target Crux profiles.
class CruxImportBulkDataHandler : public CruxImportDataHandler {
 public:
  CruxImportBulkDataHandler();
  ~CruxImportBulkDataHandler() override;

  using ProfileReadyCallback = base::OnceCallback<void(Profile* profile)>;

  CruxImportBulkDataHandler(const CruxImportBulkDataHandler&) = delete;
  CruxImportBulkDataHandler& operator=(const CruxImportBulkDataHandler&) =
      delete;

 protected:
  void HandleImportDataBulk(const base::ListValue& args);

  std::optional<int> GetProfileIndex(
      const user_data_importer::SourceProfile& source_profile);

  void PrepareProfile(const std::u16string& name,
                      ProfileReadyCallback callback);

  void ProfileReadyForImport(
      const user_data_importer::SourceProfile& source_profile,
      uint16_t imported_items,
      Profile* profile);
  // CruxImportDataHandler
  void NotifyImportProgress(
      const user_data_importer::SourceProfile& source_profile,
      const base::DictValue& info) override;
  void OnImportEnded(
      const user_data_importer::SourceProfile& source_profile) override;

  // SettingsPageUIHandler
  void RegisterMessages() override;

  // ImportDataHandler overrides:
  void StartImport(const user_data_importer::SourceProfile& source_profile,
                   uint16_t imported_items) override;

 private:
  base::flat_set<int> importing_profiles_;
  base::WeakPtrFactory<CruxImportBulkDataHandler> weak_factory_{this};
};

}  // namespace settings

#endif  // CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_IMPORT_BULK_DATA_HANDLER_H_
