# Copyright (c) 2023 The Brave Authors. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# you can obtain one at https://mozilla.org/MPL/2.0/.
"""A inline part of android_browser_backend_settings.py"""

ANDROID_CRUX = GenericChromeBackendSettings(
    browser_type='android-crux', package='com.brave.browser'
)

ANDROID_CRUX_DEFAULT = GenericChromeBackendSettings(
    browser_type='android-crux-default', package='com.brave.browser_default'
)

ANDROID_CRUX_BETA = GenericChromeBackendSettings(
    browser_type='android-crux-beta', package='com.brave.browser_beta'
)

ANDROID_CRUX_DEV = GenericChromeBackendSettings(
    browser_type='android-crux-dev', package='com.brave.browser_dev'
)

ANDROID_CRUX_NIGHTLY = GenericChromeBackendSettings(
    browser_type='android-crux-nightly', package='com.brave.browser_nightly'
)

CRUX_ANDROID_BACKEND_SETTINGS = (
    ANDROID_CRUX_DEFAULT,
    ANDROID_CRUX,
    ANDROID_CRUX_BETA,
    ANDROID_CRUX_DEV,
    ANDROID_CRUX_NIGHTLY,
)

# Add crux items to chromium ANDROID_BACKEND_SETTINGS:
ANDROID_BACKEND_SETTINGS = (
    CRUX_ANDROID_BACKEND_SETTINGS + ANDROID_BACKEND_SETTINGS
)
