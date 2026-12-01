/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_REDEEM_CONFIRMATION_NON_REWARD_URL_REQUEST_BUILDERS_CREATE_NON_REWARD_CONFIRMATION_URL_REQUEST_BUILDER_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_REDEEM_CONFIRMATION_NON_REWARD_URL_REQUEST_BUILDERS_CREATE_NON_REWARD_CONFIRMATION_URL_REQUEST_BUILDER_H_

#include <string>

#include "crux/components/crux_ads/core/internal/account/confirmations/confirmation_info.h"
#include "crux/components/crux_ads/core/internal/common/url/request_builder/url_request_builder_interface.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

class GURL;

namespace crux_ads {

class CreateNonRewardConfirmationUrlRequestBuilder final
    : public UrlRequestBuilderInterface {
 public:
  explicit CreateNonRewardConfirmationUrlRequestBuilder(
      ConfirmationInfo confirmation);

  // UrlRequestBuilderInterface:
  mojom::UrlRequestInfoPtr Build() override;

 private:
  GURL BuildUrl() const;

  std::string BuildBody() const;

  const ConfirmationInfo confirmation_;
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_REDEEM_CONFIRMATION_NON_REWARD_URL_REQUEST_BUILDERS_CREATE_NON_REWARD_CONFIRMATION_URL_REQUEST_BUILDER_H_
