// Copyright (c) 2019 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_SHIELDS_CORE_BROWSER_CRUX_SHIELDS_TEST_UTILS_H_
#define CRUX_COMPONENTS_CRUX_SHIELDS_CORE_BROWSER_CRUX_SHIELDS_TEST_UTILS_H_

#include <stdint.h>

#include "base/auto_reset.h"
#include "base/token.h"

namespace crux_shields {

class ScopedStableFarblingTokensForTesting {
 public:
  // The seed value determines whether the farbling is random or deterministic.
  // If the seed is 0, the farbling is random (production mode). If the seed is
  // non-zero, the farbling is deterministic.
  // |profile_token| set to an empty base::Token() removes the randomness
  // introduced by the additonal profile level entropy.
  explicit ScopedStableFarblingTokensForTesting(uint32_t seed,
                                                base::Token profile_token);
  ~ScopedStableFarblingTokensForTesting();

 private:
  base::AutoReset<uint32_t> scoped_stable_farbling_token_seed_;
  base::AutoReset<std::optional<base::Token>> profile_token_;
};

}  // namespace crux_shields

#endif  // CRUX_COMPONENTS_CRUX_SHIELDS_CORE_BROWSER_CRUX_SHIELDS_TEST_UTILS_H_
