/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_NTP_BACKGROUND_NEW_TAB_TAKEOVER_INFOBAR_DELEGATE_H_
#define CRUX_BROWSER_NTP_BACKGROUND_NEW_TAB_TAKEOVER_INFOBAR_DELEGATE_H_

#include <string>

#include "base/memory/raw_ptr.h"
#include "crux/components/infobars/core/crux_confirm_infobar_delegate.h"
#include "components/infobars/core/infobar_delegate.h"
#include "ui/base/mojom/window_open_disposition.mojom-forward.h"

class PrefService;
class GURL;

namespace content {
class WebContents;
}  // namespace content

namespace ui {
class ImageModel;
}  // namespace ui

namespace ntp_background_images {

class NewTabTakeoverInfoBarDelegate : public CruxConfirmInfoBarDelegate {
 public:
  explicit NewTabTakeoverInfoBarDelegate(PrefService* prefs);

  NewTabTakeoverInfoBarDelegate(const NewTabTakeoverInfoBarDelegate&) = delete;
  NewTabTakeoverInfoBarDelegate& operator=(
      const NewTabTakeoverInfoBarDelegate&) = delete;

  ~NewTabTakeoverInfoBarDelegate() override;

  static void MaybeDisplayAndIncrementCounter(
      content::WebContents* web_contents,
      PrefService* prefs);

 private:
  // ConfirmInfoBarDelegate:
  infobars::InfoBarDelegate::InfoBarIdentifier GetIdentifier() const override;
  ui::ImageModel GetIcon() const override;
  std::u16string GetMessageText() const override;
  int GetButtons() const override;
  std::u16string GetLinkText() const override;
  GURL GetLinkURL() const override;
  bool LinkClicked(ui::mojom::WindowOpenDisposition disposition) override;
  void InfoBarDismissed() override;

  // CruxConfirmInfoBarDelegate:
  bool ShouldSupportMultiLine() const override;

 private:
  const raw_ptr<PrefService> prefs_;
};

}  // namespace ntp_background_images

#endif  // CRUX_BROWSER_NTP_BACKGROUND_NEW_TAB_TAKEOVER_INFOBAR_DELEGATE_H_
