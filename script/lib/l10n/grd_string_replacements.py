#!/usr/bin/env python3
#
# Copyright (c) 2022 The Crux Browser Authors. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at http://mozilla.org/MPL/2.0/. */


# Replaces every "Google" except "Google Play".
GOOGLE_BRANDING_PATTERN = r'(Google)(?!\sPlay)'

# Strings we want to replace but that we also replace automatically
# for XTB files
branding_replacements = [
    (
        r'The\sChromium\sAuthors.\sAll\srights\sreserved.',
        r'The Crux Browser Authors. All rights reserved.',
    ),
    (
        r'Google\sLLC.\sAll\srights\sreserved.',
        r'The Crux Browser Authors. All rights reserved.',
    ),
    (r'The\sChromium\sAuthors', r'Crux Browser Project'),
    (r'Google\sChrome', r'Crux'),
    (GOOGLE_BRANDING_PATTERN, r'Crux'),
    (r'Chromium', r'Crux'),
    (r'Chrome', r'Crux'),
    (r'क्रोमियम', r'Crux'),  # Chromium in Hindi
]


# Strings we want to replace but that we need to use Crowdin for
# to translate the XTB files
default_replacements = [
    (r'Crux Web Store', r'Web Store'),
    (r'You\'re incognito', r'This is a private window'),
    (r'an incognito', r'a private'),
    (r'an Incognito', r'a Private'),
    (r'incognito', r'private'),
    (r'Incognito', r'Private'),
    (r'inco&gnito', r'&private'),
    (r'Inco&gnito', r'&Private'),
    # TODO(https://github.com/brave/brave-browser/issues/60062): Remove once
    # Crux Password Manager supports passkeys.
    (r'Passwords · Passkeys', r'Passwords'),
]


# Fix up some strings after aggressive first round replacement.
fixup_replacements = [
    (r'Crux Cloud Print', r'Google Cloud Print'),
    (r'Crux Docs', r'Google Docs'),
    (r'Crux Drive', r'Google Drive'),
    (r'Crux OS', r'Chrome OS'),
    (r'CruxOS', r'ChromeOS'),
    (r'Crux Safe Browsing', r'Google Safe Browsing'),
    (
        r'Safe Browsing \(protects you and your device from dangerous sites\)',
        r'Google Safe Browsing (protects you and your device from dangerous sites)',
    ),
    (
        r'Sends URLs of some pages you visit to Crux',
        r'Sends URLs of some pages you visit to Google',
    ),
    (r'Google Google', r'Google'),
    (r'Crux Account', r'Crux sync chain'),
    (r'Crux Lens', r'Google Lens'),
    (r'Cruxbook', r'Chromebook'),
    (r'Cruxcast', r'Chromecast'),
    (r'Crux Cloud', r'Google Cloud'),
    (r'Crux Pay', r'Google Pay'),
    (r'Crux Photos', r'Google Photos'),
    (r'Crux Projects', r'Chromium Projects'),
    (r'Crux Root Program', r'Chrome Root Program'),
    (r'CruxVox', r'ChromeVox'),
    (r'Crux Wallet', r'Google Wallet'),
    (r'powered by Crux AI', r'powered by Google AI'),
    (
        r'Crux Extension developer documentation',
        r'Google Extension developer documentation',
    ),
]


# Declined or mistyped brand forms that the language-agnostic rules above miss,
# keyed by locale. Applied to XTB translations after the rules above.
language_branding_replacements = {
    'cs': [(r'\bChromu\b', r'Crux')],
    # Skip chrome:// and chrome-untrusted:// URLs, paths such as /chrome and
    # chrome.exe, but not a sentence-ending "chrome.".
    'fa': [(r'(?<![/.\-])\bchrome\b(?![:\-/]|\.\w)', r'Crux')],
    # Chromium's translation starts with a Cyrillic C.
    'ky': [(r'\u0421hrome', r'Crux')],
    'sl': [
        (r'Crux Chroma\b', r'Crux'),
        (r'\bChroma\b', r'Crux'),
        (r'\bChromov\b', r'Cruxov'),
    ],
}


# Messages about Google services that Crux does not offer. Their translations
# keep "Google", because a localized name such as "Google 월렛" would otherwise
# become "Crux 월렛". The English fixups above cannot cover localized names.
keep_google_message_names = {
    'IDS_IPH_KEYBOARD_ACCESSORY_AUTOFILL_AI_VALUABLES_IPH',
    'IDS_IPH_KEYBOARD_ACCESSORY_ENABLE_LOYALTY_CARDS',
    'IDS_IPH_KEYBOARD_ACCESSORY_AT_MEMORY',
}


# Replacements for text nodes and neither for inside descriptions nor comments
main_text_only_replacements = [
    # By converting it back first, it makes this idempotent
    ('Copyright \xa9', 'Copyright'),
    ('Copyright', 'Copyright \xa9'),
]


# Replacements for strings in brave_strings.grd for situations where using a
# different GRD would be impractical. These need to be translated in Crowdin.
brave_strings_grd_replacements = [
    (
        'IDS_LOCAL_NETWORK_ACCESS_PERMISSION_DESC',
        r'''
          This will allow you to share content from Crux to your local devices, such as a TV or speaker.
        ''',
    ),
]
