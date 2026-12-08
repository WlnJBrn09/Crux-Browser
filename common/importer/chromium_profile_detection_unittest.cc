// Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "base/base_paths.h"
#include "base/files/file_util.h"
#include "base/files/scoped_temp_dir.h"
#include "base/scoped_environment_variable_override.h"
#include "base/test/scoped_path_override.h"
#include "components/user_data_importer/common/importer_data_types.h"
#include "crux/common/importer/chrome_importer_utils.h"
#include "testing/gtest/include/gtest/gtest.h"

class ChromiumProfileDetectionTest : public testing::Test {
 protected:
  void SetUp() override { ASSERT_TRUE(temp_.CreateUniqueTempDir()); }

  base::FilePath root() const { return temp_.GetPath(); }
  base::FilePath state() const { return root().AppendASCII("Local State"); }

  void AddProfile(const char* id) {
    const auto path = root().AppendASCII(id);
    ASSERT_TRUE(base::CreateDirectory(path));
    ASSERT_TRUE(base::WriteFile(path.AppendASCII("Bookmarks"), "{}"));
  }

 private:
  base::ScopedTempDir temp_;
};

TEST_F(ChromiumProfileDetectionTest, MissingLocalStateFindsDefaultAndProfiles) {
  AddProfile("Default");
  AddProfile("Profile 2");
  AddProfile("System Profile");
  const auto profiles = GetChromeSourceProfiles(state());
  ASSERT_EQ(profiles.size(), 2u);
  for (const auto& profile : profiles) {
    const auto& id = *profile.GetDict().FindString("id");
    EXPECT_TRUE(id == "Default" || id == "Profile 2");
    uint16_t services = user_data_importer::NONE;
    EXPECT_TRUE(ChromeImporterCanImport(
        root().AppendASCII(id), user_data_importer::TYPE_CHROME, &services));
    EXPECT_EQ(services, user_data_importer::FAVORITES);
  }
}

TEST_F(ChromiumProfileDetectionTest, DamagedLocalStateStillFindsData) {
  AddProfile("Default");
  ASSERT_TRUE(base::WriteFile(state(), "{broken"));
  const auto profiles = GetChromeSourceProfiles(state());
  ASSERT_EQ(profiles.size(), 1u);
  EXPECT_EQ(*profiles[0].GetDict().FindString("id"), "Default");
}

TEST_F(ChromiumProfileDetectionTest, IncompleteCacheKeepsNamesAndFindsOthers) {
  AddProfile("Default");
  AddProfile("Profile 1");
  ASSERT_TRUE(base::WriteFile(state(), R"({"profile":{"info_cache":{
    "Default":{"name":"Personal"}}}})"));
  const auto profiles = GetChromeSourceProfiles(state());
  ASSERT_EQ(profiles.size(), 2u);
  EXPECT_EQ(*profiles[0].GetDict().FindString("name"), "Personal");
  EXPECT_EQ(*profiles[1].GetDict().FindString("id"), "Profile 1");
}

TEST_F(ChromiumProfileDetectionTest, MissingNameUsesDirectoryName) {
  ASSERT_TRUE(base::WriteFile(state(), R"({"profile":{"info_cache":{
    "Default":{}}}})"));
  const auto profiles = GetChromeSourceProfiles(state());
  ASSERT_EQ(profiles.size(), 1u);
  EXPECT_EQ(*profiles[0].GetDict().FindString("name"), "Default");
}

TEST_F(ChromiumProfileDetectionTest, RejectsPathsOutsideTheProfileRoot) {
  ASSERT_TRUE(base::WriteFile(state(), R"({"profile":{"info_cache":{
    "../outside":{"name":"Outside"},"/absolute":{"name":"Absolute"},
    "nested/path":{"name":"Nested"},"Default":{"name":"Personal"}}}})"));
  const auto profiles = GetChromeSourceProfiles(state());
  ASSERT_EQ(profiles.size(), 1u);
  EXPECT_EQ(*profiles[0].GetDict().FindString("id"), "Default");
}

TEST_F(ChromiumProfileDetectionTest, EdgeOffersBookmarksAndHistory) {
  ASSERT_TRUE(base::WriteFile(root().AppendASCII("Bookmarks"), "{}"));
  ASSERT_TRUE(base::WriteFile(root().AppendASCII("History"), "history"));
  ASSERT_TRUE(base::WriteFile(root().AppendASCII("Login Data"), "encrypted"));
  uint16_t services = user_data_importer::NONE;
  EXPECT_TRUE(ChromeImporterCanImport(
      root(), user_data_importer::TYPE_EDGE_CHROMIUM, &services));
  EXPECT_EQ(services,
            user_data_importer::FAVORITES | user_data_importer::HISTORY);
}

TEST_F(ChromiumProfileDetectionTest, LinuxSourcesRespectConfigAndFlatpakPaths) {
  base::ScopedPathOverride home(base::DIR_HOME, root());
  const auto config = root().AppendASCII("custom-config");
  base::ScopedEnvironmentVariableOverride xdg("XDG_CONFIG_HOME",
                                              config.value());
  EXPECT_EQ(GetEdgeUserDataFolder(), config.AppendASCII("microsoft-edge"));
  const auto sources = GetAdditionalChromiumImportSources();
  ASSERT_EQ(sources.size(), 7u);
  EXPECT_EQ(sources[0].user_data_folder,
            config.AppendASCII("BraveSoftware/Brave-Browser"));
  EXPECT_EQ(sources[3].user_data_folder,
            root().AppendASCII(".var/app/com.brave.Browser/config/"
                               "BraveSoftware/Brave-Browser"));
  EXPECT_EQ(sources[6].user_data_folder,
            root().AppendASCII(".var/app/com.microsoft.Edge/config/"
                               "microsoft-edge"));
}
