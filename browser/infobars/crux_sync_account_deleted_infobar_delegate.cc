/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/infobars/crux_sync_account_deleted_infobar_delegate.h"

#include <memory>
#include <utility>

#include "base/memory/ptr_util.h"
#include "crux/browser/ui/views/infobars/crux_sync_account_deleted_infobar.h"
#include "crux/components/crux_sync/crux_sync_prefs.h"
#include "crux/components/constants/webui_url_constants.h"
#include "crux/grit/crux_generated_resources.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/chrome_pages.h"
#include "components/infobars/content/content_infobar_manager.h"
#include "components/infobars/core/infobar.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/base/mojom/window_open_disposition.mojom.h"
#include "ui/views/vector_icons.h"

// static
void CruxSyncAccountDeletedInfoBarDelegate::Create(
    content::WebContents* active_web_contents,
    Profile* profile) {
  crux_sync::Prefs crux_sync_prefs(profile->GetPrefs());
  const bool notification_pending =
      crux_sync_prefs.IsSyncAccountDeletedNoticePending();
  if (!notification_pending) {
    return;
  }

  // If we already are on crux://settings/cruxSync/setup page, don't show
  // informer
  if (!active_web_contents || active_web_contents->GetURL() ==
                                  chrome::GetSettingsUrl(kCruxSyncSetupPath)) {
    return;
  }

  infobars::ContentInfoBarManager* infobar_manager =
      infobars::ContentInfoBarManager::FromWebContents(active_web_contents);

  if (!infobar_manager) {
    return;
  }

  infobar_manager->AddInfoBar(std::make_unique<CruxSyncAccountDeletedInfoBar>(
      base::WrapUnique<CruxConfirmInfoBarDelegate>(
          new CruxSyncAccountDeletedInfoBarDelegate(profile))));
}

// Start class impl
CruxSyncAccountDeletedInfoBarDelegate::CruxSyncAccountDeletedInfoBarDelegate(
    Profile* profile)
    : profile_(profile) {}

CruxSyncAccountDeletedInfoBarDelegate::
    ~CruxSyncAccountDeletedInfoBarDelegate() {}

infobars::InfoBarDelegate::InfoBarIdentifier
CruxSyncAccountDeletedInfoBarDelegate::GetIdentifier() const {
  return CRUX_SYNC_ACCOUNT_DELETED_INFOBAR;
}

const gfx::VectorIcon& CruxSyncAccountDeletedInfoBarDelegate::GetVectorIcon()
    const {
  return views::kInfoOldIcon;
}

bool CruxSyncAccountDeletedInfoBarDelegate::ShouldExpire(
    const NavigationDetails& details) const {
  return false;
}

void CruxSyncAccountDeletedInfoBarDelegate::InfoBarDismissed() {
  crux_sync::Prefs crux_sync_prefs(profile_->GetPrefs());
  crux_sync_prefs.SetSyncAccountDeletedNoticePending(false);
}

std::u16string CruxSyncAccountDeletedInfoBarDelegate::GetMessageText() const {
  // The replacement with empty string here is required to eat placeholder $1
  // in grit string resource. And it's impossible to have empty placeholder
  // <ph name="NAME"></ph>, grit compiler gives error. Placeholder is required
  // to explane translation team that message string and link text are part of
  // the same sentense.
  return l10n_util::GetStringFUTF16(
      IDS_CRUX_SYNC_ACCOUNT_DELETED_INFOBAR_MESSAGE, u"");
}

int CruxSyncAccountDeletedInfoBarDelegate::GetButtons() const {
  return BUTTON_OK;
}

std::u16string CruxSyncAccountDeletedInfoBarDelegate::GetButtonLabel(
    InfoBarButton button) const {
  return l10n_util::GetStringUTF16(
      IDS_CRUX_SYNC_ACCOUNT_DELETED_INFOBAR_BUTTON);
}

std::u16string CruxSyncAccountDeletedInfoBarDelegate::GetLinkText() const {
  // See comment at |CruxSyncAccountDeletedInfoBarDelegate::GetMessageText|
  // above for empty substitution
  return l10n_util::GetStringFUTF16(
      IDS_CRUX_SYNC_ACCOUNT_DELETED_INFOBAR_LINK_TEXT, u"");
}

GURL CruxSyncAccountDeletedInfoBarDelegate::GetLinkURL() const {
  return chrome::GetSettingsUrl(kCruxSyncSetupPath);
}

bool CruxSyncAccountDeletedInfoBarDelegate::Accept() {
  crux_sync::Prefs crux_sync_prefs(profile_->GetPrefs());
  crux_sync_prefs.SetSyncAccountDeletedNoticePending(false);
  return true;
}

bool CruxSyncAccountDeletedInfoBarDelegate::LinkClicked(
    ui::mojom::WindowOpenDisposition disposition) {
  crux_sync::Prefs crux_sync_prefs(profile_->GetPrefs());
  crux_sync_prefs.SetSyncAccountDeletedNoticePending(false);
  InfoBarDelegate::LinkClicked(disposition);
  return true;
}

bool CruxSyncAccountDeletedInfoBarDelegate::IsCloseable() const {
  return false;
}
