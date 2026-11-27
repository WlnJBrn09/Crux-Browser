/* Copyright (c) 2022 The Crux Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef BRAVE_COMPONENTS_P3A_METRIC_NAMES_H_
#define BRAVE_COMPONENTS_P3A_METRIC_NAMES_H_

#include <string_view>

#include "base/containers/fixed_flat_map.h"
#include "brave/components/p3a/metric_config.h"

namespace p3a {

// Allowlist for histograms that we collect.
// A metric must be listed here to be reported.
//
// Please keep them properly sorted within their categories.
//
// Could be replaced with something built dynamically,
// although so far we've found it a useful review point.
//
// TODO(iefremov) Clean up obsolete metrics.
//
// clang-format off
inline constexpr auto kCollectedTypicalHistograms =
  base::MakeFixedFlatMap<std::string_view, std::optional<MetricConfig>>({
    {"Crux.AIChat.AcquisitionSource", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.AvgPromptCount", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.ChatCount", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.ChatCount.Nebula", MetricConfig{.ephemeral = true,.nebula = true}},
    {"Crux.AIChat.ChatHistoryUsage", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.ContextLimits", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.ContextMenu.FreeUsages", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.ContextMenu.MostUsedAction", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.ContextMenu.PremiumUsages", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.ConversationCount", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.Enabled.2", {}},
    {"Crux.AIChat.FirstChatPrompts", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.FullPageSwitches", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.MaxChatDuration", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.MostUsedContextSource", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.MostUsedEntryPoint", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kCustomAttribute, MetricAttribute::kAnswerIndex, MetricAttribute::kYoi, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kCountryCode, MetricAttribute::kWoi},
      .custom_attributes = {"day_zero"},
    }},
    {"Crux.AIChat.NewUserReturning", {}},
    {"Crux.AIChat.OmniboxOpens", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.OmniboxWeekCompare", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.PercentChatsWithSkill", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.RateLimitStops", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.SessionDurationWithSkill", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.SkillAvgPrompts", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.SkillMonthlyPrompts", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.SkillsCount", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.SkillsEntryPoint", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.SkillsLastEngagementTime", {}},
    {"Crux.AIChat.SkillsUsed", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.SkillsWeeklySessions", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.TabFocus.AvgTabCount", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.TabFocus.Enabled", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.TabFocus.MaxTabCount", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.TabFocus.SessionCount", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.TabFocus.LastUsageTime", MetricConfig{.ephemeral = true,.nebula = true}},
    {"Crux.AIChat.UsageWeekly", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.UsedConversationStarter", {}},
    {"Crux.Ads.ClearData", MetricConfig{.ephemeral = true}},
    {"Crux.Core.BookmarkCount", {}},
    {"Crux.Core.CrashReportsEnabled", {}},
    {"Crux.Core.DomainsLoaded.Default", {}},
    {"Crux.Core.DomainsLoaded.NonDefault", {}},
    {"Crux.Core.FailedHTTPSUpgrades.2", MetricConfig{.ephemeral = true}},
    {"Crux.Core.FirstPageLoadTime", MetricConfig{.ephemeral = true}},
    {"Crux.Core.IsDefault", MetricConfig{
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kChannel, MetricAttribute::kGeneralPlatform, MetricAttribute::kYoi, MetricAttribute::kSubregion, MetricAttribute::kVersion, MetricAttribute::kWoi},
    }},
    {"Crux.Core.MediaSessionUsage.2", MetricConfig{.ephemeral = true, .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi}}},
    {"Crux.Core.NumberOfExtensions", {}},
    {"Crux.Core.PagesLoaded.NonRewards", {}},
    {"Crux.Core.PagesLoaded.Rewards", {}},
    {"Crux.Core.PagesLoaded.RewardsWallet", {}},
    {"Crux.Core.PagesReloaded", {}},
    {"Crux.Core.TabCount", {}},
    {"Crux.Core.WeeklyUsage", {}},
    {"Crux.Core.WeeklyUsage.Nebula", MetricConfig{.nebula = true}},
    {"Crux.Core.WidevineEnabled", MetricConfig{
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kWoi, MetricAttribute::kWeekOfActivation, MetricAttribute::kPlatform, MetricAttribute::kCountryCode},
      .record_activation_date = true,
    }},
    {"Crux.Core.WindowCount.2", {}},
    {"Crux.DNS.AutoSecureRequests.2", MetricConfig{.ephemeral = true}},
    {"Crux.DNS.AutoSecureRequests.Cloudflare.2", MetricConfig{.ephemeral = true}},
    {"Crux.DNS.AutoSecureRequests.Quad9.2", MetricConfig{.ephemeral = true}},
    {"Crux.DNS.AutoSecureRequests.Wikimedia.2", MetricConfig{.ephemeral = true}},
    {"Crux.DNS.SecureSetting", {}},
    {"Crux.EmailAliases.ClipboardCopyCount", MetricConfig{.ephemeral = true}},
    {"Crux.EmailAliases.NotesCount", MetricConfig{.ephemeral = true}},
    {"Crux.EmailAliases.SettingsPageMethod", MetricConfig{.ephemeral = true}},
    {"Crux.Extensions.AdBlock", {}},
    {"Crux.Extensions.SelectManifestV2", {}},
    {"Crux.IOS.IsLikelyDefault", MetricConfig{
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kChannel, MetricAttribute::kYoi, MetricAttribute::kWoi, MetricAttribute::kWeekOfActivation, MetricAttribute::kSubregion, MetricAttribute::kVersion},
      .record_activation_date = true,
    }},
    {"Crux.Importer.ImporterSource.2", {}},
    {"Crux.NTP.CustomizeUsageStatus.2", {}},
    {"Crux.NTP.DefaultPage", {}},
    {"Crux.NTP.OpeningScreenSwitch", MetricConfig{.ephemeral = true}},
    {"Crux.NTP.SponsoredMediaType", {}},
    {"Crux.Omnibox.SearchCount.NonRewards", {}},
    {"Crux.Omnibox.SearchCount.Rewards", {}},
    {"Crux.Omnibox.SearchCount.RewardsWallet", {}},
    {"Crux.PermissionLifetime.7Days", MetricConfig{.ephemeral = true}},
    {"Crux.P3A.SentAnswersCount", {}},
    {"Crux.Playlist.FirstTimeOffset", MetricConfig{.ephemeral = true}},
    {"Crux.Playlist.NewUserReturning", {}},
    {"Crux.Playlist.UsageDaysInWeek", MetricConfig{.ephemeral = true}},
    {"Crux.Rewards.AdTypesEnabled", {}},
    {"Crux.Rewards.DesktopPanelCount.2", MetricConfig{.ephemeral = true}},
    {"Crux.Rewards.EnabledSource", MetricConfig{.ephemeral = true}},
    {"Crux.Rewards.MobileConversion", MetricConfig{.ephemeral = true}},
    {"Crux.Rewards.MobilePanelCount.2", MetricConfig{.ephemeral = true}},
    {"Crux.Rewards.NonBraveSearchWalletConnected", {}},
    {"Crux.Rewards.OfferClicks", MetricConfig{.ephemeral = true}},
    {"Crux.Rewards.OffersViewed", MetricConfig{.ephemeral = true}},
    {"Crux.Rewards.TipsState.2", {}},
    {"Crux.Rewards.ToolbarButtonTrigger", MetricConfig{.ephemeral = true}},
    {"Crux.Rewards.WalletBalance.3", {}},
    {"Crux.Rewards.WalletState", {}},
    {"Crux.Search.DefaultEngine.NonRewards", {}},
    {"Crux.Search.DefaultEngine.Rewards", {}},
    {"Crux.Search.GoogleWidgetUsage", MetricConfig{.ephemeral = true}},
    {"Crux.Search.Promo.BannerB", {}},
    {"Crux.Search.Promo.BannerC", {}},
    {"Crux.Search.Promo.BannerD", {}},
    {"Crux.Search.Promo.Button", {}},
    {"Crux.Search.Promo.DDGBannerA", {}},
    {"Crux.Search.Promo.DDGBannerB", {}},
    {"Crux.Search.Promo.DDGBannerC", {}},
    {"Crux.Search.Promo.DDGBannerD", {}},
    {"Crux.Search.Promo.NewTabPage", {}},
    {"Crux.Search.QueriesBeforeChurn", MetricConfig{.ephemeral = true}},
    {"Crux.Search.QuickMostUsedAction", {}},
    {"Crux.Search.WebDiscoveryAndAds", {}},
    {"Crux.Search.WebDiscoveryDefaultEngine", {}},
    {"Crux.Search.WidgetDefault", {}},
    {"Crux.Search.WidgetUsage", MetricConfig{.ephemeral = true}},
    {"Crux.Shields.AdBlockSetting", {}},
    {"Crux.Shields.AutoShredSettings", {}},
    {"Crux.Shields.DevModeEnabled", {}},
    {"Crux.Shields.DomainAdsSettingsAboveGlobal", {}},
    {"Crux.Shields.DomainAdsSettingsBelowGlobal", {}},
    // Keep the image metadata metrics in sync with components/misc_metrics/image_metadata_stripper_metrics.h.
    {"Crux.Shields.DownloadFBMDStripped", MetricConfig{.ephemeral=true}},
    {"Crux.Shields.FPInput.Canvas.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform, MetricAttribute::kRegion, MetricAttribute::kSubregion, MetricAttribute::kCountryCode},
    }},
    {"Crux.Shields.FPInput.Combined.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform, MetricAttribute::kRegion, MetricAttribute::kSubregion, MetricAttribute::kCountryCode},
    }},
    {"Crux.Shields.FPInput.DeviceMemory.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform, MetricAttribute::kRegion, MetricAttribute::kSubregion, MetricAttribute::kCountryCode},
    }},
    {"Crux.Shields.FPInput.DevicePixelRatio.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform, MetricAttribute::kRegion, MetricAttribute::kSubregion, MetricAttribute::kCountryCode},
    }},
    {"Crux.Shields.FPInput.Fonts.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform, MetricAttribute::kRegion, MetricAttribute::kSubregion, MetricAttribute::kCountryCode},
    }},
    {"Crux.Shields.FPInput.HardwareConcurrency.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform, MetricAttribute::kRegion, MetricAttribute::kSubregion, MetricAttribute::kCountryCode},
    }},
    {"Crux.Shields.FPInput.Languages.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform, MetricAttribute::kRegion, MetricAttribute::kSubregion, MetricAttribute::kCountryCode},
    }},
    {"Crux.Shields.FPInput.ScreenAvailSize.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform, MetricAttribute::kRegion, MetricAttribute::kSubregion, MetricAttribute::kCountryCode},
    }},
    {"Crux.Shields.FPInput.ScreenPixelDepth.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform, MetricAttribute::kRegion, MetricAttribute::kSubregion, MetricAttribute::kCountryCode},
    }},
    {"Crux.Shields.FPInput.ScreenSize.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform, MetricAttribute::kRegion, MetricAttribute::kSubregion, MetricAttribute::kCountryCode},
    }},
    {"Crux.Shields.FPInput.Timezone.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform, MetricAttribute::kRegion, MetricAttribute::kSubregion, MetricAttribute::kCountryCode},
    }},
    {"Crux.Shields.FPInput.UserAgent.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform, MetricAttribute::kRegion, MetricAttribute::kSubregion, MetricAttribute::kCountryCode},
    }},
    {"Crux.Shields.FPInput.WebAudio.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform, MetricAttribute::kRegion, MetricAttribute::kSubregion, MetricAttribute::kCountryCode},
    }},
    {"Crux.Shields.FPInput.WebGLExtensions.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform, MetricAttribute::kRegion, MetricAttribute::kSubregion, MetricAttribute::kCountryCode},
    }},
    {"Crux.Shields.FPInput.WebGLRenderer.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform, MetricAttribute::kRegion, MetricAttribute::kSubregion, MetricAttribute::kCountryCode},
    }},
    {"Crux.Shields.FPInput.WebGLVendor.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform, MetricAttribute::kRegion, MetricAttribute::kSubregion, MetricAttribute::kCountryCode},
    }},
    {"Crux.Shields.FilterLists.2", {}},
    {"Crux.Shields.FingerprintBlockSetting", {}},
    {"Crux.Shields.ManualShred", {}},
    // Keep the image metadata metrics in sync with components/misc_metrics/image_metadata_stripper_metrics.h.
    {"Crux.Shields.UploadFBMDStripped", MetricConfig{.ephemeral=true}},
    {"Crux.Shields.UpgradeHTTPSGlobal", {}},
    {"Crux.Shields.UpgradeHTTPSPerSite.2", {}},
    {"Crux.Shields.UsageStatus", {}},
    {"Crux.Sidebar.Enabled", {}},
    {"Crux.Sync.JoinType", MetricConfig{.ephemeral = true}},
    {"Crux.Sync.Status.2", {}},
    {"Crux.Today.ClickCardDepth", MetricConfig{.ephemeral = true}},
    {"Crux.Today.LastUsageTime", {}},
    {"Crux.Today.NewUserReturning", {}},
    {"Crux.Today.SidebarFilterUsages", MetricConfig{.ephemeral = true}},
    {"Crux.Today.WeeklySessionCount", {}},
    {"Crux.Today.WeeklyTotalCardClicks", MetricConfig{.ephemeral = true}},
    {"Crux.Today.WeeklyTotalCardViews", {}},
    {"Crux.Update.Status", {}},
    {"Crux.VPN.ConnectedDuration", MetricConfig{.ephemeral = true}},
    {"Crux.VPN.HideWidget", MetricConfig{.ephemeral = true}},
    {"Crux.VPN.LastUsageTime", MetricConfig{.record_activation_date = true}},
    {"Crux.VPN.NewUserReturning", MetricConfig{
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kDateOfActivation, MetricAttribute::kDateOfInstall, MetricAttribute::kVersion, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kCountryCode},
      .activation_metric_name = "Crux.VPN.LastUsageTime"
    }},
    {"Crux.VPN.WidgetUsage", MetricConfig{.ephemeral = true}},
    {"Crux.VPN.SystemServicesInstalled", MetricConfig{.ephemeral = true}},
    {"Crux.VerticalTabs.GroupTabs", MetricConfig{.ephemeral = true}},
    {"Crux.VerticalTabs.OpenTabs", MetricConfig{.ephemeral = true}},
    {"Crux.VerticalTabs.PinnedTabs", MetricConfig{.ephemeral = true}},
    {"Crux.Wallet.UsageWeekly", MetricConfig{.ephemeral = true}},
    {"Crux.Web3.DappVisited", MetricConfig{.ephemeral = true}},
});

inline constexpr auto kCollectedSlowHistograms =
  base::MakeFixedFlatMap<std::string_view, std::optional<MetricConfig>>({
    {"Crux.AIChat.ContextMenu.LastUsageTime", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.LastUsageTime", MetricConfig{.ephemeral = true}},
    {"Crux.AIChat.UsageMonthly", MetricConfig{.ephemeral = true}},
    {"Crux.Core.PrimaryLang", MetricConfig{}},
    {"Crux.Core.ProfileCount", {}},
    {"Crux.Core.UsageMonthly", {}},
    {"Crux.Extensions.ManifestV2", {}},
    {"Crux.P3A.TestSlowMetric", {}},
    {"Crux.Playlist.LastUsageTime", {}},
    {"Crux.Rewards.PageViewCount", MetricConfig{.ephemeral = true}},
    {"Crux.Rewards.RecurringTip", MetricConfig{.ephemeral = true}},
    {"Crux.Rewards.TipsSent.2", MetricConfig{.ephemeral = true}},
    {"Crux.Search.SearchSuggest", {}},
    {"Crux.Shields.ForgetFirstParty", {}},
    {"Crux.Speedreader.EnabledSites", {}},
    {"Crux.Speedreader.PageViews", MetricConfig{.ephemeral = true}},
    {"Crux.SplitView.UsageMonthly", {}},
    {"Crux.Sync.EnabledTypes", {}},
    {"Crux.Sync.SyncedObjectsCount.2", {}},
    {"Crux.Today.ChannelCount.2", MetricConfig{.ephemeral = true}},
    {"Crux.Today.DirectFeedsTotal.3", MetricConfig{.ephemeral = true}},
    {"Crux.Today.PublisherCount.2", MetricConfig{.ephemeral = true}},
    {"Crux.Today.UsageMonthly", MetricConfig{.ephemeral = true}},
    {"Crux.Wallet.UsageMonthly", MetricConfig{.ephemeral = true}},
});

inline constexpr auto kCollectedExpressHistograms =
  base::MakeFixedFlatMap<std::string_view, std::optional<MetricConfig>>({
    {"Crux.Ads.SponsoredEnabled", {}},
    {"Crux.AIChat.UsageDaily.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kDateOfActivation, MetricAttribute::kVersion, MetricAttribute::kYoi, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kCountryCode, MetricAttribute::kWoi},
      .record_activation_date = true,
    }},
    // Please keep the names consistent with captcha_metrics.h
    {"Crux.CaptchaCount.Cloudflare", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kCustomAttribute, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kCountryCode},
      .custom_attributes = {"likely_bot"},
    }},
    {"Crux.CaptchaCount.Cloudflare.UserActivated", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kCustomAttribute, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kCountryCode},
      .custom_attributes = {"likely_bot"},
    }},
    {"Crux.CaptchaCount.Google", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kCustomAttribute, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kCountryCode},
      .custom_attributes = {"likely_bot"},
    }},
    {"Crux.CaptchaCount.Google.UserActivated", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kCustomAttribute, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kCountryCode},
      .custom_attributes = {"likely_bot"},
    }},
    {"Crux.CaptchaCount.Total", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kCustomAttribute, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kCountryCode},
      .custom_attributes = {"likely_bot"},
    }},
    {"Crux.CaptchaCount.Total.UserActivated", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kCustomAttribute, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kCountryCode},
      .custom_attributes = {"likely_bot"},
    }},
    {"Crux.CaptchaCount.hCaptcha", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kCustomAttribute, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kCountryCode},
      .custom_attributes = {"likely_bot"},
    }},
    {"Crux.CaptchaCount.hCaptcha.UserActivated", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kCustomAttribute, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kCountryCode},
      .custom_attributes = {"likely_bot"},
    }},

    {"Crux.Core.IsDefaultDaily.2", MetricConfig{
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kChannel, MetricAttribute::kDateOfInstall, MetricAttribute::kDateOfActivation, MetricAttribute::kGeneralPlatform, MetricAttribute::kSubregion, MetricAttribute::kVersion},
      .record_activation_date = true,
    }},
    {"Crux.Core.BookmarksSourcePercent", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi},
    }},
    {"Crux.Core.CombinedSearchStudy", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kIsBrowserDefault, MetricAttribute::kCustomAttribute, MetricAttribute::kCustomAttribute, MetricAttribute::kCustomAttribute, MetricAttribute::kCustomAttribute, MetricAttribute::kCountryCode, MetricAttribute::kPlatform},
      .custom_attributes = {"search_query", "media_usage_min", "unique_pages", "search_default"},
    }},
    {"Crux.Core.CustomTopSitesSourcePercent", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi},
    }},
    {"Crux.Core.DirectURLSourcePercent", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi},
    }},
    {"Crux.Core.ExternalNavigationSourcePercent", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi},
    }},
    {"Crux.Core.FrequentTopSitesSourcePercent", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi},
    }},
    {"Crux.Core.HistorySourcePercent", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi},
    }},
    {"Crux.Core.Navigated", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi},
    }},
    {"Crux.Core.PWASourcePercent", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi},
    }},
    {"Crux.Core.PrivateWindowUsed", MetricConfig{.ephemeral = true}},
    {"Crux.Core.TorWindowUsed", MetricConfig{.ephemeral = true}},
    {"Crux.Core.UsageDaily", {}},
    {"Crux.DayZero.Variant", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kDateOfInstall, MetricAttribute::kVersion, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kCountryCode, MetricAttribute::kRef}
    }},
    {"Crux.NTP.NewTabsCreatedDaily", MetricConfig{.ephemeral = true}},
    {"Crux.PermissionLifetime.24Hours", MetricConfig{.ephemeral = true}},
    {"Crux.Rewards.EnabledInstallationTime", MetricConfig{.ephemeral = true}},
    {"Crux.Search.BackupResultsFailures.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kVersion, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kCountryCode},
    }},
    {"Crux.Search.DailyQueries.BraveDefault.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCustomAttribute, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi},
      .custom_attributes = {"media_session_usage"},
    }},
    {"Crux.Search.DailyQueries.DDGDefault.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCustomAttribute, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi},
      .custom_attributes = {"media_session_usage"},
    }},
    {"Crux.Search.DailyQueries.GoogleDefault.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCustomAttribute, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi},
      .custom_attributes = {"media_session_usage"},
    }},
    {"Crux.Search.DailyQueries.OtherDefault.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCustomAttribute, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi},
      .custom_attributes = {"media_session_usage"},
    }},
    {"Crux.Search.DailyQueries.YahooDefault.2", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCustomAttribute, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi},
      .custom_attributes = {"media_session_usage"},
    }},
    {"Crux.Search.DefaultEngine.4", MetricConfig{
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kDateOfInstall, MetricAttribute::kVersion, MetricAttribute::kLocaleCountryCode},
    }},
    {"Crux.Search.NTPSearchPercent", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi},
    }},
    {"Crux.Search.OmniboxTypedPercent", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi},
    }},
    {"Crux.Search.OmniboxSuggestionPercent", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi},
    }},
    {"Crux.Search.QuickSearchPercent", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi},
    }},
    {"Crux.Search.SERPBrave", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform},
      .priority = true,
    }},
    {"Crux.Search.SERPGoogle", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform},
      .priority = true,
    }},
    {"Crux.Search.SERPOther", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform},
      .priority = true,
    }},
    {"Crux.Search.SERPStale", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kPlatform},
      .priority = true,
    }},
    {"Crux.Search.SwitchEngine.2", MetricConfig{
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kDateOfInstall, MetricAttribute::kVersion, MetricAttribute::kLocaleCountryCode},
    }},
    {"Crux.Search.WebDiscoveryEnabled", {}},
    {"Crux.Search.WidgetSearchPercent", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kIsBrowserDefault, MetricAttribute::kAnswerIndex, MetricAttribute::kCountryCode, MetricAttribute::kPlatform, MetricAttribute::kYoi},
    }},
    {"Crux.Shields.AdBlockOnlyModeEnabled", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kCountryCode, MetricAttribute::kDateOfActivation},
      .record_activation_date = true,
    }},
    {"Crux.Today.EnabledSetting", MetricConfig{.attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kDateOfActivation, MetricAttribute::kDateOfInstall, MetricAttribute::kVersion, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kCountryCode}}},
    {"Crux.Today.IsEnabled", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kDateOfActivation, MetricAttribute::kDateOfInstall, MetricAttribute::kVersion, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kCountryCode},
      .activation_metric_name = "Crux.Today.UsageDaily"
    }},
    {"Crux.Today.UsageDaily", MetricConfig{
      .ephemeral = true,
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kDateOfActivation, MetricAttribute::kVersion, MetricAttribute::kYoi, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kCountryCode, MetricAttribute::kWoi},
      .record_activation_date = true
    }},
    {"Crux.Uptime.BrowserOpenTime.2", MetricConfig{.ephemeral = true}},
    {"Crux.Wallet.UsageDaily", MetricConfig{.ephemeral = true}},
    {"Crux.Welcome.InteractionStatus.2", MetricConfig{
      .attributes = MetricAttributes{MetricAttribute::kAnswerIndex, MetricAttribute::kChannel, MetricAttribute::kPlatform, MetricAttribute::kDateOfInstall, MetricAttribute::kSubregion, MetricAttribute::kVersion},
    }},
    {"creativeInstanceId.total.count", {}},
});

}  // namespace p3a

// clang-format on

#endif  // BRAVE_COMPONENTS_P3A_METRIC_NAMES_H_
