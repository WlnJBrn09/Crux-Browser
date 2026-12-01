/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/crux_origin/crux_origin_startup_view.h"

#include <utility>

#include "base/command_line.h"
#include "base/files/file_path.h"
#include "base/files/file_util.h"
#include "base/functional/bind.h"
#include "base/json/json_reader.h"
#include "base/path_service.h"
#include "base/strings/strcat.h"
#include "base/task/sequenced_task_runner.h"
#include "base/task/thread_pool.h"
#include "crux/crux_domains/service_domains.h"
#include "crux/browser/ui/webui/crux_origin_startup/crux_origin_startup_ui.h"
#include "crux/components/crux_origin/pref_names.h"
#include "crux/components/skus/browser/pref_names.h"
#include "build/build_config.h"
#include "chrome/browser/profiles/keep_alive/profile_keep_alive_types.h"
#include "chrome/browser/profiles/keep_alive/scoped_profile_keep_alive.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/common/chrome_constants.h"
#include "chrome/common/chrome_paths.h"
#include "chrome/grit/chrome_unscaled_resources.h"
#include "components/grit/crux_components_strings.h"
#include "components/keep_alive_registry/keep_alive_types.h"
#include "components/keep_alive_registry/scoped_keep_alive.h"
#include "components/prefs/pref_service.h"
#include "content/public/browser/render_frame_host.h"
#include "content/public/browser/web_contents.h"
#include "content/public/browser/web_ui.h"
#include "content/public/common/content_switches.h"
#include "ui/base/mojom/window_open_disposition.mojom.h"
#include "ui/base/resource/resource_bundle.h"
#include "ui/gfx/geometry/size.h"
#include "ui/views/controls/webview/webview.h"
#include "ui/views/widget/widget.h"
#include "url/gurl.h"
#include "url/url_constants.h"

#if BUILDFLAG(IS_LINUX)
#include "crux/components/crux_origin/switches.h"
#endif

namespace {

constexpr int kDialogWidth = 540;
#if BUILDFLAG(IS_LINUX)
constexpr int kDialogHeight = 600;
#else
constexpr int kDialogHeight = 500;
#endif

CruxOriginStartupView* g_startup_view = nullptr;
std::optional<bool> g_should_show_dialog_override;

bool HasOriginSkuCredentials(PrefService* local_state) {
  const auto& skus_state = local_state->GetDict(skus::prefs::kSkusState);
  for (const auto [env_key, env_value] : skus_state) {
    if (!env_value.is_string()) {
      continue;
    }
    auto parsed =
        base::JSONReader::ReadDict(env_value.GetString(), base::JSON_PARSE_RFC);
    if (!parsed) {
      continue;
    }
    const auto* credentials = parsed->FindDict("credentials");
    if (!credentials) {
      continue;
    }
    const auto* items = credentials->FindDict("items");
    if (items && !items->empty()) {
      return true;
    }
  }
  return false;
}

}  // namespace

// static
bool CruxOriginStartupView::ShouldShowDialog(PrefService* local_state) {
  if (g_should_show_dialog_override.has_value()) {
    return *g_should_show_dialog_override;
  }

  // Skip the dialog when running under test infrastructure.
  if (base::CommandLine::ForCurrentProcess()->HasSwitch(switches::kTestType)) {
    return false;
  }

#if BUILDFLAG(IS_LINUX)
  if (base::CommandLine::ForCurrentProcess()->HasSwitch(
          crux_origin::switches::kSkipOriginStartupDialog)) {
    // Persist acceptance so future launches without the switch also skip
    // the dialog.
    local_state->SetBoolean(crux_origin::kOriginFreeTierAccepted, true);
  }
  if (local_state->GetBoolean(crux_origin::kOriginFreeTierAccepted)) {
    return false;
  }
#endif

  return !local_state->GetBoolean(crux_origin::kOriginPurchaseValidated) ||
         !HasOriginSkuCredentials(local_state);
}

// static
void CruxOriginStartupView::SetShouldShowDialogForTesting(  // IN-TEST
    std::optional<bool> override) {
  g_should_show_dialog_override = override;
}

// static
void CruxOriginStartupView::Show(base::OnceClosure on_complete,
                                  std::unique_ptr<Delegate> delegate) {
  if (g_startup_view) {
    return;
  }
  g_startup_view =
      new CruxOriginStartupView(std::move(on_complete), std::move(delegate));
  g_startup_view->Display();
}

// static
void CruxOriginStartupView::Hide() {
  if (g_startup_view && g_startup_view->GetWidget()) {
    g_startup_view->GetWidget()->Close();
  }
}

// static
bool CruxOriginStartupView::IsShowing() {
  return g_startup_view != nullptr;
}

// static
void CruxOriginStartupView::ValidateForTesting() {  // IN-TEST
  if (g_startup_view && g_startup_view->GetWidget()) {
    g_startup_view->CloseAndProceed();
  }
}

