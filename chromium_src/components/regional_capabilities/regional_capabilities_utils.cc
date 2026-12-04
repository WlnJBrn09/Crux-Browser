/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "components/regional_capabilities/regional_capabilities_utils.h"

#include "base/check.h"
#include "base/check_op.h"
#include "base/containers/fixed_flat_map.h"
#include "base/containers/flat_map.h"
#include "base/containers/map_util.h"
#include "base/containers/span.h"
#include "crux/components/search_engines/crux_prepopulated_engines.h"
#include "components/prefs/pref_service.h"
#include "components/search_engines/search_engines_pref_names.h"

// Use Crux's lists of per-country engines.
#define GetPrepopulatedEngines GetPrepopulatedEngines_UnUsed
#include <components/regional_capabilities/regional_capabilities_utils.cc>
#undef GetPrepopulatedEngines

namespace regional_capabilities {

namespace {

// ****************************************************************************
// IMPORTANT! If you make changes to any of the search engine mappings below,
// it's critical to also increment the value `kCruxCurrentDataVersion` in
// `crux/components/search_engines/crux_prepopulated_engines.h`.
// ****************************************************************************

// Default order in which engines will appear in the UI.
// LINT.IfChange
constexpr TemplateURLPrepopulateData::CruxPrepopulatedEngineID
    kCruxEnginesDefault[] = {
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_GOOGLE,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_QWANT,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_BING,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_STARTPAGE,
};
// LINT.ThenChange(//crux/components/search_engines/crux_prepopulated_engines.h:kCruxCurrentDataVersion)

// Variations of the order / default options by country.
// LINT.IfChange
constexpr TemplateURLPrepopulateData::CruxPrepopulatedEngineID
    kCruxEnginesWithEcosia[] = {
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_GOOGLE,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_QWANT,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_BING,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_STARTPAGE,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_ECOSIA,
};
// LINT.ThenChange(//crux/components/search_engines/crux_prepopulated_engines.h:kCruxCurrentDataVersion)

// LINT.IfChange
constexpr TemplateURLPrepopulateData::CruxPrepopulatedEngineID
    kCruxEnginesWithYandex[] = {
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_GOOGLE,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_QWANT,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_BING,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_STARTPAGE,
};
// LINT.ThenChange(//crux/components/search_engines/crux_prepopulated_engines.h:kCruxCurrentDataVersion)

// LINT.IfChange
constexpr TemplateURLPrepopulateData::CruxPrepopulatedEngineID
    kCruxEnginesDE[] = {
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO_DE,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_QWANT,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_GOOGLE,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_BING,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_STARTPAGE,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_ECOSIA,
};
// LINT.ThenChange(//crux/components/search_engines/crux_prepopulated_engines.h:kCruxCurrentDataVersion)

// LINT.IfChange
constexpr TemplateURLPrepopulateData::CruxPrepopulatedEngineID
    kCruxEnginesFR[] = {
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_QWANT,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_GOOGLE,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_BING,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_STARTPAGE,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_ECOSIA,
};
// LINT.ThenChange(//crux/components/search_engines/crux_prepopulated_engines.h:kCruxCurrentDataVersion)

// LINT.IfChange
constexpr TemplateURLPrepopulateData::CruxPrepopulatedEngineID
    kCruxEnginesAUIE[] = {
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO_AU_NZ_IE,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_GOOGLE,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_QWANT,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_BING,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_STARTPAGE,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_ECOSIA,
};
// LINT.ThenChange(//crux/components/search_engines/crux_prepopulated_engines.h:kCruxCurrentDataVersion)

// LINT.IfChange
constexpr TemplateURLPrepopulateData::CruxPrepopulatedEngineID
    kCruxEnginesJP[] = {
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YAHOO_JP,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_GOOGLE,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_QWANT,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_BING,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_STARTPAGE,
};
// LINT.ThenChange(//crux/components/search_engines/crux_prepopulated_engines.h:kCruxCurrentDataVersion)

// LINT.IfChange
constexpr TemplateURLPrepopulateData::CruxPrepopulatedEngineID
    kCruxEnginesKR[] = {
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_NAVER,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DAUM,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_GOOGLE,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO,
};
// LINT.ThenChange(//crux/components/search_engines/crux_prepopulated_engines.h:kCruxCurrentDataVersion)

// LINT.IfChange
constexpr TemplateURLPrepopulateData::CruxPrepopulatedEngineID
    kCruxEnginesNZ[] = {
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO_AU_NZ_IE,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_GOOGLE,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_QWANT,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_BING,
        TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_STARTPAGE,
};
// LINT.ThenChange(//crux/components/search_engines/crux_prepopulated_engines.h:kCruxCurrentDataVersion)

// A map to keep track of a full list of default engines for countries
// that don't use the default list.
// LINT.IfChange
constexpr auto kDefaultEnginesByCountryIdMap = base::MakeFixedFlatMap<
    country_codes::CountryId,
    base::span<const TemplateURLPrepopulateData::CruxPrepopulatedEngineID>>(
    {{country_codes::CountryId("AM"), kCruxEnginesWithYandex},
     {country_codes::CountryId("AT"), kCruxEnginesWithEcosia},
     {country_codes::CountryId("AU"), kCruxEnginesAUIE},
     {country_codes::CountryId("AZ"), kCruxEnginesWithYandex},
     {country_codes::CountryId("BE"), kCruxEnginesWithEcosia},
     {country_codes::CountryId("BY"), kCruxEnginesWithYandex},
     {country_codes::CountryId("CA"), kCruxEnginesWithEcosia},
     {country_codes::CountryId("CH"), kCruxEnginesWithEcosia},
     {country_codes::CountryId("DE"), kCruxEnginesDE},
     {country_codes::CountryId("DK"), kCruxEnginesWithEcosia},
     {country_codes::CountryId("ES"), kCruxEnginesWithEcosia},
     {country_codes::CountryId("FI"), kCruxEnginesWithEcosia},
     {country_codes::CountryId("FR"), kCruxEnginesFR},
     {country_codes::CountryId("GB"), kCruxEnginesWithEcosia},
     {country_codes::CountryId("GR"), kCruxEnginesWithEcosia},
     {country_codes::CountryId("HU"), kCruxEnginesWithEcosia},
     {country_codes::CountryId("IE"), kCruxEnginesAUIE},
     {country_codes::CountryId("IT"), kCruxEnginesWithEcosia},
     {country_codes::CountryId("JP"), kCruxEnginesJP},
     {country_codes::CountryId("KG"), kCruxEnginesWithYandex},
     {country_codes::CountryId("KR"), kCruxEnginesKR},
     {country_codes::CountryId("KZ"), kCruxEnginesWithYandex},
     {country_codes::CountryId("LU"), kCruxEnginesWithEcosia},
     {country_codes::CountryId("MD"), kCruxEnginesWithYandex},
     {country_codes::CountryId("NL"), kCruxEnginesWithEcosia},
     {country_codes::CountryId("NO"), kCruxEnginesWithEcosia},
     {country_codes::CountryId("NZ"), kCruxEnginesNZ},
     {country_codes::CountryId("PT"), kCruxEnginesWithEcosia},
     {country_codes::CountryId("RU"), kCruxEnginesWithYandex},
     {country_codes::CountryId("SE"), kCruxEnginesWithEcosia},
     {country_codes::CountryId("TJ"), kCruxEnginesWithYandex},
     {country_codes::CountryId("TM"), kCruxEnginesWithYandex},
     {country_codes::CountryId("US"), kCruxEnginesWithEcosia},
     {country_codes::CountryId("UZ"), kCruxEnginesWithYandex}});
// LINT.ThenChange(//crux/components/search_engines/crux_prepopulated_engines.h:kCruxCurrentDataVersion)

// Builds a vector of PrepulatedEngine objects from the given array of
// |engine_ids|.
std::vector<raw_ptr<const TemplateURLPrepopulateData::PrepopulatedEngine>>
GetEnginesFromEngineIDs(
    base::span<const TemplateURLPrepopulateData::CruxPrepopulatedEngineID>
        engine_ids) {
  std::vector<raw_ptr<const TemplateURLPrepopulateData::PrepopulatedEngine>>
      engines;
  for (TemplateURLPrepopulateData::CruxPrepopulatedEngineID engine_id :
       engine_ids) {
    const auto* engine = base::FindPtrOrNull(
        TemplateURLPrepopulateData::kCruxEngines, engine_id);
    CHECK(engine);
    engines.push_back(engine);
  }
  return engines;
}

// Uses crux_engines_XX localized arrays of engine IDs instead of Chromium's
// localized arrays of PrepopulatedEngines to construct the vector of
// TemplateURLData.
std::vector<raw_ptr<const TemplateURLPrepopulateData::PrepopulatedEngine>>
GetCruxPrepopulatedEnginesForCountryID(country_codes::CountryId country_id) {
  base::span<const TemplateURLPrepopulateData::CruxPrepopulatedEngineID>
      crux_engine_ids = kCruxEnginesDefault;

  // Check for a per-country override of this list
  const auto* country_engines =
      base::FindOrNull(kDefaultEnginesByCountryIdMap, country_id);
  if (country_engines) {
    crux_engine_ids = *country_engines;
  }
  DCHECK_GT(crux_engine_ids.size(), 0ul);

  // Build a vector PrepopulatedEngines from
  // TemplateURLPrepopulateData::CruxPrepopulatedEngineIDs.
  std::vector<raw_ptr<const TemplateURLPrepopulateData::PrepopulatedEngine>>
      engines = GetEnginesFromEngineIDs(crux_engine_ids);
  DCHECK(engines.size() == crux_engine_ids.size());

  return engines;
}

// A versioned map tracking the singular default search engine per-country.
//
// When a profile is created, the current value for `kCruxCurrentDataVersion`
// in `//crux/components/search_engines/crux_prepopulated_engines.h`
// is stored as a profile preference.
//
// See:
// - `SetDefaultSearchVersion` in `//crux/browser/profiles/profile_util.cc`
// - `//crux/browser/profiles/crux_profile_manager.cc` where it is called
//
// If that person resets the profile using crux://settings/reset, we need to
// set the default search engine back to what it was when the profile was
// originally created. This way, a person doesn't get a new unexpected default
// when they reset the profile; it goes back to the original value.
TemplateURLPrepopulateData::CruxPrepopulatedEngineID GetDefaultSearchEngine(
    country_codes::CountryId country_id,
    int version) {
  // LINT.IfChange
  const TemplateURLPrepopulateData::CruxPrepopulatedEngineID default_v6 =
      TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_GOOGLE;
  static constexpr auto kContentV6 = base::MakeFixedFlatMap<
      country_codes::CountryId,
      TemplateURLPrepopulateData::CruxPrepopulatedEngineID>({
      {country_codes::CountryId("AU"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO_AU_NZ_IE},
      {country_codes::CountryId("DE"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO_DE},
      {country_codes::CountryId("FR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_QWANT},
      {country_codes::CountryId("IE"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO_AU_NZ_IE},
      {country_codes::CountryId("NZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO_AU_NZ_IE},
  });
  static constexpr auto kContentV8 = base::MakeFixedFlatMap<
      country_codes::CountryId,
      TemplateURLPrepopulateData::CruxPrepopulatedEngineID>({
      {country_codes::CountryId("AM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("AU"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO_AU_NZ_IE},
      {country_codes::CountryId("AZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("BY"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("DE"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO_DE},
      {country_codes::CountryId("FR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_QWANT},
      {country_codes::CountryId("IE"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO_AU_NZ_IE},
      {country_codes::CountryId("KG"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("KZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("MD"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("NZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO_AU_NZ_IE},
      {country_codes::CountryId("RU"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TJ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("UZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
  });
  static constexpr auto kContentV16 = base::MakeFixedFlatMap<
      country_codes::CountryId,
      TemplateURLPrepopulateData::CruxPrepopulatedEngineID>({
      {country_codes::CountryId("AM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("AZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("BY"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("FR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_QWANT},
      {country_codes::CountryId("KG"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("KZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("MD"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("RU"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TJ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("UZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
  });
  static constexpr auto kContentV17 = base::MakeFixedFlatMap<
      country_codes::CountryId,
      TemplateURLPrepopulateData::CruxPrepopulatedEngineID>({
      {country_codes::CountryId("AM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("AZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("BY"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("CA"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("DE"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("FR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("GB"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("KG"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("KZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("MD"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("RU"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TJ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("US"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("UZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
  });

  static constexpr auto kContentV20 = base::MakeFixedFlatMap<
      country_codes::CountryId,
      TemplateURLPrepopulateData::CruxPrepopulatedEngineID>({
      {country_codes::CountryId("AM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("AT"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("AZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("BY"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("CA"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("DE"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("ES"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("FR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("GB"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("KG"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("KZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("MD"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("MX"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("RU"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TJ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("US"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("UZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
  });

  static constexpr auto kContentV21 = base::MakeFixedFlatMap<
      country_codes::CountryId,
      TemplateURLPrepopulateData::CruxPrepopulatedEngineID>({
      {country_codes::CountryId("AM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("AR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("AT"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("AZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("BR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("BY"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("CA"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("DE"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("ES"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("FR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("GB"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("KG"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("KZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("MD"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("MX"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("RU"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TJ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("US"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("UZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
  });
  static constexpr auto kContentV22 = base::MakeFixedFlatMap<
      country_codes::CountryId,
      TemplateURLPrepopulateData::CruxPrepopulatedEngineID>({
      {country_codes::CountryId("AM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("AR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("AT"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("AZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("BR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("BY"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("CA"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("DE"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("ES"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("FR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("GB"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("IN"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("KG"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("KZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("MD"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("MX"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("RU"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TJ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("US"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("UZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
  });
  static constexpr auto kContentV25 = base::MakeFixedFlatMap<
      country_codes::CountryId,
      TemplateURLPrepopulateData::CruxPrepopulatedEngineID>({
      {country_codes::CountryId("AM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("AR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("AT"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("AZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("BR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("BY"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("CA"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("DE"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("ES"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("FR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("GB"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("IN"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("KG"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("KR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_NAVER},
      {country_codes::CountryId("KZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("MD"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("MX"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("RU"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TJ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("US"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("UZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
  });
  // Updated default for IT.
  static constexpr auto kContentV26 = base::MakeFixedFlatMap<
      country_codes::CountryId,
      TemplateURLPrepopulateData::CruxPrepopulatedEngineID>({
      {country_codes::CountryId("AM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("AR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("AT"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("AZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("BR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("BY"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("CA"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("DE"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("ES"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("FR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("GB"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("IN"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("IT"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("KG"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("KR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_NAVER},
      {country_codes::CountryId("KZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("MD"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("MX"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("RU"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TJ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("US"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("UZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
  });
  // Updated default for AU.
  static constexpr auto kContentV30 = base::MakeFixedFlatMap<
      country_codes::CountryId,
      TemplateURLPrepopulateData::CruxPrepopulatedEngineID>({
      {country_codes::CountryId("AM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("AR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("AT"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("AU"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("AZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("BR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("BY"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("CA"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("DE"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("ES"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("FR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("GB"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("IN"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("IT"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("KG"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("KR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_NAVER},
      {country_codes::CountryId("KZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("MD"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("MX"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("RU"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TJ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("US"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("UZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
  });

  // Updated default for JP.
  static constexpr auto kContentV31 = base::MakeFixedFlatMap<
      country_codes::CountryId,
      TemplateURLPrepopulateData::CruxPrepopulatedEngineID>({
      {country_codes::CountryId("AM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("AR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("AT"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("AU"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("AZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("BR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("BY"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("CA"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("DE"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("ES"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("FR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("GB"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("IN"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("IT"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("JP"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YAHOO_JP},
      {country_codes::CountryId("KG"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("KR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_NAVER},
      {country_codes::CountryId("KZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("MD"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("MX"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("RU"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TJ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("US"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX},
      {country_codes::CountryId("UZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
  });

  // DuckDuckGo everywhere (with its regional variants), except where a
  // regional engine is what people there expect.
  const TemplateURLPrepopulateData::CruxPrepopulatedEngineID default_v36 =
      TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO;
  static constexpr auto kContentV36 = base::MakeFixedFlatMap<
      country_codes::CountryId,
      TemplateURLPrepopulateData::CruxPrepopulatedEngineID>({
      {country_codes::CountryId("AM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("AU"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO_AU_NZ_IE},
      {country_codes::CountryId("AZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("BY"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("DE"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO_DE},
      {country_codes::CountryId("IE"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO_AU_NZ_IE},
      {country_codes::CountryId("JP"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YAHOO_JP},
      {country_codes::CountryId("KG"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("KR"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_NAVER},
      {country_codes::CountryId("KZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("MD"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("NZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO_AU_NZ_IE},
      {country_codes::CountryId("RU"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TJ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("TM"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
      {country_codes::CountryId("UZ"),
       TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_YANDEX},
  });
  // LINT.ThenChange(//crux/components/search_engines/crux_prepopulated_engines.h:kCruxCurrentDataVersion)

  if (version > 35) {
    const auto* v36 = base::FindOrNull(kContentV36, country_id);
    return v36 ? *v36 : default_v36;
  }

  const TemplateURLPrepopulateData::CruxPrepopulatedEngineID* content;

  if (version > 30) {
    content = base::FindOrNull(kContentV31, country_id);
  } else if (version > 29) {
    content = base::FindOrNull(kContentV30, country_id);
  } else if (version > 25) {
    content = base::FindOrNull(kContentV26, country_id);
  } else if (version > 24) {
    content = base::FindOrNull(kContentV25, country_id);
  } else if (version > 21) {
    content = base::FindOrNull(kContentV22, country_id);
  } else if (version > 20) {
    content = base::FindOrNull(kContentV21, country_id);
  } else if (version > 19) {
    content = base::FindOrNull(kContentV20, country_id);
  } else if (version > 16) {
    content = base::FindOrNull(kContentV17, country_id);
  } else if (version > 15) {
    content = base::FindOrNull(kContentV16, country_id);
  } else if (version > 7) {
    content = base::FindOrNull(kContentV8, country_id);
  } else {
    content = base::FindOrNull(kContentV6, country_id);
  }

  if (!content) {
    return default_v6;
  }
  return *content;
}

}  // namespace

std::vector<raw_ptr<const TemplateURLPrepopulateData::PrepopulatedEngine>>
GetPrepopulatedEngines(CountryId country_id,
                       PrefService& prefs,
                       SearchEngineListType search_engine_list_type) {
  return GetCruxPrepopulatedEnginesForCountryID(country_id);
}

TemplateURLPrepopulateData::CruxPrepopulatedEngineID GetDefaultEngine(
    CountryId country_id,
    PrefService& prefs) {
  int version = TemplateURLPrepopulateData::kCruxCurrentDataVersion;
  if (prefs.HasPrefPath(::prefs::kCruxDefaultSearchVersion)) {
    version = prefs.GetInteger(::prefs::kCruxDefaultSearchVersion);
  }

  return GetDefaultSearchEngine(country_id, version);
}

}  // namespace regional_capabilities
