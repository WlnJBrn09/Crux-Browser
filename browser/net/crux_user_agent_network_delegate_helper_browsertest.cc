/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include <optional>
#include <string>
#include <vector>

#include "base/feature_list.h"
#include "base/path_service.h"
#include "base/test/scoped_feature_list.h"
#include "base/values.h"
#include "crux/components/crux_user_agent/browser/crux_user_agent_exceptions.h"
#include "crux/components/crux_user_agent/common/brand_names.h"
#include "crux/components/crux_user_agent/common/features.h"
#include "crux/components/constants/crux_paths.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"
#include "chrome/test/base/in_process_browser_test.h"
#include "chrome/test/base/ui_test_utils.h"
#include "content/public/browser/render_frame_host.h"
#include "content/public/test/browser_test.h"
#include "content/public/test/browser_test_utils.h"
#include "net/dns/mock_host_resolver.h"
#include "net/http/http_status_code.h"
#include "net/test/embedded_test_server/http_request.h"
#include "net/test/embedded_test_server/http_response.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace {

constexpr char kSecCHUAHeader[] = "Sec-CH-UA";
constexpr char kSecCHUAFullVersionListHeader[] = "Sec-CH-UA-Full-Version-List";
using crux_user_agent::kCruxBrand;
using crux_user_agent::kGoogleChromeBrand;

struct HeaderCapture {
  bool allows_crux_header = false;
  std::string path;
  std::optional<std::string> sec_ch_ua;
  std::optional<std::string> sec_ch_ua_full_version_list;
};

std::unique_ptr<::net::test_server::HttpResponse> CreateBasicHttpResponse(
    const std::string& content,
    const std::string& content_type) {
  auto* basic = new ::net::test_server::BasicHttpResponse();
  basic->set_content(content);
  basic->set_content_type(content_type);
  return std::unique_ptr<::net::test_server::HttpResponse>(basic);
}

class CruxUserAgentNetworkDelegateBrowserTest
    : public InProcessBrowserTest,
      public ::testing::WithParamInterface<bool> {
 public:
  CruxUserAgentNetworkDelegateBrowserTest() {
    if (GetParam()) {
      feature_list_.InitAndEnableFeature(
          crux_user_agent::features::kUseCruxUserAgent);
    } else {
      feature_list_.InitAndDisableFeature(
          crux_user_agent::features::kUseCruxUserAgent);
    }
  }

  void SetUpOnMainThread() override {
    InProcessBrowserTest::SetUpOnMainThread();
    if (GetParam()) {
      // Add excepted domains for testing
      auto* exceptions =
          crux_user_agent::CruxUserAgentExceptions::GetInstance();
      exceptions->AddToExceptedDomainsForTesting("a.test");
      exceptions->SetIsReadyForTesting();
    } else {
      ASSERT_FALSE(crux_user_agent::CruxUserAgentExceptions::GetInstance());
    }

    host_resolver()->AddRule("*", "127.0.0.1");
    https_server_.SetSSLConfig(net::EmbeddedTestServer::CERT_TEST_NAMES);
    https_server_.RegisterRequestMonitor(base::BindRepeating(
        &CruxUserAgentNetworkDelegateBrowserTest::HandleRequest,
        base::Unretained(this)));
    https_server_.RegisterRequestHandler(base::BindRepeating(
        &CruxUserAgentNetworkDelegateBrowserTest::HandleCustomRequest,
        base::Unretained(this)));
    base::FilePath test_data_dir =
        base::PathService::CheckedGet(crux::DIR_TEST_DATA);
    https_server_.ServeFilesFromDirectory(test_data_dir);
    ASSERT_TRUE(https_server_.Start());
  }

 protected:
  std::unique_ptr<::net::test_server::HttpResponse> HandleCustomRequest(
      const net::test_server::HttpRequest& request);
  void HandleRequest(const net::test_server::HttpRequest& request);
  void StartTracking();
  const std::vector<HeaderCapture>& header_capture();
  net::EmbeddedTestServer& https_server();
  void RunBrandHeaderTest(const std::string& domain, const std::string& path);
  void NavigateAndWait(const GURL& url);
  void ExpectBrands(const std::string& brands,
                    const std::string& full_version_list,
                    bool allows_crux_brand);
  void ExpectBrandsInFrame(const content::ToRenderFrameHost& frame,
                           bool allows_crux_brand);
  void ExpectUserAgentDataBrands(const std::string& domain,
                                 bool allows_crux_brand);

  void ExpectHeaderBrands(const std::vector<HeaderCapture>& captures) {
    ASSERT_TRUE(!captures.empty());

    for (const auto& capture : captures) {
      SCOPED_TRACE(capture.path);

      ASSERT_TRUE(capture.sec_ch_ua.has_value());
      ASSERT_TRUE(capture.sec_ch_ua_full_version_list.has_value());

      const bool feature_enabled = GetParam();
      const bool contains_crux =
          capture.allows_crux_header || !feature_enabled;
      const bool contains_chrome =
          !capture.allows_crux_header && feature_enabled;

      EXPECT_NE(contains_crux, contains_chrome);

      EXPECT_EQ(contains_crux, capture.sec_ch_ua->contains(kCruxBrand));
      EXPECT_EQ(contains_crux,
                capture.sec_ch_ua_full_version_list->contains(kCruxBrand));
      EXPECT_EQ(contains_chrome,
                capture.sec_ch_ua->contains(kGoogleChromeBrand));
      EXPECT_EQ(contains_chrome, capture.sec_ch_ua_full_version_list->contains(
                                     kGoogleChromeBrand));
    }
  }

 private:
  base::Lock header_lock_;
  bool start_tracking_ = false;
  std::vector<HeaderCapture> header_capture_;
  net::EmbeddedTestServer https_server_{net::EmbeddedTestServer::TYPE_HTTPS};
  base::test::ScopedFeatureList feature_list_;
};

