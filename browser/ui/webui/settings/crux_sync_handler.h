// Copyright (c) 2020 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_SYNC_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_SYNC_HANDLER_H_

#include "base/memory/raw_ptr.h"
#include "base/memory/weak_ptr.h"
#include "base/scoped_observation.h"
#include "base/values.h"
#include "chrome/browser/ui/webui/settings/settings_page_ui_handler.h"
#include "components/sync/engine/sync_protocol_error.h"
#include "components/sync_device_info/device_info_tracker.h"

namespace syncer {
class DeviceInfoTracker;
class LocalDeviceInfoProvider;
class CruxSyncServiceImpl;
}  // namespace syncer
class Profile;

class CruxSyncHandler : public settings::SettingsPageUIHandler,
                         public syncer::DeviceInfoTracker::Observer {
 public:
  CruxSyncHandler();
  CruxSyncHandler(const CruxSyncHandler&) = delete;
  CruxSyncHandler& operator=(const CruxSyncHandler&) = delete;
  ~CruxSyncHandler() override;

  // syncer::DeviceInfoTracker::Observer
  void OnDeviceInfoChange() override;

 private:
  // SettingsPageUIHandler overrides:
  void RegisterMessages() override;
  void OnJavascriptAllowed() override;
  void OnJavascriptDisallowed() override;

  // Custom message handlers:
  void HandleGetDeviceList(const base::ListValue& args);
  void HandleGetSyncCode(const base::ListValue& args);
  void HandleGetPureSyncCode(const base::ListValue& args);
  void HandleSetSyncCode(const base::ListValue& args);
  void HandleGetQRCode(const base::ListValue& args);
  void HandleReset(const base::ListValue& args);
  void HandleDeleteDevice(const base::ListValue& args);
  void HandlePermanentlyDeleteAccount(const base::ListValue& args);
  void HandleSyncGetWordsCount(const base::ListValue& args);
  void HandleCopySyncCodeToClipboard(const base::ListValue& args);

  void OnResetDone(base::Value callback_id);
  void OnAccountPermanentlyDeleted(base::Value callback_id,
                                   const syncer::SyncProtocolError& spe);

  void OnJoinChainResult(base::Value callback_id, bool result);

  base::ListValue GetSyncDeviceList();
  syncer::CruxSyncServiceImpl* GetSyncService() const;
  syncer::DeviceInfoTracker* GetDeviceInfoTracker() const;
  syncer::LocalDeviceInfoProvider* GetLocalDeviceInfoProvider() const;

  raw_ptr<Profile> profile_ = nullptr;

  // Manages observer lifetimes.
  base::ScopedObservation<syncer::DeviceInfoTracker,
                          syncer::DeviceInfoTracker::Observer>
      device_info_tracker_observer_{this};

  base::WeakPtrFactory<CruxSyncHandler> weak_ptr_factory_;

  friend class CruxSyncHandlerUnittest;
};

#endif  // CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_SYNC_HANDLER_H_
