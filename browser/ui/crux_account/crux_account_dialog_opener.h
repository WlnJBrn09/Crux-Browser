/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_CRUX_ACCOUNT_CRUX_ACCOUNT_DIALOG_OPENER_H_
#define CRUX_BROWSER_UI_CRUX_ACCOUNT_CRUX_ACCOUNT_DIALOG_OPENER_H_

#include "crux/components/crux_account/mojom/crux_account.mojom.h"

namespace content {
class WebContents;
}

namespace crux_account {

void OpenCruxAccountDialog(content::WebContents& web_contents,
                            mojom::DialogMode dialog_mode);

}  // namespace crux_account

#endif  // CRUX_BROWSER_UI_CRUX_ACCOUNT_CRUX_ACCOUNT_DIALOG_OPENER_H_
