/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include <memory>
#include <optional>

#include "base/functional/callback_helpers.h"
#include "base/path_service.h"
#include "crux/browser/crux_wallet/crux_wallet_service_factory.h"
#include "crux/components/crux_wallet/browser/crux_wallet_service.h"
#include "crux/components/crux_wallet/browser/crux_wallet_utils.h"
#include "crux/components/crux_wallet/browser/json_rpc_service.h"
#include "crux/components/crux_wallet/browser/keyring_service.h"
#include "crux/components/crux_wallet/browser/test_utils.h"
#include "crux/components/crux_wallet/browser/wallet_data_files_installer.h"
#include "crux/components/crux_wallet/common/crux_wallet_types.h"
#include "crux/components/constants/crux_paths.h"
#include "build/build_config.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_commands.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"
#include "chrome/common/chrome_isolated_world_ids.h"
#include "chrome/test/base/in_process_browser_test.h"
#include "chrome/test/base/ui_test_utils.h"
#include "content/public/browser/web_contents.h"
#include "content/public/test/browser_test.h"
#include "content/public/test/browser_test_utils.h"
#include "content/public/test/content_mock_cert_verifier.h"
#include "extensions/buildflags/buildflags.h"
#include "net/dns/mock_host_resolver.h"
#include "net/test/embedded_test_server/embedded_test_server.h"
#include "third_party/abseil-cpp/absl/strings/str_format.h"
#include "ui/base/mojom/window_open_disposition.mojom.h"
#include "url/gurl.h"

#if BUILDFLAG(ENABLE_EXTENSIONS)
#include "chrome/browser/extensions/extension_service.h"
#include "extensions/browser/extension_system.h"
#include "extensions/common/extension.h"
#include "extensions/common/extension_builder.h"
#endif  // BUILDFLAG(ENABLE_EXTENSIONS)

namespace {

constexpr char kTestEIP6963[] = R"(
    (async () => {
      try {
        let promise = new Promise((resolve) => {
          const listener = (event) => {
            window.removeEventListener("eip6963:announceProvider", listener);
            let is_crux_wallet = event.detail.info.name === "Crux Wallet" &&
                                  event.detail.provider.isCruxWallet === true;
            resolve(is_crux_wallet);
          }
          window.addEventListener("eip6963:announceProvider", listener);
          window.dispatchEvent(new Event("eip6963:requestProvider"));
        })
        return await promise;
      } catch (e) {
        return false;
      }
    })();)";

std::string NonWriteableScriptProperty(const std::string& property) {
  return absl::StrFormat(
      R"(window.ethereum.%s = "crux";
         !(window.ethereum.%s === "crux");)",
      property, property);
}

// Resolves with the provider's chain id once it equals `chain_id`. The check
// and the listener registration run in one JS task, so a change cannot slip
// between them. The event arguments are used because the provider updates its
// cached chainId after firing the events. `connect` is needed too: until the
// provider's first chain id lookup returns, chainId is empty, and that lookup
// may already see the new chain, which fires `connect` and suppresses the
// following `chainChanged`.
std::string WaitForChainIdScript(const std::string& provider,
                                 const std::string& chain_id) {
  return absl::StrFormat(
      R"(new Promise((resolve) => {
           const expected = '%s';
           const provider = window.%s;
           if (provider.chainId === expected) {
             resolve(expected);
             return;
           }
           provider.on('chainChanged', (id) => {
             if (id === expected) {
               resolve(id);
             }
           });
           provider.on('connect', (info) => {
             if (info.chainId === expected) {
               resolve(info.chainId);
             }
           });
         }))",
      chain_id, provider);
}

std::string NonWriteableScriptMethod(const std::string& provider,
                                     const std::string& method) {
  return absl::StrFormat(
      R"(window.%s.%s = "crux";
         typeof window.%s.%s === "function";)",
      provider, method, provider, method);
}
}  // namespace

class JSEthereumProviderBrowserTest : public InProcessBrowserTest {
 public:
  JSEthereumProviderBrowserTest()
      : https_server_(net::EmbeddedTestServer::TYPE_HTTPS) {}

  ~JSEthereumProviderBrowserTest() override = default;

