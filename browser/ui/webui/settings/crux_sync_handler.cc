// Copyright (c) 2020 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/settings/crux_sync_handler.h"

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "base/check.h"
#include "base/check_op.h"
#include "base/functional/bind.h"
#include "base/logging.h"
#include "base/notreached.h"
#include "base/strings/string_number_conversions.h"
#include "base/strings/utf_string_conversions.h"
#include "crux/components/crux_sync/crux_sync_prefs.h"
#include "crux/components/crux_sync/crypto/crypto.h"
#include "crux/components/crux_sync/qr_code_data.h"
#include "crux/components/crux_sync/sync_service_impl_helper.h"
#include "crux/components/crux_sync/time_limited_words.h"
#include "crux/components/sync/service/crux_sync_service_impl.h"
#include "crux/grit/crux_generated_resources.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/sync/device_info_sync_service_factory.h"
#include "chrome/browser/sync/sync_service_factory.h"
#include "components/qr_code_generator/bitmap_generator.h"
#include "components/sync/engine/sync_protocol_error.h"
#include "components/sync/service/sync_user_settings.h"
#include "components/sync_device_info/device_info_sync_service.h"
#include "components/sync_device_info/device_info_tracker.h"
#include "components/sync_device_info/local_device_info_provider.h"
#include "content/public/browser/web_ui.h"
#include "ui/base/clipboard/scoped_clipboard_writer.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/base/webui/web_ui_util.h"

using crux_sync::TimeLimitedWords;

namespace {

std::string GetSyncCodeValidationErrorString(
    TimeLimitedWords::ValidationStatus validation_result) {
  using ValidationStatus = TimeLimitedWords::ValidationStatus;
  switch (validation_result) {
    case ValidationStatus::kWrongWordsNumber:
    case ValidationStatus::kNotValidPureWords:
      return l10n_util::GetStringUTF8(IDS_CRUX_SYNC_CODE_INVALID);
    case ValidationStatus::kVersionDeprecated:
      return l10n_util::GetStringUTF8(
          IDS_CRUX_SYNC_CODE_FROM_DEPRECATED_VERSION);
    case ValidationStatus::kExpired:
      return l10n_util::GetStringUTF8(IDS_CRUX_SYNC_CODE_EXPIRED);
    case ValidationStatus::kValidForTooLong:
      return l10n_util::GetStringUTF8(IDS_CRUX_SYNC_CODE_VALID_FOR_TOO_LONG);
    case ValidationStatus::kValid:
      // kValid means no error and we don't display any error when all is ok
      return "OK";
  }
  NOTREACHED() << "Unexpected value for TimeLimitedWords::ValidationStatus: "
               << std::to_underlying(validation_result);
}

}  // namespace

CruxSyncHandler::CruxSyncHandler() : weak_ptr_factory_(this) {}

CruxSyncHandler::~CruxSyncHandler() = default;

