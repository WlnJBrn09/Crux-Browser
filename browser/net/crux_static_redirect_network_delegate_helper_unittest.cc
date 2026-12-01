/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/net/crux_static_redirect_network_delegate_helper.h"

#include <memory>
#include <string>

#include "crux/browser/net/url_context.h"
#include "crux/components/geolocation/crux_geolocation_buildflags.h"
#include "crux/components/static_redirect_helper/static_redirect_helper.h"
#include "components/component_updater/component_updater_url_constants.h"
#include "net/base/net_errors.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "url/gurl.h"
#include "url/url_constants.h"

using crux::ResponseCallback;

TEST(CruxStaticRedirectNetworkDelegateHelperTest, NoModifyTypicalURL) {
  const GURL url("https://bradhatesprimes.brave.com/composite_numbers_ftw");
  GURL new_url;
  int rc = crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url, &new_url);
  EXPECT_TRUE(new_url.is_empty());
  EXPECT_EQ(rc, net::OK);
}

TEST(CruxStaticRedirectNetworkDelegateHelperTest, ModifyGeoURL) {
  const GURL url(
      "https://www.googleapis.com/geolocation/v1/geolocate?key=2_3_5_7");
  const GURL expected_url(BUILDFLAG(GOOGLEAPIS_URL));

  GURL new_url;
  int rc = crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url, &new_url);
  EXPECT_EQ(new_url, expected_url);
  EXPECT_EQ(rc, net::OK);
}

TEST(CruxStaticRedirectNetworkDelegateHelperTest, ModifyCRLSet1) {
  const GURL url(
      "https://dl.google.com/release2/chrome_component/AJ4r388iQSJq_4819/"
      "4819_all_crl-set-5934829738003798040.data.crx3");
  const GURL expected_url(
      "https://redirector.brave.com/release2/chrome_component/"
      "AJ4r388iQSJq_4819/4819_all_crl-set-5934829738003798040.data.crx3");

  GURL new_url;
  int rc = crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url, &new_url);
  EXPECT_EQ(new_url, expected_url);
  EXPECT_EQ(rc, net::OK);
}

TEST(CruxStaticRedirectNetworkDelegateHelperTest, ModifyCRLSet2) {
  const GURL url(
      "https://r2---sn-8xgp1vo-qxoe.gvt1.com/edgedl/release2/"
      "chrome_component/AJ4r388iQSJq_4819/4819_all_crl-set-5934829738003798040"
      ".data.crx3");
  const GURL expected_url(
      "https://redirector.brave.com/edgedl/release2/chrome_compone"
      "nt/AJ4r388iQSJq_4819/4819_all_crl-set-5934829738003798040.data.crx3");

  GURL new_url;
  int rc = crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url, &new_url);
  EXPECT_EQ(new_url, expected_url);
  EXPECT_EQ(rc, net::OK);
}

TEST(CruxStaticRedirectNetworkDelegateHelperTest, ModifyCRLSet3) {
  const GURL url(
      "https://www.google.com/dl/release2/chrome_component/"
      "LLjIBPPmveI_4988/"
      "4988_all_crl-set-6296993568184466307.data.crx3");
  const GURL expected_url(
      "https://redirector.brave.com/dl/release2/chrome_component/"
      "LLjIBPPmveI_4988/"
      "4988_all_crl-set-6296993568184466307.data.crx3");

  GURL new_url;
  int rc = crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url, &new_url);
  EXPECT_EQ(new_url, expected_url);
  EXPECT_EQ(rc, net::OK);
}

TEST(CruxStaticRedirectNetworkDelegateHelperTest, ModifyCRLSet1_http) {
  const GURL url(
      "http://dl.google.com/release2/chrome_component/AJ4r388iQSJq_4819/"
      "4819_all_crl-set-5934829738003798040.data.crx3");
  const GURL expected_url(
      "https://redirector.brave.com/release2/chrome_component/"
      "AJ4r388iQSJq_4819/4819_all_crl-set-5934829738003798040.data.crx3");

  GURL new_url;
  int rc = crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url, &new_url);
  EXPECT_EQ(new_url, expected_url);
  EXPECT_EQ(rc, net::OK);
}