  void SetUpCommandLine(base::CommandLine* command_line) override {
    InProcessBrowserTest::SetUpCommandLine(command_line);
    mock_cert_verifier_.SetUpCommandLine(command_line);
  }

  void SetUpInProcessBrowserTestFixture() override {
    InProcessBrowserTest::SetUpInProcessBrowserTestFixture();
    mock_cert_verifier_.SetUpInProcessBrowserTestFixture();
  }

  void TearDownInProcessBrowserTestFixture() override {
    mock_cert_verifier_.TearDownInProcessBrowserTestFixture();
    InProcessBrowserTest::TearDownInProcessBrowserTestFixture();
  }

  void SetUpOnMainThread() override {
    crux_wallet::SetDefaultEthereumWallet(
        browser()->GetProfile()->GetPrefs(),
        crux_wallet::mojom::DefaultWallet::CruxWallet);
    InProcessBrowserTest::SetUpOnMainThread();

    base::FilePath test_data_dir;
    base::PathService::Get(crux::DIR_TEST_DATA, &test_data_dir);
    https_server_.ServeFilesFromDirectory(test_data_dir);
    mock_cert_verifier_.mock_cert_verifier()->set_default_result(net::OK);
    // Map all hosts to localhost.
    host_resolver()->AddRule("*", "127.0.0.1");
    ASSERT_TRUE(https_server_.Start());
    ASSERT_TRUE(test_server_handle_ =
                    embedded_test_server()->StartAndReturnHandle());

    // We need to prevent the wallet creation from being stuck waiting to
    // download a restrictions list that doesn't exist.
    crux_wallet::WalletDataFilesInstaller::GetInstance().Reset();
  }

  content::WebContents* web_contents() {
    return browser()->tab_strip_model()->GetActiveWebContents();
  }

  content::RenderFrameHost* primary_main_frame() {
    return web_contents()->GetPrimaryMainFrame();
  }

  void ReloadAndWaitForLoadStop() {
    chrome::Reload(browser(), ui::mojom::WindowOpenDisposition::kCurrentTab);
    ASSERT_TRUE(content::WaitForLoadStop(web_contents()));
  }

  crux_wallet::JsonRpcService* GetJsonRpcService() {
    return crux_wallet::CruxWalletServiceFactory::GetServiceForContext(
               browser()->GetProfile())
        ->json_rpc_service();
  }
  crux_wallet::KeyringService* GetKeyringService() {
    return crux_wallet::CruxWalletServiceFactory::GetServiceForContext(
               browser()->GetProfile())
        ->keyring_service();
  }

  // Providers are only injected once a wallet exists, so most tests here need
  // one before they navigate.
  void RestoreWallet() {
    ASSERT_TRUE(GetKeyringService()->RestoreWalletSync(
        crux_wallet::kMnemonicScarePiece, crux_wallet::kTestWalletPassword,
        false));
  }

 protected:
  net::test_server::EmbeddedTestServerHandle test_server_handle_;
  content::ContentMockCertVerifier mock_cert_verifier_;
  net::EmbeddedTestServer https_server_;
};

