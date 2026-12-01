/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_SIGNIN_INTERNAL_IDENTITY_MANAGER_CRUX_MUTABLE_PROFILE_OAUTH2_TOKEN_SERVICE_DELEGATE_H_
#define CRUX_COMPONENTS_SIGNIN_INTERNAL_IDENTITY_MANAGER_CRUX_MUTABLE_PROFILE_OAUTH2_TOKEN_SERVICE_DELEGATE_H_

#include <memory>

#include "base/memory/raw_ptr.h"
#include "components/signin/internal/identity_manager/mutable_profile_oauth2_token_service_delegate.h"

class CruxMutableProfileOAuth2TokenServiceDelegate
    : public MutableProfileOAuth2TokenServiceDelegate {
 public:
  CruxMutableProfileOAuth2TokenServiceDelegate(
      SigninClient* client,
      AccountTrackerService* account_tracker_service,
      network::NetworkConnectionTracker* network_connection_tracker,
      scoped_refptr<TokenWebData> token_web_data,
      RevokeAllTokensOnLoad revoke_all_tokens_on_load,
      std::unique_ptr<TokenBindingHelper> token_binding_helper,
      FixRequestErrorCallback fix_request_error_callback);
  ~CruxMutableProfileOAuth2TokenServiceDelegate() override;
  CruxMutableProfileOAuth2TokenServiceDelegate(
      const CruxMutableProfileOAuth2TokenServiceDelegate&) = delete;
  CruxMutableProfileOAuth2TokenServiceDelegate& operator=(
      const CruxMutableProfileOAuth2TokenServiceDelegate&) = delete;

  void LoadCredentialsInternal(
      const CoreAccountId& primary_account_id) override;

 private:
  raw_ptr<AccountTrackerService> account_tracker_service_ = nullptr;
};

#endif  // CRUX_COMPONENTS_SIGNIN_INTERNAL_IDENTITY_MANAGER_CRUX_MUTABLE_PROFILE_OAUTH2_TOKEN_SERVICE_DELEGATE_H_
