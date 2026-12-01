/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#define InitializePageLoadMetricsForWebContents \
  InitializePageLoadMetricsForWebContents_Chromium
#include <chrome/browser/page_load_metrics/page_load_metrics_initialize.cc>
#undef InitializePageLoadMetricsForWebContents

#include <memory>

#include "crux/components/crux_perf_predictor/browser/perf_predictor_page_metrics_observer.h"
#include "chrome/browser/profiles/profile.h"

// Forward-declared to avoid adding a compile-time dependency.
// impl target is //crux/browser/misc_metrics:misc_metrics_impl.
// Returns a nullptr for non-regular profile.
std::unique_ptr<page_load_metrics::PageLoadMetricsObserverInterface>
CruxCreateCaptchaPageLoadMetricsObserver(Profile* profile);

namespace {

class CruxPageLoadMetricsEmbedder : public PageLoadMetricsEmbedder {
 public:
  explicit CruxPageLoadMetricsEmbedder(content::WebContents* web_contents);
  CruxPageLoadMetricsEmbedder(const CruxPageLoadMetricsEmbedder&) = delete;
  CruxPageLoadMetricsEmbedder& operator=(const CruxPageLoadMetricsEmbedder&) =
      delete;
  ~CruxPageLoadMetricsEmbedder() override;

 protected:
  // page_load_metrics::PageLoadMetricsEmbedderBase:
  void RegisterObservers(page_load_metrics::PageLoadTracker* tracker,
                         content::NavigationHandle* navigation_handle) override;
};

CruxPageLoadMetricsEmbedder::CruxPageLoadMetricsEmbedder(
    content::WebContents* web_contents)
    : PageLoadMetricsEmbedder(web_contents) {}

CruxPageLoadMetricsEmbedder::~CruxPageLoadMetricsEmbedder() = default;

void CruxPageLoadMetricsEmbedder::RegisterObservers(
    page_load_metrics::PageLoadTracker* tracker,
    content::NavigationHandle* navigation_handle) {
  PageLoadMetricsEmbedder::RegisterObservers(tracker, navigation_handle);

  tracker->AddObserver(
      std::make_unique<
          crux_perf_predictor::PerfPredictorPageMetricsObserver>());

  auto* profile =
      Profile::FromBrowserContext(web_contents()->GetBrowserContext());
  if (auto observer = CruxCreateCaptchaPageLoadMetricsObserver(profile)) {
    tracker->AddObserver(std::move(observer));
  }
}

}  // namespace

void InitializePageLoadMetricsForWebContents(
    content::WebContents* web_contents) {
  // TODO(bug https://github.com/brave/brave-browser/issues/7784)
  // change
  // android_webview/browser/page_load_metrics/page_load_metrics_initialize.cc
  // as well to register Page Load Metrics Observers
  page_load_metrics::MetricsWebContentsObserver::CreateForWebContents(
      web_contents,
      std::make_unique<CruxPageLoadMetricsEmbedder>(web_contents));
}
