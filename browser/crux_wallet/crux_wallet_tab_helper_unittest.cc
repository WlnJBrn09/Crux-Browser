/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_wallet/crux_wallet_tab_helper.h"

#include "chrome/test/base/browser_with_test_window_test.h"
#include "components/tabs/public/mock_tab_interface.h"
#include "components/tabs/public/tab_interface.h"
#include "content/public/test/web_contents_tester.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace crux_wallet {

class CruxWalletTabHelperUnitTest : public BrowserWithTestWindowTest {
 public:
  CruxWalletTabHelperUnitTest() = default;
  ~CruxWalletTabHelperUnitTest() override = default;

  void SetUp() override {
    BrowserWithTestWindowTest::SetUp();
    web_contents_ =
        content::WebContentsTester::CreateTestWebContents(profile(), nullptr);
    ASSERT_TRUE(web_contents_.get());
    ON_CALL(tab_, GetContents())
        .WillByDefault(testing::Return(web_contents_.get()));
    tabs::TabLookupFromWebContents::CreateForWebContents(web_contents_.get(),
                                                         &tab_);
    crux_wallet_tab_helper_ =
        std::make_unique<crux_wallet::CruxWalletTabHelper>(tab_);
  }

  void TearDown() override {
    crux_wallet_tab_helper_.reset();
    web_contents_.reset();
    BrowserWithTestWindowTest::TearDown();
  }

  crux_wallet::CruxWalletTabHelper* crux_wallet_tab_helper() {
    return crux_wallet_tab_helper_.get();
  }

  content::WebContents* web_contents() { return web_contents_.get(); }

 private:
  std::unique_ptr<content::WebContents> web_contents_;
  tabs::MockTabInterface tab_;
  std::unique_ptr<crux_wallet::CruxWalletTabHelper> crux_wallet_tab_helper_;
};

TEST_F(CruxWalletTabHelperUnitTest, GetApproveBubbleURL) {
  auto* helper = crux_wallet_tab_helper();
  ASSERT_TRUE(helper);
  ASSERT_EQ(helper->GetApproveBubbleURL(),
            GURL("chrome://wallet-panel.top-chrome/#approveTransaction"));
}

}  // namespace crux_wallet
