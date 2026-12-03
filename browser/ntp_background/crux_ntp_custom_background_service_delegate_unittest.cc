/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ntp_background/crux_ntp_custom_background_service_delegate.h"

#include "base/files/file_path.h"
#include "base/files/file_util.h"
#include "base/path_service.h"
#include "base/test/test_future.h"
#include "base/threading/thread_restrictions.h"
#include "crux/browser/ntp_background/constants.h"
#include "crux/browser/ntp_background/custom_background_file_manager.h"
#include "crux/browser/ntp_background/ntp_background_prefs.h"
#include "crux/components/constants/crux_paths.h"
#include "chrome/test/base/testing_browser_process.h"
#include "chrome/test/base/testing_profile.h"
#include "chrome/test/base/testing_profile_manager.h"
#include "content/public/test/browser_task_environment.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "url/gurl.h"

class CruxNTPCustomBackgroundServiceDelegateUnitTest : public testing::Test {
 public:
  CruxNTPCustomBackgroundServiceDelegateUnitTest() = default;
  ~CruxNTPCustomBackgroundServiceDelegateUnitTest() override = default;

  void SetUp() override {
    testing::Test::SetUp();

    profile_manager_ = std::make_unique<TestingProfileManager>(
        TestingBrowserProcess::GetGlobal());
    ASSERT_TRUE(profile_manager_->SetUp());
    profile_ = profile_manager_->CreateTestingProfile("Test");
    service_delegate_ =
        std::make_unique<CruxNTPCustomBackgroundServiceDelegate>(profile_);
  }

  void TearDown() override {
    profile_ = nullptr;
    service_delegate_.reset();
    profile_manager_->DeleteAllTestingProfiles();
    profile_manager_.reset();
    testing::Test::TearDown();
  }

 protected:
  TestingProfile& profile() { return *profile_; }
  CruxNTPCustomBackgroundServiceDelegate& service_delegate() {
    return *service_delegate_;
  }

 private:
  content::BrowserTaskEnvironment env_;

  std::unique_ptr<TestingProfileManager> profile_manager_;
  raw_ptr<TestingProfile> profile_ = nullptr;

  std::unique_ptr<CruxNTPCustomBackgroundServiceDelegate> service_delegate_;
};

TEST_F(CruxNTPCustomBackgroundServiceDelegateUnitTest, MigrationSuccess) {
  NTPBackgroundPrefs ntp_prefs(profile().GetPrefs());

  // Get ready for old data.
  {
    ntp_prefs.SetType(NTPBackgroundPrefs::Type::kCustomImage);
    ntp_prefs.SetShouldUseRandomValue(false);
    ntp_prefs.SetSelectedValue(std::string());

    base::ScopedAllowBlockingForTesting allow_blocking_call;
    base::FilePath test_data_dir;
    ASSERT_TRUE(base::PathService::Get(crux::DIR_TEST_DATA, &test_data_dir));

    ASSERT_TRUE(base::CopyFile(
        test_data_dir.Append(
            FILE_PATH_LITERAL("ntp_background/background.jpg")),
        profile().GetPath().AppendASCII(
            ntp_background_images::kSanitizedImageFileNameDeprecated)));
  }

  EXPECT_TRUE(service_delegate().ShouldMigrateCustomImagePref());

  base::test::TestFuture<bool> future;
  service_delegate().MigrateCustomImage(future.GetCallback());
  EXPECT_TRUE(future.Get());

  {
    base::ScopedAllowBlockingForTesting allow_blocking_call;
    EXPECT_TRUE(base::PathExists(
        service_delegate()
            .file_manager_->GetCustomBackgroundDirectory()
            .AppendASCII(
                ntp_background_images::kSanitizedImageFileNameDeprecated)));
  }
  EXPECT_TRUE(ntp_prefs.IsCustomImageType());
  EXPECT_EQ(1u, ntp_prefs.GetCustomImageList().size());
  EXPECT_EQ(ntp_background_images::kSanitizedImageFileNameDeprecated,
            ntp_prefs.GetCustomImageList().front());
}

TEST_F(CruxNTPCustomBackgroundServiceDelegateUnitTest, MigrationFail) {
  NTPBackgroundPrefs ntp_prefs(profile().GetPrefs());

  // Get ready for old data but doesn't have image file
  {
    ntp_prefs.SetType(NTPBackgroundPrefs::Type::kCustomImage);
    ntp_prefs.SetShouldUseRandomValue(false);
    ntp_prefs.SetSelectedValue(std::string());
  }

  EXPECT_TRUE(service_delegate().ShouldMigrateCustomImagePref());

  base::test::TestFuture<bool> future;
  service_delegate().MigrateCustomImage(future.GetCallback());
  EXPECT_FALSE(future.Get());

  // When failed, should be reset to default.
  EXPECT_TRUE(ntp_prefs.IsCruxType());
  EXPECT_TRUE(ntp_prefs.ShouldUseRandomValue());
}

TEST_F(CruxNTPCustomBackgroundServiceDelegateUnitTest,
       WallpaperUrlResolvesInsideDirectory) {
  base::FilePath path = service_delegate().GetCustomBackgroundImageLocalFilePath(
      GURL("chrome://custom-wallpaper/photo.png"));
  ASSERT_FALSE(path.empty());
  EXPECT_TRUE(service_delegate()
                  .file_manager_->GetCustomBackgroundDirectory()
                  .IsParent(path));
  EXPECT_EQ(FILE_PATH_LITERAL("photo.png"), path.BaseName().value());
}

TEST_F(CruxNTPCustomBackgroundServiceDelegateUnitTest,
       WallpaperUrlTraversalRejected) {
  // Percent-encoded separators survive GURL canonicalization and only
  // become separators when the converter decodes the path; none of these
  // may resolve to a filesystem path.
  for (const char* url :
       {"chrome://custom-wallpaper/..%2F..%2Fsecret.txt",
        "chrome://custom-wallpaper/%2E%2E%2Fsecret.txt",
        "chrome://custom-wallpaper/subdir%2Fphoto.png",
        "chrome://custom-wallpaper/..",
        "chrome://custom-wallpaper/",
        "chrome://other-host/photo.png",
        "https://custom-wallpaper/photo.png"}) {
    EXPECT_TRUE(service_delegate()
                    .GetCustomBackgroundImageLocalFilePath(GURL(url))
                    .empty())
        << url;
  }
}