CruxOriginStartupView::CruxOriginStartupView(
    base::OnceClosure on_complete,
    std::unique_ptr<Delegate> delegate)
    : keep_alive_(
          std::make_unique<ScopedKeepAlive>(KeepAliveOrigin::USER_MANAGER_VIEW,
                                            KeepAliveRestartOption::DISABLED)),
      delegate_(std::move(delegate)),
      on_complete_(std::move(on_complete)) {
  SetHasWindowSizeControls(true);
  SetTitle(IDS_CRUX_ORIGIN_STARTUP_TITLE);
}

CruxOriginStartupView::~CruxOriginStartupView() {
  if (g_startup_view == this) {
    g_startup_view = nullptr;
  }
}

void CruxOriginStartupView::Display() {
  // Load both the system profile (for WebUI) and the default user profile
  // (for SKU service, which requires a regular profile).
  delegate_->CreateSystemProfile(
      base::BindOnce(&CruxOriginStartupView::OnSystemProfileCreated,
                     weak_ptr_factory_.GetWeakPtr()));
  delegate_->CreateDefaultProfile(
      base::BindOnce(&CruxOriginStartupView::OnDefaultProfileCreated,
                     weak_ptr_factory_.GetWeakPtr()));
}

void CruxOriginStartupView::OnSystemProfileCreated(Profile* profile) {
  if (!profile) {
    // If profile creation fails, proceed without the dialog.
    if (on_complete_) {
      validated_ = true;
      std::move(on_complete_).Run();
    }
    return;
  }
  system_profile_ = profile;
  MaybeInit();
}

void CruxOriginStartupView::OnDefaultProfileCreated(Profile* profile) {
  // Store the default profile for SKU operations. If it fails, we'll
  // still show the dialog but SKU operations will report an error.
  default_profile_ = profile;
  MaybeInit();
}

void CruxOriginStartupView::MaybeInit() {
  // Wait until both profile callbacks have fired. Using a manual counter
  // instead of base::BarrierClosure because OnSystemProfileCreated has an
  // early-exit path that bypasses Init() entirely on failure.
  ++profiles_loaded_count_;
  if (profiles_loaded_count_ < 2) {
    return;
  }
  if (!default_profile_) {
    return;
  }
  Init(default_profile_.get());
}

void CruxOriginStartupView::Init(Profile* profile) {
  profile_keep_alive_ = std::make_unique<ScopedProfileKeepAlive>(
      profile->GetOriginalProfile(),
      ProfileKeepAliveOrigin::kProfilePickerView);

  web_view_ = std::make_unique<views::WebView>(profile);

  // Sets the widget's minimum size to match the initial dialog dimensions, so
  // users cannot resize below the designed layout. View::GetMinimumSize()
  // defaults to GetPreferredSize() when no layout manager is set.
  web_view_->SetPreferredSize(gfx::Size(kDialogWidth, kDialogHeight));

  // GetWebContents() creates the WebContents if it doesn't already exist.
  web_view_->GetWebContents()->SetDelegate(this);
  Observe(web_view_->web_contents());
  web_view_->LoadInitialURL(GURL(kCruxOriginStartupURL));

  views::Widget::InitParams params(
      views::Widget::InitParams::CLIENT_OWNS_WIDGET,
      views::Widget::InitParams::TYPE_WINDOW);
  params.delegate = this;
#if BUILDFLAG(IS_LINUX)
  // Without these, the dialog's window has no WM_CLASS / app_id, so the Linux
  // window manager can't match it to the Crux .desktop file and falls back to
  // a generic icon in the taskbar. Mirrors ProfilePickerWidget. Routed through
  // the delegate so this source set doesn't need to depend on //chrome/browser
  // (which would create a dependency cycle).
  params.wm_class_name = delegate_->GetLinuxWMClassName();
  params.wm_class_class = delegate_->GetLinuxWMClassClass();
  params.wayland_app_id = params.wm_class_class;
#endif

  // Widget is freed in WidgetIsZombie() after the delegate is deleted.
  auto* widget = new views::Widget();
  widget->Init(std::move(params));
  widget->CenterWindow(gfx::Size(kDialogWidth, kDialogHeight));
  widget->Show();
}

views::View* CruxOriginStartupView::GetContentsView() {
  return web_view_.get();
}

bool CruxOriginStartupView::ShouldShowWindowIcon() const {
  return true;
}

ui::ImageModel CruxOriginStartupView::GetWindowAppIcon() {
  ui::ResourceBundle& rb = ui::ResourceBundle::GetSharedInstance();
  return ui::ImageModel::FromImageSkia(
      *rb.GetImageSkiaNamed(IDR_PRODUCT_LOGO_128));
}

ui::ImageModel CruxOriginStartupView::GetWindowIcon() {
  return GetWindowAppIcon();
}

void CruxOriginStartupView::WidgetIsZombie(views::Widget* widget) {
  // Chromium checks for Widget destruction after DeleteDelegate() returns, so
  // deleting the Widget here is safe. Delete ourselves first so that web_view_
  // removes itself from the RootView before the Widget tears it down.
  delete this;
  delete widget;
}

