/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_TEST_FILE_PATH_TEST_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_TEST_FILE_PATH_TEST_UTIL_H_

namespace base {
class FilePath;
}  // namespace base

namespace crux_ads::test {

// Returns the path to the `components/crux_ads/core/test/data` directory,
// which contains all mocked data.
base::FilePath DataPath();

// Returns the path to the
// `components/crux_ads/core/test/data/resources/components` directory, which
// contains mocked resource components.
base::FilePath ResourceComponentsDataPath();

// Provides the path to the `components/crux_ads/core/test/data/url_responses`
// directory, which contains mocked URL responses for use with
// `MockUrlResponses`.
base::FilePath UrlResponsesDataPath();

}  // namespace crux_ads::test

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_TEST_FILE_PATH_TEST_UTIL_H_
