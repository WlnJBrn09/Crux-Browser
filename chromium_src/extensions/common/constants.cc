/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "base/containers/map_util.h"

#include <extensions/common/constants.cc>

namespace extensions_mv2 {

namespace {

// Checks kCruxHosted and kWebStoreHosted maps are in consistent state at
// compile time. Keys of one map should be the values of another.
consteval bool CheckExtensionMaps() {
  for (const auto& [crux_hosted_key, crux_hosted_value] : kCruxHosted) {
    if (crux_hosted_value.empty()) {
      // skip Crux-hosted extension which doesn't have the WebStore
      // counterpart.
      continue;
    }

    bool ok = false;
    for (const auto& [webstore_hosted_key, webstore_hosted_value] :
         kWebStoreHosted) {
      if (crux_hosted_value == webstore_hosted_key &&
          crux_hosted_key == webstore_hosted_value) {
        ok = true;
        break;
      }
    }
    if (!ok) {
      return false;
    }
  }
  return true;
}

static_assert(CheckExtensionMaps(),
              "kCruxHosted & kWebStoreHosted aren't consistent");
}  // namespace

bool IsKnownCruxHostedExtension(const extensions::ExtensionId& id) {
  return kCruxHosted.contains(id);
}

bool IsKnownWebStoreHostedExtension(const extensions::ExtensionId& id) {
  return kWebStoreHosted.contains(id);
}

std::optional<extensions::ExtensionId> GetCruxHostedExtensionId(
    const extensions::ExtensionId& webstore_extension_id) {
  if (const auto* fnd =
          base::FindOrNull(kWebStoreHosted, webstore_extension_id)) {
    return extensions::ExtensionId(*fnd);
  }
  return std::nullopt;
}

std::optional<extensions::ExtensionId> GetWebStoreHostedExtensionId(
    const extensions::ExtensionId& crux_hosted_extension_id) {
  if (const auto* fnd =
          base::FindOrNull(kCruxHosted, crux_hosted_extension_id)) {
    return extensions::ExtensionId(*fnd);
  }
  return std::nullopt;
}

}  // namespace extensions_mv2