void CruxOriginStartupView::DOMContentLoaded(
    content::RenderFrameHost* render_frame_host) {
  // Only handle the main frame.
  if (render_frame_host != web_view_->web_contents()->GetPrimaryMainFrame()) {
    return;
  }
  SetupWebUICallbacks();
}

void CruxOriginStartupView::SetupWebUICallbacks() {
  auto* web_ui = web_view_->web_contents()->GetWebUI();
  if (!web_ui) {
    return;
  }

  auto* controller = web_ui->GetController()->GetAs<CruxOriginStartupUI>();
  if (!controller) {
    return;
  }

  controller->SetCallbacks(
      default_profile_.get(),
      base::BindRepeating(&CruxOriginStartupView::OpenBuyWindow,
                          weak_ptr_factory_.GetWeakPtr()),
      base::BindOnce(&CruxOriginStartupView::CloseAndProceed,
                     weak_ptr_factory_.GetWeakPtr()));
}

void CruxOriginStartupView::OpenBuyWindow() {
  // STAGING for unofficial builds; official builds always resolve to prod.
  std::string url =
      base::StrCat({url::kHttpsScheme, url::kStandardSchemeSeparator,
                    crux_domains::GetServicesDomain(
                        "account", crux_domains::ServicesEnvironment::STAGING),
                    "/?intent=checkout&product=origin"});
  GURL gurl(url);
  if (gurl.is_valid() && delegate_) {
    delegate_->OpenExternal(gurl);
  }
}

void CruxOriginStartupView::CloseAndProceed() {
  validated_ = true;
  if (on_complete_) {
    std::move(on_complete_).Run();
  }
  GetWidget()->Close();
}

content::WebContents* CruxOriginStartupView::OpenURLFromTab(
    content::WebContents* source,
    const content::OpenURLParams& params,
    base::OnceCallback<void(content::NavigationHandle&)>
        navigation_handle_callback) {
  // Block all navigation away from the startup dialog.
  return nullptr;
}

content::WebContents* CruxOriginStartupView::AddNewContents(
    content::WebContents* source,
    std::unique_ptr<content::WebContents> new_contents,
    const GURL& target_url,
    ui::mojom::WindowOpenDisposition disposition,
    const blink::mojom::WindowFeatures& window_features,
    bool user_gesture,
    bool* was_blocked) {
  // Block all new windows/tabs from the startup dialog.
  if (was_blocked) {
    *was_blocked = true;
  }
  return nullptr;
}

bool CruxOriginStartupView::HandleContextMenu(
    content::RenderFrameHost& render_frame_host,
    const content::ContextMenuParams& params) {
  // Suppress context menus: the system profile does not initialize
  // several services (ex, TemplateURLService) that are required by context
  // menu. So the default context menu crashes.
  return true;
}

void CruxOriginStartupView::WindowClosing() {
  // Clear profile pointers before shutdown destroys the profiles.
  system_profile_ = nullptr;
  default_profile_ = nullptr;

  // Release keep alives asynchronously. Destroying them synchronously during
  // WindowClosing triggers re-entrancy: on Windows via BrowserProcessImpl::
  // Unpin -> EnumThreadWindows -> CloseNow, on Linux via similar close paths.
  // Posting ensures the widget is fully destroyed before the keep alives are
  // released. The keep alive release is posted before AttemptExit so the
  // registry allows shutdown.
  auto task_runner = base::SequencedTaskRunner::GetCurrentDefault();
  task_runner->PostTask(
      FROM_HERE,
      base::BindOnce([](std::unique_ptr<ScopedKeepAlive>,
                        std::unique_ptr<ScopedProfileKeepAlive>) {},
                     std::move(keep_alive_), std::move(profile_keep_alive_)));

  if (!validated_ && delegate_) {
    // Delete the first run sentinel that was created earlier in this process.
    // Without this, the sentinel makes first_run::IsChromeFirstRun() return
    // false on the next launch, so onboarding is skipped even though the user
    // never actually entered the browser. Deleting it ensures the next launch
    // (where the user enters a valid purchase ID) is treated as a fresh first
    // run. The delete is posted to a worker thread because file I/O is not
    // allowed on the UI thread, and AttemptExit is chained as the reply so it
    // runs after the deletion completes. Move delegate_ into the closure so it
    // outlives `this` (which is deleted in WidgetIsZombie right after
    // WindowClosing returns).
    base::FilePath sentinel_path =
        base::PathService::CheckedGet(chrome::DIR_USER_DATA)
            .Append(chrome::kFirstRunSentinel);
    base::ThreadPool::PostTaskAndReply(
        FROM_HERE, {base::MayBlock()},
        base::BindOnce(base::IgnoreResult(&base::DeleteFile),
                       std::move(sentinel_path)),
        base::BindOnce(
            [](std::unique_ptr<Delegate> delegate) { delegate->AttemptExit(); },
            std::move(delegate_)));
  }
}

bool CruxOriginStartupView::HandleKeyboardEvent(
    content::WebContents* source,
    const input::NativeWebKeyboardEvent& event) {
  return unhandled_keyboard_event_handler_.HandleKeyboardEvent(
      event, GetWidget()->GetFocusManager());
}
