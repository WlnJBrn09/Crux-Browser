/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include <memory>

#include "base/check_deref.h"
#include "base/memory/weak_ptr.h"
#include "crux/browser/crux_account/crux_account_dialog_mode_holder.h"
#include "crux/browser/ui/crux_account/crux_account_dialog_opener.h"
#include "crux/components/constants/webui_url_constants.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/webui/constrained_web_dialog_ui.h"
#include "content/public/browser/web_contents.h"
#include "content/public/browser/web_contents_user_data.h"
#include "ui/compositor/layer.h"
#include "ui/gfx/geometry/rounded_corners_f.h"
#include "ui/gfx/geometry/size.h"
#include "ui/views/widget/widget.h"
#include "ui/web_dialogs/web_dialog_delegate.h"
#include "url/gurl.h"

namespace crux_account {

namespace {

constexpr float kDialogBorderRadius = 16;
constexpr int kDialogWidth = 500;
constexpr gfx::Size kDialogMinSize(kDialogWidth, 300);
constexpr gfx::Size kDialogMaxSize(kDialogWidth, 800);

// Tracks whether a Crux Account dialog is open for a WebContents.
// This prevents multiple dialogs from being created via rapid clicks.
class CruxAccountDialogTracker
    : public content::WebContentsUserData<CruxAccountDialogTracker> {
 public:
  ~CruxAccountDialogTracker() override = default;

 private:
  friend class content::WebContentsUserData<CruxAccountDialogTracker>;

  explicit CruxAccountDialogTracker(content::WebContents* web_contents)
      : content::WebContentsUserData<CruxAccountDialogTracker>(*web_contents) {
  }

  WEB_CONTENTS_USER_DATA_KEY_DECL();
};

WEB_CONTENTS_USER_DATA_KEY_IMPL(CruxAccountDialogTracker);

class CruxAccountDialogDelegate : public ui::WebDialogDelegate {
 public:
  explicit CruxAccountDialogDelegate(content::WebContents* web_contents)
      : web_contents_(CHECK_DEREF(web_contents).GetWeakPtr()) {
    CruxAccountDialogTracker::CreateForWebContents(web_contents);

    set_delete_on_close(false);
    set_dialog_content_url(GURL(kCruxAccountURL));
    set_show_dialog_title(false);
  }

  ~CruxAccountDialogDelegate() override {
    if (web_contents_) {
      web_contents_->RemoveUserData(CruxAccountDialogTracker::UserDataKey());
    }
  }

 private:
  base::WeakPtr<content::WebContents> web_contents_;
};

}  // namespace

void OpenCruxAccountDialog(content::WebContents& web_contents,
                            mojom::DialogMode dialog_mode) {
  if (CruxAccountDialogTracker::FromWebContents(&web_contents)) {
    return;
  }

  auto& delegate = CHECK_DEREF(ShowConstrainedWebDialogWithAutoResize(
      Profile::FromBrowserContext(web_contents.GetBrowserContext()),
      std::make_unique<CruxAccountDialogDelegate>(&web_contents),
      &web_contents, kDialogMinSize, kDialogMaxSize));

  // On the dialog's own `WebContents` - the one that hosts crux://account,
  // not the opener's.
  CruxAccountDialogModeHolder::SetDialogMode(
      CHECK_DEREF(delegate.GetWebContents()), dialog_mode);

  auto* widget =
      views::Widget::GetWidgetForNativeWindow(delegate.GetNativeDialog());
  if (!widget) {
    return;
  }

  if (auto* layer = widget->GetLayer()) {
    layer->SetRoundedCornerRadius(gfx::RoundedCornersF(kDialogBorderRadius));
  }
}

}  // namespace crux_account
