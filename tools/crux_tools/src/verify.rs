// Port of test/debloat_defaults_test.py: verify Crux debloating, defaults,
// branding, localization, patches and build artifacts. Exit 0 = all pass.

use std::path::PathBuf;

use regex::Regex;

use crate::{prune, rename, root};

struct Ctx {
    root: PathBuf,     // src/crux
    src_root: PathBuf, // src/
}

impl Ctx {
    fn read(&self, rel: &str) -> Result<String, String> {
        std::fs::read_to_string(self.root.join(rel))
            .map_err(|e| format!("reading {rel}: {e}"))
    }
}

fn assert_regex(text: &str, pattern: &str, what: &str) -> Result<(), String> {
    let re = Regex::new(pattern).map_err(|e| format!("bad regex {pattern}: {e}"))?;
    if re.is_match(text) {
        Ok(())
    } else {
        Err(format!("{what}: pattern not found: {pattern}"))
    }
}

fn assert_in(needle: &str, text: &str, what: &str) -> Result<(), String> {
    if text.contains(needle) {
        Ok(())
    } else {
        Err(format!("{what}: missing: {needle:?}"))
    }
}

fn assert_not_in(needle: &str, text: &str, what: &str) -> Result<(), String> {
    if text.contains(needle) {
        Err(format!("{what}: must not contain: {needle:?}"))
    } else {
        Ok(())
    }
}

/// Collects every failure in a check instead of stopping at the first.
struct Check(Vec<String>);
impl Check {
    fn new() -> Self {
        Self(Vec::new())
    }
    fn add(&mut self, r: Result<(), String>) {
        if let Err(e) = r {
            self.0.push(e);
        }
    }
    fn finish(self) -> Result<(), String> {
        if self.0.is_empty() {
            Ok(())
        } else {
            Err(self.0.join("\n  "))
        }
    }
}

fn crypto_and_ads(ctx: &Ctx) -> Result<(), String> {
    let mut c = Check::new();
    for (rel, flag) in [
        ("components/crux_rewards/core/buildflags/buildflags.gni", "enable_crux_rewards"),
        ("components/crux_ads/buildflags/buildflags.gni", "enable_crux_ads"),
        ("components/crux_wallet/common/buildflags/buildflags.gni", "enable_crux_wallet"),
    ] {
        let text = ctx.read(rel)?;
        c.add(assert_regex(&text, &format!(r"{flag}\s*=\s*false"), rel));
        c.add(assert_regex(&text, &format!(r"assert\(!{flag}"), rel));
    }
    c.finish()
}

fn ai_feeds_and_services(ctx: &Ctx) -> Result<(), String> {
    let mut c = Check::new();
    for (rel, flag) in [
        ("components/ai_chat/core/common/buildflags/buildflags.gni", "enable_ai_chat"),
        ("components/local_ai/buildflags/buildflags.gni", "enable_local_ai"),
        ("components/crux_news/common/buildflags/buildflags.gni", "enable_crux_news"),
        ("components/crux_talk/buildflags/buildflags.gni", "enable_crux_talk"),
        ("components/crux_education/buildflags.gni", "enable_crux_education"),
        ("components/tor/buildflags/buildflags.gni", "enable_tor"),
    ] {
        let text = ctx.read(rel)?;
        c.add(assert_regex(&text, &format!(r"{flag}\s*=\s*false"), rel));
        c.add(assert_regex(&text, &format!(r"assert\(!{flag}"), rel));
    }
    let vpn = ctx.read("components/crux_vpn/common/buildflags/buildflags.gni")?;
    c.add(assert_regex(&vpn, r"enable_crux_vpn_v1\s*=\s*false", "vpn"));
    c.add(assert_regex(&vpn, r"enable_crux_vpn_v2\s*=\s*false", "vpn"));
    c.add(assert_regex(
        &vpn,
        r"assert\(!enable_crux_vpn_v1\s*&&\s*!enable_crux_vpn_v2",
        "vpn",
    ));
    c.finish()
}