TEST(CruxStaticRedirectNetworkDelegateHelperTest, ModifyCRLSet2_http) {
  const GURL url(
      "http://r2---sn-8xgp1vo-qxoe.gvt1.com/edgedl/release2/"
      "chrome_component/AJ4r388iQSJq_4819/4819_all_crl-set-5934829738003798040"
      ".data.crx3");
  const GURL expected_url(
      "https://redirector.brave.com/edgedl/release2/chrome_compone"
      "nt/AJ4r388iQSJq_4819/4819_all_crl-set-5934829738003798040.data.crx3");

  GURL new_url;
  int rc = crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url, &new_url);
  EXPECT_EQ(new_url, expected_url);
  EXPECT_EQ(rc, net::OK);
}

TEST(CruxStaticRedirectNetworkDelegateHelperTest, ModifyCRLSet3_http) {
  const GURL url(
      "http://www.google.com/dl/release2/chrome_component/LLjIBPPmveI_4988/"
      "4988_all_crl-set-6296993568184466307.data.crx3");
  const GURL expected_url(
      "https://redirector.brave.com/dl/release2/chrome_component/"
      "LLjIBPPmveI_4988/"
      "4988_all_crl-set-6296993568184466307.data.crx3");

  GURL new_url;
  int rc = crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url, &new_url);
  EXPECT_EQ(new_url, expected_url);
  EXPECT_EQ(rc, net::OK);
}

TEST(CruxStaticRedirectNetworkDelegateHelperTest, ModifyCRLSet5_http) {
  const GURL url(
      "http://www.google.com/dl/release2/chrome_component/"
      "cxpsjblnoxgjoqggdsbvujtof4_58/"
      "khaoiebndkojlmppeemjhbpbandiljpe_58_win_advr4ucepztwtigvw3fduftsvbeq."
      "crx3");
  const GURL expected_url(
      "https://redirector.brave.com/dl/release2/chrome_component/"
      "cxpsjblnoxgjoqggdsbvujtof4_58/"
      "khaoiebndkojlmppeemjhbpbandiljpe_58_win_advr4ucepztwtigvw3fduftsvbeq."
      "crx3");

  GURL new_url;
  int rc = crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url, &new_url);
  EXPECT_EQ(new_url, expected_url);
  EXPECT_EQ(rc, net::OK);
}

TEST(CruxStaticRedirectNetworkDelegateHelperTest, ModifySafeBrowsingURLV4) {
  crux::SetSafeBrowsingEndpointForTesting(true);
  const GURL url(
      "https://safebrowsing.googleapis.com/v4/"
      "threatListUpdates:fetch?$req=ChkKCGNocm9taXVtEg02Ni");
  GURL::Replacements replacements;
  replacements.SetHostStr(crux::kSafeBrowsingTestingEndpoint);
  const GURL expected_url(url.ReplaceComponents(replacements));

  GURL new_url;
  int rc = crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url, &new_url);
  EXPECT_EQ(new_url, expected_url);
  EXPECT_EQ(rc, net::OK);
}

TEST(CruxStaticRedirectNetworkDelegateHelperTest, ModifySafeBrowsingURLV5) {
  crux::SetSafeBrowsingEndpointForTesting(true);
  const GURL url(
      "https://safebrowsing.googleapis.com/v5/"
      "threatListUpdates:fetch?$req=ChkKCGNocm9taXVtEg02Ni");
  GURL::Replacements replacements;
  replacements.SetHostStr(crux::kSafeBrowsingTestingEndpoint);
  GURL expected_url(url.ReplaceComponents(replacements));

  GURL new_url;
  int rc = crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url, &new_url);
  EXPECT_EQ(new_url, expected_url);
  EXPECT_EQ(rc, net::OK);
}

TEST(CruxStaticRedirectNetworkDelegateHelperTest, ModifyGvt1) {
  const GURL url(
      "http://redirector.gvt1.com/edgedl/release2/"
      "NfaZYtcKdtFc0LUvFkcNFA_0.3/AKveSIjhHAm2K09XAMovFEQ");
  const GURL expected_url(
      "https://redirector.brave.com/edgedl/release2/"
      "NfaZYtcKdtFc0LUvFkcNFA_0.3/AKveSIjhHAm2K09XAMovFEQ");

  GURL new_url;
  int rc = crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url, &new_url);
  EXPECT_EQ(new_url, expected_url);
  EXPECT_EQ(rc, net::OK);
}

