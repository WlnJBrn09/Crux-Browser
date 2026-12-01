/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ORIGIN_CRUX_ORIGIN_SETTINGS_HANDLER_IMPL_H_
#define CRUX_COMPONENTS_CRUX_ORIGIN_CRUX_ORIGIN_SETTINGS_HANDLER_IMPL_H_

#include "crux/components/crux_origin/mojom/crux_origin_settings.mojom.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/receiver.h"

namespace crux_origin {
class CruxOriginService;

class CruxOriginSettingsHandlerImpl
    : public mojom::CruxOriginSettingsHandler {
 public:
  explicit CruxOriginSettingsHandlerImpl(
      CruxOriginService* crux_origin_service);
  ~CruxOriginSettingsHandlerImpl() override;

  CruxOriginSettingsHandlerImpl(const CruxOriginSettingsHandlerImpl&) =
      delete;
  CruxOriginSettingsHandlerImpl& operator=(
      const CruxOriginSettingsHandlerImpl&) = delete;

  void BindInterface(
      mojo::PendingReceiver<mojom::CruxOriginSettingsHandler> receiver);

  // mojom::CruxOriginSettingsHandler:
  void IsCruxOriginUser(IsCruxOriginUserCallback callback) override;
  void RefreshPurchaseState(RefreshPurchaseStateCallback callback) override;
  void IsPolicyControlledByCruxOrigin(
      const std::string& policy_key,
      IsPolicyControlledByCruxOriginCallback callback) override;
  void GetPolicyValue(const std::string& policy_key,
                      GetPolicyValueCallback callback) override;
  void SetPolicyValue(const std::string& policy_key,
                      bool value,
                      SetPolicyValueCallback callback) override;
  void GetNeedsRestart(GetNeedsRestartCallback callback) override;
  void ProceedFree(ProceedFreeCallback callback) override;

 private:
  raw_ptr<CruxOriginService> crux_origin_service_;
  mojo::Receiver<mojom::CruxOriginSettingsHandler> receiver_{this};
};

}  // namespace crux_origin

#endif  // CRUX_COMPONENTS_CRUX_ORIGIN_CRUX_ORIGIN_SETTINGS_HANDLER_IMPL_H_
