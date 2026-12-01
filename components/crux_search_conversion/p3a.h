// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_SEARCH_CONVERSION_P3A_H_
#define CRUX_COMPONENTS_CRUX_SEARCH_CONVERSION_P3A_H_

#include "crux/components/crux_search_conversion/types.h"

class PrefRegistrySimple;
class PrefService;

namespace crux_search_conversion {
namespace p3a {

inline constexpr char kSearchPromoButtonHistogramName[] =
    "Crux.Search.Promo.Button";
inline constexpr char kSearchPromoBannerBHistogramName[] =
    "Crux.Search.Promo.BannerB";
inline constexpr char kSearchPromoBannerCHistogramName[] =
    "Crux.Search.Promo.BannerC";
inline constexpr char kSearchPromoBannerDHistogramName[] =
    "Crux.Search.Promo.BannerD";
inline constexpr char kSearchPromoDDGBannerCHistogramName[] =
    "Crux.Search.Promo.DDGBannerC";
inline constexpr char kSearchPromoDDGBannerDHistogramName[] =
    "Crux.Search.Promo.DDGBannerD";

inline constexpr char kSearchPromoNTPHistogramName[] =
    "Crux.Search.Promo.NewTabPage";
inline constexpr char kSearchQueriesBeforeChurnHistogramName[] =
    "Crux.Search.QueriesBeforeChurn";

void RegisterLocalStatePrefs(PrefRegistrySimple* registry);
void RegisterLocalStatePrefsForMigration(PrefRegistrySimple* registry);
void MigrateObsoleteLocalStatePrefs(PrefService* local_state);

void RecordPromoShown(PrefService* prefs, ConversionType type);
void RecordPromoTrigger(PrefService* prefs, ConversionType type);

void RecordLocationBarQuery(PrefService* prefs);
void RecordDefaultEngineConversion(PrefService* prefs);
void RecordDefaultEngineChurn(PrefService* prefs);

}  // namespace p3a
}  // namespace crux_search_conversion

#endif  // CRUX_COMPONENTS_CRUX_SEARCH_CONVERSION_P3A_H_
