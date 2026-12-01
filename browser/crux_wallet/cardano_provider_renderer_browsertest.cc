/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include <optional>

#include "base/functional/callback_helpers.h"
#include "base/memory/weak_ptr.h"
#include "base/path_service.h"
#include "crux/browser/crux_content_browser_client.h"
#include "crux/browser/crux_wallet/crux_wallet_service_factory.h"
#include "crux/components/crux_wallet/browser/crux_wallet_service.h"
#include "crux/components/crux_wallet/browser/crux_wallet_utils.h"
#include "crux/components/crux_wallet/browser/keyring_service.h"
#include "crux/components/crux_wallet/browser/test_utils.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "crux/components/crux_wallet/common/features.h"
#include "crux/components/constants/crux_paths.h"
#include "build/build_config.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_commands.h"
#include "chrome/test/base/in_process_browser_test.h"
#include "chrome/test/base/ui_test_utils.h"
#include "content/public/common/content_client.h"
#include "content/public/test/browser_test.h"
#include "content/public/test/browser_test_utils.h"
#include "content/public/test/content_mock_cert_verifier.h"
#include "mojo/public/cpp/bindings/binder_map.h"
#include "mojo/public/cpp/bindings/pending_remote.h"
#include "net/dns/mock_host_resolver.h"
#include "net/test/embedded_test_server/embedded_test_server.h"
#include "third_party/abseil-cpp/absl/strings/str_format.h"
#include "ui/base/mojom/window_open_disposition.mojom.h"

namespace crux_wallet {

namespace {

using testing::_;

constexpr char kCheckCardanoProviderScript[] =
    "!!window.cardano && !!window.cardano.crux";
constexpr char kOverwriteCardanoScript[] =
    "window.cardano = ['test']; window.cardano[0]";
constexpr char kOverwriteCardanoCruxScript[] =
    "window.cardano.crux = ['test']; window.cardano.crux[0]";
constexpr char kExtensionWallet[] = "window.cardano.somewallet = ['test'];";
constexpr char kCheckExtensionWallet[] =
    "!!window.cardano && !!window.cardano.somewallet";

std::string NonWriteableScriptMethod(std::string_view provider,
                                     std::string_view method) {
  return absl::StrFormat(
      R"(new Promise(resolve => {
          window.%s.%s = "crux"
          if (typeof window.%s.%s === "function")
            resolve(true);
          else
            resolve(false);
          });
        )",
      provider, method, provider, method);
}

std::string NonWriteableScriptApiMethod(std::string_view method) {
  return absl::StrFormat(
      R"(async function check() {
          let x = await window.cardano.crux.enable()
          x.%s = "crux"
          if (typeof x.%s === "function")
            return true;
          else
            return false;
          }
          check();
        )",
      method, method);
}

std::string EnableScript() {
  return
      R"(async function connect() {
          try {
            const result = await window.cardano.crux.enable();
            return true;
          } catch (err) {
            return false;
          }
        }
        connect();)";
}

std::string NonWriteableScriptProperty(const std::string& property) {
  return absl::StrFormat(
      R"(window.cardano.crux.%s = "crux";
         !(window.cardano.crux.%s === "crux");)",
      property, property);
}

class TestCardanoProvider : public crux_wallet::mojom::CardanoProvider {
 public:
  TestCardanoProvider() = default;
  ~TestCardanoProvider() override = default;

  MOCK_METHOD1(Enable, void(EnableCallback));
  MOCK_METHOD1(IsEnabled, void(IsEnabledCallback));

  void BindReceiver(
      mojo::PendingReceiver<crux_wallet::mojom::CardanoProvider> receiver) {
    receivers_.Add(this, std::move(receiver));
  }

 private:
  mojo::ReceiverSet<crux_wallet::mojom::CardanoProvider> receivers_;
};

class TestCardanoApi : public crux_wallet::mojom::CardanoApi {
 public:
  TestCardanoApi() = default;
  ~TestCardanoApi() override = default;

  MOCK_METHOD1(GetNetworkId, void(GetNetworkIdCallback));
  MOCK_METHOD1(GetUsedAddresses, void(GetUsedAddressesCallback callback));
  MOCK_METHOD1(GetUnusedAddresses, void(GetUnusedAddressesCallback callback));
  MOCK_METHOD1(GetChangeAddress, void(GetChangeAddressCallback callback));
  MOCK_METHOD1(GetRewardAddresses, void(GetRewardAddressesCallback callback));
  MOCK_METHOD1(GetBalance, void(GetBalanceCallback callback));
  MOCK_METHOD3(GetUtxos,
               void(const std::optional<std::string>& amount,
                    mojom::CardanoProviderPaginationPtr paginate,
                    GetUtxosCallback callback));
  MOCK_METHOD3(SignTx,
               void(const std::string& tx_cbor,
                    bool partial_sign,
                    SignTxCallback callback));
  MOCK_METHOD2(SubmitTx,
               void(const std::string& signed_tx_cbor,
                    SubmitTxCallback callback));
  MOCK_METHOD3(SignData,
               void(const std::string& address,
                    const std::string& payload_hex,
                    SignDataCallback callback));
  MOCK_METHOD2(GetCollateral,
               void(const std::string& amount, GetCollateralCallback callback));

  void BindReceiver(
      mojo::PendingReceiver<crux_wallet::mojom::CardanoApi> receiver) {
    receivers_.Add(this, std::move(receiver));
  }

 private:
  mojo::ReceiverSet<crux_wallet::mojom::CardanoApi> receivers_;
};

class TestCruxContentBrowserClient : public CruxContentBrowserClient {
 public:
  TestCruxContentBrowserClient() {
    provider_ = std::make_unique<TestCardanoProvider>();
  }

  ~TestCruxContentBrowserClient() override = default;
  TestCruxContentBrowserClient(const TestCruxContentBrowserClient&) = delete;
  TestCruxContentBrowserClient& operator=(
      const TestCruxContentBrowserClient&) = delete;

  void RegisterBrowserInterfaceBindersForFrame(
      content::RenderFrameHost* render_frame_host,
      mojo::BinderMapWithContext<content::RenderFrameHost*>* map) override {
    CruxContentBrowserClient::RegisterBrowserInterfaceBindersForFrame(
        render_frame_host, map);
    // override binding for CardanoProvider
    map->Add<crux_wallet::mojom::CardanoProvider>(
        base::BindRepeating(&TestCruxContentBrowserClient::BindCardanoProvider,
                            weak_ptr_factory_.GetWeakPtr()));
  }