void CruxSyncHandler::RegisterMessages() {
  profile_ = Profile::FromWebUI(web_ui());
  web_ui()->RegisterMessageCallback(
      "SyncGetDeviceList",
      base::BindRepeating(&CruxSyncHandler::HandleGetDeviceList,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "SyncSetupSetSyncCode",
      base::BindRepeating(&CruxSyncHandler::HandleSetSyncCode,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "SyncSetupGetSyncCode",
      base::BindRepeating(&CruxSyncHandler::HandleGetSyncCode,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "SyncSetupGetPureSyncCode",
      base::BindRepeating(&CruxSyncHandler::HandleGetPureSyncCode,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "SyncGetQRCode", base::BindRepeating(&CruxSyncHandler::HandleGetQRCode,
                                           base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "SyncSetupReset", base::BindRepeating(&CruxSyncHandler::HandleReset,
                                            base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "SyncDeleteDevice",
      base::BindRepeating(&CruxSyncHandler::HandleDeleteDevice,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "SyncPermanentlyDeleteAccount",
      base::BindRepeating(&CruxSyncHandler::HandlePermanentlyDeleteAccount,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "SyncGetWordsCount",
      base::BindRepeating(&CruxSyncHandler::HandleSyncGetWordsCount,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "SyncCopySyncCodeToClipboard",
      base::BindRepeating(&CruxSyncHandler::HandleCopySyncCodeToClipboard,
                          base::Unretained(this)));
}

void CruxSyncHandler::OnJavascriptAllowed() {
  syncer::DeviceInfoTracker* tracker = GetDeviceInfoTracker();
  DCHECK(tracker);
  if (tracker) {
    device_info_tracker_observer_.Reset();
    device_info_tracker_observer_.Observe(tracker);
  }
}

void CruxSyncHandler::OnJavascriptDisallowed() {
  device_info_tracker_observer_.Reset();
}

void CruxSyncHandler::OnDeviceInfoChange() {
  if (IsJavascriptAllowed()) {
    FireWebUIListener("device-info-changed", GetSyncDeviceList());
  }
}

void CruxSyncHandler::HandleGetDeviceList(const base::ListValue& args) {
  AllowJavascript();
  CHECK_EQ(1U, args.size());
  ResolveJavascriptCallback(args[0], GetSyncDeviceList());
}

void CruxSyncHandler::HandleGetSyncCode(const base::ListValue& args) {
  AllowJavascript();
  CHECK_EQ(1U, args.size());

  auto* sync_service = GetSyncService();
  std::string sync_code;
  if (sync_service) {
    sync_code = sync_service->GetOrCreateSyncCode();
  }

  auto time_limited_sync_code = TimeLimitedWords::GenerateForNow(sync_code);
  if (time_limited_sync_code.has_value()) {
    ResolveJavascriptCallback(args[0],
                              base::Value(time_limited_sync_code.value()));
  } else {
    LOG(ERROR) << "Failed to generate time limited sync code, "
               << TimeLimitedWords::GenerateResultToText(
                      time_limited_sync_code.error());
    RejectJavascriptCallback(args[0], base::Value());
  }
}

void CruxSyncHandler::HandleCopySyncCodeToClipboard(
    const base::ListValue& args) {
  AllowJavascript();
  CHECK_EQ(2U, args.size());
  CHECK(args[1].is_string());
  const std::string time_limited_sync_code = args[1].GetString();

  {
    ui::ScopedClipboardWriter scw(ui::ClipboardBuffer::kCopyPaste);
    scw.WriteText(base::UTF8ToUTF16(time_limited_sync_code));
    scw.MarkAsConfidential();
  }

  ResolveJavascriptCallback(args[0].Clone(), base::Value());
}

void CruxSyncHandler::HandleGetPureSyncCode(const base::ListValue& args) {
  AllowJavascript();
  CHECK_EQ(1U, args.size());

  auto* sync_service = GetSyncService();
  std::string sync_code;
  if (sync_service) {
    sync_code = sync_service->GetOrCreateSyncCode();
  }

  ResolveJavascriptCallback(args[0], base::Value(sync_code));
}

void CruxSyncHandler::HandleGetQRCode(const base::ListValue& args) {
  AllowJavascript();
  CHECK_EQ(2U, args.size());
  CHECK(args[1].is_string());
  const std::string time_limited_sync_code = args[1].GetString();

  // Sync code arrives here with time-limit 25th word, remove it to get proper
  // pure seed for QR generation  (QR codes have their own expiry)
  auto pure_words_with_status =
      TimeLimitedWords::ParseIgnoreDate(time_limited_sync_code);
  CHECK(pure_words_with_status.has_value());
  CHECK_NE(pure_words_with_status.value().size(), 0u);

  std::vector<uint8_t> seed;
  if (!crux_sync::crypto::PassphraseToBytes32(pure_words_with_status.value(),
                                               &seed)) {
    LOG(ERROR) << "invalid sync code when generating qr code";
    RejectJavascriptCallback(args[0], base::Value("invalid sync code"));
    return;
  }

  // QR code version 3 can only carry 84 bytes so we hex encode 32 bytes
  // seed then we will have 64 bytes input data
  const std::string sync_code_hex = base::HexEncode(seed);
  const std::string qr_code_string =
      crux_sync::QrCodeData::CreateWithActualDate(sync_code_hex)->ToJson();

  auto qr_image = qr_code_generator::GenerateBitmap(
      base::as_byte_span(qr_code_string),
      qr_code_generator::ModuleStyle::kCircles,
      qr_code_generator::LocatorStyle::kRounded,
      qr_code_generator::CenterImage::kDino,
      qr_code_generator::QuietZone::kWillBeAddedByClient);

  if (!qr_image.has_value()) {
    VLOG(1) << "QR code generator failure: "
            << std::to_underlying(qr_image.error());
    ResolveJavascriptCallback(args[0].Clone(), base::Value(false));
    return;
  }

  const std::string data_url = webui::GetBitmapDataUrl(qr_image.value());
  ResolveJavascriptCallback(args[0].Clone(), base::Value(data_url));
}

void CruxSyncHandler::HandleSetSyncCode(const base::ListValue& args) {
  AllowJavascript();
  CHECK_EQ(2U, args.size());
  CHECK(args[1].is_string());
  const std::string time_limited_sync_code = args[1].GetString();
  if (time_limited_sync_code.empty()) {
    LOG(ERROR) << "No sync code parameter provided!";
    RejectJavascriptCallback(
        args[0].Clone(), l10n_util::GetStringUTF8(IDS_CRUX_SYNC_CODE_EMPTY));
    return;
  }

  auto pure_words_with_status = TimeLimitedWords::Parse(time_limited_sync_code);

  if (!pure_words_with_status.has_value()) {
    LOG(ERROR) << "Could not validate a sync code, validation_result="
               << static_cast<int>(pure_words_with_status.error()) << " "
               << GetSyncCodeValidationErrorString(
                      pure_words_with_status.error());
    RejectJavascriptCallback(args[0],
                             base::Value(GetSyncCodeValidationErrorString(
                                 pure_words_with_status.error())));
    return;
  }

  CHECK(!pure_words_with_status.value().empty());

  auto* sync_service = GetSyncService();
  if (!sync_service) {
    LOG(ERROR) << "Cannot get sync_service";
    RejectJavascriptCallback(
        args[0].Clone(),
        l10n_util::GetStringUTF8(IDS_CRUX_SYNC_INTERNAL_SETUP_ERROR));
    return;
  }

  base::Value callback_id_arg(args[0].Clone());
  sync_service->SetJoinChainResultCallback(base::BindOnce(
      &CruxSyncHandler::OnJoinChainResult, weak_ptr_factory_.GetWeakPtr(),
      std::move(callback_id_arg)));

  if (!sync_service->SetSyncCode(pure_words_with_status.value())) {
    RejectJavascriptCallback(
        args[0].Clone(),
        l10n_util::GetStringUTF8(IDS_CRUX_SYNC_INTERNAL_SETUP_ERROR));
    return;
  }

  // Originally it was invoked through
  // #2 syncer::SyncPrefs::SetSyncRequested()
  // #3 settings::PeopleHandler::MarkFirstSetupComplete()
  // #4 settings::PeopleHandler::OnDidClosePage()
  // #4 crux_sync_subpage.js didNavigateAwayFromSyncPage()
  // #5 crux_sync_subpage.js onNavigateAwayFromPage_()
  // But we forcing it here because we need detect the case when we are trying
  // to join the deleted chain. So we allow Sync system to proceed and then
  // we will set the result at CruxSyncHandler::OnJoinChainResult.
  // Otherwise we will not let to send request to the server.

  sync_service->GetUserSettings()->SetInitialSyncFeatureSetupComplete();
}

void CruxSyncHandler::OnJoinChainResult(base::Value callback_id, bool result) {
  if (result) {
    ResolveJavascriptCallback(callback_id, base::Value(true));
  } else {
    std::string errorText =
        l10n_util::GetStringUTF8(IDS_CRUX_SYNC_JOINING_DELETED_ACCOUNT);
    RejectJavascriptCallback(callback_id, base::Value(errorText));
  }
}

void CruxSyncHandler::HandleReset(const base::ListValue& args) {
  AllowJavascript();
  CHECK_EQ(1U, args.size());

  auto* sync_service = GetSyncService();
  if (!sync_service) {
    ResolveJavascriptCallback(args[0], base::Value(true));
    return;
  }

  base::Value callback_id_arg(args[0].Clone());
  auto* device_info_sync_service =
      DeviceInfoSyncServiceFactory::GetForProfile(profile_);
  crux_sync::ResetSync(sync_service, device_info_sync_service,
                        base::BindOnce(&CruxSyncHandler::OnResetDone,
                                       weak_ptr_factory_.GetWeakPtr(),
                                       std::move(callback_id_arg)));
}

void CruxSyncHandler::OnAccountPermanentlyDeleted(
    base::Value callback_id,
    const syncer::SyncProtocolError& sync_protocol_error) {
  if (sync_protocol_error.error_description.empty()) {
    ResolveJavascriptCallback(callback_id, base::Value(true));
  } else {
    RejectJavascriptCallback(
        callback_id, base::Value(sync_protocol_error.error_description));
  }
}

void CruxSyncHandler::HandlePermanentlyDeleteAccount(
    const base::ListValue& args) {
  AllowJavascript();
  CHECK_EQ(1U, args.size());

  auto* sync_service = GetSyncService();
  if (!sync_service) {
    RejectJavascriptCallback(
        args[0].Clone(),
        l10n_util::GetStringUTF8(IDS_CRUX_SYNC_INTERNAL_ACCOUNT_DELETE_ERROR));
    return;
  }

  base::Value callback_id_arg(args[0].Clone());
  sync_service->PermanentlyDeleteAccount(base::BindOnce(
      &CruxSyncHandler::OnAccountPermanentlyDeleted,
      weak_ptr_factory_.GetWeakPtr(), std::move(callback_id_arg)));
}

void CruxSyncHandler::HandleDeleteDevice(const base::ListValue& args) {
  AllowJavascript();
  CHECK_EQ(2U, args.size());
  CHECK(args[1].is_string());
  const std::string device_guid = args[1].GetString();

  if (device_guid.empty()) {
    LOG(ERROR) << "No device id to remove!";
    RejectJavascriptCallback(args[0], base::Value(false));
    return;
  }

  auto* sync_service = GetSyncService();
  if (!sync_service) {
    ResolveJavascriptCallback(args[0], base::Value(false));
    return;
  }

  auto* device_info_sync_service =
      DeviceInfoSyncServiceFactory::GetForProfile(profile_);
  crux_sync::DeleteDevice(sync_service, device_info_sync_service, device_guid);
  ResolveJavascriptCallback(args[0], base::Value(true));
}

syncer::CruxSyncServiceImpl* CruxSyncHandler::GetSyncService() const {
  return SyncServiceFactory::IsSyncAllowed(profile_)
             ? static_cast<syncer::CruxSyncServiceImpl*>(
                   SyncServiceFactory::GetForProfile(profile_))
             : nullptr;
}

syncer::DeviceInfoTracker* CruxSyncHandler::GetDeviceInfoTracker() const {
  auto* device_info_sync_service =
      DeviceInfoSyncServiceFactory::GetForProfile(profile_);
  return device_info_sync_service->GetDeviceInfoTracker();
}

syncer::LocalDeviceInfoProvider* CruxSyncHandler::GetLocalDeviceInfoProvider()
    const {
  auto* device_info_sync_service =
      DeviceInfoSyncServiceFactory::GetForProfile(profile_);
  return device_info_sync_service->GetLocalDeviceInfoProvider();
}

void CruxSyncHandler::OnResetDone(base::Value callback_id) {
  ResolveJavascriptCallback(callback_id, base::Value(true));
}

base::ListValue CruxSyncHandler::GetSyncDeviceList() {
  AllowJavascript();
  syncer::DeviceInfoTracker* tracker = GetDeviceInfoTracker();
  DCHECK(tracker);
  const syncer::DeviceInfo* local_device_info =
      GetLocalDeviceInfoProvider()->GetLocalDeviceInfo();

  base::ListValue device_list;

  for (const auto& device : tracker->GetAllCruxDeviceInfo()) {
    auto device_value = device.ToValue();
    bool is_current_device =
        local_device_info && local_device_info->guid() == device.guid();
    device_value.Set("isCurrentDevice", is_current_device);
    device_value.Set("guid", device.guid());
    device_value.Set(
        "supportsSelfDelete",
        !is_current_device && device.self_delete_support() ==
                                  syncer::SelfDeleteSupport::kSupported);

    device_list.Append(std::move(device_value));
  }

  return device_list;
}

void CruxSyncHandler::HandleSyncGetWordsCount(const base::ListValue& args) {
  AllowJavascript();
  CHECK_EQ(2U, args.size());
  CHECK(args[1].is_string());
  const std::string time_limited_sync_code = args[1].GetString();
  ResolveJavascriptCallback(
      args[0].Clone(),
      base::Value(TimeLimitedWords::GetWordsCount(time_limited_sync_code)));
}
