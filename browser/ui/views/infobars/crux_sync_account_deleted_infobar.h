/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_INFOBARS_CRUX_SYNC_ACCOUNT_DELETED_INFOBAR_H_
#define CRUX_BROWSER_UI_VIEWS_INFOBARS_CRUX_SYNC_ACCOUNT_DELETED_INFOBAR_H_

#include <memory>

#include "crux/browser/ui/views/infobars/crux_confirm_infobar.h"

// Customized CruxConfirmInfoBar:
//   "Text _link_                     [ok_button]"
// cancel_button is not supported.
class CruxSyncAccountDeletedInfoBar : public CruxConfirmInfoBar {
 public:
  explicit CruxSyncAccountDeletedInfoBar(
      std::unique_ptr<CruxConfirmInfoBarDelegate> delegate);

  CruxSyncAccountDeletedInfoBar(const CruxSyncAccountDeletedInfoBar&) =
      delete;
  CruxSyncAccountDeletedInfoBar& operator=(
      const CruxSyncAccountDeletedInfoBar&) = delete;

  ~CruxSyncAccountDeletedInfoBar() override;

  // CruxConfirmInfoBar:
  void Layout(PassKey) override;
};

#endif  // CRUX_BROWSER_UI_VIEWS_INFOBARS_CRUX_SYNC_ACCOUNT_DELETED_INFOBAR_H_
