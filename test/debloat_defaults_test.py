#!/usr/bin/env python3
"""Verify Crux Browser debloating, defaults, branding, localization, patches, and build artifacts."""

from __future__ import annotations

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC_ROOT = ROOT.parent


def _read(rel: str) -> str:
    return (ROOT / rel).read_text(encoding="utf-8")


class DebloatDefaultsTest(unittest.TestCase):
    def test_crypto_and_ads_buildflags_disabled_and_asserted(self):
        rewards = _read("components/crux_rewards/core/buildflags/buildflags.gni")
        self.assertRegex(rewards, r"enable_crux_rewards\s*=\s*false")
        self.assertRegex(rewards, r"assert\(!enable_crux_rewards")

        ads = _read("components/crux_ads/buildflags/buildflags.gni")
        self.assertRegex(ads, r"enable_crux_ads\s*=\s*false")
        self.assertRegex(ads, r"assert\(!enable_crux_ads")

        wallet = _read("components/crux_wallet/common/buildflags/buildflags.gni")
        self.assertRegex(wallet, r"enable_crux_wallet\s*=\s*false")
        self.assertRegex(wallet, r"assert\(!enable_crux_wallet")

    def test_ai_feeds_and_services_buildflags_disabled_and_asserted(self):
        checks = [
            ("components/ai_chat/core/common/buildflags/buildflags.gni", "enable_ai_chat"),
            ("components/local_ai/buildflags/buildflags.gni", "enable_local_ai"),
            ("components/crux_news/common/buildflags/buildflags.gni", "enable_crux_news"),
            ("components/crux_talk/buildflags/buildflags.gni", "enable_crux_talk"),
            ("components/crux_education/buildflags.gni", "enable_crux_education"),
            ("components/tor/buildflags/buildflags.gni", "enable_tor"),
        ]
        for rel, flag in checks:
            text = _read(rel)
            self.assertRegex(text, rf"{flag}\s*=\s*false")
            self.assertRegex(text, rf"assert\(!{flag}")

        vpn = _read("components/crux_vpn/common/buildflags/buildflags.gni")
        self.assertRegex(vpn, r"enable_crux_vpn_v1\s*=\s*false")
        self.assertRegex(vpn, r"enable_crux_vpn_v2\s*=\s*false")
        self.assertRegex(vpn, r"assert\(!enable_crux_vpn_v1\s*&&\s*!enable_crux_vpn_v2")

    def test_telemetry_and_web3_disabled(self):
        stats = _read("browser/crux_stats/buildflags.gni")
        self.assertRegex(stats, r"enable_crux_stats_updater\s*=\s*false")
        self.assertRegex(stats, r"assert\(!enable_crux_stats_updater")

        wd = _read("components/web_discovery/buildflags/buildflags.gni")
        self.assertRegex(wd, r"enable_web_discovery_native\s*=\s*false")
        self.assertRegex(wd, r"enable_web_discovery\s*=\s*false")
        self.assertRegex(wd, r"assert\(!enable_web_discovery\s*&&\s*!enable_web_discovery_native")

        ipfs = _read("components/ipfs/buildflags/buildflags.gni")
        self.assertRegex(ipfs, r"deprecate_ipfs\s*=\s*true")
        self.assertRegex(ipfs, r"assert\(deprecate_ipfs")

        defaults_gni = _read("build/args/crux_defaults.gni")
        for line in (
            "enable_ai_chat = false",
            "enable_local_ai = false",
            "enable_crux_ads = false",
            "enable_crux_education = false",
            "enable_crux_news = false",
            "enable_crux_rewards = false",
            "enable_crux_stats_updater = false",
            "enable_crux_talk = false",
            "enable_crux_vpn_v1 = false",
            "enable_crux_vpn_v2 = false",
            "enable_crux_wallet = false",
            "enable_tor = false",
            "enable_web_discovery = false",
            "enable_web_discovery_native = false",
            "deprecate_ipfs = true",
        ):
            self.assertIn(line, defaults_gni)

        p3a = _read("components/p3a/p3a_service.cc")
        self.assertIn("registry->RegisterBooleanPref(kP3AEnabled, false);", p3a)
        self.assertIn(
            "registry->RegisterBooleanPref(kP3ANoticeAcknowledged, true);", p3a
        )

        ddns = _read("components/decentralized_dns/core/utils.cc")
        reg_block = ddns.split("void RegisterLocalStatePrefs(", 1)[1].split(
            "\n}\n", 1
        )[0]
        self.assertIn("ResolveMethodTypes::DISABLED", reg_block)
        self.assertIn("EnsOffchainResolveMethod::kDisabled", reg_block)
        self.assertNotIn("ResolveMethodTypes::ASK", reg_block)
        self.assertNotIn("EnsOffchainResolveMethod::kAsk", reg_block)

        extra_parts = _read("browser/crux_browser_main_extra_parts.cc")
        self.assertNotIn("crux_referrals_service()", extra_parts)

    def test_sponsored_ntp_and_skus_disabled(self):
        ntp_features = _read("components/ntp_background_images/browser/features.cc")
        self.assertIn("base::FEATURE_DISABLED_BY_DEFAULT", ntp_features)
        self.assertNotIn("base::FEATURE_ENABLED_BY_DEFAULT", ntp_features)

        ntp_prefs = _read(
            "components/ntp_background_images/common/view_counter_pref_registry.cc"
        )
        self.assertIn(
            "registry->RegisterBooleanPref(prefs::kNewTabTakeoverNotificationDismissed,\n"
            "                                true);",
            ntp_prefs,
        )
        self.assertIn(
            "prefs::kNewTabTakeoverInfobarRemainingDisplayCount, 0);", ntp_prefs
        )
        self.assertIn(
            "prefs::kNewTabTakeoverDisclosureTooltipRemainingDisplayCount, 0);",
            ntp_prefs,
        )

        skus = _read("components/skus/common/features.cc")
        self.assertIn("base::FEATURE_DISABLED_BY_DEFAULT", skus)
        self.assertNotIn("base::FEATURE_ENABLED_BY_DEFAULT", skus)

    def test_clean_ui_defaults(self):
        profile_prefs = _read("browser/crux_profile_prefs.cc")
        self.assertIn(
            "registry->RegisterBooleanPref(kShowSidePanelButton, false);",
            profile_prefs,
        )
        self.assertIn(
            "registry->RegisterBooleanPref(kNewTabPageShowRewards, false);",
            profile_prefs,
        )

        sidebar = _read("browser/ui/sidebar/sidebar_utils.cc")
        self.assertIn(
            "GetDefaultShowSidebarOption(\n"
            "    version_info::Channel channel) {\n"
            "  return ShowSidebarOption::kShowNever;\n"
            "}",
            sidebar,
        )

    def test_keyboard_power_and_zen_chrome_defaults(self):
        tab_prefs = _read("browser/ui/tabs/crux_tab_prefs.cc")
        self.assertIn("kTabHoverMode, TabHoverMode::TOOLTIP", tab_prefs)
        self.assertIn("kVerticalTabsEnabled, true", tab_prefs)
        self.assertIn("kVerticalTabsCollapsed, true", tab_prefs)
        self.assertIn("kVerticalTabsShowTitleOnWindow, false", tab_prefs)
        self.assertIn(
            "kVerticalTabsHideCompletelyWhenCollapsed,\n                                  true",
            tab_prefs,
        )
        self.assertIn("kSharedPinnedTab, true", tab_prefs)
        self.assertIn(
            "kCruxTabMode,\n                                static_cast<int>(CruxTabMode::kCruxVertical)",
            tab_prefs,
        )
        self.assertIn("kCompactHorizontalTabs, false", tab_prefs)

        prefs_util = _read(
            "browser/extensions/api/settings_private/crux_prefs_util.cc"
        )
        self.assertIn("crux_tabs::kCruxTabMode", prefs_util)
        self.assertIn("crux_tabs::kVerticalTabsCollapsed", prefs_util)
        self.assertIn('"crux.focus_mode.enabled"', prefs_util)

        toolbar_cc = _read("browser/ui/views/toolbar/crux_toolbar_view.cc")
        self.assertIn("extensions_container->SetVisible(false)", toolbar_cc)

        accel = _read("chromium_src/chrome/browser/ui/accelerator_table.cc")
        self.assertIn("IDC_COMMANDER", accel)
        self.assertIn("IDC_NEW_SPLIT_TAB", accel)
        self.assertIn("IDC_TOGGLE_VERTICAL_TABS_EXPANDED", accel)
        self.assertNotIn("IDC_NEW_OFFTHERECORD_WINDOW_TOR", accel)

        profile_prefs = _read("browser/crux_profile_prefs.cc")
        self.assertIn("kShowBookmarksButton, false", profile_prefs)
        self.assertIn("kLocationBarIsWide, true", profile_prefs)
        self.assertIn("kNewTabPageShowClock, true", profile_prefs)
        self.assertIn("kNewTabPageShowStats, false", profile_prefs)

        ntp_prefs = _read(
            "components/ntp_background_images/common/view_counter_pref_registry.cc"
        )
        self.assertIn("kNewTabPageShowBackgroundImage, false", ntp_prefs)

        ntp_app = _read(
            "browser/resources/crux_new_tab_page_refresh/components/app.tsx"
        )
        self.assertIn("zen-canvas", ntp_app)
        self.assertIn("shortcut-bar", ntp_app)
        self.assertIn("Ctrl+Space", ntp_app)
        self.assertNotIn("LazyNewsFeed", ntp_app)
        self.assertNotIn("WidgetStack", ntp_app)

        startup = _read("browser/ui/startup/crux_startup_tab_provider_impl.cc")
        self.assertNotIn("kWelcomeURL", startup)
        welcome_prefs = _read(
            "browser/ui/webui/crux_welcome_page/crux_welcome_page_prefs.cc"
        )
        self.assertIn("kHasSeenCruxWelcomePage, true", welcome_prefs)

        self.assertIn("kCruxDarkerMode, true", profile_prefs)
        self.assertIn(
            "kAlwaysShowBookmarkBarOnNTP,\n                                false",
            profile_prefs,
        )
        self.assertIn("kPinShareMenuButton, false", profile_prefs)
        theme_svc = _read("browser/themes/crux_theme_service.cc")
        self.assertIn("SetBrowserColorScheme(BrowserColorScheme::kDark)", theme_svc)
        palette = _read("browser/ui/color/color_palette.h")
        self.assertIn("SkColorSetRGB(0x0E, 0x0F, 0x11)", palette)

    def test_bookmark_patch_tracked_in_crux_patches(self):
        patch_path = ROOT / "patches/components-bookmarks-browser-bookmark_utils.cc.patch"
        self.assertTrue(patch_path.is_file(), f"Missing patch file: {patch_path}")
        patch_text = patch_path.read_text(encoding="utf-8")
        self.assertIn("BookmarkBarVisibilityState::kAlwaysHide", patch_text)

        bookmark_utils = SRC_ROOT / "components/bookmarks/browser/bookmark_utils.cc"
        if bookmark_utils.exists():
            self.assertIn(
                "BookmarkBarVisibilityState::kAlwaysHide",
                bookmark_utils.read_text(encoding="utf-8"),
            )

    def test_crux_ui_strings_are_localized(self):
        settings_grdp = _read("app/crux_settings_strings.grdp")
        for label in (
            "Crux Vertical",
            "Crux Horizontal",
            "Safari",
            "Classic",
            "Classic Vertical",
            "Extensions &amp; Plugins",
        ):
            self.assertIn(label, settings_grdp)

        tabs_html = _read("browser/resources/settings/crux_appearance_page/tabs.html")
        self.assertIn("$i18n{appearanceSettingsCruxTabMode}", tabs_html)
        self.assertIn("$i18n{appearanceSettingsCruxExtensionsLabel}", tabs_html)
        self.assertNotIn(">Tab mode<", tabs_html)

        tabs_ts = _read("browser/resources/settings/crux_appearance_page/tabs.ts")
        self.assertIn("loadTimeData.getString(", tabs_ts)
        self.assertIn("appearanceSettingsCruxTabModeVertical", tabs_ts)
        self.assertNotIn("'Crux Vertical (auto-hide on left)'", tabs_ts)

        ntp_grdp = _read("components/resources/crux_new_tab_page_strings.grdp")
        self.assertIn("IDS_NEW_TAB_CRUX_SEARCH_PLACEHOLDER", ntp_grdp)
        self.assertIn("IDS_NEW_TAB_CRUX_SHORTCUT_COMMANDS", ntp_grdp)

        ntp_app = _read(
            "browser/resources/crux_new_tab_page_refresh/components/app.tsx"
        )
        self.assertIn("S.NEW_TAB_CRUX_SETTINGS_ARIA_LABEL", ntp_app)
        self.assertIn("S.NEW_TAB_CRUX_SHORTCUT_COMMANDS", ntp_app)
        self.assertNotIn("aria-label='New Tab Settings'", ntp_app)

        search_box = _read(
            "browser/resources/crux_new_tab_page_refresh/components/search/search_box.tsx"
        )
        self.assertIn("S.NEW_TAB_CRUX_SEARCH_PLACEHOLDER", search_box)
        self.assertNotIn("placeholder='Search or enter URL...'", search_box)

    def test_rebranding_and_toolchain_integrity(self):
        pkg = json.loads(_read("package.json"))
        self.assertEqual(pkg["devEngines"]["runtime"]["onFail"], "error")
        self.assertIn("test:crux", pkg["scripts"])

        for suffix in ("", ".development", ".beta", ".dev", ".nightly"):
            branding = _read(f"app/theme/crux/BRANDING{suffix}")
            self.assertIn("PRODUCT_FULLNAME=Crux Browser", branding)
            self.assertIn("PRODUCT_SHORTNAME=Crux", branding)
            self.assertIn("MAC_BUNDLE_ID=org.crux.Browser", branding)

        crux_strings = _read("app/crux_strings.grd")
        self.assertRegex(
            crux_strings,
            r'IDS_PRODUCT_NAME"[^>]*>\s*Crux\s*</message>',
        )
        config_gni = _read("build/config.gni")
        self.assertIn('crux_product_name = "crux"', config_gni)
        self.assertIn('crux_linux_package_name = "crux-browser"', config_gni)
        self.assertIn('group("crux")', _read("BUILD.gn"))

        # Version consistency between package.json, chrome/VERSION, and version.gni
        chrome_version_path = SRC_ROOT / "chrome/VERSION"
        if chrome_version_path.exists():
            chrome_version = chrome_version_path.read_text(encoding="utf-8")
            fields = dict(re.findall(r"^([A-Z]+)=(\d+)$", chrome_version, re.MULTILINE))
            version_from_chrome = f"{fields['MINOR']}.{fields['BUILD']}.{fields['PATCH']}"
            self.assertEqual(version_from_chrome, pkg["version"])

        version_gni_path = ROOT / "build/version.gni"
        if version_gni_path.exists():
            version_gni = version_gni_path.read_text(encoding="utf-8")
            self.assertIn(f'crux_version = "{pkg["version"]}"', version_gni)

    def test_rebrand_did_not_touch_endpoints_or_licenses(self):
        # An earlier blind rename once rewrote service endpoints to a domain
        # that does not exist (breaking updates, filter lists, Safe Browsing
        # proxying, search) and stripped MPL copyright notices.
        import subprocess

        def git_grep(*args):
            r = subprocess.run(["git", "grep", "-l", *args], cwd=ROOT,
                               capture_output=True, text=True)
            return [l for l in r.stdout.splitlines() if l]

        fake_domain = git_grep("-E", r"crux\.browser", "--", "*.cc", "*.h",
                               "*.mm", "*.gn", "*.gni", "*.ts", "*.tsx",
                               "*.js", "*.json", "*.py",
                               ":!test/debloat_defaults_test.py")
        self.assertEqual(fake_domain, [], "fake crux.browser endpoints")
        renamed_copyright = git_grep("-E", r"Copyright .* The Crux Authors",
                                     "--", "*.cc", "*.h")
        self.assertEqual(renamed_copyright, [], "MPL notices must be kept")

        self.assertIn('kCruxProxyPattern[] = "*.brave.com"',
                      _read("components/constants/crux_services_key_helper.cc"))
        # Crux keeps its own profile dir so it never shares the upstream's.
        self.assertIn('"CruxBrowser/Crux-Browser"',
                      _read("chromium_src/chrome/common/chrome_paths_linux.cc"))

    def test_upstream_name_only_names_external_things(self):
        # Every path, identifier and string inherited from upstream was renamed.
        # The old name may only remain in licence notices, other parties'
        # hostnames/URLs/packages, and values their servers expect
        # (script/crux_rename_upstream.py lists the rules).
        import subprocess
        import sys
        r = subprocess.run(
            [sys.executable, "script/crux_rename_upstream.py", "check"],
            cwd=ROOT, capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)

    def test_tree_is_pruned_to_linux(self):
        # Crux is Arch-only. After an upstream merge, re-run
        # script/crux_prune_platforms.py; anything left must be in the
        # allowlist below (files the Linux build itself loads or compiles).
        import os
        import subprocess
        import sys
        sys.path.insert(0, str(ROOT / "script"))
        import crux_prune_platforms as prune  # pylint: disable=import-error

        allowed_dirs = ("build/mac/", "chromium_src/chrome/installer/util/",
                        "chromium_src/chrome/updater/", "installer/util/",
                        "updater/", "android/BUILD.gn",
                        "android/android_browser_tests.gni",
                        "android/crux_java_resources.gni",
                        "android/crux_java_sources.gni",
                        "browser/widevine/widevine_permission_android_unittest.cc")
        tracked = subprocess.run(["git", "ls-files"], cwd=ROOT, check=True,
                                 capture_output=True, text=True).stdout
        leftovers = [p for p in tracked.splitlines()
                     if prune.is_candidate(p) and (ROOT / p).exists()
                     and not p.startswith(allowed_dirs)]
        self.assertEqual(leftovers, [], "run script/crux_prune_platforms.py")

        allowed_patches = {
            "base-i18n-win-embedded_i18n-create_string_rc.py.patch",
            "base-i18n-win-embedded_i18n-generate_embedded_i18n.gni.patch",
            "chrome-installer-util-BUILD.gn.patch",
            "chrome-updater-branding.gni.patch",
            "chrome-updater-test-test_installer-BUILD.gn.patch",
            "build-config-android-config.gni.patch",
        }
        patches = [n for n in sorted(os.listdir(ROOT / "patches"))
                   if n.endswith(".patch") and n not in allowed_patches
                   and prune.is_candidate(
                       prune.patch_target(str(ROOT / "patches" / n)) or "")]
        self.assertEqual(patches, [], "run script/crux_prune_platforms.py")

    def test_generated_build_artifacts_if_present(self):
        out_dir = SRC_ROOT / "out/Component"
        if not (out_dir / "args.gn").exists():
            return

        gen_checks = {
            "gen/crux/components/crux_rewards/core/buildflags/buildflags.h": "ENABLE_CRUX_REWARDS() (0)",
            "gen/crux/components/crux_ads/buildflags/buildflags.h": "ENABLE_CRUX_ADS() (0)",
            "gen/crux/components/crux_wallet/common/buildflags/buildflags.h": "ENABLE_CRUX_WALLET() (0)",
            "gen/crux/components/ai_chat/core/common/buildflags/buildflags.h": "ENABLE_AI_CHAT() (0)",
            "gen/crux/components/local_ai/buildflags/buildflags.h": "ENABLE_LOCAL_AI() (0)",
            "gen/crux/components/crux_news/common/buildflags/buildflags.h": "ENABLE_CRUX_NEWS() (0)",
            "gen/crux/components/crux_talk/buildflags/buildflags.h": "ENABLE_CRUX_TALK() (0)",
            "gen/crux/components/crux_vpn/common/buildflags/buildflags.h": "ENABLE_CRUX_VPN() (0)",
            "gen/crux/components/crux_education/buildflags.h": "ENABLE_CRUX_EDUCATION() (0)",
            "gen/crux/components/tor/buildflags/buildflags.h": "ENABLE_TOR() (0)",
            "gen/crux/browser/crux_stats/buildflags.h": "ENABLE_CRUX_STATS_UPDATER() (0)",
            "gen/crux/components/web_discovery/buildflags/buildflags.h": "ENABLE_WEB_DISCOVERY() (0)",
            "gen/crux/components/ipfs/buildflags/buildflags.h": "DEPRECATE_IPFS() (1)",
        }
        for rel_header, expected in gen_checks.items():
            header_path = out_dir / rel_header
            if header_path.exists():
                self.assertIn(expected, header_path.read_text(encoding="utf-8"))


if __name__ == "__main__":
    unittest.main()
