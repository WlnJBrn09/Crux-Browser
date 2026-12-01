/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_CHROMIUM_SRC_EXTENSIONS_COMMON_CONSTANTS_H_
#define CRUX_CHROMIUM_SRC_EXTENSIONS_COMMON_CONSTANTS_H_

#include "extensions/buildflags/buildflags.h"

#if !BUILDFLAG(ENABLE_EXTENSIONS_CORE)
// Builds without the extensions system cannot include extensions deps.
namespace extensions {
inline constexpr char kExtensionScheme[] = "chrome-extension";
}
#else
#include <extensions/common/constants.h>  // IWYU pragma: export

#include <array>
#include <optional>
#include <string>

#include "base/containers/fixed_flat_map.h"
#include "extensions/common/extension_id.h"

inline constexpr int kCruxActionLeftMarginExtra = -2;

inline constexpr char crux_extension_id[] = "mnojpmjdmbbfmejpflffifhffcmidifd";
inline constexpr char crl_set_extension_id[] =
    "hfnkpimlhhgieaddgfemjhofmfblmnib";

inline constexpr char google_translate_extension_id[] =
    "aapbdbdomjkkjkaonfhkkikfgjllcleb";

namespace extensions_mv2 {

inline constexpr char kNoScriptId[] = "bgkmgpgeempochogfoddiobpbhdfgkdi";
inline constexpr char kUBlockId[] = "jcokkipkhhgiakinbnnplhkdbjbgcgpe";
inline constexpr char kUMatrixId[] = "fplfeajmkijmaeldaknocljmmoebdgmk";
inline constexpr char kAdGuardId[] = "ejoelgckfgogkoppbgkklbbjdkjdbmen";

inline constexpr char kWebStoreNoScriptId[] =
    "doojmbjmlfjjnbmnoijecmcbfeoakpjm";
inline constexpr char kWebStoreUBlockId[] = "cjpalhdlnbpafiamejdnhcphjbkeiagm";
inline constexpr char kWebStoreUMatrixId[] = "ogfcmafjalglgifnmanfmnieipoejdcf";
inline constexpr char kWebStoreAdGuardId[] = "gfggjaccafhcbfogfkogggoepomehbjl";

inline constexpr auto kCruxHosted =
    base::MakeFixedFlatMap<std::string_view, std::string_view>(
        {{kNoScriptId, kWebStoreNoScriptId},
         {kUBlockId, kWebStoreUBlockId},
         {kUMatrixId, kWebStoreUMatrixId},
         {kAdGuardId, kWebStoreAdGuardId}});

inline constexpr auto kWebStoreHosted =
    base::MakeFixedFlatMap<std::string_view, std::string_view>(
        {{kWebStoreNoScriptId, kNoScriptId},
         {kWebStoreUBlockId, kUBlockId},
         {kWebStoreUMatrixId, kUMatrixId},
         {kWebStoreAdGuardId, kAdGuardId}});

// In future there can be more crux-hosted mv2 extensions than published on
// WebStore.
static_assert(kCruxHosted.size() >= kWebStoreHosted.size());

namespace internal {
consteval std::array<std::string_view, kCruxHosted.size()>
GetPreconfiguredManifestV2Extensions() {
  // This can be made more idiomatic once Chromium style allows
  // std::views::keys
  std::array<std::string_view, kCruxHosted.size()> result{};
  std::ranges::transform(kCruxHosted, result.begin(),
                         [](const auto& p) { return p.first; });
  return result;
}
}  // namespace internal

inline constexpr auto kPreconfiguredManifestV2Extensions =
    internal::GetPreconfiguredManifestV2Extensions();

static_assert(kPreconfiguredManifestV2Extensions.size() == kCruxHosted.size());

EXTENSIONS_EXPORT bool IsKnownCruxHostedExtension(
    const extensions::ExtensionId& id);
EXTENSIONS_EXPORT bool IsKnownWebStoreHostedExtension(
    const extensions::ExtensionId& id);

// Returns the Crux-hosted extension id for a given WebStore-hosted.
// In case if the given id is unknown returns nullopt.
EXTENSIONS_EXPORT std::optional<extensions::ExtensionId>
GetCruxHostedExtensionId(const extensions::ExtensionId& webstore_extension_id);

// Returns the WebStore-hosted extension id for a given Crux-hosted.
// In case if the given id is unknown returns nullopt.
EXTENSIONS_EXPORT std::optional<extensions::ExtensionId>
GetWebStoreHostedExtensionId(
    const extensions::ExtensionId& crux_hosted_extension_id);

}  // namespace extensions_mv2

#endif

#endif  // CRUX_CHROMIUM_SRC_EXTENSIONS_COMMON_CONSTANTS_H_
