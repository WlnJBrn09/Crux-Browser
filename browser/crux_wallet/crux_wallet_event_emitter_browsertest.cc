/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include <memory>
#include <optional>

#include "base/functional/callback_helpers.h"
#include "crux/browser/crux_wallet/crux_wallet_service_factory.h"
#include "crux/components/crux_wallet/browser/crux_wallet_service.h"
#include "crux/components/crux_wallet/browser/crux_wallet_utils.h"
#include "crux/components/crux_wallet/browser/json_rpc_service.h"
#include "crux/components/crux_wallet/browser/keyring_service.h"
#include "crux/components/crux_wallet/browser/permission_utils.h"
#include "crux/components/crux_wallet/browser/test_utils.h"
#include "crux/components/permissions/contexts/crux_wallet_permission_context.h"
#include "chrome/browser/content_settings/host_content_settings_map_factory.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/test/base/in_process_browser_test.h"
#include "chrome/test/base/ui_test_utils.h"
#include "components/content_settings/core/browser/host_content_settings_map.h"
#include "components/network_session_configurator/common/network_switches.h"
#include "content/public/test/browser_test.h"
#include "content/public/test/browser_test_utils.h"
#include "content/public/test/content_mock_cert_verifier.h"
#include "mojo/public/cpp/bindings/pending_remote.h"
#include "net/dns/mock_host_resolver.h"
#include "third_party/abseil-cpp/absl/strings/str_format.h"
#include "url/gurl.h"
#include "url/origin.h"

namespace {

std::string CheckForEventScript(const std::string& event_var) {
  return absl::StrFormat(R"(
      new Promise(resolve => {
        const timer = setInterval(function () {
          if (%s) {
            clearInterval(timer);
            resolve(true);
          }
        }, 100);
      });
    )",
                         event_var);
}

}  // namespace

namespace crux_wallet {

class CruxWalletEventEmitterTest : public InProcessBrowserTest {
 public:
  CruxWalletEventEmitterTest() = default;

  void SetUpInProcessBrowserTestFixture() override {
    InProcessBrowserTest::SetUpInProcessBrowserTestFixture();
    mock_cert_verifier_.SetUpInProcessBrowserTestFixture();
  }

  void TearDownInProcessBrowserTestFixture() override {
    InProcessBrowserTest::TearDownInProcessBrowserTestFixture();
    mock_cert_verifier_.TearDownInProcessBrowserTestFixture();
  }

  void SetUpOnMainThread() override {
    crux_wallet::SetDefaultEthereumWallet(
        browser()->GetProfile()->GetPrefs(),
        crux_wallet::mojom::DefaultWallet::CruxWallet);
    InProcessBrowserTest::SetUpOnMainThread();
    mock_cert_verifier_.mock_cert_verifier()->set_default_result(net::OK);
    host_resolver()->AddRule("*", "127.0.0.1");

    https_server_ = std::make_unique<net::EmbeddedTestServer>(
        net::test_server::EmbeddedTestServer::TYPE_HTTPS);
    https_server_->SetSSLConfig(net::EmbeddedTestServer::CERT_OK);

    https_server_->ServeFilesFromDirectory(CruxWalletTestDataFolder());

    ASSERT_TRUE(https_server_->Start());
  }

  void SetUpCommandLine(base::CommandLine* command_line) override {
    InProcessBrowserTest::SetUpCommandLine(command_line);
    mock_cert_verifier_.SetUpCommandLine(command_line);
  }

  net::EmbeddedTestServer* https_server() { return https_server_.get(); }

  mojo::Remote<crux_wallet::mojom::JsonRpcService> GetJsonRpcService() {
    if (!json_rpc_service_) {
      mojo::PendingRemote<crux_wallet::mojom::JsonRpcService> remote;
      crux_wallet_service()->json_rpc_service()->Bind(
          remote.InitWithNewPipeAndPassReceiver());
      json_rpc_service_.Bind(std::move(remote));
    }
    return std::move(json_rpc_service_);
  }

