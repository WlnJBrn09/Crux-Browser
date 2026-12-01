/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/toolbar/crux_vpn_button.h"

#include <memory>
#include <string>
#include <utility>

#include "base/functional/callback_helpers.h"
#include "base/memory/scoped_refptr.h"
#include "base/run_loop.h"
#include "base/test/run_until.h"
#include "crux/app/vector_icons/vector_icons.h"
#include "crux/browser/crux_vpn/crux_vpn_service_factory.h"
#include "crux/components/crux_vpn/browser/crux_vpn_service.h"
#include "crux/components/skus/browser/skus_utils.h"
#include "crux/test/base/testing_crux_browser_process.h"
#include "chrome/browser/prefs/browser_prefs.h"
#include "chrome/browser/themes/theme_service_factory.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/browser_window/public/create_browser_window.h"
#include "chrome/browser/ui/views/chrome_layout_provider.h"
#include "chrome/test/base/test_browser_window.h"
#include "chrome/test/base/testing_browser_process.h"
#include "chrome/test/base/testing_profile.h"
#include "components/prefs/testing_pref_service.h"
#include "components/sync_preferences/testing_pref_service_syncable.h"
#include "content/public/test/browser_task_environment.h"
#include "services/network/public/cpp/weak_wrapper_shared_url_loader_factory.h"
#include "services/network/test/test_url_loader_factory.h"
#include "testing/gtest/include/gtest/gtest.h"

#if BUILDFLAG(ENABLE_CRUX_VPN_V1)
#include "crux/components/crux_vpn/browser/connection/crux_vpn_connection_manager.h"
#include "crux/components/crux_vpn/browser/connection/connection_api_impl.h"
#include "crux/components/crux_vpn/browser/connection/ikev2/connection_api_impl_sim.h"
#endif  // BUILDFLAG(ENABLE_CRUX_VPN_V1)

namespace crux_vpn {

class CruxVpnButtonUnitTest : public testing::Test {
 public:
  CruxVpnButtonUnitTest() = default;

  CruxVpnButtonUnitTest(const CruxVpnButtonUnitTest&) = delete;
  CruxVpnButtonUnitTest& operator=(const CruxVpnButtonUnitTest&) = delete;

  BrowserWindowInterface* GetBrowser() {
    if (!browser_) {
      BrowserWindowCreateParams params(profile(), true);
      auto test_window = std::make_unique<TestBrowserWindow>();
      params.window = test_window.release();
      browser_ =
          DeprecatedCreateOwnedBrowserWindowForTesting(std::move(params));
    }
    return browser_.get();
  }
  Profile* profile() { return profile_.get(); }

  void SetUp() override {
    TestingProfile::Builder builder;
    builder.AddTestingFactory(CruxVpnServiceFactory::GetInstance(),
                              CruxVpnServiceFactory::GetDefaultFactory());

    auto prefs =
        std::make_unique<sync_preferences::TestingPrefServiceSyncable>();
    RegisterUserProfilePrefs(prefs->registry());
    builder.SetPrefService(std::move(prefs));

    profile_ = builder.Build();

    shared_url_loader_factory_ =
        base::MakeRefCounted<network::WeakWrapperSharedURLLoaderFactory>(
            &url_loader_factory_);
#if BUILDFLAG(ENABLE_CRUX_VPN_V1)
    auto manager = std::make_unique<CruxVPNConnectionManager>(
        shared_url_loader_factory_,
        TestingBrowserProcess::GetGlobal()->GetTestingLocalState(),
        base::NullCallback());
    manager->SetConnectionAPIImplForTesting(
        std::make_unique<ConnectionAPIImplSim>(manager.get(),
                                               shared_url_loader_factory_));
    TestingCruxBrowserProcess::GetGlobal()
        ->SetCruxVPNConnectionManagerForTesting(std::move(manager));
#endif  // BUILDFLAG(ENABLE_CRUX_VPN_V1)
    ASSERT_TRUE(crux_vpn::CruxVpnServiceFactory::GetForProfile(
        GetBrowser()->GetProfile()));
    ASSERT_TRUE(ThemeServiceFactory::GetForProfile(GetBrowser()->GetProfile()));
    button_ = std::make_unique<CruxVPNButton>(GetBrowser());
  }

