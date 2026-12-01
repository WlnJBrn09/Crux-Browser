/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/autocomplete/crux_autocomplete_scheme_classifier.h"

#include <string>

#include "base/strings/string_util.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/constants/url_constants.h"
#include "chrome/browser/profiles/profile.h"
#include "components/prefs/pref_service.h"

CruxAutocompleteSchemeClassifier::CruxAutocompleteSchemeClassifier(
    Profile* profile)
    : ChromeAutocompleteSchemeClassifier(profile) {}

CruxAutocompleteSchemeClassifier::~CruxAutocompleteSchemeClassifier() =
    default;

// Without this override, typing in crux:// URLs will search Google
metrics::OmniboxInputType
CruxAutocompleteSchemeClassifier::GetInputTypeForScheme(
    const std::string& scheme) const {
  if (scheme.empty()) {
    return metrics::OmniboxInputType::EMPTY;
  }
  if (base::IsStringASCII(scheme) &&
      base::EqualsCaseInsensitiveASCII(scheme, kCruxUIScheme)) {
    return metrics::OmniboxInputType::URL;
  }

  return ChromeAutocompleteSchemeClassifier::GetInputTypeForScheme(scheme);
}
