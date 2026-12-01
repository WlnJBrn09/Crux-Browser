/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/global_state/global_state.h"

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsGlobalStateTest : public test::TestBase {};

TEST_F(CruxAdsGlobalStateTest, HasInstance) {
  // Act & Assert
  EXPECT_TRUE(GlobalState::HasInstance());
}

}  // namespace crux_ads
