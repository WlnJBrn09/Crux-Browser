/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/permissions/contexts/crux_wallet_permission_context.h"

#include <string>
#include <vector>

#include "base/memory/ptr_util.h"
#include "base/memory/scoped_refptr.h"
#include "crux/components/crux_wallet/browser/permission_utils.h"
#include "chrome/browser/content_settings/host_content_settings_map_factory.h"
#include "chrome/browser/permissions/permission_manager_factory.h"
#include "chrome/test/base/testing_profile.h"
#include "components/content_settings/core/browser/host_content_settings_map.h"
#include "components/permissions/permission_manager.h"
#include "components/permissions/permission_util.h"
#include "content/public/test/browser_task_environment.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "url/gurl.h"

namespace permissions {

class CruxWalletPermissionContextUnitTest : public testing::Test {
 public:
  CruxWalletPermissionContextUnitTest() = default;
  ~CruxWalletPermissionContextUnitTest() override = default;

  void SetUp() override {
    map_ = HostContentSettingsMapFactory::GetForProfile(&profile_);
    profile_.SetPermissionControllerDelegate(
        base::WrapUnique(static_cast<PermissionManager*>(
            PermissionManagerFactory::GetInstance()
                ->BuildServiceInstanceForBrowserContext(browser_context())
                .release())));
  }

  void TearDown() override {
    profile_.SetPermissionControllerDelegate(nullptr);
  }

  HostContentSettingsMap* map() { return map_.get(); }

  content::BrowserContext* browser_context() { return &profile_; }
  bool Matches(const GURL& url1, const GURL& url2) {
    return (url1.scheme() == url2.scheme()) && (url1.host() == url2.host()) &&
           ((url1.has_port() && url2.has_port()) ? url1.port() == url2.port()
                                                 : true);
  }

