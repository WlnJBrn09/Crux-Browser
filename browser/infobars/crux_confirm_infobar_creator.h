/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_INFOBARS_CRUX_CONFIRM_INFOBAR_CREATOR_H_
#define CRUX_BROWSER_INFOBARS_CRUX_CONFIRM_INFOBAR_CREATOR_H_

#include <memory>

class CruxConfirmInfoBarDelegate;

namespace infobars {
class InfoBar;
}  // namespace infobars

std::unique_ptr<infobars::InfoBar> CreateCruxConfirmInfoBar(
    std::unique_ptr<CruxConfirmInfoBarDelegate> delegate);

#endif  // CRUX_BROWSER_INFOBARS_CRUX_CONFIRM_INFOBAR_CREATOR_H_