std::unique_ptr<::net::test_server::HttpResponse>
CruxUserAgentNetworkDelegateBrowserTest::HandleCustomRequest(
    const net::test_server::HttpRequest& request) {
  if (request.relative_url == "/a.test/redirect_a_to_b.html") {
    auto* response = new ::net::test_server::BasicHttpResponse();
    response->set_code(net::HTTP_FOUND);
    response->AddCustomHeader(
        "Location",
        https_server_.GetURL("b.test", "/b.test/simple.html").spec());
    response->AddCustomHeader("Accept-CH", "Sec-CH-UA-Full-Version-List");
    return std::unique_ptr<::net::test_server::HttpResponse>(response);
  }
  if (request.relative_url == "/b.test/redirect_b_to_a.html") {
    auto* response = new ::net::test_server::BasicHttpResponse();
    response->set_code(net::HTTP_FOUND);
    response->AddCustomHeader(
        "Location",
        https_server_.GetURL("a.test", "/a.test/simple.html").spec());
    response->AddCustomHeader("Accept-CH", "Sec-CH-UA-Full-Version-List");
    return std::unique_ptr<::net::test_server::HttpResponse>(response);
  }
  if (request.relative_url == "/a.test/page_with_image.html") {
    auto* response = new ::net::test_server::BasicHttpResponse();
    response->set_content(
        "<html><body><img src=\"https://b.test/b.test/image.png\" "
        "/></body></html>");
    response->set_content_type("text/html");
    response->AddCustomHeader("Accept-CH", "Sec-CH-UA-Full-Version-List");
    return std::unique_ptr<::net::test_server::HttpResponse>(response);
  }
  if (request.relative_url == "/a.test/simple.html" ||
      request.relative_url == "/b.test/simple.html") {
    auto* response = new ::net::test_server::BasicHttpResponse();
    response->set_content("<html><body>ok</body></html>");
    response->set_content_type("text/html");
    response->AddCustomHeader("Accept-CH", "Sec-CH-UA-Full-Version-List");
    return std::unique_ptr<::net::test_server::HttpResponse>(response);
  }
  if (request.relative_url == "/b.test/image.png") {
    return CreateBasicHttpResponse("fake image", "image/png");
  }
  return nullptr;
}

