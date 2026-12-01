/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_INFOBARS_CRUX_SYNC_ACCOUNT_DELETED_INFOBAR_DELEGATE_H_
#define CRUX_BROWSER_INFOBARS_CRUX_SYNC_ACCOUNT_DELETED_INFOBAR_DELEGATE_H_

#include "base/compiler_specific.h"
#include "base/memory/raw_ptr.h"
#include "crux/components/infobars/core/crux_confirm_infobar_delegate.h"
#include "ui/base/mojom/window_open_disposition.mojom-forward.h"

class Profile;

namespace content {
class WebContents;
}

// An infobar that is run with a string, "re-create account" link and a button.
class CruxSyncAccountDeletedInfoBarDelegate
    : public CruxConfirmInfoBarDelegate {
 public:
  CruxSyncAccountDeletedInfoBarDelegate(
      const CruxSyncAccountDeletedInfoBarDelegate&) = delete;
  CruxSyncAccountDeletedInfoBarDelegate& operator=(
      const CruxSyncAccountDeletedInfoBarDelegate&) = delete;

  static void Create(content::WebContents* active_web_contents,
                     Profile* profile);

 private:
  explicit CruxSyncAccountDeletedInfoBarDelegate(Profile* profile);
  ~CruxSyncAccountDeletedInfoBarDelegate() override;

  infobars::InfoBarDelegate::InfoBarIdentifier GetIdentifier() const override;
  const gfx::VectorIcon& GetVectorIcon() const override;
  bool ShouldExpire(const NavigationDetails& details) const override;
  void InfoBarDismissed() override;
  std::u16string GetMessageText() const override;
  int GetButtons() const override;
  GURL GetLinkURL() const override;
  std::u16string GetLinkText() const override;
  std::u16string GetButtonLabel(InfoBarButton button) const override;
  bool Accept() override;
  bool LinkClicked(ui::mojom::WindowOpenDisposition disposition) override;
  bool IsCloseable() const override;

  raw_ptr<Profile> profile_ = nullptr;
};

#endif  // CRUX_BROWSER_INFOBARS_CRUX_SYNC_ACCOUNT_DELETED_INFOBAR_DELEGATE_H_
