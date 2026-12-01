/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_ACCOUNT_CRUX_ACCOUNT_DIALOG_MODE_HOLDER_H_
#define CRUX_BROWSER_CRUX_ACCOUNT_CRUX_ACCOUNT_DIALOG_MODE_HOLDER_H_

#include "crux/components/crux_account/mojom/crux_account.mojom.h"
#include "content/public/browser/web_contents_user_data.h"

namespace content {
class WebContents;
}  // namespace content

namespace crux_account {

// WebContentsUserData that holds onto the dialog mode the crux://account WebUI
// page was opened in. Set by the host surface that opens the page, before the
// page is loaded; read back when the page asks via
// `mojom::DialogController::GetDialogMode()`.
class CruxAccountDialogModeHolder
    : public content::WebContentsUserData<CruxAccountDialogModeHolder> {
 public:
  CruxAccountDialogModeHolder(const CruxAccountDialogModeHolder&) = delete;
  CruxAccountDialogModeHolder& operator=(const CruxAccountDialogModeHolder&) =
      delete;

  ~CruxAccountDialogModeHolder() override;

  // Replaces any dialog mode already set on `web_contents`.
  static void SetDialogMode(content::WebContents& web_contents,
                            mojom::DialogMode dialog_mode);

  // Returns `kDefault` if no dialog mode was set.
  static mojom::DialogMode GetDialogMode(content::WebContents& web_contents);

 private:
  friend class content::WebContentsUserData<CruxAccountDialogModeHolder>;

  CruxAccountDialogModeHolder(content::WebContents* web_contents,
                               mojom::DialogMode dialog_mode);

  const mojom::DialogMode dialog_mode_;

  WEB_CONTENTS_USER_DATA_KEY_DECL();
};

}  // namespace crux_account

#endif  // CRUX_BROWSER_CRUX_ACCOUNT_CRUX_ACCOUNT_DIALOG_MODE_HOLDER_H_