fn telemetry_and_web3(ctx: &Ctx) -> Result<(), String> {
    let mut c = Check::new();
    let stats = ctx.read("browser/crux_stats/buildflags.gni")?;
    c.add(assert_regex(&stats, r"enable_crux_stats_updater\s*=\s*false", "stats"));
    c.add(assert_regex(&stats, r"assert\(!enable_crux_stats_updater", "stats"));

    let wd = ctx.read("components/web_discovery/buildflags/buildflags.gni")?;
    c.add(assert_regex(&wd, r"enable_web_discovery_native\s*=\s*false", "web_discovery"));
    c.add(assert_regex(&wd, r"enable_web_discovery\s*=\s*false", "web_discovery"));
    c.add(assert_regex(
        &wd,
        r"assert\(!enable_web_discovery\s*&&\s*!enable_web_discovery_native",
        "web_discovery",
    ));

    let ipfs = ctx.read("components/ipfs/buildflags/buildflags.gni")?;
    c.add(assert_regex(&ipfs, r"deprecate_ipfs\s*=\s*true", "ipfs"));
    c.add(assert_regex(&ipfs, r"assert\(deprecate_ipfs", "ipfs"));

    let defaults = ctx.read("build/args/crux_defaults.gni")?;
    for line in [
        "enable_ai_chat = false", "enable_local_ai = false", "enable_crux_ads = false",
        "enable_crux_education = false", "enable_crux_news = false",
        "enable_crux_rewards = false", "enable_crux_stats_updater = false",
        "enable_crux_talk = false", "enable_crux_vpn_v1 = false",
        "enable_crux_vpn_v2 = false", "enable_crux_wallet = false", "enable_tor = false",
        "enable_web_discovery = false", "enable_web_discovery_native = false",
        "deprecate_ipfs = true",
    ] {
        c.add(assert_in(line, &defaults, "crux_defaults.gni"));
    }

    let p3a = ctx.read("components/p3a/p3a_service.cc")?;
    c.add(assert_in("registry->RegisterBooleanPref(kP3AEnabled, false);", &p3a, "p3a"));
    c.add(assert_in(
        "registry->RegisterBooleanPref(kP3ANoticeAcknowledged, true);",
        &p3a, "p3a",
    ));

    let ddns = ctx.read("components/decentralized_dns/core/utils.cc")?;
    let reg_block = ddns
        .split("void RegisterLocalStatePrefs(")
        .nth(1)
        .and_then(|rest| rest.split("\n}\n").next())
        .ok_or("ddns: RegisterLocalStatePrefs block not found")?;
    c.add(assert_in("ResolveMethodTypes::DISABLED", reg_block, "ddns"));
    c.add(assert_in("EnsOffchainResolveMethod::kDisabled", reg_block, "ddns"));
    c.add(assert_not_in("ResolveMethodTypes::ASK", reg_block, "ddns"));
    c.add(assert_not_in("EnsOffchainResolveMethod::kAsk", reg_block, "ddns"));

    let extra = ctx.read("browser/crux_browser_main_extra_parts.cc")?;
    c.add(assert_not_in("crux_referrals_service()", &extra, "extra_parts"));
    c.finish()
}

fn sponsored_ntp_and_skus(ctx: &Ctx) -> Result<(), String> {
    let mut c = Check::new();
    let features = ctx.read("components/ntp_background_images/browser/features.cc")?;
    c.add(assert_in("base::FEATURE_DISABLED_BY_DEFAULT", &features, "ntp features"));
    c.add(assert_not_in("base::FEATURE_ENABLED_BY_DEFAULT", &features, "ntp features"));

    let prefs = ctx.read("components/ntp_background_images/common/view_counter_pref_registry.cc")?;
    c.add(assert_in(
        "registry->RegisterBooleanPref(prefs::kNewTabTakeoverNotificationDismissed,\n                                true);",
        &prefs, "ntp prefs",
    ));
    c.add(assert_in("prefs::kNewTabTakeoverInfobarRemainingDisplayCount, 0);", &prefs, "ntp prefs"));
    c.add(assert_in(
        "prefs::kNewTabTakeoverDisclosureTooltipRemainingDisplayCount, 0);",
        &prefs, "ntp prefs",
    ));

    let skus = ctx.read("components/skus/common/features.cc")?;
    c.add(assert_in("base::FEATURE_DISABLED_BY_DEFAULT", &skus, "skus"));
    c.add(assert_not_in("base::FEATURE_ENABLED_BY_DEFAULT", &skus, "skus"));
    c.finish()
}

