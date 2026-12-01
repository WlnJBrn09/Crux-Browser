/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/infobars/sync_cannot_run_infobar_delegate.h"

#include <memory>
#include <string>
#include <utility>

#include "base/check.h"
#include "base/check_op.h"
#include "base/memory/ptr_util.h"
#include "base/memory/raw_ptr.h"
#include "crux/browser/ui/crux_pages.h"
#include "crux/components/sync/service/crux_sync_service_impl.h"
#include "crux/grit/crux_generated_resources.h"
#include "chrome/browser/infobars/confirm_infobar_creation_allowlist.h"
#include "chrome/browser/infobars/confirm_infobar_creator.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/sync/sync_service_factory.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "components/infobars/content/content_infobar_manager.h"
#include "components/infobars/core/infobar.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/views/vector_icons.h"

using syncer::CruxSyncServiceImpl;

namespace {

CruxSyncServiceImpl* GetSyncService(Profile* profile) {
  return SyncServiceFactory::IsSyncAllowed(profile)
             ? static_cast<CruxSyncServiceImpl*>(
                   SyncServiceFactory::GetForProfile(profile))
             : nullptr;
}

}  // namespace

// static
void SyncCannotRunInfoBarDelegate::Create(
    infobars::ContentInfoBarManager* infobar_manager,
    BrowserWindowInterface* browser) {
  CruxSyncServiceImpl* crux_sync_service =
      GetSyncService(browser->GetProfile());
  if (!crux_sync_service || !crux_sync_service->has_encryptor()) {
    return;
  }

  if (crux_sync_service->GetSeed().has_value()) {
    return;
  }

  infobar_manager->AddInfoBar(CreateConfirmInfoBar(
      ConfirmInfoBarCreationAllowlist::GetPassKeyForMigration(),
      base::WrapUnique<ConfirmInfoBarDelegate>(
          new SyncCannotRunInfoBarDelegate(browser))));
}

// Start class impl
SyncCannotRunInfoBarDelegate::SyncCannotRunInfoBarDelegate(
    BrowserWindowInterface* browser)
    : browser_(browser) {}

SyncCannotRunInfoBarDelegate::~SyncCannotRunInfoBarDelegate() = default;

infobars::InfoBarDelegate::InfoBarIdentifier
SyncCannotRunInfoBarDelegate::GetIdentifier() const {
  return SYNC_CANNOT_RUN_INFOBAR;
}

const gfx::VectorIcon& SyncCannotRunInfoBarDelegate::GetVectorIcon() const {
  return views::kInfoOldIcon;
}

bool SyncCannotRunInfoBarDelegate::ShouldExpire(
    const NavigationDetails& details) const {
  return false;
}

void SyncCannotRunInfoBarDelegate::InfoBarDismissed() {
  // Small cross on right top was pressed
}

std::u16string SyncCannotRunInfoBarDelegate::GetMessageText() const {
  return l10n_util::GetStringUTF16(IDS_CRUX_SYNC_CANNOT_RUN_INFOBAR_MESSAGE);
}

int SyncCannotRunInfoBarDelegate::GetButtons() const {
  return BUTTON_OK | BUTTON_CANCEL;
}

std::u16string SyncCannotRunInfoBarDelegate::GetButtonLabel(
    InfoBarButton button) const {
  if (button == BUTTON_CANCEL) {
    return l10n_util::GetStringUTF16(
        IDS_CRUX_SYNC_CANNOT_RUN_INFOBAR_DONT_SHOW_BUTTON);
  }

  DCHECK(button == BUTTON_OK);

  return l10n_util::GetStringUTF16(
      IDS_CRUX_SYNC_CANNOT_RUN_INFOBAR_CHECK_DETAILS_BUTTON);
}

bool SyncCannotRunInfoBarDelegate::Accept() {
  // "Check details" button
  crux::ShowSync(browser_);
  return true;
}

bool SyncCannotRunInfoBarDelegate::Cancel() {
  // "Don't show again" button
  crux_sync::Prefs crux_sync_prefs(browser_->GetProfile()->GetPrefs());
  crux_sync_prefs.DismissFailedDecryptSeedNotice();
  return true;
}
