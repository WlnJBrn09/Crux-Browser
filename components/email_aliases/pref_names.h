/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_EMAIL_ALIASES_PREF_NAMES_H_
#define CRUX_COMPONENTS_EMAIL_ALIASES_PREF_NAMES_H_

namespace email_aliases::prefs {

inline constexpr char kEmailAliasesEnabled[] = "crux.email_aliases.enabled";

// Preference key for storing the aliases notes.
inline constexpr char kEmailAliasesNotes[] = "crux.email_aliases.notes";

// Set to true once the user has at least one alias.
inline constexpr char kAliasesPresent[] = "crux.email_aliases.aliases_present";

// Weekly storage list for clipboard copy count metric.
inline constexpr char kClipboardCopyCountStorage[] =
    "crux.email_aliases.clipboard_copy_count_storage";

// Set to true once the settings page access method metric has been recorded.
inline constexpr char kSettingsPageMethodReported[] =
    "crux.email_aliases.settings_page_method_reported";

inline constexpr char kPromoShown[] = "crux.email_aliases.promo_shown";

// Whether to suggest email aliases in autofill.
inline constexpr char kEmailAliasesNewAliasAutofillSuggestionEnabled[] =
    "crux.email_aliases.new_alias_autofill_suggestion_enabled";

// List of alias email addresses cached from the last successful refresh.
inline constexpr char kCachedAliases[] = "crux.email_aliases.cached_aliases";

}  // namespace email_aliases::prefs

#endif  // CRUX_COMPONENTS_EMAIL_ALIASES_PREF_NAMES_H_
