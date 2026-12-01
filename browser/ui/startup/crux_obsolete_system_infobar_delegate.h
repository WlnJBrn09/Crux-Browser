/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_STARTUP_CRUX_OBSOLETE_SYSTEM_INFOBAR_DELEGATE_H_
#define CRUX_BROWSER_UI_STARTUP_CRUX_OBSOLETE_SYSTEM_INFOBAR_DELEGATE_H_

#include <string>

#include "base/memory/weak_ptr.h"
#include "crux/components/infobars/core/crux_confirm_infobar_delegate.h"

namespace infobars {
class ContentInfoBarManager;
}  // namespace infobars

class CruxObsoleteSystemInfoBarDelegate : public CruxConfirmInfoBarDelegate {
 public:
  static void Create(infobars::ContentInfoBarManager* infobar_manager);

  CruxObsoleteSystemInfoBarDelegate(
      const CruxObsoleteSystemInfoBarDelegate&) = delete;
  CruxObsoleteSystemInfoBarDelegate& operator=(
      const CruxObsoleteSystemInfoBarDelegate&) = delete;

 private:
  CruxObsoleteSystemInfoBarDelegate();
  ~CruxObsoleteSystemInfoBarDelegate() override;

  // CruxConfirmInfoBarDelegate overrides:
  bool HasCheckbox() const override;
  std::u16string GetCheckboxText() const override;
  void SetCheckboxChecked(bool checked) override;
  bool InterceptClosing() override;
  infobars::InfoBarDelegate::InfoBarIdentifier GetIdentifier() const override;
  std::u16string GetLinkText() const override;
  GURL GetLinkURL() const override;
  std::u16string GetMessageText() const override;
  int GetButtons() const override;
  bool ShouldExpire(const NavigationDetails& details) const override;

  void OnConfirmDialogClosing(bool suppress);

  bool launch_confirmation_dialog_ = false;

  base::WeakPtrFactory<CruxObsoleteSystemInfoBarDelegate> weak_factory_{this};
};

#endif  // CRUX_BROWSER_UI_STARTUP_CRUX_OBSOLETE_SYSTEM_INFOBAR_DELEGATE_H_
