/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/components/omnibox/browser/crux_fake_autocomplete_provider_client.h"

#include "base/memory/scoped_refptr.h"
#include "crux/components/omnibox/browser/crux_omnibox_prefs.h"
#include "components/bookmarks/browser/bookmark_model.h"
#include "components/bookmarks/test/test_bookmark_client.h"
#include "components/omnibox/browser/shortcuts_backend.h"

CruxFakeAutocompleteProviderClient::CruxFakeAutocompleteProviderClient()
    : bookmark_model_(bookmarks::TestBookmarkClient::CreateModel()),
      pref_service_(std::make_unique<TestingPrefServiceSimple>()) {
  omnibox::RegisterCruxProfilePrefs(pref_service_->registry());
}

CruxFakeAutocompleteProviderClient::~CruxFakeAutocompleteProviderClient() =
    default;

PrefService* CruxFakeAutocompleteProviderClient::GetPrefs() const {
  return pref_service_.get();
}

bookmarks::BookmarkModel*
CruxFakeAutocompleteProviderClient::GetBookmarkModel() {
  return bookmark_model_.get();
}

scoped_refptr<ShortcutsBackend>
CruxFakeAutocompleteProviderClient::GetShortcutsBackend() {
  return shortcuts_backend_;
}

scoped_refptr<ShortcutsBackend>
CruxFakeAutocompleteProviderClient::GetShortcutsBackendIfExists() {
  return shortcuts_backend_;
}
