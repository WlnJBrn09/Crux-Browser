/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_AUTOCOMPLETE_CRUX_AUTOCOMPLETE_SCHEME_CLASSIFIER_H_
#define CRUX_BROWSER_AUTOCOMPLETE_CRUX_AUTOCOMPLETE_SCHEME_CLASSIFIER_H_

#include <string>

#include "chrome/browser/autocomplete/chrome_autocomplete_scheme_classifier.h"

class CruxAutocompleteSchemeClassifier
    : public ChromeAutocompleteSchemeClassifier {
 public:
  explicit CruxAutocompleteSchemeClassifier(Profile* profile);
  CruxAutocompleteSchemeClassifier(const CruxAutocompleteSchemeClassifier&) =
      delete;
  CruxAutocompleteSchemeClassifier& operator=(
      const CruxAutocompleteSchemeClassifier&) = delete;
  ~CruxAutocompleteSchemeClassifier() override;

  metrics::OmniboxInputType GetInputTypeForScheme(
      const std::string& scheme) const override;
};

#endif  // CRUX_BROWSER_AUTOCOMPLETE_CRUX_AUTOCOMPLETE_SCHEME_CLASSIFIER_H_