  HostContentSettingsMap* host_content_settings_map() {
    return HostContentSettingsMapFactory::GetForProfile(
        browser()->GetProfile());
  }

  content::WebContents* web_contents() {
    return browser()->tab_strip_model()->GetActiveWebContents();
  }

  CruxWalletService* crux_wallet_service() {
    return CruxWalletServiceFactory::GetServiceForContext(
        browser()->GetProfile());
  }

  KeyringService* keyring_service() {
    return crux_wallet_service()->keyring_service();
  }

  url::Origin GetLastCommitedOrigin() {
    return url::Origin::Create(web_contents()->GetLastCommittedURL());
  }

  AccountUtils GetAccountUtils() { return AccountUtils(keyring_service()); }

  void RestoreWallet() {
    ASSERT_TRUE(keyring_service()->RestoreWalletSync(
        kMnemonicDripCaution, kTestWalletPassword, false));
  }

  void SetSelectedAccount(const mojom::AccountIdPtr& account_id) {
    ASSERT_TRUE(keyring_service()->SetSelectedAccountSync(account_id.Clone()));
  }

 private:
  content::ContentMockCertVerifier mock_cert_verifier_;
  mojo::Remote<crux_wallet::mojom::JsonRpcService> json_rpc_service_;
  std::unique_ptr<net::EmbeddedTestServer> https_server_;
};

IN_PROC_BROWSER_TEST_F(CruxWalletEventEmitterTest, CheckForAConnectEvent) {
  RestoreWallet();
  GURL url =
      https_server()->GetURL("a.com", "/crux_wallet_event_emitter.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));
  content::WebContents* contents =
      browser()->tab_strip_model()->GetActiveWebContents();

  auto result_first =
      EvalJs(contents, CheckForEventScript("received_connect_event"));
  EXPECT_EQ(base::Value(true), result_first);
}

IN_PROC_BROWSER_TEST_F(CruxWalletEventEmitterTest,
                       CheckForAChainChangedEvent) {
  RestoreWallet();
  GURL url =
      https_server()->GetURL("a.com", "/crux_wallet_event_emitter.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));
  content::WebContents* contents =
      browser()->tab_strip_model()->GetActiveWebContents();
  auto service = GetJsonRpcService();
  service->SetNetwork(crux_wallet::mojom::kSepoliaChainId,
                      crux_wallet::mojom::CoinType::ETH, std::nullopt,
                      base::DoNothing());

  auto result_first =
      EvalJs(contents, CheckForEventScript("received_chain_changed_event"));
  EXPECT_EQ(base::Value(true), result_first);
}

IN_PROC_BROWSER_TEST_F(CruxWalletEventEmitterTest,
                       CheckForAnAccountChangedEvent) {
  RestoreWallet();
  auto eth_account = GetAccountUtils().EnsureEthAccount(0);
  GURL url =
      https_server()->GetURL("a.com", "/crux_wallet_event_emitter.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));
  content::WebContents* contents =
      browser()->tab_strip_model()->GetActiveWebContents();

  auto sub_request_origin = crux_wallet::GetSubRequestOrigin(
      permissions::RequestType::kCruxEthereum, GetLastCommitedOrigin(),
      eth_account->address);
  ASSERT_TRUE(sub_request_origin);
  host_content_settings_map()->SetContentSettingDefaultScope(
      sub_request_origin->GetURL(), GetLastCommitedOrigin().GetURL(),
      ContentSettingsType::CRUX_ETHEREUM,
      ContentSetting::CONTENT_SETTING_ALLOW);
  SetSelectedAccount(eth_account->account_id);

  auto result_first =
      EvalJs(contents, CheckForEventScript("received_account_changed_event"));
  EXPECT_EQ(base::Value(true), result_first);
}

}  // namespace crux_wallet
