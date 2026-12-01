/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/issuers/token_issuers/confirmation_token_issuer_util.h"

#include <cstddef>

#include "crux/components/crux_ads/core/internal/account/issuers/issuers_feature.h"
#include "crux/components/crux_ads/core/internal/account/issuers/issuers_info.h"

namespace crux_ads {

bool IsConfirmationTokenIssuerValid(const IssuersInfo& issuers) {
  return !issuers.confirmation_token_issuer.public_keys.empty() &&
         issuers.confirmation_token_issuer.public_keys.size() <=
             kMaximumTokenIssuerPublicKeys.Get();
}

}  // namespace crux_ads