fn clean_ui_defaults(ctx: &Ctx) -> Result<(), String> {
    let mut c = Check::new();
    let prefs = ctx.read("browser/crux_profile_prefs.cc")?;
    c.add(assert_in("registry->RegisterBooleanPref(kShowSidePanelButton, false);", &prefs, "profile prefs"));
    c.add(assert_in("registry->RegisterBooleanPref(kNewTabPageShowRewards, false);", &prefs, "profile prefs"));
    let sidebar = ctx.read("browser/ui/sidebar/sidebar_utils.cc")?;
    c.add(assert_in(
        "GetDefaultShowSidebarOption(\n    version_info::Channel channel) {\n  return ShowSidebarOption::kShowNever;\n}",
        &sidebar, "sidebar",
    ));
    c.finish()
}

fn keyboard_power_and_zen(ctx: &Ctx) -> Result<(), String> {
    let mut c = Check::new();
    let tab_prefs = ctx.read("browser/ui/tabs/crux_tab_prefs.cc")?;
    for needle in [
        "kTabHoverMode, TabHoverMode::TOOLTIP", "kVerticalTabsEnabled, true",
        "kVerticalTabsCollapsed, true", "kVerticalTabsShowTitleOnWindow, false",
        "kVerticalTabsHideCompletelyWhenCollapsed,\n                                  true",
        "kSharedPinnedTab, true",
        "kCruxTabMode,\n                                static_cast<int>(CruxTabMode::kCruxVertical)",
        "kCompactHorizontalTabs, false",
    ] {
        c.add(assert_in(needle, &tab_prefs, "tab prefs"));
    }

    let prefs_util = ctx.read("browser/extensions/api/settings_private/crux_prefs_util.cc")?;
    for needle in ["crux_tabs::kCruxTabMode", "crux_tabs::kVerticalTabsCollapsed", "\"crux.focus_mode.enabled\""] {
        c.add(assert_in(needle, &prefs_util, "prefs_util"));
    }

    let toolbar = ctx.read("browser/ui/views/toolbar/crux_toolbar_view.cc")?;
    c.add(assert_in("extensions_container->SetVisible(false)", &toolbar, "toolbar"));

    let accel = ctx.read("chromium_src/chrome/browser/ui/accelerator_table.cc")?;
    for needle in ["IDC_COMMANDER", "IDC_NEW_SPLIT_TAB", "IDC_TOGGLE_VERTICAL_TABS_EXPANDED"] {
        c.add(assert_in(needle, &accel, "accelerators"));
    }
    c.add(assert_not_in("IDC_NEW_OFFTHERECORD_WINDOW_TOR", &accel, "accelerators"));

    let prefs = ctx.read("browser/crux_profile_prefs.cc")?;
    for needle in [
        "kShowBookmarksButton, false", "kLocationBarIsWide, true",
        "kNewTabPageShowClock, true", "kNewTabPageShowStats, false",
        "kAlwaysShowBookmarkBarOnNTP,\n                                false",
        "kPinShareMenuButton, false",
    ] {
        c.add(assert_in(needle, &prefs, "profile prefs"));
    }

    let ntp_prefs = ctx.read("components/ntp_background_images/common/view_counter_pref_registry.cc")?;
    c.add(assert_in("kNewTabPageShowBackgroundImage, false", &ntp_prefs, "ntp prefs"));

    let ntp_app = ctx.read("browser/resources/crux_new_tab_page_refresh/components/app.tsx")?;
    for needle in ["zen-canvas", "shortcut-bar", "Ctrl+Alt+Space"] {
        c.add(assert_in(needle, &ntp_app, "ntp app"));
    }
    for needle in ["LazyNewsFeed", "WidgetStack"] {
        c.add(assert_not_in(needle, &ntp_app, "ntp app"));
    }

    let startup = ctx.read("browser/ui/startup/crux_startup_tab_provider_impl.cc")?;
    c.add(assert_not_in("kWelcomeURL", &startup, "startup"));
    let welcome = ctx.read("browser/ui/webui/crux_welcome_page/crux_welcome_page_prefs.cc")?;
    c.add(assert_in("kHasSeenCruxWelcomePage, true", &welcome, "welcome prefs"));

    // The UI follows the desktop palette: light/dark from it, ref colors
    // generated from it, no built-in themes.
    let theme = ctx.read("browser/themes/crux_theme_service.cc")?;
    c.add(assert_in("crux::GetSystemPalette()", &theme, "theme"));
    let ref_mixer = ctx.read("ui/color/crux_ref_color_mixer.cc")?;
    c.add(assert_in("AddFromSystemPalette(provider, *palette)", &ref_mixer, "ref mixer"));
    c.add(assert_not_in("darker_theme", &ctx.read("browser/sources.gni")?, "browser sources"));
    let layout = ctx.read("browser/ui/views/crux_layout_provider.cc")?;
    c.add(assert_not_in("return 4;", &layout, "layout provider"));
    c.finish()
}