 private:
  content::BrowserTaskEnvironment browser_task_environment_;
  TestingProfile profile_;
  scoped_refptr<HostContentSettingsMap> map_;
};

TEST_F(CruxWalletPermissionContextUnitTest, AddPermission) {
  url::Origin origin = url::Origin::Create(GURL("https://www.brave.com/"));
  const struct {
    const char* address;
    blink::PermissionType type;
  } cases[] = {{"0x407637cC04893DA7FA4A7C0B58884F82d69eD448",
                blink::PermissionType::CRUX_ETHEREUM},
               {"BrG44HdsEhzapvs8bEqzvkq4egwevS3fRE6ze2ENo6S8",
                blink::PermissionType::CRUX_SOLANA},
               {"addr1q8gg2r3vf9zggn48g7m8vx62rwf6warcs4k7ej8mdzmqmesj30jz7psdu"
                "yk6n4n2qrud2xlv9fgj53n6ds3t8cs4fvzs05yzmz",
                blink::PermissionType::CRUX_CARDANO}};
  for (auto entry : cases) {
    SCOPED_TRACE(entry.address);
    bool has_permission;
    bool success = permissions::CruxWalletPermissionContext::HasPermission(
        entry.type, browser_context(), origin, entry.address, &has_permission);
    EXPECT_TRUE(success);
    EXPECT_FALSE(has_permission);

    success = permissions::CruxWalletPermissionContext::AddPermission(
        entry.type, browser_context(), origin, entry.address);
    EXPECT_TRUE(success);

    // Verify the permission is set
    success = permissions::CruxWalletPermissionContext::HasPermission(
        entry.type, browser_context(), origin, entry.address, &has_permission);
    EXPECT_TRUE(success);
    EXPECT_TRUE(has_permission);

    // Set blocked content setting for the url.
    map()->SetContentSettingDefaultScope(
        origin.GetURL(), origin.GetURL(),
        PermissionUtil::PermissionTypeToContentSettingsTypeSafe(entry.type),
        CONTENT_SETTING_BLOCK);
    success = permissions::CruxWalletPermissionContext::HasPermission(
        entry.type, browser_context(), origin, entry.address, &has_permission);
    EXPECT_TRUE(success);
    EXPECT_FALSE(has_permission);

    // Set content setting to default
    map()->SetContentSettingDefaultScope(
        origin.GetURL(), origin.GetURL(),
        PermissionUtil::PermissionTypeToContentSettingsTypeSafe(entry.type),
        CONTENT_SETTING_DEFAULT);
    success = permissions::CruxWalletPermissionContext::HasPermission(
        entry.type, browser_context(), origin, entry.address, &has_permission);
    EXPECT_TRUE(success);
    EXPECT_TRUE(has_permission);
  }
}

TEST_F(CruxWalletPermissionContextUnitTest, ResetPermission) {
  url::Origin origin = url::Origin::Create(GURL("https://www.brave.com/"));
  const struct {
    const char* address;
    blink::PermissionType type;
  } cases[] = {{"0x407637cC04893DA7FA4A7C0B58884F82d69eD448",
                blink::PermissionType::CRUX_ETHEREUM},
               {"BrG44HdsEhzapvs8bEqzvkq4egwevS3fRE6ze2ENo6S8",
                blink::PermissionType::CRUX_SOLANA},
               {"addr1q8gg2r3vf9zggn48g7m8vx62rwf6warcs4k7ej8mdzmqmesj30jz7psdu"
                "yk6n4n2qrud2xlv9fgj53n6ds3t8cs4fvzs05yzmz",
                blink::PermissionType::CRUX_CARDANO}};
  for (auto entry : cases) {
    SCOPED_TRACE(entry.address);
    bool success = permissions::CruxWalletPermissionContext::AddPermission(
        entry.type, browser_context(), origin, entry.address);
    EXPECT_TRUE(success);

    // Adding twice is OK
    success = permissions::CruxWalletPermissionContext::AddPermission(
        entry.type, browser_context(), origin, entry.address);
    EXPECT_TRUE(success);

    // Verify the permission is set
    bool has_permission;
    success = permissions::CruxWalletPermissionContext::HasPermission(
        entry.type, browser_context(), origin, entry.address, &has_permission);
    EXPECT_TRUE(success);
    EXPECT_TRUE(has_permission);

    // CONTENT_SETTING_BLOCK shouldn't affect reset.
    map()->SetContentSettingDefaultScope(
        origin.GetURL(), origin.GetURL(),
        PermissionUtil::PermissionTypeToContentSettingsTypeSafe(entry.type),
        CONTENT_SETTING_BLOCK);
    // Reset the permission
    ASSERT_TRUE(permissions::CruxWalletPermissionContext::ResetPermission(
        entry.type, browser_context(), origin, entry.address));
    map()->SetContentSettingDefaultScope(
        origin.GetURL(), origin.GetURL(),
        PermissionUtil::PermissionTypeToContentSettingsTypeSafe(entry.type),
        CONTENT_SETTING_DEFAULT);

    // Verify the permission is reset
    success = permissions::CruxWalletPermissionContext::HasPermission(
        entry.type, browser_context(), origin, entry.address, &has_permission);
    EXPECT_TRUE(success);
    EXPECT_FALSE(has_permission);
  }
}

TEST_F(CruxWalletPermissionContextUnitTest, ResetAllPermissions) {
  url::Origin origin = url::Origin::Create(GURL("https://www.brave.com/"));
  const struct {
    const char* address;
    blink::PermissionType type;
  } cases[] = {{"0x407637cC04893DA7FA4A7C0B58884F82d69eD448",
                blink::PermissionType::CRUX_ETHEREUM},
               {"BrG44HdsEhzapvs8bEqzvkq4egwevS3fRE6ze2ENo6S8",
                blink::PermissionType::CRUX_SOLANA},
               {"addr1q8gg2r3vf9zggn48g7m8vx62rwf6warcs4k7ej8mdzmqmesj30jz7psdu"
                "yk6n4n2qrud2xlv9fgj53n6ds3t8cs4fvzs05yzmz",
                blink::PermissionType::CRUX_CARDANO}};
  for (auto entry : cases) {
    SCOPED_TRACE(entry.address);
    bool success = permissions::CruxWalletPermissionContext::AddPermission(
        entry.type, browser_context(), origin, entry.address);
    EXPECT_TRUE(success);

    // Verify the permission is set
    bool has_permission;
    success = permissions::CruxWalletPermissionContext::HasPermission(
        entry.type, browser_context(), origin, entry.address, &has_permission);
    EXPECT_TRUE(success);
    EXPECT_TRUE(has_permission);
  }

  // Reset all permissions
  permissions::CruxWalletPermissionContext::ResetAllPermissions(
      browser_context());

  // Verify permissions are reset
  for (auto entry : cases) {
    SCOPED_TRACE(entry.address);
    bool has_permission;
    bool success = permissions::CruxWalletPermissionContext::HasPermission(
        entry.type, browser_context(), origin, entry.address, &has_permission);
    EXPECT_TRUE(success);
    EXPECT_FALSE(has_permission);
  }
}

TEST_F(CruxWalletPermissionContextUnitTest, ResetPermissionsForAccount) {
  url::Origin first_origin =
      url::Origin::Create(GURL("https://www.brave.com/"));
  url::Origin second_origin =
      url::Origin::Create(GURL("https://wallet.brave.com/"));
  const struct {
    const char* address;
    const char* other_address;
    blink::PermissionType permission;
    ContentSettingsType content_settings_type;
  } cases[] = {
      {"0x407637cC04893DA7FA4A7C0B58884F82d69eD448",
       "0xaf5Ad1E10926C0Ee4af4eDAC61DD60E853753f8A",
       blink::PermissionType::CRUX_ETHEREUM,
       ContentSettingsType::CRUX_ETHEREUM},
      {"BrG44HdsEhzapvs8bEqzvkq4egwevS3fRE6ze2ENo6S8",
       "4Nd1m9JqEDez3tJ6aLzHgk8aG9Qr6X6Pz5jV9uZk1B2C",
       blink::PermissionType::CRUX_SOLANA, ContentSettingsType::CRUX_SOLANA},
      {"1815_0_0_0", "1815_1_0_0", blink::PermissionType::CRUX_CARDANO,
       ContentSettingsType::CRUX_CARDANO}};

  for (auto entry : cases) {
    SCOPED_TRACE(entry.address);

    ASSERT_TRUE(CruxWalletPermissionContext::AddPermission(
        entry.permission, browser_context(), first_origin, entry.address));
    ASSERT_TRUE(CruxWalletPermissionContext::AddPermission(
        entry.permission, browser_context(), second_origin, entry.address));
    ASSERT_TRUE(CruxWalletPermissionContext::AddPermission(
        entry.permission, browser_context(), first_origin,
        entry.other_address));

    CruxWalletPermissionContext::ResetPermissionsForAccount(
        browser_context(), entry.content_settings_type, entry.address);

    bool has_permission;
    ASSERT_TRUE(CruxWalletPermissionContext::HasPermission(
        entry.permission, browser_context(), first_origin, entry.address,
        &has_permission));
    EXPECT_FALSE(has_permission);
    ASSERT_TRUE(CruxWalletPermissionContext::HasPermission(
        entry.permission, browser_context(), second_origin, entry.address,
        &has_permission));
    EXPECT_FALSE(has_permission);
    ASSERT_TRUE(CruxWalletPermissionContext::HasPermission(
        entry.permission, browser_context(), first_origin, entry.other_address,
        &has_permission));
    EXPECT_TRUE(has_permission);

    CruxWalletPermissionContext::ResetAllPermissions(browser_context());
  }
}

TEST_F(CruxWalletPermissionContextUnitTest, GetWebSitesWithPermission) {
  url::Origin origin = url::Origin::Create(GURL("https://www.brave.com/"));
  const struct {
    const char* address;
    ContentSettingsType type;
    blink::PermissionType permission;
  } cases[] = {
      {"0x407637cC04893DA7FA4A7C0B58884F82d69eD448",
       ContentSettingsType::CRUX_ETHEREUM,
       blink::PermissionType::CRUX_ETHEREUM},
      {"BrG44HdsEhzapvs8bEqzvkq4egwevS3fRE6ze2ENo6S8",
       ContentSettingsType::CRUX_SOLANA, blink::PermissionType::CRUX_SOLANA},
      {"addr1q8gg2r3vf9zggn48g7m8vx62rwf6warcs4k7ej8mdzmqmesj30jz7psduyk6n4n2qr"
       "ud2xlv9fgj53n6ds3t8cs4fvzs05yzmz",
       ContentSettingsType::CRUX_CARDANO,
       blink::PermissionType::CRUX_CARDANO}};
  for (auto entry : cases) {
    SCOPED_TRACE(entry.address);
    bool success = permissions::CruxWalletPermissionContext::AddPermission(
        entry.permission, browser_context(), origin, entry.address);
    EXPECT_TRUE(success);

    std::vector<std::string> web_sites =
        permissions::CruxWalletPermissionContext::GetWebSitesWithPermission(
            entry.permission, browser_context());
    ASSERT_EQ(web_sites.size(), 1u);

    auto origin_wallet_address = crux_wallet::GetSubRequestOrigin(
        permissions::ContentSettingsTypeToRequestType(entry.type), origin,
        entry.address);
    ASSERT_TRUE(origin_wallet_address);
    // origin_wallet_address looks like that
    // "https://www.brave.com__brg44hdsehzapvs8beqzvkq4egwevs3fre6ze2eno6s8/"
    // web_sites[0] looks like that
    // "https://www.brave.com__brg44hdsehzapvs8beqzvkq4egwevs3fre6ze2eno6s8:443"
    // That's why we are going to compare scheme, host and port if it's exist
    // in both URLs
    EXPECT_TRUE(Matches(origin_wallet_address->GetURL(), GURL(web_sites[0])));
  }
}

TEST_F(CruxWalletPermissionContextUnitTest, ResetWebSitePermission) {
  url::Origin origin = url::Origin::Create(GURL("https://www.brave.com/"));
  const struct {
    const char* address;
    ContentSettingsType type;
    blink::PermissionType permission;
  } cases[] = {
      {"0x407637cC04893DA7FA4A7C0B58884F82d69eD448",
       ContentSettingsType::CRUX_ETHEREUM,
       blink::PermissionType::CRUX_ETHEREUM},
      {"BrG44HdsEhzapvs8bEqzvkq4egwevS3fRE6ze2ENo6S8",
       ContentSettingsType::CRUX_SOLANA, blink::PermissionType::CRUX_SOLANA},
      {"addr1q8gg2r3vf9zggn48g7m8vx62rwf6warcs4k7ej8mdzmqmesj30jz7psduyk6n4n2qr"
       "ud2xlv9fgj53n6ds3t8cs4fvzs05yzmz",
       ContentSettingsType::CRUX_CARDANO,
       blink::PermissionType::CRUX_CARDANO}};
  for (auto entry : cases) {
    SCOPED_TRACE(entry.address);
    bool success = permissions::CruxWalletPermissionContext::AddPermission(
        entry.permission, browser_context(), origin, entry.address);
    EXPECT_TRUE(success);

    std::vector<std::string> web_sites =
        permissions::CruxWalletPermissionContext::GetWebSitesWithPermission(
            entry.permission, browser_context());
    ASSERT_EQ(web_sites.size(), 1u);

    // Not a valid URL test
    EXPECT_FALSE(
        permissions::CruxWalletPermissionContext::ResetWebSitePermission(
            entry.permission, browser_context(), "not_valid"));

    EXPECT_TRUE(
        permissions::CruxWalletPermissionContext::ResetWebSitePermission(
            entry.permission, browser_context(), web_sites[0]));

    web_sites =
        permissions::CruxWalletPermissionContext::GetWebSitesWithPermission(
            entry.permission, browser_context());
    EXPECT_EQ(web_sites.size(), (uint32_t)0);
  }
}

}  // namespace permissions
