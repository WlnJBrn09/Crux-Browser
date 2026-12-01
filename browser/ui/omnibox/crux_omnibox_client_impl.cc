/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/omnibox/crux_omnibox_client_impl.h"

#include <string>
#include <utility>

#include "base/check.h"
#include "base/check_is_test.h"
#include "crux/browser/autocomplete/crux_autocomplete_scheme_classifier.h"
#include "crux/browser/misc_metrics/profile_misc_metrics_service.h"
#include "crux/browser/misc_metrics/profile_misc_metrics_service_factory.h"
#include "crux/browser/search_engines/search_engine_tracker.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/pref_names.h"
#include "crux/components/crux_search_conversion/p3a.h"
#include "crux/components/crux_search_conversion/utils.h"
#include "crux/components/misc_metrics/page_metrics.h"
#include "crux/components/omnibox/browser/crux_omnibox_prefs.h"
#include "crux/components/omnibox/browser/promotion_utils.h"
#include "crux/components/p3a_utils/bucket.h"
#include "crux/components/search_engines/crux_prepopulated_engines.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/omnibox/chrome_omnibox_client.h"
#include "components/omnibox/browser/autocomplete_match.h"
#include "components/omnibox/browser/autocomplete_result.h"
#include "components/omnibox/browser/omnibox_log.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/prefs/pref_service.h"
#include "components/search_engines/template_url.h"
#include "components/search_engines/template_url_service.h"
#include "ui/base/mojom/window_open_disposition.mojom.h"
#include "ui/gfx/image/image.h"

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/browser/ai_chat_metrics.h"
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
#include "crux/browser/email_aliases/email_aliases_service_factory.h"
#include "crux/components/email_aliases/constants.h"
#include "crux/components/email_aliases/email_aliases_metrics.h"
#include "crux/components/email_aliases/email_aliases_service.h"
#include "crux/components/email_aliases/features.h"
#endif

namespace {

using crux_search_conversion::ConversionType;
using crux_search_conversion::GetConversionType;

constexpr char kSearchCountPrefName[] = "crux.weekly_storage.search_count";
constexpr char kSearchCountNonRewardsHistogramName[] =
    "Crux.Omnibox.SearchCount.NonRewards";
constexpr char kSearchCountRewardsHistogramName[] =
    "Crux.Omnibox.SearchCount.Rewards";
constexpr char kSearchCountRewardsWalletHistogramName[] =
    "Crux.Omnibox.SearchCount.RewardsWallet";
constexpr const char* kAllSearchCountHistogramNames[] = {
    kSearchCountNonRewardsHistogramName,
    kSearchCountRewardsHistogramName,
    kSearchCountRewardsWalletHistogramName,
};
constexpr int kSearchCountBuckets[] = {0, 5, 10, 20, 50, 100, 500};

bool IsCruxSearchProvider(const TemplateURL* template_url) {
  if (!template_url) {
    return false;
  }

  const auto id = template_url->prepopulate_id();
  return id == TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX ||
         id == TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX_TOR;
}

bool IsSearchEvent(const AutocompleteMatch& match) {
  switch (match.type) {
    case omnibox::AutocompleteMatchType::kSearchWhatYouTyped:
    case omnibox::AutocompleteMatchType::kSearchHistory:
    case omnibox::AutocompleteMatchType::kSearchSuggest:
    case omnibox::AutocompleteMatchType::kSearchSuggestEntity:
    case omnibox::AutocompleteMatchType::kSearchSuggestTail:
    case omnibox::AutocompleteMatchType::kSearchSuggestPersonalized:
    case omnibox::AutocompleteMatchType::kSearchSuggestProfile:
    case omnibox::AutocompleteMatchType::kSearchOtherEngine:
      return true;
    default:
      return false;
  }
}

}  // namespace