  TestCardanoProvider* GetProvider(content::RenderFrameHost* frame_host) {
    return provider_.get();
  }

 private:
  void BindCardanoProvider(
      content::RenderFrameHost* const frame_host,
      mojo::PendingReceiver<crux_wallet::mojom::CardanoProvider> receiver) {
    provider_->BindReceiver(std::move(receiver));
  }

  std::unique_ptr<TestCardanoProvider> provider_;
  base::WeakPtrFactory<TestCruxContentBrowserClient> weak_ptr_factory_{this};
};

}  // namespace

class CardanoProviderRendererTest : public InProcessBrowserTest {
 public:
  CardanoProviderRendererTest()
      : https_server_(net::EmbeddedTestServer::TYPE_HTTPS) {
    scoped_feature_list_.InitWithFeaturesAndParameters(
        {{features::kCruxWalletCardanoFeature,
          {{"cardano_dapp_support", "true"}}}},
        {});
  }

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
    InProcessBrowserTest::SetUpOnMainThread();
    // The provider is only injected once a wallet exists, so create one before
    // the navigations below.
    ASSERT_TRUE(GetKeyringService()->RestoreWalletSync(
        kMnemonicScarePiece, kTestWalletPassword, false));
    content::SetBrowserClientForTesting(&test_content_browser_client_);
    base::FilePath test_data_dir =
        base::PathService::CheckedGet(crux::DIR_TEST_DATA);
    https_server_.ServeFilesFromDirectory(test_data_dir);
    mock_cert_verifier_.mock_cert_verifier()->set_default_result(net::OK);
    host_resolver()->AddRule("*", "127.0.0.1");
    ASSERT_TRUE(https_server_.Start());
    ASSERT_TRUE(test_server_handle_ =
                    embedded_test_server()->StartAndReturnHandle());

    // This is intentional to trigger
    // TestCruxContentBrowserClient::RegisterBrowserInterfaceBindersForFrame
    ASSERT_TRUE(
        ui_test_utils::NavigateToURL(browser(), GURL("crux://settings")));

    GURL url = embedded_test_server()->GetURL("/empty.html");
    ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));
  }

  content::WebContents* web_contents(BrowserWindowInterface* browser) const {
    return browser->tab_strip_model()->GetActiveWebContents();
  }

  void ReloadAndWaitForLoadStop(BrowserWindowInterface* browser) {
    chrome::Reload(browser, ui::mojom::WindowOpenDisposition::kCurrentTab);
    ASSERT_TRUE(content::WaitForLoadStop(web_contents(browser)));
  }

  crux_wallet::KeyringService* GetKeyringService() {
    return crux_wallet::CruxWalletServiceFactory::GetServiceForContext(
               browser()->GetProfile())
        ->keyring_service();
  }

 protected:
  net::EmbeddedTestServer https_server_;
  TestCruxContentBrowserClient test_content_browser_client_;

 private:
  base::test::ScopedFeatureList scoped_feature_list_;
  content::ContentMockCertVerifier mock_cert_verifier_;
  net::test_server::EmbeddedTestServerHandle test_server_handle_;
};

class CardanoProviderDisabledRendererTest : public CardanoProviderRendererTest {
 public:
  CardanoProviderDisabledRendererTest() {
    scoped_feature_list_.InitWithFeaturesAndParameters(
        {{features::kCruxWalletCardanoFeature,
          {{"cardano_dapp_support", "false"}}}},
        {});
  }

 private:
  base::test::ScopedFeatureList scoped_feature_list_;
};