fn bookmark_patch(ctx: &Ctx) -> Result<(), String> {
    let mut c = Check::new();
    let patch_path = ctx.root.join("patches/components-bookmarks-browser-bookmark_utils.cc.patch");
    if !patch_path.is_file() {
        return Err(format!("Missing patch file: {}", patch_path.display()));
    }
    let patch_text = std::fs::read_to_string(&patch_path)
        .map_err(|e| format!("reading patch: {e}"))?;
    c.add(assert_in("BookmarkBarVisibilityState::kAlwaysShow", &patch_text, "bookmark patch"));
    let bookmark_utils = ctx.src_root.join("components/bookmarks/browser/bookmark_utils.cc");
    if bookmark_utils.exists() {
        let text = std::fs::read_to_string(&bookmark_utils)
            .map_err(|e| format!("reading bookmark_utils.cc: {e}"))?;
        c.add(assert_in("BookmarkBarVisibilityState::kAlwaysShow", &text, "bookmark_utils.cc"));
    }
    c.finish()
}

fn ui_strings_localized(ctx: &Ctx) -> Result<(), String> {
    let mut c = Check::new();
    let grdp = ctx.read("app/crux_settings_strings.grdp")?;
    for label in [">\n    Horizontal\n", "Crux Horizontal", ">\n    Vertical\n", "Crux Vertical", ">\n    Safari\n", "Crux Safari", "Extensions &amp; Plugins"] {
        c.add(assert_in(label, &grdp, "settings grdp"));
    }
    let tabs_html = ctx.read("browser/resources/settings/crux_appearance_page/tabs.html")?;
    c.add(assert_in("$i18n{appearanceSettingsCruxTabMode}", &tabs_html, "tabs.html"));
    c.add(assert_in("$i18n{appearanceSettingsCruxExtensionsLabel}", &tabs_html, "tabs.html"));
    c.add(assert_not_in(">Tab mode<", &tabs_html, "tabs.html"));

    let tabs_ts = ctx.read("browser/resources/settings/crux_appearance_page/tabs.ts")?;
    c.add(assert_in("loadTimeData.getString(", &tabs_ts, "tabs.ts"));
    c.add(assert_in("appearanceSettingsCruxTabModeVertical", &tabs_ts, "tabs.ts"));
    c.add(assert_not_in("'Crux Vertical (auto-hide on left)'", &tabs_ts, "tabs.ts"));

    let ntp_grdp = ctx.read("components/resources/crux_new_tab_page_strings.grdp")?;
    c.add(assert_in("IDS_NEW_TAB_CRUX_SEARCH_PLACEHOLDER", &ntp_grdp, "ntp grdp"));
    c.add(assert_in("IDS_NEW_TAB_CRUX_SHORTCUT_COMMANDS", &ntp_grdp, "ntp grdp"));

    let ntp_app = ctx.read("browser/resources/crux_new_tab_page_refresh/components/app.tsx")?;
    c.add(assert_in("S.NEW_TAB_CRUX_SETTINGS_ARIA_LABEL", &ntp_app, "ntp app"));
    c.add(assert_in("S.NEW_TAB_CRUX_SHORTCUT_COMMANDS", &ntp_app, "ntp app"));
    c.add(assert_not_in("aria-label='New Tab Settings'", &ntp_app, "ntp app"));

    let search_box = ctx.read("browser/resources/crux_new_tab_page_refresh/components/search/search_box.tsx")?;
    c.add(assert_in("S.NEW_TAB_CRUX_SEARCH_PLACEHOLDER", &search_box, "search box"));
    c.add(assert_not_in("placeholder='Search or enter URL...'", &search_box, "search box"));
    c.finish()
}