void CruxUserAgentNetworkDelegateBrowserTest::HandleRequest(
    const net::test_server::HttpRequest& request) {
  base::AutoLock auto_lock(header_lock_);
  if (!start_tracking_) {
    return;
  }

  if (request.relative_url.starts_with("/favicon")) {
    return;
  }

  HeaderCapture capture;
  capture.path = request.relative_url;
  capture.allows_crux_header = !request.relative_url.starts_with("/a.test/");

  auto it = request.headers.find(kSecCHUAHeader);
  if (it != request.headers.end()) {
    capture.sec_ch_ua = it->second;
  }
  auto it2 = request.headers.find(kSecCHUAFullVersionListHeader);
  if (it2 != request.headers.end()) {
    capture.sec_ch_ua_full_version_list = it2->second;
  }

  header_capture_.push_back(std::move(capture));
}

void CruxUserAgentNetworkDelegateBrowserTest::StartTracking() {
  base::AutoLock auto_lock(header_lock_);
  start_tracking_ = true;
  header_capture_.clear();
}

const std::vector<HeaderCapture>&
CruxUserAgentNetworkDelegateBrowserTest::header_capture() {
  base::AutoLock auto_lock(header_lock_);
  return header_capture_;
}

net::EmbeddedTestServer&
CruxUserAgentNetworkDelegateBrowserTest::https_server() {
  return https_server_;
}

void CruxUserAgentNetworkDelegateBrowserTest::NavigateAndWait(
    const GURL& url) {
  ASSERT_TRUE(ui_test_utils::NavigateToURL(browser(), url));
  auto* rfh = browser()
                  ->tab_strip_model()
                  ->GetActiveWebContents()
                  ->GetPrimaryMainFrame();
  ASSERT_TRUE(content::ExecJs(rfh, R"(
    new Promise(resolve => {
      if (document.readyState === 'complete') resolve();
      else window.onload = () => resolve();
    });
  )"));
}

void CruxUserAgentNetworkDelegateBrowserTest::ExpectBrands(
    const std::string& brands,
    const std::string& full_version_list,
    bool allows_crux_brand) {
  // When the feature is off no domain is excepted, so Crux is always shown.
  const bool expect_crux = allows_crux_brand || !GetParam();
  for (const std::string& value : {brands, full_version_list}) {
    SCOPED_TRACE(value);
    EXPECT_EQ(expect_crux, value.find(kCruxBrand) != std::string::npos);
    EXPECT_EQ(!expect_crux,
              value.find(kGoogleChromeBrand) != std::string::npos);
  }
}

void CruxUserAgentNetworkDelegateBrowserTest::ExpectBrandsInFrame(
    const content::ToRenderFrameHost& frame,
    bool allows_crux_brand) {
  const std::string brands =
      content::EvalJs(frame,
                      "navigator.userAgentData.brands.map(b => b.brand)"
                      ".join(',')")
          .ExtractString();
  const std::string full_version_list =
      content::EvalJs(frame,
                      "navigator.userAgentData"
                      ".getHighEntropyValues(['fullVersionList'])"
                      ".then(v => v.fullVersionList.map(b => b.brand)"
                      ".join(','))")
          .ExtractString();
  ExpectBrands(brands, full_version_list, allows_crux_brand);
}

void CruxUserAgentNetworkDelegateBrowserTest::ExpectUserAgentDataBrands(
    const std::string& domain,
    bool allows_crux_brand) {
  NavigateAndWait(https_server().GetURL(domain, "/" + domain + "/simple.html"));
  ExpectBrandsInFrame(browser()->tab_strip_model()->GetActiveWebContents(),
                      allows_crux_brand);
}

void CruxUserAgentNetworkDelegateBrowserTest::RunBrandHeaderTest(
    const std::string& domain,
    const std::string& path) {
  const GURL url = https_server().GetURL(domain, path);
  NavigateAndWait(url);  // Prime client hint cache
  StartTracking();
  NavigateAndWait(url);  // Actual test navigation
  ExpectHeaderBrands(header_capture());
}

IN_PROC_BROWSER_TEST_P(CruxUserAgentNetworkDelegateBrowserTest,
                       SecCHUAHeadersBrandCheck) {
  RunBrandHeaderTest("a.test", "/a.test/simple.html");
}

IN_PROC_BROWSER_TEST_P(CruxUserAgentNetworkDelegateBrowserTest,
                       SecCHUAHeadersBrandCheckOnThirdPartyRequest) {
  RunBrandHeaderTest("a.test", "/a.test/page_with_image.html");
}

IN_PROC_BROWSER_TEST_P(CruxUserAgentNetworkDelegateBrowserTest,
                       SecCHUAHeadersAfterRedirectFromExceptedToNonExcepted) {
  RunBrandHeaderTest("a.test", "/a.test/redirect_a_to_b.html");
}

IN_PROC_BROWSER_TEST_P(CruxUserAgentNetworkDelegateBrowserTest,
                       SecCHUAHeadersAfterRedirectFromNonExceptedToExcepted) {
  RunBrandHeaderTest("b.test", "/b.test/redirect_b_to_a.html");
}

// navigator.userAgentData must agree with the Sec-CH-UA headers, otherwise a
// site can detect Crux from JavaScript despite the header rewrite.
IN_PROC_BROWSER_TEST_P(CruxUserAgentNetworkDelegateBrowserTest,
                       UserAgentDataBrandsOnExceptedDomain) {
  ExpectUserAgentDataBrands("a.test", /*allows_crux_brand=*/false);
}

IN_PROC_BROWSER_TEST_P(CruxUserAgentNetworkDelegateBrowserTest,
                       UserAgentDataBrandsOnNonExceptedDomain) {
  ExpectUserAgentDataBrands("b.test", /*allows_crux_brand=*/true);
}

// The decision is keyed on the top frame, so a non-excepted iframe embedded in
// an excepted page must also hide the brand.
IN_PROC_BROWSER_TEST_P(CruxUserAgentNetworkDelegateBrowserTest,
                       UserAgentDataBrandsInIframeFollowsTopFrame) {
  NavigateAndWait(https_server().GetURL("a.test", "/a.test/simple.html"));
  content::RenderFrameHost* main_frame = browser()
                                             ->tab_strip_model()
                                             ->GetActiveWebContents()
                                             ->GetPrimaryMainFrame();
  ASSERT_TRUE(content::ExecJs(
      main_frame, content::JsReplace(
                      R"(
        new Promise(resolve => {
          const frame = document.createElement('iframe');
          frame.src = $1;
          frame.onload = () => resolve();
          document.body.appendChild(frame);
        });
      )",
                      https_server().GetURL("b.test", "/b.test/simple.html"))));
  content::RenderFrameHost* child = content::ChildFrameAt(main_frame, 0);
  ASSERT_TRUE(child);
  ExpectBrandsInFrame(child, /*allows_crux_brand=*/false);
}

