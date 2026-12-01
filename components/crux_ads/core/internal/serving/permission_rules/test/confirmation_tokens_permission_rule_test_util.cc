/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/permission_rules/test/confirmation_tokens_permission_rule_test_util.h"

#include "crux/components/crux_ads/core/internal/account/tokens/confirmation_tokens/test/confirmation_tokens_test_util.h"

namespace crux_ads::test {

void ForceConfirmationTokensPermissionRule() {
  RefillConfirmationTokens(/*count=*/50);
}

}  // namespace crux_ads::test