  void TearDown() override {
    browser_.reset();
    profile_.reset();

#if BUILDFLAG(ENABLE_CRUX_VPN_V1)
    // CruxVPNConnectionManager should be reset after profile is destoryed
    // and before local_state is gone as it uses local_state.
    TestingCruxBrowserProcess::GetGlobal()
        ->SetCruxVPNConnectionManagerForTesting(nullptr);
#endif  // BUILDFLAG(ENABLE_CRUX_VPN_V1)

    base::RunLoop().RunUntilIdle();
  }

  CruxVpnService* service() {
    return CruxVpnServiceFactory::GetForProfile(profile());
  }

  // The badge icon is what the button shows for its error state.
  bool IsErrorState() const {
    return &button_->GetBadgeIcon() == &kVpnIndicatorErrorIcon;
  }

  void FireVpnState(mojom::ConnectionState state) {
    button_->SetVpnConnectionStateForTesting(state);
    button_->OnConnectionStateChanged(state);
  }

  // Give button's visual connection state, which is shown by its badge icon.
  bool DoesButtonHaveConnectedState() const {
    return &button_->GetBadgeIcon() == &kVpnIndicatorOnIcon;
  }

  void SetPurchasedState(const std::string& env, mojom::PurchasedState state) {
    service()->SetPurchasedStateForTesting(env, state);
  }

  void SetConnectionState(mojom::ConnectionState state) {
    service()->SetConnectionStateForTesting(state);
  }

  bool IsOsVpnConnected() {
    return service()->GetConnectionState() == mojom::ConnectionState::CONNECTED;
  }

  content::BrowserTaskEnvironment task_environment_;
  std::unique_ptr<CruxVPNButton> button_;
  ChromeLayoutProvider layout_provider_;
  network::TestURLLoaderFactory url_loader_factory_;
  scoped_refptr<network::SharedURLLoaderFactory> shared_url_loader_factory_;
  std::unique_ptr<BrowserWindowInterface> browser_;
  std::unique_ptr<TestingProfile> profile_;
};

TEST_F(CruxVpnButtonUnitTest, SkipAttemptsToConnectInFailedState) {
  EXPECT_FALSE(IsErrorState());
  FireVpnState(crux_vpn::mojom::ConnectionState::CONNECT_FAILED);
  EXPECT_TRUE(IsErrorState());
  FireVpnState(crux_vpn::mojom::ConnectionState::CONNECTING);
  EXPECT_TRUE(IsErrorState());
  FireVpnState(crux_vpn::mojom::ConnectionState::DISCONNECTING);
  EXPECT_TRUE(IsErrorState());
  FireVpnState(crux_vpn::mojom::ConnectionState::CONNECTED);
  EXPECT_FALSE(IsErrorState());

  FireVpnState(crux_vpn::mojom::ConnectionState::CONNECT_FAILED);
  EXPECT_TRUE(IsErrorState());
  FireVpnState(crux_vpn::mojom::ConnectionState::DISCONNECTED);
  EXPECT_FALSE(IsErrorState());
}

TEST_F(CruxVpnButtonUnitTest, ButtonStateTestWithPurchasedState) {
  // Set underlying vpn state as connected state and check button's connect
  // state.
  std::string env = skus::GetDefaultEnvironment();
  SetConnectionState(mojom::ConnectionState::CONNECTED);
  EXPECT_TRUE(IsOsVpnConnected());

  // Button should have not connected state when not purchased.
  // The button starts without the connected state and it doesn't change here,
  // so there is nothing to wait for.
  SetPurchasedState(env, mojom::PurchasedState::NOT_PURCHASED);
  EXPECT_FALSE(DoesButtonHaveConnectedState());
  EXPECT_TRUE(IsOsVpnConnected());

  // Button should have connected state when changed to purchased.
  SetPurchasedState(env, mojom::PurchasedState::PURCHASED);
  ASSERT_TRUE(
      base::test::RunUntil([&] { return DoesButtonHaveConnectedState(); }));
  EXPECT_TRUE(IsOsVpnConnected());

  SetPurchasedState(env, mojom::PurchasedState::NOT_PURCHASED);
  ASSERT_TRUE(
      base::test::RunUntil([&] { return !DoesButtonHaveConnectedState(); }));
  EXPECT_TRUE(IsOsVpnConnected());
}

}  // namespace crux_vpn