TEST(CruxStaticRedirectNetworkDelegateHelperTest, ModifyGoogleDl) {
  const GURL url(
      "http://dl.google.com/release2/"
      "NfaZYtcKdtFc0LUvFkcNFA_0.3/AKveSIjhHAm2K09XAMovFEQ");
  const GURL expected_url(
      "https://redirector.brave.com/release2/"
      "NfaZYtcKdtFc0LUvFkcNFA_0.3/AKveSIjhHAm2K09XAMovFEQ");

  GURL new_url;
  int rc = crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url, &new_url);
  EXPECT_EQ(new_url, expected_url);
  EXPECT_EQ(rc, net::OK);
}

TEST(CruxStaticRedirectNetworkDelegateHelperTest, DontModifyGvt1ForWidevine) {
  const GURL url(
      "http://r2---sn-n4v7sn7y.gvt1.com/edgedl/chromewebstore/"
      "L2Nocm9tZV9leHRlbnNpb24vYmxvYnMvYjYxQUFXaFBmeUtPbVFUYUh"
      "mRGV0MS1Wdw/4.10.1610.0_oimompecagnajdejgnnjijobebaeigek"
      ".crx");
  GURL new_url;
  int rc = crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url, &new_url);
  EXPECT_TRUE(new_url.is_empty());
  EXPECT_EQ(rc, net::OK);
}

TEST(CruxStaticRedirectNetworkDelegateHelperTest, DontModifyGvt1ForWidevine2) {
  const GURL url(
      "http://r2---sn-n4v7sn7y.gvt1.com/edgedl/release2/chrome_component/"
      "adpwdrehowm2a6w7spq52lx3eyla_4.10.2891.0/"
      "oimompecagnajdejgnnjijobebaeigek_4.10.2891.0_mac_arm64_"
      "adebp6igda2i2udepjmfqykgfjja.crx3");
  GURL new_url;
  int rc = crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url, &new_url);
  EXPECT_TRUE(new_url.is_empty());
  EXPECT_EQ(rc, net::OK);
}

TEST(CruxStaticRedirectNetworkDelegateHelperTest,
     DontModifyGoogleDlForWidevine) {
  const GURL url(
      "http://dl.google.com/edgedl/chromewebstore/"
      "L2Nocm9tZV9leHRlbnNpb24vYmxvYnMvYjYxQUFXaFBmeUtPbVFUYUh"
      "mRGV0MS1Wdw/4.10.1610.0_oimompecagnajdejgnnjijobebaeigek"
      ".crx");
  GURL new_url;
  int rc = crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url, &new_url);
  EXPECT_TRUE(new_url.is_empty());
  EXPECT_EQ(rc, net::OK);
}

TEST(CruxStaticRedirectNetworkDelegateHelperTest,
     DontModifyGoogleDlForWidevine2) {
  const GURL url(
      "http://dl.google.com/edgedl/release2/chrome_component/"
      "adpwdrehowm2a6w7spq52lx3eyla_4.10.2891.0/"
      "oimompecagnajdejgnnjijobebaeigek_4.10.2891.0_mac_arm64_"
      "adebp6igda2i2udepjmfqykgfjja.crx3");
  GURL new_url;
  int rc = crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url, &new_url);
  EXPECT_TRUE(new_url.is_empty());
  EXPECT_EQ(rc, net::OK);
}

TEST(CruxStaticRedirectNetworkDelegateHelperTest,
     ModifySafeBrowsingFileCheckURL) {
  crux::SetSafeBrowsingEndpointForTesting(true);
  const GURL url(
      "https://sb-ssl.google.com/safebrowsing/clientreport/download?"
      "key=DUMMY_KEY");
  GURL expected_url(
      "https://sb-ssl.brave.com/safebrowsing/clientreport/download?"
      "key=DUMMY_KEY");

  GURL new_url;
  int rc = crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url, &new_url);
  EXPECT_EQ(new_url, expected_url);
  EXPECT_EQ(rc, net::OK);
}
