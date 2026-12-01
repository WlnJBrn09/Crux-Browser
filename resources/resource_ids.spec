# Since cr144 changes upstream, Chromium is now using almost the entire ID
# range of //out/<BUILD_TYPE>/gen/tools/gritsettings/default_resource_ids). We
# now filter out all chromeos/ash entries by doing additional pre-processing of
# tools/gritsettings/resource_ids.spec via //crux/tools/gritsettings filter.
# Currently, after filtering the upstreams IDs range reaches ~43,500. Leaving
# a gap for upstream to expand, we will be starting our strings from 53,000.
# This would currently put the end of our strings at ~58,000.
{
  "SRCDIR": "../..",
  "crux/common/extensions/api/crux_api_resources.grd": {
    "includes": [53000],
  },
  "crux/components/resources/crux_components_resources.grd": {
    "includes": [53020],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_adblock/crux_adblock.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53040],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_new_tab/crux_new_tab.grd": {
    "META": {"sizes": {"includes": [50]}},
    "includes": [53060],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_welcome/crux_welcome.grd": {
    "META": {"sizes": {"includes": [20]}},
    "includes": [53080],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/browser/resources/settings/crux_settings_resources.grd": {
    "META": {"sizes": {"includes": [25]}},
    "includes": [53100],
  },
  "crux/app/crux_generated_resources.grd": {
    "includes": [53120],
    "messages": [53140],
  },
  "crux/app/theme/crux_theme_resources.grd": {
    "structures": [53160],
  },
  "crux/app/theme/crux_unscaled_resources.grd": {
    "includes": [53180],
  },
  "crux/components/crux_rewards/resources/crux_rewards_static_resources.grd": {
    "includes": [53200],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-rewards_internals/rewards_internals.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53220],
  },
  "crux/components/resources/crux_components_strings.grd": {
    "messages": [53240],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_wallet_page/crux_wallet_page.grd": {
    "META": {"sizes": {"includes": [200]}},
    "includes": [53260],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_wallet_panel/crux_wallet_panel.grd": {
    "META": {"sizes": {"includes": [200]}},
    "includes": [53280],
  },
  "crux/components/crux_extension/extension/resources.grd": {
    "includes": [53300],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_extension/crux_extension.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53320],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-webcompat_reporter/webcompat_reporter.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53340],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-cosmetic_filters/cosmetic_filters.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53360],
  },
  "crux/components/tor/resources/tor_static_resources.grd": {
    "includes": [53380],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-tor_internals/tor_internals.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53400],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_wallet_script/crux_wallet_script.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53420],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_vpn_panel/crux_vpn_panel.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53440],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_shields_panel/crux_shields_panel.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53460],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-trezor_bridge/trezor_bridge.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53480],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-market_display/market_display.grd": {
    "META": {"sizes": {"includes": [50]}},
    "includes": [53500],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_private_new_tab/crux_private_new_tab.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53520],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-playlist/playlist.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53540],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-ledger_bridge/ledger_bridge.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53560],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-nft_display/nft_display.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53580],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_speedreader_toolbar/crux_speedreader_toolbar.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53600],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_adblock_internals/crux_adblock_internals.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53620],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-tip_panel/tip_panel.grd": {
    "META": {"sizes": {"includes": [20]}},
    "includes": [53720]
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-ai_chat_ui/ai_chat_ui.grd": {
    # Math rendering adds 22 resources: the 20 KaTeX woff2 fonts plus the
    # lazily loaded KaTeX chunks. Sized with headroom so further code splitting
    # doesn't need another bump.
    "META": {"sizes": {"includes": [60]}},
    "includes": [53740],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-skus_internals/skus_internals.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53760],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_news_internals/crux_news_internals.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53780],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_news_sidebar/crux_news_sidebar.grd": {
    "META": {"sizes": {"includes": [9]}},
    "includes": [53790],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-line_chart_display/line_chart_display.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53800]
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-rewards_page/rewards_page.grd": {
    "META": {"sizes": {"includes": [50]}},
    "includes": [53840],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-creator_detection/creator_detection.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53860],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-ads_internals/ads_internals.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53880],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-custom_site_distiller_scripts/custom_site_distiller_scripts.grd": {
    "META": {"sizes": {"includes": [50]}},
    "includes": [53900],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/browser/resources/crux_education/resources.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53920],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/browser/resources/crux_origin_startup/crux_origin_startup_static_resources.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53930],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-new_tab_takeover/new_tab_takeover.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53940],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_origin_startup/crux_origin_startup.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [53950],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_new_tab_page_refresh/crux_new_tab_page_refresh.grd": {
    "META": {"sizes": {"includes": [30]}},
    "includes": [53960],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-email_aliases/email_aliases.grd": {
    "META": {"sizes": {"includes": [40]}},
    "includes": [53980],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/components/crux_account/resources/resources.grd": {
    "META": {"sizes": {"includes": [70]}},
    "includes": [54000],
  },
  "crux/ios/web/test/test_resources.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [54020],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/browser/resources/ai_chat_agent_new_tab_page/ai_chat_agent_new_tab_page_static_resources.grd": {
    "META": {"sizes": {"includes": [1]}},
    "includes": [54030],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-ai_chat_agent_new_tab_page/ai_chat_agent_new_tab_page.grd": {
    "META": {"sizes": {"includes": [20]}},
    "includes": [54040],
  },
  "crux/browser/resources/bookmark_icon/bookmark_icon_resources.grd": {
    "structures": [54060],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_welcome_page/crux_welcome_page.grd": {
    "META": {"sizes": {"includes": [20]}},
    "includes": [54080],
  },
  "crux/components/resources/crux_components_scaled_resources.grd": {
    "structures": [54100],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_shields_panel_new/crux_shields_panel_new.grd": {
    "META": {"sizes": {"includes": [20]}},
    "includes": [54120],
  },
  "crux/components/psst/resources/crux_psst_static_resources.grd": {
    "includes": [54140],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_psst_dialog/crux_psst_dialog.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [54150],
  },
  "crux/components/local_ai/resources/speech_worker/ort_dist_resources.grd": {
    "META": {"sizes": {"includes": [5]}},
    "includes": [54160],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-on_device_speech_recognition_worker/on_device_speech_recognition_worker.grd": {
    "META": {"sizes": {"includes": [5]}},
    "includes": [54165],
  },
  "crux/browser/resources/tab_strip/tab_strip_resources.grd": {
    "structures": [54170],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-snap_host/snap_host.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [54180],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-snaps_container/snaps_container.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [54190],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/browser/resources/crux_recap/crux_recap_static_resources.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [54200],
  },
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-crux_recap/crux_recap.grd": {
    "META": {"sizes": {"includes": [10]}},
    "includes": [54210],
  },
  # This file is generated during the build.
  "<(SHARED_INTERMEDIATE_DIR)/crux/web-ui-polkadot_bridge/polkadot_bridge.grd": {
      "META": {"sizes": {"includes": [10]}},
    "includes": [54220],
  },
  # WARNING: The IDs range is 2^16-1. Check
  # out/<BUILD_TYPE>/gen/crux/resources/crux_resource_ids for how much the
  # ids got expanded for the build.
}
