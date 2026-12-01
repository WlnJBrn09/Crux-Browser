/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/components/omnibox/browser/promotion_utils.h"

#include "base/check.h"
#include "base/strings/string_number_conversions.h"
#include "crux/components/crux_search_conversion/types.h"
#include "crux/components/crux_search_conversion/utils.h"
#include "components/omnibox/browser/autocomplete_match.h"
#include "components/omnibox/browser/autocomplete_result.h"

using crux_search_conversion::ConversionType;
using crux_search_conversion::GetPromoURL;

namespace {
constexpr char kCruxSearchPromotionTypeProperty[] =
    "crux_search_promotion_type_property";
}  // namespace

void SortCruxSearchPromotionMatch(AutocompleteResult* result) {
  DCHECK(result);

  if (result->size() == 0)
    return;

  // If first match is not from search query with default provider,
  // it means there are better matches from other providers.
  // In this case, remove the promotion match from |result|.
  // NOTE: kSearchWhatYouTyped : The input is a search query (with the
  // default engine).
  if (result->begin()->type !=
      omnibox::AutocompleteMatchType::kSearchWhatYouTyped) {
    result->EraseMatchesWhere(IsCruxSearchPromotionMatch);
    return;
  }

  // Put banner type match at last.
  result->MoveMatchToBeLast(IsCruxSearchPromotionMatch);
}

bool IsCruxSearchPromotionMatch(const AutocompleteMatch& match) {
  return GetConversionTypeFromMatch(match) != ConversionType::kNone;
}

ConversionType GetConversionTypeFromMatch(const AutocompleteMatch& match) {
  // TODO: `GetAdditionalInfoForDebugging()` shouldn't be used for non-debugging
  // purposes.
  const std::string type_string =
      match.GetAdditionalInfoForDebugging(kCruxSearchPromotionTypeProperty);
  // |match| doesn't have type info.
  if (type_string.empty())
    return ConversionType::kNone;
  int type_int;
  if (!base::StringToInt(type_string, &type_int))
    return ConversionType::kNone;
  const ConversionType type = static_cast<ConversionType>(type_int);
  CHECK((type >= ConversionType::kBannerTypeB &&
         type <= ConversionType::kDDGBannerTypeD));
  return type;
}

void SetConversionTypeToMatch(ConversionType type, AutocompleteMatch* match) {
  match->RecordAdditionalInfo(kCruxSearchPromotionTypeProperty,
                              static_cast<int>(type));
}