CruxOmniboxClientImpl::CruxOmniboxClientImpl(LocationBar* location_bar,
                                               BrowserWindowInterface* browser,
                                               Profile* profile)
    : ChromeOmniboxClient(location_bar, browser, profile),
      profile_(profile),
      search_engine_tracker_(
          SearchEngineTrackerFactory::GetForBrowserContext(profile)),
      scheme_classifier_(profile),
      search_storage_(profile_->GetPrefs(), kSearchCountPrefName) {
  // Record initial search count p3a value.
  RecordSearchEventP3A();

  auto* profile_metrics =
      misc_metrics::ProfileMiscMetricsServiceFactory::GetServiceForContext(
          profile);
  if (profile_metrics) {
#if BUILDFLAG(ENABLE_AI_CHAT)
    ai_chat_metrics_ = profile_metrics->GetAIChatMetrics();
    CHECK(ai_chat_metrics_);
#endif
  }

  auto* original_profile_metrics =
      misc_metrics::ProfileMiscMetricsServiceFactory::GetServiceForContext(
          profile->GetOriginalProfile());
  if (original_profile_metrics) {
    page_metrics_ = original_profile_metrics->GetPageMetrics();
  }

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
  if (email_aliases::features::IsEmailAliasesEnabled()) {
    auto* email_aliases_service =
        email_aliases::EmailAliasesServiceFactory::GetServiceForProfile(
            profile);
    if (email_aliases_service) {
      email_aliases_metrics_ = &email_aliases_service->metrics();
    }
  }
#endif

  pref_change_registrar_.Init(profile_->GetPrefs());
  pref_change_registrar_.Add(
      crux_rewards::prefs::kEnabled,
      base::BindRepeating(&CruxOmniboxClientImpl::RecordSearchEventP3A,
                          base::Unretained(this)));
  pref_change_registrar_.Add(
      crux_rewards::prefs::kExternalWalletType,
      base::BindRepeating(&CruxOmniboxClientImpl::RecordSearchEventP3A,
                          base::Unretained(this)));
}

CruxOmniboxClientImpl::~CruxOmniboxClientImpl() = default;

void CruxOmniboxClientImpl::RegisterProfilePrefs(
    PrefRegistrySimple* registry) {
  registry->RegisterListPref(kSearchCountPrefName);
}

const AutocompleteSchemeClassifier&
CruxOmniboxClientImpl::GetSchemeClassifier() const {
  return scheme_classifier_;
}

gfx::Image CruxOmniboxClientImpl::GetFaviconForDefaultSearchProvider(
    FaviconFetchedCallback on_favicon_fetched) {
  // The Crux logo already stands for Shields in the location bar, so showing
  // it again for Crux Search is confusing. Returning an empty image makes the
  // omnibox fall back to the generic search vector icon.
  if (IsCruxSearchProvider(
          GetTemplateURLService()->GetDefaultSearchProvider())) {
    return gfx::Image();
  }

  return ChromeOmniboxClient::GetFaviconForDefaultSearchProvider(
      std::move(on_favicon_fetched));
}

gfx::Image CruxOmniboxClientImpl::GetFaviconForKeywordSearchProvider(
    const TemplateURL* template_url,
    FaviconFetchedCallback on_favicon_fetched) {
  if (IsCruxSearchProvider(template_url)) {
    return gfx::Image();
  }

  return ChromeOmniboxClient::GetFaviconForKeywordSearchProvider(
      template_url, std::move(on_favicon_fetched));
}

void CruxOmniboxClientImpl::OnURLOpenedFromOmnibox(OmniboxLog* log) {
  if (log->selection.line <= 0) {
    return;
  }
  const auto match = log->result->match_at(log->selection.line);
  if (IsCruxSearchPromotionMatch(match)) {
    crux_search_conversion::p3a::RecordPromoTrigger(
        g_browser_process->local_state(), GetConversionTypeFromMatch(match));
  }
}