IN_PROC_BROWSER_TEST_F(CardanoProviderDisabledRendererTest,
                       NotAttached_FeatureDisabled) {
  ReloadAndWaitForLoadStop(browser());

  auto result = EvalJs(web_contents(browser()), kCheckCardanoProviderScript);
  EXPECT_EQ(base::Value(false), result);
  EXPECT_EQ(browser()->tab_strip_model()->count(), 1);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, Incognito) {
  BrowserWindowInterface* private_browser = CreateIncognitoBrowser(nullptr);
  GURL url = embedded_test_server()->GetURL("/empty.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(private_browser, url));

  auto result =
      EvalJs(web_contents(private_browser), kCheckCardanoProviderScript);
  EXPECT_EQ(base::Value(false), result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, ExtensionWallet) {
  ReloadAndWaitForLoadStop(browser());
  // Add a new wallet along with the crux one
  EXPECT_TRUE(
      content::EvalJs(web_contents(browser()), kExtensionWallet).is_ok());
  auto result = EvalJs(web_contents(browser()), kCheckExtensionWallet);
  EXPECT_EQ(base::Value(true), result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, ExtensionOverwriteCardano) {
  ReloadAndWaitForLoadStop(browser());
  // can't be overwritten
  EXPECT_TRUE(content::EvalJs(web_contents(browser()), kOverwriteCardanoScript)
                  .is_ok());
  auto result = EvalJs(web_contents(browser()), kCheckCardanoProviderScript);
  EXPECT_EQ(base::Value(true), result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest,
                       ExtensionOverwriteCardanoCrux) {
  ReloadAndWaitForLoadStop(browser());
  // can't be overwritten
  EXPECT_TRUE(
      content::EvalJs(web_contents(browser()), kOverwriteCardanoCruxScript)
          .is_ok());
  {
    auto result = EvalJs(web_contents(browser()), kCheckCardanoProviderScript);
    EXPECT_EQ(base::Value(true), result);
  }

  {
    auto result = EvalJs(web_contents(browser()), kCheckCardanoProviderScript);
    EXPECT_EQ(base::Value(true), result);
  }
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, Properties) {
  ReloadAndWaitForLoadStop(browser());

  {
    auto result = EvalJs(web_contents(browser()), "window.cardano.crux.name");
    EXPECT_EQ(base::Value("Crux"), result);
  }

  {
    auto result = EvalJs(web_contents(browser()),
                         "window.cardano.crux.supportedExtensions");
    EXPECT_EQ(base::ListValue(), result);
  }

  {
    auto result = EvalJs(web_contents(browser()), "window.cardano.crux.icon");
    EXPECT_TRUE(result.ExtractString().starts_with("data:image/png;base64,"));
  }
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest,
                       DoNotAttachIfNoWalletCreated) {
  GetKeyringService()->Reset(false);

  ReloadAndWaitForLoadStop(browser());

  auto result = EvalJs(web_contents(browser()), "!!window.cardano");
  EXPECT_EQ(base::Value(false), result);
  EXPECT_EQ(browser()->tab_strip_model()->count(), 1);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, AttachIfWalletCreated) {
  ReloadAndWaitForLoadStop(browser());

  auto result = EvalJs(web_contents(browser()), kCheckCardanoProviderScript);
  EXPECT_EQ(base::Value(true), result);
  EXPECT_EQ(browser()->tab_strip_model()->count(), 1);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, NonWritableCardanoCrux) {
  {
    auto result = EvalJs(web_contents(browser()),
                         NonWriteableScriptMethod("cardano.crux", "enable"));
    EXPECT_EQ(base::Value(true), result) << result;
  }

  {
    auto result =
        EvalJs(web_contents(browser()),
               NonWriteableScriptMethod("cardano.crux", "isEnabled"));
    EXPECT_EQ(base::Value(true), result) << result;
  }

  // window.cardano.crux.* (properties)
  for (const std::string& property : {"name", "supportedExtensions", "icon"}) {
    SCOPED_TRACE(property);
    auto result =
        EvalJs(web_contents(browser()), NonWriteableScriptProperty(property));
    EXPECT_EQ(base::Value(true), result) << result;
  }
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest,
                       NonWritableCardanoWalletApi) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        std::ignore = pending_remote.InitWithNewPipeAndPassReceiver();
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  for (const std::string& method :
       {"getNetworkId", "getUsedAddresses", "getUnusedAddresses",
        "getChangeAddress", "getRewardAddresses", "getUtxos", "getBalance",
        "signTx", "signData", "submitTx", "getExtensions", "getCollateral"}) {
    SCOPED_TRACE(method);
    auto result =
        EvalJs(web_contents(browser()), NonWriteableScriptApiMethod(method));
    EXPECT_EQ(base::Value(true), result) << result;
  }
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, EnableSuccess) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        std::ignore = pending_remote.InitWithNewPipeAndPassReceiver();
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });

  auto result = EvalJs(web_contents(browser()), EnableScript());
  EXPECT_EQ(base::Value(true), result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, EnableFail) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        std::move(callback).Run(
            mojo::NullRemote(),
            mojom::CardanoProviderErrorBundle::New(-3, "Refused", nullptr));
      });

  auto result =
      content::EvalJs(web_contents(browser()), R"(async function connect() {
          try {
            return await window.cardano.crux.enable();
          } catch (err) {
            return err;
          }
        }
        connect();)");

  base::DictValue error_value;
  error_value.Set("code", base::Value(-3));
  error_value.Set("info", "Refused");

  EXPECT_EQ(error_value, result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, IsEnabled) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  ON_CALL(*provider, IsEnabled(_))
      .WillByDefault([&](TestCardanoProvider::IsEnabledCallback callback) {
        std::move(callback).Run(true);
      });

  auto result = EvalJs(
      web_contents(browser()),
      "(async () => { return await window.cardano.crux.isEnabled()})()");
  EXPECT_EQ(base::Value(true), result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, NotIsEnabled) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  ON_CALL(*provider, IsEnabled(_))
      .WillByDefault([&](TestCardanoProvider::IsEnabledCallback callback) {
        std::move(callback).Run(false);
      });

  auto result = EvalJs(
      web_contents(browser()),
      "(async () => { return await window.cardano.crux.isEnabled()})()");
  EXPECT_EQ(base::Value(false), result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetNetworkId) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, GetNetworkId(_))
      .WillByDefault([&](TestCardanoApi::GetNetworkIdCallback callback) {
        std::move(callback).Run(1, nullptr);
      });
  auto result = EvalJs(web_contents(browser()),
                       "(async () => { return await (await "
                       "window.cardano.crux.enable()).getNetworkId() })();");
  EXPECT_EQ(base::Value(1), result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetNetworkId_Error) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, GetNetworkId(_))
      .WillByDefault([&](TestCardanoApi::GetNetworkIdCallback callback) {
        std::move(callback).Run(
            0, mojom::CardanoProviderErrorBundle::New(-1, "Invalid", nullptr));
      });
  auto result = EvalJs(web_contents(browser()),
                       "(async () => { try { return await (await "
                       "window.cardano.crux.enable()).getNetworkId() } "
                       "catch(err){return err;}})();");
  base::DictValue error_value;
  error_value.Set("code", base::Value(-1));
  error_value.Set("info", "Invalid");

  EXPECT_EQ(error_value, result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetUsedAddresses) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, GetUsedAddresses(_))
      .WillByDefault([&](TestCardanoApi::GetUsedAddressesCallback callback) {
        std::vector<std::string> result{"1", "2"};
        std::move(callback).Run(result, nullptr);
      });
  auto result =
      EvalJs(web_contents(browser()),
             "(async () => { return await (await "
             "window.cardano.crux.enable()).getUsedAddresses() })();");
  base::ListValue list_value;
  list_value.Append(base::Value("1"));
  list_value.Append(base::Value("2"));

  EXPECT_EQ(list_value, result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetUsedAddresses_Error) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, GetUsedAddresses(_))
      .WillByDefault([&](TestCardanoApi::GetUsedAddressesCallback callback) {
        std::move(callback).Run({}, mojom::CardanoProviderErrorBundle::New(
                                        -4, "Account change", nullptr));
      });
  auto result = EvalJs(web_contents(browser()),
                       "(async () => { try { return await (await "
                       "window.cardano.crux.enable()).getUsedAddresses() } "
                       "catch(err) {return err;}})();");
  base::DictValue error_value;
  error_value.Set("code", base::Value(-4));
  error_value.Set("info", "Account change");

  EXPECT_EQ(error_value, result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetUnusedAddresses) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, GetUnusedAddresses(_))
      .WillByDefault([&](TestCardanoApi::GetUnusedAddressesCallback callback) {
        std::vector<std::string> result{"1", "2"};
        std::move(callback).Run(result, nullptr);
      });
  auto result =
      EvalJs(web_contents(browser()),
             "(async () => { return await (await "
             "window.cardano.crux.enable()).getUnusedAddresses() })();");
  base::ListValue list_value;
  list_value.Append(base::Value("1"));
  list_value.Append(base::Value("2"));

  EXPECT_EQ(list_value, result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetUnusedAddresses_Error) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, GetUnusedAddresses(_))
      .WillByDefault([&](TestCardanoApi::GetUnusedAddressesCallback callback) {
        std::move(callback).Run({}, mojom::CardanoProviderErrorBundle::New(
                                        -2, "Internal", nullptr));
      });
  auto result = EvalJs(web_contents(browser()),
                       "(async () => { try { return await (await "
                       "window.cardano.crux.enable()).getUnusedAddresses() } "
                       "catch(err) {return err}})();");

  base::DictValue error_value;
  error_value.Set("code", base::Value(-2));
  error_value.Set("info", "Internal");

  EXPECT_EQ(error_value, result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetBalance) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, GetBalance(_))
      .WillByDefault([&](TestCardanoApi::GetBalanceCallback callback) {
        std::move(callback).Run("1", nullptr);
      });
  auto result = EvalJs(web_contents(browser()),
                       "(async () => { return await (await "
                       "window.cardano.crux.enable()).getBalance() })();");

  EXPECT_EQ(base::Value("1"), result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetBalance_Error) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, GetBalance(_))
      .WillByDefault([&](TestCardanoApi::GetBalanceCallback callback) {
        std::move(callback).Run(
            std::nullopt,
            mojom::CardanoProviderErrorBundle::New(-2, "Internal", nullptr));
      });
  auto result = EvalJs(web_contents(browser()),
                       "(async () => { try { return await (await "
                       "window.cardano.crux.enable()).getBalance() } "
                       "catch(err) {return err}})();");

  base::DictValue error_value;
  error_value.Set("code", base::Value(-2));
  error_value.Set("info", "Internal");

  EXPECT_EQ(error_value, result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetChangeAddress) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, GetChangeAddress(_))
      .WillByDefault([&](TestCardanoApi::GetChangeAddressCallback callback) {
        std::move(callback).Run("1", nullptr);
      });
  auto result =
      EvalJs(web_contents(browser()),
             "(async () => { return await (await "
             "window.cardano.crux.enable()).getChangeAddress() })();");

  EXPECT_EQ(base::Value("1"), result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetChangeAddress_Error) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, GetChangeAddress(_))
      .WillByDefault([&](TestCardanoApi::GetChangeAddressCallback callback) {
        std::move(callback).Run(
            std::nullopt,
            mojom::CardanoProviderErrorBundle::New(-2, "Internal", nullptr));
      });
  auto result = EvalJs(web_contents(browser()),
                       "(async () => { try{ return await (await "
                       "window.cardano.crux.enable()).getChangeAddress() } "
                       "catch(err) {return err}})();");

  base::DictValue error_value;
  error_value.Set("code", base::Value(-2));
  error_value.Set("info", "Internal");

  EXPECT_EQ(error_value, result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetRewardAddresses) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, GetRewardAddresses(_))
      .WillByDefault([&](TestCardanoApi::GetRewardAddressesCallback callback) {
        std::vector<std::string> result{"1", "2"};
        std::move(callback).Run(result, nullptr);
      });

  auto result =
      EvalJs(web_contents(browser()),
             "(async () => { return await (await "
             "window.cardano.crux.enable()).getRewardAddresses() })();");

  base::ListValue list_value;
  list_value.Append(base::Value("1"));
  list_value.Append(base::Value("2"));

  EXPECT_EQ(list_value, result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetRewardAddresses_Error) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, GetRewardAddresses(_))
      .WillByDefault([&](TestCardanoApi::GetRewardAddressesCallback callback) {
        std::move(callback).Run({}, mojom::CardanoProviderErrorBundle::New(
                                        -2, "Internal", nullptr));
      });

  auto result = EvalJs(web_contents(browser()),
                       "(async () => { try { return await (await "
                       "window.cardano.crux.enable()).getRewardAddresses() } "
                       "catch(err){return err}})();");

  base::DictValue error_value;
  error_value.Set("code", base::Value(-2));
  error_value.Set("info", "Internal");

  EXPECT_EQ(error_value, result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetUtxos) {
  // Amount and pagination are defined.
  {
    TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
        web_contents(browser())->GetPrimaryMainFrame());
    auto cardano_api = std::make_unique<TestCardanoApi>();
    ON_CALL(*provider, Enable(_))
        .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
          mojo::PendingRemote<mojom::CardanoApi> pending_remote;
          cardano_api->BindReceiver(
              pending_remote.InitWithNewPipeAndPassReceiver());
          std::move(callback).Run(std::move(pending_remote), nullptr);
        });
    ON_CALL(*cardano_api, GetUtxos(_, _, _))
        .WillByDefault([&](const std::optional<std::string>& amount,
                           mojom::CardanoProviderPaginationPtr paginate,
                           TestCardanoApi::GetUtxosCallback callback) {
          EXPECT_EQ("1", amount.value());
          EXPECT_EQ(2, paginate->page);
          EXPECT_EQ(3, paginate->limit);
          std::move(callback).Run(std::vector<std::string>({"1", "2"}),
                                  nullptr);
        });

    auto result =
        EvalJs(web_contents(browser()),
               "(async () => { return await (await "
               "window.cardano.crux.enable()).getUtxos(\"1\", {page: "
               "2, limit:3}) })();");

    base::ListValue list_value;
    list_value.Append(base::Value("1"));
    list_value.Append(base::Value("2"));
    EXPECT_EQ(list_value, result);
  }

  // Amount undefined, pagination not defined.
  {
    TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
        web_contents(browser())->GetPrimaryMainFrame());
    auto cardano_api = std::make_unique<TestCardanoApi>();
    ON_CALL(*provider, Enable(_))
        .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
          mojo::PendingRemote<mojom::CardanoApi> pending_remote;
          cardano_api->BindReceiver(
              pending_remote.InitWithNewPipeAndPassReceiver());
          std::move(callback).Run(std::move(pending_remote), nullptr);
        });
    ON_CALL(*cardano_api, GetUtxos(_, _, _))
        .WillByDefault([&](const std::optional<std::string>& amount,
                           mojom::CardanoProviderPaginationPtr paginate,
                           TestCardanoApi::GetUtxosCallback callback) {
          EXPECT_FALSE(amount);
          EXPECT_FALSE(paginate);
          std::move(callback).Run(std::vector<std::string>({"1", "2"}),
                                  nullptr);
        });

    auto result =
        EvalJs(web_contents(browser()),
               "(async () => { return await (await "
               "window.cardano.crux.enable()).getUtxos(undefined) })();");

    base::ListValue list_value;
    list_value.Append(base::Value("1"));
    list_value.Append(base::Value("2"));
    EXPECT_EQ(list_value, result);
  }

  // Amount undefined with defined pagination.
  {
    TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
        web_contents(browser())->GetPrimaryMainFrame());
    auto cardano_api = std::make_unique<TestCardanoApi>();
    ON_CALL(*provider, Enable(_))
        .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
          mojo::PendingRemote<mojom::CardanoApi> pending_remote;
          cardano_api->BindReceiver(
              pending_remote.InitWithNewPipeAndPassReceiver());
          std::move(callback).Run(std::move(pending_remote), nullptr);
        });
    ON_CALL(*cardano_api, GetUtxos(_, _, _))
        .WillByDefault([&](const std::optional<std::string>& amount,
                           mojom::CardanoProviderPaginationPtr paginate,
                           TestCardanoApi::GetUtxosCallback callback) {
          EXPECT_FALSE(amount);
          EXPECT_EQ(2, paginate->page);
          EXPECT_EQ(3, paginate->limit);
          std::move(callback).Run(std::vector<std::string>({"1", "2"}),
                                  nullptr);
        });

    auto result =
        EvalJs(web_contents(browser()),
               "(async () => { return await (await "
               "window.cardano.crux.enable()).getUtxos(undefined, {page: "
               "2, limit:3}) })();");

    base::ListValue list_value;
    list_value.Append(base::Value("1"));
    list_value.Append(base::Value("2"));
    EXPECT_EQ(list_value, result);
  }

  // Both undefined.
  {
    TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
        web_contents(browser())->GetPrimaryMainFrame());
    auto cardano_api = std::make_unique<TestCardanoApi>();
    ON_CALL(*provider, Enable(_))
        .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
          mojo::PendingRemote<mojom::CardanoApi> pending_remote;
          cardano_api->BindReceiver(
              pending_remote.InitWithNewPipeAndPassReceiver());
          std::move(callback).Run(std::move(pending_remote), nullptr);
        });
    ON_CALL(*cardano_api, GetUtxos(_, _, _))
        .WillByDefault([&](const std::optional<std::string>& amount,
                           mojom::CardanoProviderPaginationPtr paginate,
                           TestCardanoApi::GetUtxosCallback callback) {
          EXPECT_FALSE(amount);
          EXPECT_FALSE(paginate);
          std::move(callback).Run(std::vector<std::string>({"1", "2"}),
                                  nullptr);
        });

    auto result = EvalJs(
        web_contents(browser()),
        "(async () => { return await (await "
        "window.cardano.crux.enable()).getUtxos(undefined, undefined) })();");

    base::ListValue list_value;
    list_value.Append(base::Value("1"));
    list_value.Append(base::Value("2"));
    EXPECT_EQ(list_value, result);
  }

  // With amount, pagination not defined.
  {
    TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
        web_contents(browser())->GetPrimaryMainFrame());
    auto cardano_api = std::make_unique<TestCardanoApi>();
    ON_CALL(*provider, Enable(_))
        .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
          mojo::PendingRemote<mojom::CardanoApi> pending_remote;
          cardano_api->BindReceiver(
              pending_remote.InitWithNewPipeAndPassReceiver());
          std::move(callback).Run(std::move(pending_remote), nullptr);
        });
    ON_CALL(*cardano_api, GetUtxos(_, _, _))
        .WillByDefault([&](const std::optional<std::string>& amount,
                           mojom::CardanoProviderPaginationPtr paginate,
                           TestCardanoApi::GetUtxosCallback callback) {
          EXPECT_EQ("1", amount);
          EXPECT_FALSE(paginate);
          std::move(callback).Run(std::vector<std::string>({"1", "2"}),
                                  nullptr);
        });

    auto result =
        EvalJs(web_contents(browser()),
               "(async () => { return await (await "
               "window.cardano.crux.enable()).getUtxos(\"1\") })();");

    base::ListValue list_value;
    list_value.Append(base::Value("1"));
    list_value.Append(base::Value("2"));

    EXPECT_EQ(list_value, result);
  }

  // With amount, pagination is undefined.
  {
    TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
        web_contents(browser())->GetPrimaryMainFrame());
    auto cardano_api = std::make_unique<TestCardanoApi>();
    ON_CALL(*provider, Enable(_))
        .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
          mojo::PendingRemote<mojom::CardanoApi> pending_remote;
          cardano_api->BindReceiver(
              pending_remote.InitWithNewPipeAndPassReceiver());
          std::move(callback).Run(std::move(pending_remote), nullptr);
        });
    ON_CALL(*cardano_api, GetUtxos(_, _, _))
        .WillByDefault([&](const std::optional<std::string>& amount,
                           mojom::CardanoProviderPaginationPtr paginate,
                           TestCardanoApi::GetUtxosCallback callback) {
          EXPECT_EQ("1", amount);
          EXPECT_FALSE(paginate);
          std::move(callback).Run(std::vector<std::string>({"1", "2"}),
                                  nullptr);
        });

    auto result = EvalJs(
        web_contents(browser()),
        "(async () => { return await (await "
        "window.cardano.crux.enable()).getUtxos(\"1\", undefined) })();");

    base::ListValue list_value;
    list_value.Append(base::Value("1"));
    list_value.Append(base::Value("2"));

    EXPECT_EQ(list_value, result);
  }
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetUtxos_NoArgs) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, GetUtxos(_, _, _))
      .WillByDefault([&](const std::optional<std::string>& amount,
                         mojom::CardanoProviderPaginationPtr paginate,
                         TestCardanoApi::GetUtxosCallback callback) {
        EXPECT_FALSE(amount);
        EXPECT_FALSE(paginate);
        std::move(callback).Run(std::vector<std::string>({"1", "2"}), nullptr);
      });

  auto result = EvalJs(web_contents(browser()),
                       "(async () => { return await (await "
                       "window.cardano.crux.enable()).getUtxos() })();");

  base::ListValue list_value;
  list_value.Append(base::Value("1"));
  list_value.Append(base::Value("2"));

  EXPECT_EQ(list_value, result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetUtxos_WrongArguments) {
  // Wrong argument types.
  {
    TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
        web_contents(browser())->GetPrimaryMainFrame());
    auto cardano_api = std::make_unique<TestCardanoApi>();
    ON_CALL(*provider, Enable(_))
        .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
          mojo::PendingRemote<mojom::CardanoApi> pending_remote;
          cardano_api->BindReceiver(
              pending_remote.InitWithNewPipeAndPassReceiver());
          std::move(callback).Run(std::move(pending_remote), nullptr);
        });
    ON_CALL(*cardano_api, GetUtxos(_, _, _))
        .WillByDefault([&](const std::optional<std::string>& amount,
                           mojom::CardanoProviderPaginationPtr paginate,
                           TestCardanoApi::GetUtxosCallback callback) {
          std::move(callback).Run(std::vector<std::string>({"1", "2"}),
                                  nullptr);
        });

    {
      auto result =
          EvalJs(web_contents(browser()),
                 "(async () => { return await (await "
                 "window.cardano.crux.enable()).getUtxos(1, 2) })();");
      EXPECT_FALSE(result.is_ok());
    }
  }

  // Wrong arguments amount.
  {
    TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
        web_contents(browser())->GetPrimaryMainFrame());
    auto cardano_api = std::make_unique<TestCardanoApi>();
    ON_CALL(*provider, Enable(_))
        .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
          mojo::PendingRemote<mojom::CardanoApi> pending_remote;
          cardano_api->BindReceiver(
              pending_remote.InitWithNewPipeAndPassReceiver());
          std::move(callback).Run(std::move(pending_remote), nullptr);
        });
    ON_CALL(*cardano_api, GetUtxos(_, _, _))
        .WillByDefault([&](const std::optional<std::string>& amount,
                           mojom::CardanoProviderPaginationPtr paginate,
                           TestCardanoApi::GetUtxosCallback callback) {
          std::move(callback).Run(std::vector<std::string>({"1", "2"}),
                                  nullptr);
        });

    {
      auto result = EvalJs(web_contents(browser()),
                           "(async () => { return await (await "
                           "window.cardano.crux.enable()).getUtxos(undefined, "
                           "undefined, undefined) })();");
      EXPECT_FALSE(result.is_ok());
    }
  }
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetUtxos_WrongPagination) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, GetUtxos(_, _, _))
      .WillByDefault([&](const std::optional<std::string>& amount,
                         mojom::CardanoProviderPaginationPtr paginate,
                         TestCardanoApi::GetUtxosCallback callback) {
        std::move(callback).Run(
            std::vector<std::string>(),
            mojom::CardanoProviderErrorBundle::New(
                0, "error",
                mojom::CardanoProviderPaginationErrorPayload::New(2)));
      });

  {
    auto result = EvalJs(web_contents(browser()),
                         "(async () => { try { return await (await "
                         "window.cardano.crux.enable()).getUtxos() } "
                         "catch(error) {return error} })();");
    base::DictValue dict_value;
    dict_value.Set("maxSize", base::Value(2));

    EXPECT_EQ(dict_value, result);
  }
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetUtxos_NullResult) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, GetUtxos(_, _, _))
      .WillByDefault([&](const std::optional<std::string>& amount,
                         mojom::CardanoProviderPaginationPtr paginate,
                         TestCardanoApi::GetUtxosCallback callback) {
        std::move(callback).Run(std::nullopt, nullptr);
      });

  {
    auto result = EvalJs(web_contents(browser()),
                         "(async () => { try { return await (await "
                         "window.cardano.crux.enable()).getUtxos() } "
                         "catch(error) {return error} })();");
    EXPECT_EQ(base::Value(), result);
  }
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, SignTx) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, SignTx(_, _, _))
      .WillByDefault([&](const std::string& tx, bool partial_sign,
                         TestCardanoApi::SignTxCallback callback) {
        EXPECT_EQ(partial_sign, true);
        EXPECT_EQ(tx, "tx");
        std::move(callback).Run("signed_tx", nullptr);
      });

  auto result =
      EvalJs(web_contents(browser()),
             "(async () => { return await (await "
             "window.cardano.crux.enable()).signTx(\"tx\", true) })();");

  EXPECT_EQ(base::Value("signed_tx"), result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, SignTx_Error) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, SignTx(_, _, _))
      .WillByDefault([&](const std::string& tx, bool partial_sign,
                         TestCardanoApi::SignTxCallback callback) {
        EXPECT_EQ(partial_sign, true);
        EXPECT_EQ(tx, "tx");
        std::move(callback).Run(
            std::nullopt,
            mojom::CardanoProviderErrorBundle::New(1, "Proof error", nullptr));
      });

  auto result = EvalJs(web_contents(browser()),
                       "(async () => { try { return await (await "
                       "window.cardano.crux.enable()).signTx(\"tx\", true) } "
                       "catch(err) {return err}})();");

  base::DictValue error_value;
  error_value.Set("code", base::Value(1));
  error_value.Set("info", "Proof error");

  EXPECT_EQ(error_value, result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, SignTx_PartialUndefined) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, SignTx(_, _, _))
      .WillByDefault([&](const std::string& tx, bool partial_sign,
                         TestCardanoApi::SignTxCallback callback) {
        EXPECT_EQ(partial_sign, false);
        EXPECT_EQ(tx, "tx");
        std::move(callback).Run("signed_tx", nullptr);
      });

  auto result = EvalJs(web_contents(browser()),
                       "(async () => { return await (await "
                       "window.cardano.crux.enable()).signTx(\"tx\") })();");

  EXPECT_EQ(base::Value("signed_tx"), result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, SignTx_WrongArguments) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, SignTx(_, _, _))
      .WillByDefault([&](const std::string& tx, bool partial_sign,
                         TestCardanoApi::SignTxCallback callback) {
        EXPECT_EQ(partial_sign, true);
        EXPECT_EQ(tx, "tx");
        std::move(callback).Run("signed_tx", nullptr);
      });

  {
    auto result =
        EvalJs(web_contents(browser()),
               "(async () => { return await (await "
               "window.cardano.crux.enable()).signTx(\"tx\", 1) })();");
    EXPECT_FALSE(result.is_ok());
  }

  {
    auto result =
        EvalJs(web_contents(browser()),
               "(async () => { return await (await "
               "window.cardano.crux.enable()).signTx(\"tx\", \"\") })();");
    EXPECT_FALSE(result.is_ok());
  }

  {
    auto result =
        EvalJs(web_contents(browser()),
               "(async () => { return await (await "
               "window.cardano.crux.enable()).signTx(\"tx\", 1) })();");
    EXPECT_FALSE(result.is_ok());
  }

  {
    auto result = EvalJs(web_contents(browser()),
                         "(async () => { return await (await "
                         "window.cardano.crux.enable()).signTx(1) })();");
    EXPECT_FALSE(result.is_ok());
  }

  {
    auto result = EvalJs(web_contents(browser()),
                         "(async () => { return await (await "
                         "window.cardano.crux.enable()).signTx() })();");
    EXPECT_FALSE(result.is_ok());
  }
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, SignData) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, SignData(_, _, _))
      .WillByDefault([&](const std::string& address, const std::string& data,
                         TestCardanoApi::SignDataCallback callback) {
        EXPECT_EQ("addr", address);
        EXPECT_EQ("data", data);
        base::DictValue signature_dict;
        signature_dict.Set("key", "key_value");
        signature_dict.Set("signature", "signature_value");
        std::move(callback).Run(std::move(signature_dict), nullptr);
      });

  auto result = EvalJs(
      web_contents(browser()),
      "(async () => { return await (await "
      "window.cardano.crux.enable()).signData(\"addr\", \"data\") })();");

  base::DictValue dict_value;
  dict_value.Set("key", base::Value("key_value"));
  dict_value.Set("signature", base::Value("signature_value"));

  EXPECT_EQ(dict_value, result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, SignData_WrongArguments) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, SignData(_, _, _))
      .WillByDefault([&](const std::string& address, const std::string& data,
                         TestCardanoApi::SignDataCallback callback) {
        EXPECT_EQ("addr", address);
        EXPECT_EQ("data", data);
        base::DictValue signature_dict;
        signature_dict.Set("key", "key_value");
        signature_dict.Set("signature", "signature_value");
        std::move(callback).Run(std::move(signature_dict), nullptr);
      });

  {
    auto result =
        EvalJs(web_contents(browser()),
               "(async () => { return await (await "
               "window.cardano.crux.enable()).signData(\"addr\") })();");
    EXPECT_FALSE(result.is_ok());
  }

  {
    auto result = EvalJs(web_contents(browser()),
                         "(async () => { return await (await "
                         "window.cardano.crux.enable()).signData() })();");
    EXPECT_FALSE(result.is_ok());
  }

  {
    auto result =
        EvalJs(web_contents(browser()),
               "(async () => { return await (await "
               "window.cardano.crux.enable()).signData(\"\", 1) })();");
    EXPECT_FALSE(result.is_ok());
  }

  {
    auto result = EvalJs(
        web_contents(browser()),
        "(async () => { return await (await "
        "window.cardano.crux.enable()).signData(\"\", \"\", \"\") })();");
    EXPECT_FALSE(result.is_ok());
  }
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, SignData_Error) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, SignData(_, _, _))
      .WillByDefault([&](const std::string& address, const std::string& data,
                         TestCardanoApi::SignDataCallback callback) {
        EXPECT_EQ("addr", address);
        EXPECT_EQ("data", data);
        std::move(callback).Run(std::nullopt,
                                mojom::CardanoProviderErrorBundle::New(
                                    2, "Data sign error", nullptr));
      });

  auto result = EvalJs(web_contents(browser()),
                       "(async () => { try { return await (await "
                       "window.cardano.crux.enable()).signData(\"addr\", "
                       "\"data\") } catch(err) {return err}})();");

  base::DictValue error_value;
  error_value.Set("code", base::Value(2));
  error_value.Set("info", "Data sign error");

  EXPECT_EQ(error_value, result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, SubmitTx_Error) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, SubmitTx(_, _))
      .WillByDefault([&](const std::string& tx,
                         TestCardanoApi::SubmitTxCallback callback) {
        std::move(callback).Run(
            std::nullopt,
            mojom::CardanoProviderErrorBundle::New(1, "Refused", nullptr));
      });

  auto result = EvalJs(web_contents(browser()),
                       "(async () => { try { return await (await "
                       "window.cardano.crux.enable()).submitTx(\"1\") } "
                       "catch(err) {return err}})();");

  base::DictValue error_value;
  error_value.Set("code", base::Value(1));
  error_value.Set("info", "Refused");

  EXPECT_EQ(error_value, result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, SubmitTx) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, SubmitTx(_, _))
      .WillByDefault([&](const std::string& tx,
                         TestCardanoApi::SubmitTxCallback callback) {
        std::move(callback).Run("hash", nullptr);
      });

  auto result = EvalJs(web_contents(browser()),
                       "(async () => { return await (await "
                       "window.cardano.crux.enable()).submitTx(\"1\") })();");

  EXPECT_EQ(base::Value("hash"), result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, SubmitTx_WrongArguments) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        std::ignore = pending_remote.InitWithNewPipeAndPassReceiver();
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, SubmitTx(_, _))
      .WillByDefault([&](const std::string& tx,
                         TestCardanoApi::SubmitTxCallback callback) {
        std::move(callback).Run("hash", nullptr);
      });

  {
    auto result = EvalJs(web_contents(browser()),
                         "(async () => { return await (await "
                         "window.cardano.crux.enable()).submitTx(1) })();");

    EXPECT_FALSE(result.is_ok());
  }

  {
    auto result = EvalJs(web_contents(browser()),
                         "(async () => { return await (await "
                         "window.cardano.crux.enable()).submitTx() })();");

    EXPECT_FALSE(result.is_ok());
  }

  {
    auto result =
        EvalJs(web_contents(browser()),
               "(async () => { return await (await "
               "window.cardano.crux.enable()).submitTx(\"1\", \"2\") })();");

    EXPECT_FALSE(result.is_ok());
  }
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetExtensions) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        std::ignore = pending_remote.InitWithNewPipeAndPassReceiver();
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });

  auto result = EvalJs(web_contents(browser()),
                       "(async () => { return await (await "
                       "window.cardano.crux.enable()).getExtensions()})();");
  EXPECT_EQ(base::ListValue(), result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, GetCollateral) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, GetCollateral(_, _))
      .WillByDefault([&](const std::string& amount,
                         TestCardanoApi::GetCollateralCallback callback) {
        EXPECT_EQ("amount", amount);
        std::move(callback).Run(std::vector<std::string>({"1", "2"}), nullptr);
      });

  auto result = EvalJs(web_contents(browser()),
                       "(async () => { return await (await "
                       "window.cardano.crux.enable()).getCollateral({amount: "
                       "\"amount\"}) })();");

  base::ListValue list_value;
  list_value.Append(base::Value("1"));
  list_value.Append(base::Value("2"));
  EXPECT_EQ(list_value, result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest,
                       GetCollateral_WrongArguments) {
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  auto cardano_api = std::make_unique<TestCardanoApi>();
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        cardano_api->BindReceiver(
            pending_remote.InitWithNewPipeAndPassReceiver());
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  ON_CALL(*cardano_api, GetCollateral(_, _))
      .WillByDefault([&](const std::string& amount,
                         TestCardanoApi::GetCollateralCallback callback) {
        EXPECT_EQ("amount", amount);
        std::move(callback).Run(std::vector<std::string>({"1", "2"}), nullptr);
      });

  {
    auto result =
        EvalJs(web_contents(browser()),
               "(async () => { return await (await "
               "window.cardano.crux.enable()).getCollateral(1) })();");
    EXPECT_FALSE(result.is_ok());
  }

  {
    auto result = EvalJs(
        web_contents(browser()),
        "(async () => { return await (await "
        "window.cardano.crux.enable()).getCollateral({amount: 1}) })();");
    EXPECT_FALSE(result.is_ok());
  }
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, Iframe3P) {
  GURL secure_top_url(https_server_.GetURL("a.com", "/iframe.html"));
  GURL insecure_top_url =
      embedded_test_server()->GetURL("a.com", "/iframe.html");
  GURL data_top_url = GURL(
      "data:text/html;,<html><body><iframe id='test'></iframe></body></html>");
  GURL iframe_url_1p(https_server_.GetURL("a.com", "/simple.html"));
  GURL iframe_url_3p(https_server_.GetURL("b.a.com", "/simple.html"));
  GURL data_simple_url = GURL("data:text/html;,<html><body></body></html>");

  const struct {
    std::string script;
    GURL top_url;
    GURL iframe_url;
  } cardano_undefined_cases[] =
      {{// 3p iframe
        "", secure_top_url, iframe_url_3p},
       {// 1st party iframe with sandbox="allow-scripts"
        R"(
        document.querySelector('iframe').setAttribute(
          'sandbox', 'allow-scripts');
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

    cardano_defined_cases[] = {
        {// 1st party iframe
         "", secure_top_url, iframe_url_1p},
        {// 1st party iframe sandbox="allow-scripts allow-same-origin"
         R"(
      document.querySelector('iframe')
          .setAttribute('sandbox', 'allow-scripts allow-same-origin');
      )",
         secure_top_url, iframe_url_1p}};

  for (auto& c : cardano_undefined_cases) {
    SCOPED_TRACE(testing::Message() << c.script << c.iframe_url);
    ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), c.top_url));
    content::RenderFrameHost* main_frame =
        web_contents(browser())->GetPrimaryMainFrame();
    EXPECT_TRUE(content::ExecJs(main_frame, c.script));
    EXPECT_TRUE(
        NavigateIframeToURL(web_contents(browser()), "test", c.iframe_url));
    EXPECT_FALSE(content::EvalJs(ChildFrameAt(main_frame, 0),
                                 kCheckCardanoProviderScript)
                     .ExtractBool());
  }
  for (auto& c : cardano_defined_cases) {
    SCOPED_TRACE(testing::Message() << c.script << c.top_url << c.iframe_url);
    ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), c.top_url));
    content::RenderFrameHost* main_frame =
        web_contents(browser())->GetPrimaryMainFrame();
    EXPECT_TRUE(content::ExecJs(main_frame, c.script));
    EXPECT_TRUE(
        NavigateIframeToURL(web_contents(browser()), "test", c.iframe_url));
    EXPECT_TRUE(content::EvalJs(ChildFrameAt(main_frame, 0),
                                kCheckCardanoProviderScript)
                    .ExtractBool());
  }
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, SecureContextOnly) {
  // Secure context HTTPS server
  GURL url = https_server_.GetURL("a.com", "/simple.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));
  content::RenderFrameHost* main_frame =
      web_contents(browser())->GetPrimaryMainFrame();
  EXPECT_TRUE(
      content::EvalJs(main_frame, kCheckCardanoProviderScript).ExtractBool());

  // Insecure context
  url = embedded_test_server()->GetURL("a.com", "/simple.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));
  main_frame = web_contents(browser())->GetPrimaryMainFrame();
  EXPECT_FALSE(
      content::EvalJs(main_frame, kCheckCardanoProviderScript).ExtractBool());

  // Secure context localhost HTTP
  url = embedded_test_server()->GetURL("localhost", "/simple.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));
  main_frame = web_contents(browser())->GetPrimaryMainFrame();
  EXPECT_TRUE(
      content::EvalJs(main_frame, kCheckCardanoProviderScript).ExtractBool());

  // Secure context 127.0.0.1 HTTP
  url = embedded_test_server()->GetURL("localhost", "/simple.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));
  main_frame = web_contents(browser())->GetPrimaryMainFrame();
  EXPECT_TRUE(
      content::EvalJs(main_frame, kCheckCardanoProviderScript).ExtractBool());
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest,
                       CardanoWeb3PrototypePollution) {
  ASSERT_TRUE(ExecJs(web_contents(browser()), "Object.freeze = ()=>{}"));
  TestCardanoProvider* provider = test_content_browser_client_.GetProvider(
      web_contents(browser())->GetPrimaryMainFrame());
  ON_CALL(*provider, Enable(_))
      .WillByDefault([&](TestCardanoProvider::EnableCallback callback) {
        mojo::PendingRemote<mojom::CardanoApi> pending_remote;
        std::ignore = pending_remote.InitWithNewPipeAndPassReceiver();
        std::move(callback).Run(std::move(pending_remote), nullptr);
      });
  auto result = EvalJs(web_contents(browser()), EnableScript());
  EXPECT_EQ(base::Value(true), result);
}

IN_PROC_BROWSER_TEST_F(CardanoProviderRendererTest, NotInstalled) {
  crux_wallet::SetDefaultCardanoWallet(
      browser()->GetProfile()->GetPrefs(),
      crux_wallet::mojom::DefaultWallet::None);

  GURL url = embedded_test_server()->GetURL("/simple.html");
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));

  auto result = EvalJs(web_contents(browser()), kCheckCardanoProviderScript);
  EXPECT_EQ(base::Value(false), result);
}

}  // namespace crux_wallet
