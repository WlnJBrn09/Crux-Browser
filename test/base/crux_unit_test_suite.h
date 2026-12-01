/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_TEST_BASE_CRUX_UNIT_TEST_SUITE_H_
#define CRUX_TEST_BASE_CRUX_UNIT_TEST_SUITE_H_

#include <memory>

#include "base/compiler_specific.h"
#include "base/files/file_path.h"
#include "base/test/test_discardable_memory_allocator.h"
#include "chrome/test/base/chrome_unit_test_suite.h"

class CruxUnitTestSuite : public ChromeUnitTestSuite {
 public:
  CruxUnitTestSuite(int argc, char** argv);
  CruxUnitTestSuite(const CruxUnitTestSuite&) = delete;
  CruxUnitTestSuite& operator=(const CruxUnitTestSuite&) = delete;

 protected:
  // base::TestSuite overrides:
  void Initialize() override;
};

#endif  // CRUX_TEST_BASE_CRUX_UNIT_TEST_SUITE_H_