// Workers get their shields settings over a separate path, so cover one.
IN_PROC_BROWSER_TEST_P(CruxUserAgentNetworkDelegateBrowserTest,
                       UserAgentDataBrandsInDedicatedWorker) {
  NavigateAndWait(https_server().GetURL("a.test", "/a.test/simple.html"));
  content::RenderFrameHost* main_frame = browser()
                                             ->tab_strip_model()
                                             ->GetActiveWebContents()
                                             ->GetPrimaryMainFrame();
  const content::EvalJsResult result = content::EvalJs(main_frame, R"(
        new Promise(resolve => {
          const source = `Promise.all([
              navigator.userAgentData.brands.map(b => b.brand).join(','),
              navigator.userAgentData
                  .getHighEntropyValues(['fullVersionList'])
                  .then(v => v.fullVersionList.map(b => b.brand).join(',')),
          ]).then(r => postMessage(r))`;
          const worker = new Worker(
              URL.createObjectURL(new Blob([source])));
          worker.onmessage = e => resolve(e.data);
        });
      )");
  const base::ListValue& values = result.ExtractList();
  ASSERT_EQ(2u, values.size());
  ExpectBrands(values[0].GetString(), values[1].GetString(),
               /*allows_crux_brand=*/false);
}

INSTANTIATE_TEST_SUITE_P(FeatureFlag,
                         CruxUserAgentNetworkDelegateBrowserTest,
                         ::testing::Bool());
}  // namespace
