/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/extensions/crux_base_local_data_files_browsertest.h"

#include "base/path_service.h"
#include "base/threading/thread_restrictions.h"
#include "crux/browser/crux_browser_process.h"
#include "crux/components/constants/crux_paths.h"
#include "chrome/browser/extensions/extension_browsertest.h"
#include "content/public/test/browser_test_utils.h"
#include "net/dns/mock_host_resolver.h"

using crux_component_updater::LocalDataFilesObserver;
using extensions::ExtensionBrowserTest;

void BaseLocalDataFilesBrowserTest::SetUpOnMainThread() {
  MaybeInitEmbeddedTestServer();
  ExtensionBrowserTest::SetUpOnMainThread();
}

void BaseLocalDataFilesBrowserTest::PreRunTestOnMainThread() {
  ExtensionBrowserTest::PreRunTestOnMainThread();
  ASSERT_TRUE(
      g_crux_browser_process->local_data_files_service()->IsInitialized());
}

void BaseLocalDataFilesBrowserTest::GetTestDataDir(
    base::FilePath* test_data_dir) {
  base::ScopedAllowBlockingForTesting allow_blocking;
  base::PathService::Get(crux::DIR_TEST_DATA, test_data_dir);
}

void BaseLocalDataFilesBrowserTest::MaybeInitEmbeddedTestServer() {
  base::FilePath test_data_dir;
  GetTestDataDir(&test_data_dir);
  test_data_dir = test_data_dir.AppendASCII(embedded_test_server_directory());
  content::SetupCrossSiteRedirector(embedded_test_server());
  embedded_test_server()->ServeFilesFromDirectory(test_data_dir);
  ASSERT_TRUE(embedded_test_server()->Start());
  host_resolver()->AddRule("*", "127.0.0.1");
}

bool BaseLocalDataFilesBrowserTest::InstallMockExtension() {
  base::FilePath test_data_dir;
  GetTestDataDir(&test_data_dir);
  const extensions::Extension* mock_extension =
      InstallExtension(test_data_dir.AppendASCII(test_data_directory()), 1);
  if (!mock_extension)
    return false;

  if (!service()) {
    return false;
  }

  service()->OnComponentReady(mock_extension->id(), mock_extension->path(), "");
  WaitForService();

  return true;
}