IN_PROC_BROWSER_TEST_F(JSEthereumProviderBrowserTest, AttachOnReload) {
  RestoreWallet();
  crux_wallet::SetDefaultEthereumWallet(
      browser()->GetProfile()->GetPrefs(),
      crux_wallet::mojom::DefaultWallet::None);
  const GURL url = https_server_.GetURL("/simple.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));

  std::string command = "window.ethereum.isMetaMask";
  EXPECT_THAT(content::EvalJs(primary_main_frame(), command),
              content::EvalJsResult::ErrorIs(
                  testing::HasSubstr("Cannot read properties of undefined")));
  EXPECT_EQ(browser()->tab_strip_model()->count(), 1);

  crux_wallet::SetDefaultEthereumWallet(
      browser()->GetProfile()->GetPrefs(),
      crux_wallet::mojom::DefaultWallet::CruxWallet);
  ReloadAndWaitForLoadStop();

  auto result = content::EvalJs(primary_main_frame(), command);
  EXPECT_TRUE(result.is_ok());
  ASSERT_TRUE(result.ExtractBool());
  EXPECT_EQ(browser()->tab_strip_model()->count(), 1);
  // unable to overwrite
  std::string overwrite = "window.ethereum = ['test'];window.ethereum[0]";
  EXPECT_TRUE(content::EvalJs(primary_main_frame(), overwrite).is_ok());
  ASSERT_TRUE(content::EvalJs(primary_main_frame(), command).ExtractBool());
  crux_wallet::SetDefaultEthereumWallet(
      browser()->GetProfile()->GetPrefs(),
      crux_wallet::mojom::DefaultWallet::CruxWalletPreferExtension);
  ReloadAndWaitForLoadStop();
  // overwrite successfully
  EXPECT_EQ(content::EvalJs(primary_main_frame(), overwrite).ExtractString(),
            "test");
}

IN_PROC_BROWSER_TEST_F(JSEthereumProviderBrowserTest,
                       DoNotAttachToChromePages) {
  crux_wallet::SetDefaultEthereumWallet(
      browser()->GetProfile()->GetPrefs(),
      crux_wallet::mojom::DefaultWallet::None);
  ASSERT_TRUE(
      ui_test_utils::NavigateToURL(browser(), GURL("chrome://newtab/")));

  {
    std::string command = "window.ethereum.isMetaMask";
    EXPECT_THAT(content::EvalJs(primary_main_frame(), command,
                                content::EXECUTE_SCRIPT_DEFAULT_OPTIONS,
                                ISOLATED_WORLD_ID_TRANSLATE),
                content::EvalJsResult::ErrorIs(
                    testing::HasSubstr("Cannot read properties of undefined")));
  }

  {
    std::string command = "window.cruxEthereum.isMetaMask";
    EXPECT_THAT(content::EvalJs(primary_main_frame(), command,
                                content::EXECUTE_SCRIPT_DEFAULT_OPTIONS,
                                ISOLATED_WORLD_ID_TRANSLATE),
                content::EvalJsResult::ErrorIs(
                    testing::HasSubstr("Cannot read properties of undefined")));
  }

  EXPECT_EQ(browser()->tab_strip_model()->count(), 1);
  crux_wallet::SetDefaultEthereumWallet(
      browser()->GetProfile()->GetPrefs(),
      crux_wallet::mojom::DefaultWallet::CruxWallet);
  ReloadAndWaitForLoadStop();

  {
    std::string command = "window.ethereum.isMetaMask";
    EXPECT_THAT(content::EvalJs(primary_main_frame(), command,
                                content::EXECUTE_SCRIPT_DEFAULT_OPTIONS,
                                ISOLATED_WORLD_ID_TRANSLATE),
                content::EvalJsResult::ErrorIs(
                    testing::HasSubstr("Cannot read properties of undefined")));
  }

  {
    std::string command = "window.cruxEthereum.isMetaMask";
    EXPECT_THAT(content::EvalJs(primary_main_frame(), command,
                                content::EXECUTE_SCRIPT_DEFAULT_OPTIONS,
                                ISOLATED_WORLD_ID_TRANSLATE),
                content::EvalJsResult::ErrorIs(
                    testing::HasSubstr("Cannot read properties of undefined")));
  }

  EXPECT_EQ(browser()->tab_strip_model()->count(), 1);
}

IN_PROC_BROWSER_TEST_F(JSEthereumProviderBrowserTest,
                       DoNotAttachIfNoWalletCreated) {
  GetKeyringService()->Reset(false);

  crux_wallet::SetDefaultEthereumWallet(
      browser()->GetProfile()->GetPrefs(),
      crux_wallet::mojom::DefaultWallet::CruxWalletPreferExtension);

  const GURL url = https_server_.GetURL("/simple.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));

  // Neither the prefixed nor the unprefixed provider is injected before the
  // user has created a wallet.
  for (const char* command : {"window.ethereum.isCruxWallet",
                              "window.cruxEthereum.isCruxWallet"}) {
    SCOPED_TRACE(command);
    EXPECT_THAT(content::EvalJs(primary_main_frame(), command),
                content::EvalJsResult::ErrorIs(
                    testing::HasSubstr("Cannot read properties of undefined")));
  }

  EXPECT_EQ(browser()->tab_strip_model()->count(), 1);
}

IN_PROC_BROWSER_TEST_F(JSEthereumProviderBrowserTest, AttachIfWalletCreated) {
  GetKeyringService()->CreateWallet("password", base::DoNothing());

  crux_wallet::SetDefaultEthereumWallet(
      browser()->GetProfile()->GetPrefs(),
      crux_wallet::mojom::DefaultWallet::CruxWalletPreferExtension);

  const GURL url = https_server_.GetURL("/simple.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));

  {
    constexpr char kEvalIsCruxWallet[] = "window.ethereum.isCruxWallet";
    EXPECT_TRUE(content::EvalJs(primary_main_frame(), kEvalIsCruxWallet)
                    .ExtractBool());
  }

  {
    constexpr char kEvalIsCruxWallet[] = "window.cruxEthereum.isCruxWallet";
    EXPECT_TRUE(content::EvalJs(primary_main_frame(), kEvalIsCruxWallet)
                    .ExtractBool());
  }

  EXPECT_EQ(browser()->tab_strip_model()->count(), 1);
}

IN_PROC_BROWSER_TEST_F(JSEthereumProviderBrowserTest,
                       DoNotAttachIfDefaultWalletNone) {
  GetKeyringService()->CreateWallet("password", base::DoNothing());

  crux_wallet::SetDefaultEthereumWallet(
      browser()->GetProfile()->GetPrefs(),
      crux_wallet::mojom::DefaultWallet::None);

  const GURL url = https_server_.GetURL("/simple.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));

  {
    constexpr char kEvalIsCruxWallet[] = "window.ethereum.isCruxWallet";
    EXPECT_THAT(content::EvalJs(primary_main_frame(), kEvalIsCruxWallet),
                content::EvalJsResult::ErrorIs(
                    testing::HasSubstr("Cannot read properties of undefined")));
  }

  {
    constexpr char kEvalIsCruxWallet[] = "window.cruxEthereum.isCruxWallet";
    EXPECT_THAT(content::EvalJs(primary_main_frame(), kEvalIsCruxWallet),
                content::EvalJsResult::ErrorIs(
                    testing::HasSubstr("Cannot read properties of undefined")));
  }

  EXPECT_EQ(browser()->tab_strip_model()->count(), 1);
}

IN_PROC_BROWSER_TEST_F(JSEthereumProviderBrowserTest, EIP6369) {
  GetKeyringService()->CreateWallet("password", base::DoNothing());

  crux_wallet::SetDefaultEthereumWallet(
      browser()->GetProfile()->GetPrefs(),
      crux_wallet::mojom::DefaultWallet::CruxWalletPreferExtension);

  const GURL url = https_server_.GetURL("/simple.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));

  EXPECT_TRUE(
      content::EvalJs(primary_main_frame(), kTestEIP6963).ExtractBool());

  EXPECT_EQ(browser()->tab_strip_model()->count(), 1);
}

IN_PROC_BROWSER_TEST_F(JSEthereumProviderBrowserTest,
                       EIP6369_MetaMaskAttached) {
  GetKeyringService()->CreateWallet("password", base::DoNothing());

  scoped_refptr<const extensions::Extension> extension(
      extensions::ExtensionBuilder("MetaMask")
          .SetID(crux_wallet::kMetamaskExtensionId)
          .Build());
  extensions::ExtensionRegistrar::Get(browser()->GetProfile())
      ->AddExtension(extension);

  crux_wallet::SetDefaultEthereumWallet(
      browser()->GetProfile()->GetPrefs(),
      crux_wallet::mojom::DefaultWallet::CruxWalletPreferExtension);

  const GURL url = https_server_.GetURL("/simple.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));

  constexpr char kEvalIsCruxWallet[] = "window.cruxEthereum.isCruxWallet";
  EXPECT_TRUE(
      content::EvalJs(primary_main_frame(), kEvalIsCruxWallet).ExtractBool());

  EXPECT_TRUE(
      content::EvalJs(primary_main_frame(), kTestEIP6963).ExtractBool());

  EXPECT_EQ(browser()->tab_strip_model()->count(), 1);
}

#if BUILDFLAG(ENABLE_EXTENSIONS)

IN_PROC_BROWSER_TEST_F(JSEthereumProviderBrowserTest,
                       DoNotAttachIfMetaMaskInstalled) {
  GetKeyringService()->CreateWallet("password", base::DoNothing());

  scoped_refptr<const extensions::Extension> extension(
      extensions::ExtensionBuilder("MetaMask")
          .SetID(crux_wallet::kMetamaskExtensionId)
          .Build());
  extensions::ExtensionRegistrar::Get(browser()->GetProfile())
      ->AddExtension(extension);

  crux_wallet::SetDefaultEthereumWallet(
      browser()->GetProfile()->GetPrefs(),
      crux_wallet::mojom::DefaultWallet::CruxWalletPreferExtension);

  const GURL url = https_server_.GetURL("/simple.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));

  // Check whether window.ethereum is not installed
  {
    std::string command = "window.ethereum.isCruxWallet";
    EXPECT_THAT(content::EvalJs(primary_main_frame(), command),
                content::EvalJsResult::ErrorIs(
                    testing::HasSubstr("Cannot read properties of undefined")));
  }

  // Check whether window.cruxEthereum is installed
  {
    std::string command = "window.cruxEthereum.isCruxWallet";
    EXPECT_EQ(base::Value(true),
              content::EvalJs(primary_main_frame(), command));
  }

  EXPECT_EQ(browser()->tab_strip_model()->count(), 1);
}
#endif  // BUILDFLAG(ENABLE_EXTENSIONS)

IN_PROC_BROWSER_TEST_F(JSEthereumProviderBrowserTest, NonWritable) {
  RestoreWallet();
  const GURL url = https_server_.GetURL("/simple.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));

  // window.ethereum.* (properties)
  for (const std::string& property : {"isCruxWallet", "_metamask", "chainId",
                                      "networkVersion", "selectedAddress"}) {
    SCOPED_TRACE(property);
    auto result = EvalJs(web_contents(), NonWriteableScriptProperty(property));
    EXPECT_EQ(base::Value(true), result) << result;
  }
  // window.ethereum.* (methods)
  // send should be writable because of
  // https://github.com/brave/brave-browser/issues/25078
  for (const std::string& method :
       {"on", "emit", "removeListener", "removeAllListeners", "request",
        "isConnected", "enable", "sendAsync"}) {
    SCOPED_TRACE(method);
    {
      auto result =
          EvalJs(web_contents(), NonWriteableScriptMethod("ethereum", method));
      EXPECT_EQ(base::Value(true), result) << result;
    }

    {
      auto result = EvalJs(web_contents(),
                           NonWriteableScriptMethod("cruxEthereum", method));
      EXPECT_EQ(base::Value(true), result) << result;
    }
  }
  {
    auto result =
        EvalJs(web_contents(), NonWriteableScriptMethod("ethereum", "send"));
    EXPECT_EQ(base::Value(false), result) << result;
  }

  {
    auto result = EvalJs(web_contents(),
                         NonWriteableScriptMethod("cruxEthereum", "send"));
    EXPECT_EQ(base::Value(false), result) << result;
  }

  // window._metamask.isUnlocked()
  {
    auto result =
        EvalJs(web_contents(),
               NonWriteableScriptMethod("ethereum._metamask", "isUnlocked"));
    EXPECT_EQ(base::Value(true), result) << result;
  }
}

// See https://github.com/brave/brave-browser/issues/22213 for details
IN_PROC_BROWSER_TEST_F(JSEthereumProviderBrowserTest, IsMetaMaskWritable) {
  RestoreWallet();
  const GURL url = https_server_.GetURL("/simple.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));

  std::string overwrite =
      "window.ethereum.isMetaMask = false;"
      "window.ethereum.isMetaMask";
  EXPECT_FALSE(content::EvalJs(primary_main_frame(), overwrite).ExtractBool());
}

IN_PROC_BROWSER_TEST_F(JSEthereumProviderBrowserTest, NonConfigurable) {
  RestoreWallet();
  crux_wallet::SetDefaultEthereumWallet(
      browser()->GetProfile()->GetPrefs(),
      crux_wallet::mojom::DefaultWallet::CruxWallet);
  const GURL url = https_server_.GetURL("/simple.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));
  std::string overwrite =
      R"(try {
         Object.defineProperty(window, 'ethereum', {
           writable: true,
         });
       } catch (e) {}
       window.ethereum = 42;
       typeof window.ethereum === 'object'
    )";
  EXPECT_TRUE(content::EvalJs(primary_main_frame(), overwrite).ExtractBool());
}

IN_PROC_BROWSER_TEST_F(JSEthereumProviderBrowserTest,
                       CruxEthereum_NonConfigurable) {
  RestoreWallet();
  crux_wallet::mojom::DefaultWallet non_configurable_states[] = {
      crux_wallet::mojom::DefaultWallet::CruxWallet,
      crux_wallet::mojom::DefaultWallet::CruxWalletPreferExtension};
  for (const auto& default_wallet : non_configurable_states) {
    crux_wallet::SetDefaultEthereumWallet(browser()->GetProfile()->GetPrefs(),
                                           default_wallet);
    const GURL url = https_server_.GetURL("/simple.html");
    ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));
    std::string overwrite =
        R"(try {
           Object.defineProperty(window, 'cruxEthereum', {
             writable: true,
           });
         } catch (e) {}
         window.cruxEthereum = 42;
         typeof window.cruxEthereum === 'object'
      )";
    EXPECT_TRUE(content::EvalJs(primary_main_frame(), overwrite).ExtractBool());
  }
}

IN_PROC_BROWSER_TEST_F(JSEthereumProviderBrowserTest, OnlyWriteOwnProperty) {
  RestoreWallet();
  crux_wallet::SetDefaultEthereumWallet(
      browser()->GetProfile()->GetPrefs(),
      crux_wallet::mojom::DefaultWallet::CruxWallet);
  const GURL url = https_server_.GetURL("/simple.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));

  const std::string get_chain_id = "window.ethereum.chainId";

  ASSERT_EQ(content::EvalJs(primary_main_frame(),
                            WaitForChainIdScript("ethereum", "0x1")),
            "0x1");

  ASSERT_TRUE(GetJsonRpcService()->SetNetwork(
      "0xaa36a7", crux_wallet::mojom::CoinType::ETH, std::nullopt));
  // The chain change reaches the renderer asynchronously, so wait for it.
  ASSERT_EQ(content::EvalJs(primary_main_frame(),
                            WaitForChainIdScript("ethereum", "0xaa36a7")),
            "0xaa36a7");
  EXPECT_EQ(content::EvalJs(primary_main_frame(), get_chain_id).ExtractString(),
            "0xaa36a7");

  crux_wallet::SetDefaultEthereumWallet(
      browser()->GetProfile()->GetPrefs(),
      crux_wallet::mojom::DefaultWallet::CruxWalletPreferExtension);
  ReloadAndWaitForLoadStop();
  ASSERT_EQ(content::EvalJs(
                primary_main_frame(),
                "window.ethereum = {chainId: '0x89'}; window.ethereum.chainId")
                .ExtractString(),
            "0x89");

  // 0x1 is used because 0x4 is not a known chain.
  ASSERT_TRUE(GetJsonRpcService()->SetNetwork(
      "0x1", crux_wallet::mojom::CoinType::ETH, std::nullopt));
  // Wait for the Crux provider to receive the chain change, then check that
  // the overwritten window.ethereum was left alone.
  ASSERT_EQ(content::EvalJs(primary_main_frame(),
                            WaitForChainIdScript("cruxEthereum", "0x1")),
            "0x1");
  EXPECT_EQ(content::EvalJs(primary_main_frame(), get_chain_id).ExtractString(),
            "0x89");
}

IN_PROC_BROWSER_TEST_F(JSEthereumProviderBrowserTest, Iframe3P) {
  RestoreWallet();
  constexpr char kEvalEthereumUndefined[] =
      R"(typeof window.ethereum === 'undefined')";

  GURL secure_top_url(https_server_.GetURL("a.com", "/iframe.html"));
  GURL insecure_top_url =
      embedded_test_server()->GetURL("a.com", "/iframe.html");
  GURL data_top_url = GURL(
      "data:text/html;,<html><body><iframe id='test'></iframe></body></html>");
  GURL iframe_url_3p(https_server_.GetURL("b.a.com", "/simple.html"));
  GURL iframe_url_1p(https_server_.GetURL("a.com", "/"));
  GURL data_simple_url = GURL("data:text/html;,<html><body></body></html>");

  const struct {
    std::string script;
    GURL top_url;
    GURL iframe_url;
  } ethereum_undefined_cases[] =
      {{// 3p iframe
        "", secure_top_url, iframe_url_3p},
       {// 1st party iframe with sandbox="allow-scripts"
        R"(
      document.querySelector('iframe').setAttribute('sandbox', 'allow-scripts');
      )",
        secure_top_url, iframe_url_1p},
       {// 3p iframe with sandbox="allow-scripts allow-same-origin"
        R"(
      document.querySelector('iframe')
          .setAttribute('sandbox', 'allow-scripts allow-same-origin');
      )",
        secure_top_url, iframe_url_3p},
       {// 3p iframe with insecure top level
        "", insecure_top_url, iframe_url_3p},
       {// 3p iframe with insecure top level (data URI)
        "", data_top_url, iframe_url_3p},
       {// insecure iframe
        "", secure_top_url, data_simple_url},
       {// insecure top level and insecure iframe
        "", data_top_url, data_simple_url}},
    ethereum_defined_cases[] = {
        {// 1st party iframe
         "", secure_top_url, iframe_url_1p},
        {// 1st party iframe sandbox="allow-scripts allow-same-origin"
         R"(
      document.querySelector('iframe')
          .setAttribute('sandbox', 'allow-scripts allow-same-origin');
      )",
         secure_top_url, iframe_url_1p}};

  for (auto& c : ethereum_undefined_cases) {
    SCOPED_TRACE(testing::Message() << c.script << c.top_url << c.iframe_url);
    ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), c.top_url));
    EXPECT_TRUE(content::ExecJs(primary_main_frame(), c.script));
    EXPECT_TRUE(NavigateIframeToURL(web_contents(), "test", c.iframe_url));
    EXPECT_TRUE(content::EvalJs(ChildFrameAt(primary_main_frame(), 0),
                                kEvalEthereumUndefined)
                    .ExtractBool());
  }
  for (auto& c : ethereum_defined_cases) {
    SCOPED_TRACE(testing::Message() << c.script << c.top_url << c.iframe_url);
    ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), c.top_url));
    EXPECT_TRUE(content::ExecJs(primary_main_frame(), c.script));
    EXPECT_TRUE(NavigateIframeToURL(web_contents(), "test", c.iframe_url));
    EXPECT_FALSE(content::EvalJs(ChildFrameAt(primary_main_frame(), 0),
                                 kEvalEthereumUndefined)
                     .ExtractBool());
  }
}

IN_PROC_BROWSER_TEST_F(JSEthereumProviderBrowserTest, SecureContextOnly) {
  RestoreWallet();
  // Secure context HTTPS server
  GURL url = https_server_.GetURL("a.com", "/simple.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));
  constexpr char kEvalEthereum[] = "typeof window.ethereum !== 'undefined'";
  EXPECT_TRUE(
      content::EvalJs(primary_main_frame(), kEvalEthereum).ExtractBool());

  // Insecure context
  url = embedded_test_server()->GetURL("a.com", "/empty.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));
  EXPECT_FALSE(
      content::EvalJs(primary_main_frame(), kEvalEthereum).ExtractBool());

  // Secure context localhost HTTP
  url = embedded_test_server()->GetURL("localhost", "/empty.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));
  EXPECT_TRUE(
      content::EvalJs(primary_main_frame(), kEvalEthereum).ExtractBool());

  // Secure context 127.0.0.1 HTTP
  url = embedded_test_server()->GetURL("localhost", "/empty.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));
  EXPECT_TRUE(
      content::EvalJs(primary_main_frame(), kEvalEthereum).ExtractBool());
}
