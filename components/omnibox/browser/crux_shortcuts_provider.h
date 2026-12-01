/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_OMNIBOX_BROWSER_CRUX_SHORTCUTS_PROVIDER_H_
#define CRUX_COMPONENTS_OMNIBOX_BROWSER_CRUX_SHORTCUTS_PROVIDER_H_

#include "components/omnibox/browser/shortcuts_provider.h"

class CruxShortcutsProvider : public ShortcutsProvider {
 public:
  using ShortcutsProvider::ShortcutsProvider;

  CruxShortcutsProvider(const CruxShortcutsProvider&) = delete;
  CruxShortcutsProvider& operator=(const CruxShortcutsProvider&) = delete;

  void Start(const AutocompleteInput& input, bool minimal_changes) override;

 private:
  ~CruxShortcutsProvider() override;
};

#endif  // CRUX_COMPONENTS_OMNIBOX_BROWSER_CRUX_SHORTCUTS_PROVIDER_H_