void CruxOmniboxClientImpl::OnAutocompleteAccept(
    const GURL& destination_url,
    TemplateURLRef::PostContent* post_content,
    ui::mojom::WindowOpenDisposition disposition,
    ui::PageTransition transition,
    omnibox::AutocompleteMatchType match_type,
    base::TimeTicks match_selection_timestamp,
    bool destination_url_entered_without_scheme,
    bool destination_url_entered_with_http_scheme,
    const std::u16string& text,
    const AutocompleteMatch& match,
    const AutocompleteMatch& alternative_nav_match) {
  if (IsSearchEvent(match)) {
    // TODO(iefremov): Optimize this.
    search_storage_.AddDelta(1);
    RecordSearchEventP3A();
    if (search_engine_tracker_ != nullptr) {
      search_engine_tracker_->RecordLocationBarQuery();
    }
#if BUILDFLAG(ENABLE_AI_CHAT)
    if (ai_chat_metrics_) {
      ai_chat_metrics_->RecordOmniboxSearchQuery();
    }
#endif

    // Record omnibox entry type for Crux Search queries
    if (page_metrics_) {
      bool is_suggestion =
          match.type != omnibox::AutocompleteMatchType::kSearchWhatYouTyped;
      page_metrics_->crux_search_metrics().MaybeRecordOmniboxQuery(
          destination_url, is_suggestion);
      page_metrics_->RecordOmniboxQuery();
    }
  }
  if (page_metrics_ && destination_url.SchemeIsHTTPOrHTTPS()) {
    switch (match.type) {
      case omnibox::AutocompleteMatchType::kUrlWhatYouTyped:
        page_metrics_->navigation_source_metrics().RecordDirectNavigation();
        break;
      case omnibox::AutocompleteMatchType::kHistoryUrl:
      case omnibox::AutocompleteMatchType::kHistoryTitle:
      case omnibox::AutocompleteMatchType::kHistoryBody:
      case omnibox::AutocompleteMatchType::kHistoryKeyword:
        page_metrics_->navigation_source_metrics().RecordHistoryNavigation();
        break;
      case omnibox::AutocompleteMatchType::kBookmarkTitle:
        page_metrics_->navigation_source_metrics().RecordBookmarkNavigation();
        break;
      default:
        break;
    }
  }
#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
  if (email_aliases_metrics_ &&
      match.type == omnibox::AutocompleteMatchType::kUrlWhatYouTyped &&
      destination_url.spec() == email_aliases::kEmailAliasesSettingsURL) {
    email_aliases_metrics_->RecordSettingsPageNavigation(
        email_aliases::SettingsPageMethod::kManualNavigation);
  }
#endif

  ChromeOmniboxClient::OnAutocompleteAccept(
      destination_url, post_content, disposition, transition, match_type,
      match_selection_timestamp, destination_url_entered_without_scheme,
      destination_url_entered_with_http_scheme, text, match,
      alternative_nav_match);
}

void CruxOmniboxClientImpl::RecordSearchEventP3A() {
  const char* report_histogram_name = nullptr;
  auto number_of_searches = search_storage_.GetWeeklySum();

  if (profile_->GetPrefs()->GetBoolean(crux_rewards::prefs::kEnabled)) {
    const std::string wallet_type = profile_->GetPrefs()->GetString(
        crux_rewards::prefs::kExternalWalletType);
    if (wallet_type.empty()) {
      report_histogram_name = kSearchCountRewardsHistogramName;
    } else {
      report_histogram_name = kSearchCountRewardsWalletHistogramName;
    }
  } else {
    report_histogram_name = kSearchCountNonRewardsHistogramName;
  }

  for (const auto* histogram_name : kAllSearchCountHistogramNames) {
    if (report_histogram_name == histogram_name) {
      p3a_utils::RecordToHistogramBucket(histogram_name, kSearchCountBuckets,
                                         number_of_searches);
    } else {
      base::UmaHistogramExactLinear(histogram_name, INT_MAX - 1, 8);
    }
  }
}
