/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_IMPORT_DATA_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_IMPORT_DATA_HANDLER_H_

#include <memory>
#include <unordered_map>

#include "base/memory/weak_ptr.h"
#include "crux/browser/ui/webui/settings/crux_importer_observer.h"
#include "build/build_config.h"
#include "chrome/browser/ui/webui/settings/import_data_handler.h"
#include "content/public/browser/web_contents_observer.h"

namespace settings {

// This class checks whether Crux has full disk access permission to import
// safari data on macOS. ImportDataHandler::StartImport() will be run after
// checking disk access permission. If Crux doesn't have that permission, this
// will launch tab modal dialog to notify users about this lack of permission.

// We should display tab modal dialog after import dialog is closed from webui.
// To do that, this observes web contents to launch dialog after import dialog
// closed. If dialog is launched right after notifying import failure,
// dialog will be closed immediately because tab modal dialog is closed with
// new navigation start and tab is newly loaded for closing webui import dialog.
// The reason why native tab modal dialog is used here is to avoid modifying
// upstream import html/js source code.
class CruxImportDataHandler : public ImportDataHandler,
                                      content::WebContentsObserver {
 public:
  CruxImportDataHandler();
  ~CruxImportDataHandler() override;

  CruxImportDataHandler(const CruxImportDataHandler&) = delete;
  CruxImportDataHandler& operator=(const CruxImportDataHandler&) = delete;

 protected:
  using ContinueImportCallback = base::OnceCallback<void()>;

  const user_data_importer::SourceProfile& GetSourceProfileAt(
      int browser_index);
  void HandleImportData(const base::ListValue& args);
  // ImportDataHandler overrides:
  void StartImport(const user_data_importer::SourceProfile& source_profile,
                   uint16_t imported_items) override;

  void StartImportImpl(const user_data_importer::SourceProfile& source_profile,
                       uint16_t imported_items,
                       Profile* profile);
  virtual void NotifyImportProgress(
      const user_data_importer::SourceProfile& source_profile,
      const base::DictValue& info);
  virtual void OnImportEnded(
      const user_data_importer::SourceProfile& source_profile);

  void OnJavascriptDisallowed() override;

  void OnStartImport(const user_data_importer::SourceProfile& source_profile,
                     uint16_t imported_items);
#if BUILDFLAG(IS_MAC)
  void CheckDiskAccess(uint16_t imported_items,
                       base::FilePath source_path,
                       user_data_importer::ImporterType importer_type,
                       ContinueImportCallback callback);
  void OnGetDiskAccessPermission(ContinueImportCallback callback,
                                 base::FilePath source_path,
                                 bool allowed);

  // content::WebContentsObserver overrides:
  void DidStopLoading() override;

  bool guide_dialog_is_requested_ = false;
#endif
 private:
  std::unordered_map<base::FilePath, std::unique_ptr<CruxImporterObserver>>
      import_observers_;
  base::WeakPtrFactory<CruxImportDataHandler> weak_factory_{this};
};

}  // namespace settings

#endif  // CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_IMPORT_DATA_HANDLER_H_