fn rebranding_and_toolchain(ctx: &Ctx) -> Result<(), String> {
    let mut c = Check::new();
    let pkg_text = ctx.read("package.json")?;
    let pkg: serde_json::Value =
        serde_json::from_str(&pkg_text).map_err(|e| format!("package.json: {e}"))?;
    let on_fail = pkg["devEngines"]["runtime"]["onFail"].as_str();
    if on_fail != Some("error") {
        c.add(Err(format!("package.json devEngines.runtime.onFail = {on_fail:?}, want \"error\"")));
    }
    if pkg["scripts"].get("test:crux").is_none() {
        c.add(Err("package.json scripts missing test:crux".into()));
    }
    let version = pkg["version"].as_str().unwrap_or_default().to_string();

    for suffix in ["", ".development", ".beta", ".dev", ".nightly"] {
        let branding = ctx.read(&format!("app/theme/crux/BRANDING{suffix}"))?;
        for needle in ["PRODUCT_FULLNAME=Crux Browser", "PRODUCT_SHORTNAME=Crux", "MAC_BUNDLE_ID=org.crux.Browser"] {
            c.add(assert_in(needle, &branding, "BRANDING"));
        }
    }

    let strings = ctx.read("app/crux_strings.grd")?;
    c.add(assert_regex(&strings, r#"IDS_PRODUCT_NAME"[^>]*>\s*Crux\s*</message>"#, "crux_strings.grd"));
    let config = ctx.read("build/config.gni")?;
    c.add(assert_in("crux_product_name = \"crux\"", &config, "config.gni"));
    c.add(assert_in("crux_linux_package_name = \"crux-browser\"", &config, "config.gni"));
    c.add(assert_in("group(\"crux\")", &ctx.read("BUILD.gn")?, "BUILD.gn"));

    let chrome_version_path = ctx.src_root.join("chrome/VERSION");
    if chrome_version_path.exists() {
        let text = std::fs::read_to_string(&chrome_version_path)
            .map_err(|e| format!("reading chrome/VERSION: {e}"))?;
        let re = Regex::new(r"(?m)^([A-Z]+)=(\d+)$").unwrap();
        let fields: std::collections::HashMap<String, String> = re
            .captures_iter(&text)
            .map(|cap| (cap[1].to_string(), cap[2].to_string()))
            .collect();
        let from_chrome = format!(
            "{}.{}.{}",
            fields.get("MINOR").cloned().unwrap_or_default(),
            fields.get("BUILD").cloned().unwrap_or_default(),
            fields.get("PATCH").cloned().unwrap_or_default()
        );
        if from_chrome != version {
            c.add(Err(format!("chrome/VERSION Crux version {from_chrome} != package.json {version}")));
        }
    }

    let version_gni_path = ctx.root.join("build/version.gni");
    if version_gni_path.exists() {
        let text = std::fs::read_to_string(&version_gni_path)
            .map_err(|e| format!("reading version.gni: {e}"))?;
        c.add(assert_in(&format!("crux_version = \"{version}\""), &text, "version.gni"));
    }

    let pkgbuild_path = ctx.root.join("packaging/arch/PKGBUILD");
    if pkgbuild_path.exists() {
        let text = std::fs::read_to_string(&pkgbuild_path)
            .map_err(|e| format!("reading PKGBUILD: {e}"))?;
        let pkgver = text
            .lines()
            .find_map(|line| line.strip_prefix("pkgver="))
            .unwrap_or_default()
            .trim();
        if pkgver != version {
            c.add(Err(format!(
                "packaging/arch/PKGBUILD pkgver ({pkgver}) != package.json ({version})"
            )));
        }
    }
    c.finish()
}

fn git_grep(ctx: &Ctx, args: &[&str]) -> Result<Vec<String>, String> {
    let mut argv = vec!["grep", "-l"];
    argv.extend(args);
    let out = root::git_bytes_allow_codes(&ctx.root, &argv, &[0, 1])?;
    Ok(String::from_utf8_lossy(&out)
        .lines()
        .filter(|l| !l.is_empty())
        .map(str::to_string)
        .collect())
}

fn rebrand_endpoints_licenses(ctx: &Ctx) -> Result<(), String> {
    let mut c = Check::new();
    // An earlier blind rename once rewrote service endpoints to a domain that
    // does not exist and stripped MPL copyright notices.
    let fake = git_grep(ctx, &[
        "-E", r"crux\.browser", "--", "*.cc", "*.h", "*.mm", "*.gn", "*.gni",
        "*.ts", "*.tsx", "*.js", "*.json", "*.py", ":!tools/crux_tools/src/verify.rs",
    ])?;
    if !fake.is_empty() {
        c.add(Err(format!("fake crux.browser endpoints: {fake:?}")));
    }
    let renamed = git_grep(ctx, &["-E", r"Copyright .* The Crux Authors", "--", "*.cc", "*.h"])?;
    if !renamed.is_empty() {
        c.add(Err(format!("MPL notices must be kept: {renamed:?}")));
    }
    c.add(assert_in(
        "kCruxProxyPattern[] = \"*.brave.com\"",
        &ctx.read("components/constants/crux_services_key_helper.cc")?,
        "services key helper",
    ));
    c.add(assert_in(
        "\"CruxBrowser/Crux-Browser\"",
        &ctx.read("chromium_src/chrome/common/chrome_paths_linux.cc")?,
        "chrome_paths_linux",
    ));
    c.finish()
}

fn upstream_name_only_external(ctx: &Ctx) -> Result<(), String> {
    let leftovers = rename::find_leftovers(&ctx.root)?;
    if leftovers.is_empty() {
        Ok(())
    } else {
        let lines: Vec<String> = leftovers
            .iter()
            .map(|(p, l, t)| format!("{p}:{l}: {t}"))
            .collect();
        Err(lines.join("\n  "))
    }
}

fn tree_pruned_to_linux(ctx: &Ctx) -> Result<(), String> {
    let mut c = Check::new();
    const ALLOWED_DIRS: [&str; 10] = [
        "build/mac/", "chromium_src/chrome/installer/util/", "chromium_src/chrome/updater/",
        "installer/util/", "updater/", "android/BUILD.gn",
        "android/android_browser_tests.gni", "android/crux_java_resources.gni",
        "android/crux_java_sources.gni",
        "browser/widevine/widevine_permission_android_unittest.cc",
    ];
    let tracked = root::git(&ctx.root, &["ls-files"], false)?;
    let leftovers: Vec<&str> = tracked
        .lines()
        .filter(|p| {
            prune::is_candidate(p)
                && ctx.root.join(p).exists()
                && !ALLOWED_DIRS.iter().any(|d| p.starts_with(d))
        })
        .collect();
    if !leftovers.is_empty() {
        c.add(Err(format!("run crux-tools prune-platforms; leftovers: {leftovers:?}")));
    }

    const ALLOWED_PATCHES: [&str; 6] = [
        "base-i18n-win-embedded_i18n-create_string_rc.py.patch",
        "base-i18n-win-embedded_i18n-generate_embedded_i18n.gni.patch",
        "chrome-installer-util-BUILD.gn.patch",
        "chrome-updater-branding.gni.patch",
        "chrome-updater-test-test_installer-BUILD.gn.patch",
        "build-config-android-config.gni.patch",
    ];
    let patches_dir = ctx.root.join("patches");
    let mut names: Vec<String> = std::fs::read_dir(&patches_dir)
        .map_err(|e| format!("reading patches/: {e}"))?
        .filter_map(|e| e.ok().map(|e| e.file_name().to_string_lossy().into_owned()))
        .collect();
    names.sort();
    let bad: Vec<&String> = names
        .iter()
        .filter(|n| {
            n.ends_with(".patch")
                && !ALLOWED_PATCHES.contains(&n.as_str())
                && prune::is_candidate(
                    prune::patch_target(&patches_dir.join(n.as_str()))
                        .as_deref()
                        .unwrap_or(""),
                )
        })
        .collect();
    if !bad.is_empty() {
        c.add(Err(format!("run crux-tools prune-platforms; patches: {bad:?}")));
    }
    c.finish()
}

fn generated_build_artifacts(ctx: &Ctx) -> Result<(), String> {
    let mut c = Check::new();
    let out_dir = ctx.src_root.join("out/Component");
    if !out_dir.join("args.gn").exists() {
        return Ok(());
    }
    for (rel, expected) in [
        ("gen/crux/components/crux_rewards/core/buildflags/buildflags.h", "ENABLE_CRUX_REWARDS() (0)"),
        ("gen/crux/components/crux_ads/buildflags/buildflags.h", "ENABLE_CRUX_ADS() (0)"),
        ("gen/crux/components/crux_wallet/common/buildflags/buildflags.h", "ENABLE_CRUX_WALLET() (0)"),
        ("gen/crux/components/ai_chat/core/common/buildflags/buildflags.h", "ENABLE_AI_CHAT() (0)"),
        ("gen/crux/components/local_ai/buildflags/buildflags.h", "ENABLE_LOCAL_AI() (0)"),
        ("gen/crux/components/crux_news/common/buildflags/buildflags.h", "ENABLE_CRUX_NEWS() (0)"),
        ("gen/crux/components/crux_talk/buildflags/buildflags.h", "ENABLE_CRUX_TALK() (0)"),
        ("gen/crux/components/crux_vpn/common/buildflags/buildflags.h", "ENABLE_CRUX_VPN() (0)"),
        ("gen/crux/components/crux_education/buildflags.h", "ENABLE_CRUX_EDUCATION() (0)"),
        ("gen/crux/components/tor/buildflags/buildflags.h", "ENABLE_TOR() (0)"),
        ("gen/crux/browser/crux_stats/buildflags.h", "ENABLE_CRUX_STATS_UPDATER() (0)"),
        ("gen/crux/components/web_discovery/buildflags/buildflags.h", "ENABLE_WEB_DISCOVERY() (0)"),
        ("gen/crux/components/ipfs/buildflags/buildflags.h", "DEPRECATE_IPFS() (1)"),
    ] {
        let header = out_dir.join(rel);
        if header.exists() {
            let text = std::fs::read_to_string(&header)
                .map_err(|e| format!("reading {rel}: {e}"))?;
            c.add(assert_in(expected, &text, rel));
        }
    }
    c.finish()
}

/// `crux-tools verify [-v]`
pub fn run(args: &[String]) -> Result<(), String> {
    let verbose = args.iter().any(|a| a == "-v" || a == "--verbose");
    let crux_root = root::find_crux_root()?;
    let src_root = crux_root
        .parent()
        .ok_or("crux root has no parent")?
        .to_path_buf();
    let ctx = Ctx { root: crux_root, src_root };

    type CheckFn = fn(&Ctx) -> Result<(), String>;
    let checks: [(&str, CheckFn); 13] = [
        ("crypto_and_ads_buildflags_disabled_and_asserted", crypto_and_ads),
        ("ai_feeds_and_services_buildflags_disabled_and_asserted", ai_feeds_and_services),
        ("telemetry_and_web3_disabled", telemetry_and_web3),
        ("sponsored_ntp_and_skus_disabled", sponsored_ntp_and_skus),
        ("clean_ui_defaults", clean_ui_defaults),
        ("keyboard_power_and_zen_chrome_defaults", keyboard_power_and_zen),
        ("bookmark_patch_tracked_in_crux_patches", bookmark_patch),
        ("crux_ui_strings_are_localized", ui_strings_localized),
        ("rebranding_and_toolchain_integrity", rebranding_and_toolchain),
        ("rebrand_did_not_touch_endpoints_or_licenses", rebrand_endpoints_licenses),
        ("upstream_name_only_names_external_things", upstream_name_only_external),
        ("tree_is_pruned_to_linux", tree_pruned_to_linux),
        ("generated_build_artifacts_if_present", generated_build_artifacts),
    ];

    let mut failures: Vec<String> = Vec::new();
    for (name, check) in checks {
        match check(&ctx) {
            Ok(()) => {
                if verbose {
                    println!("{name} ... ok");
                }
            }
            Err(e) => {
                if verbose {
                    println!("{name} ... FAIL");
                }
                failures.push(format!("FAIL {name}:\n  {e}"));
            }
        }
    }
    println!("----------------------------------------------------------------------");
    println!("Ran {} checks", checks.len());
    if failures.is_empty() {
        println!("OK");
        Ok(())
    } else {
        for f in &failures {
            eprintln!("{f}");
        }
        Err(String::new())
    }
}
