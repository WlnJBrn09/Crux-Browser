/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_PREF_NAMES_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_PREF_NAMES_H_

namespace crux_rewards::prefs {

// Used to enable/disable Rewards via a policy.
inline constexpr char kDisabledByPolicy[] = "crux.rewards.disabled_by_policy";

// Stores the "Rewards version" in which the user's Rewards account was created.
// This value is intended to be used to distinguish "legacy" users when Rewards
// features are migrated. Note that if the user has not yet created a Rewards
// account, this value will default to the empty string.
inline constexpr char kUserVersion[] = "crux.rewards.user_version";
inline constexpr char kCurrentUserVersion[] = "2.5";

inline constexpr char kHideButton[] =
    "crux.hide_crux_rewards_button";  // DEPRECATED
inline constexpr char kShowButton[] =
    "crux.show_crux_rewards_button";  // DEPRECATED
inline constexpr char kShowLocationBarButton[] =
    "crux.rewards.show_crux_rewards_button_in_location_bar";
inline constexpr char kEnabled[] = "crux.rewards.enabled";
inline constexpr char kDeclaredGeo[] = "crux.rewards.declared_geo";
inline constexpr char kNotifications[] = "crux.rewards.notifications";
inline constexpr char kNotificationTimerInterval[] =
    "crux.rewards.notification_timer_interval";
inline constexpr char kBackupNotificationInterval[] =
    "crux.rewards.backup_notification_interval";  // DEPRECATED
inline constexpr char kBackupSucceeded[] =
    "crux.rewards.backup_succeeded";  // DEPRECATED
inline constexpr char kUserHasFunded[] =
    "crux.rewards.user_has_funded";  // DEPRECATED
inline constexpr char kUserHasClaimedGrant[] =
    "crux.rewards.user_has_claimed_grant";  // DEPRECATED
inline constexpr char kAddFundsNotification[] =
    "crux.rewards.add_funds_notification";  // DEPRECATED
inline constexpr char kNotificationStartupDelay[] =
    "crux.rewards.notification_startup_delay";
inline constexpr char kExternalWallets[] =
    "crux.rewards.external_wallets";  // DEPRECATED

// Defined in core
inline constexpr char kServerPublisherListStamp[] =
    "crux.rewards.publisher_prefix_list_stamp";
inline constexpr char kUpholdAnonAddress[] =
    "crux.rewards.uphold_anon_address";  // DEPRECATED
inline constexpr char kBadgeText[] = "crux.rewards.badge_text";
inline constexpr char kUseRewardsStagingServer[] =
    "crux.rewards.use_staging_server";
inline constexpr char kExternalWalletType[] =
    "crux.rewards.external_wallet_type";
inline constexpr char kSelfCustodyAvailable[] =
    "crux.rewards.self_custody_available";
inline constexpr char kSelfCustodyInviteDismissed[] =
    "crux.rewards.self_custody_invite_dismissed";
inline constexpr char kP3APanelTriggerCount[] =
    "crux.rewards.p3a_panel_trigger_count";
inline constexpr char kP3AOfferClickCount[] =
    "crux.rewards.p3a_offer_click_count";
inline constexpr char kPromotionLastFetchStamp[] =
    "crux.rewards.promotion_last_fetch_stamp";  // DEPRECATED
inline constexpr char kPromotionCorruptedMigrated[] =
    "crux.rewards.promotion_corrupted_migrated2";  // DEPRECATED
inline constexpr char kAnonTransferChecked[] =
    "crux.rewards.anon_transfer_checked";
inline constexpr char kVersion[] = "crux.rewards.version";
inline constexpr char kMinVisitTime[] = "crux.rewards.ac.min_visit_time";
inline constexpr char kMinVisits[] = "crux.rewards.ac.min_visits";
inline constexpr char kAllowNonVerified[] =
    "crux.rewards.ac.allow_non_verified";  // DEPRECATED
inline constexpr char kAllowVideoContribution[] =
    "crux.rewards.ac.allow_video_contributions";  // DEPRECATED
inline constexpr char kScoreA[] = "crux.rewards.ac.score.a";
inline constexpr char kScoreB[] = "crux.rewards.ac.score.b";
inline constexpr char kAutoContributeEnabled[] = "crux.rewards.ac.enabled";
inline constexpr char kAutoContributeAmount[] = "crux.rewards.ac.amount";
inline constexpr char kNextReconcileStamp[] =
    "crux.rewards.ac.next_reconcile_stamp";
inline constexpr char kCreationStamp[] = "crux.rewards.creation_stamp";
inline constexpr char kRecoverySeed[] =
    "crux.rewards.wallet.seed";  // DEPRECATED
inline constexpr char kPaymentId[] =
    "crux.rewards.wallet.payment_id";  // DEPRECATED
inline constexpr char kInlineTipButtonsEnabled[] =
    "crux.rewards.inline_tip_buttons_enabled";  // DEPRECATED
inline constexpr char kInlineTipRedditEnabled[] =
    "crux.rewards.inline_tip.reddit";  // DEPRECATED
inline constexpr char kInlineTipTwitterEnabled[] =
    "crux.rewards.inline_tip.twitter";  // DEPRECATED
inline constexpr char kInlineTipGithubEnabled[] =
    "crux.rewards.inline_tip.github";  // DEPRECATED
inline constexpr char kParameters[] = "crux.rewards.parameters";
inline constexpr char kFetchOldBalance[] =
    "crux.rewards.fetch_old_balance";  // DEPRECATED
inline constexpr char kEmptyBalanceChecked[] =
    "crux.rewards.empty_balance_checked";  // DEPRECATED
inline constexpr char kWalletCrux[] = "crux.rewards.wallets.crux";
inline constexpr char kWalletUphold[] = "crux.rewards.wallets.uphold";
inline constexpr char kWalletBitflyer[] = "crux.rewards.wallets.bitflyer";
inline constexpr char kWalletGemini[] = "crux.rewards.wallets.gemini";
inline constexpr char kWalletZebPay[] = "crux.rewards.wallets.zebpay";
inline constexpr char kWalletSolana[] = "crux.rewards.wallets.solana";
inline constexpr char kWalletCreationEnvironment[] =
    "crux.rewards.wallet_creation_environment";
inline constexpr char kTosVersion[] = "crux.rewards.tos_version";

inline constexpr char kRewardsPageViewCount[] =
    "crux.rewards.p3a_page_view_count";
inline constexpr char kRewardsDesktopPanelViewCount[] =
    "crux.rewards.p3a_desktop_panel_view_count";

// deprecated p3a prefs
inline constexpr char kAdsWereDisabled[] = "crux.crux_ads.were_disabled";
inline constexpr char kHasAdsP3AState[] = "crux.crux_ads.has_p3a_state";
inline constexpr char kAdsEnabledTimeDelta[] =
    "crux.rewards.ads_enabled_time_delta";
inline constexpr char kAdsEnabledTimestamp[] =
    "crux.rewards.ads_enabled_timestamp";

}  // namespace crux_rewards::prefs

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_PREF_NAMES_H_
