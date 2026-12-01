/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/infobars/core/crux_confirm_infobar_delegate.h"

CruxConfirmInfoBarDelegate::CruxConfirmInfoBarDelegate() = default;
CruxConfirmInfoBarDelegate::~CruxConfirmInfoBarDelegate() = default;

bool CruxConfirmInfoBarDelegate::HasCheckbox() const {
  return false;
}

std::u16string CruxConfirmInfoBarDelegate::GetCheckboxText() const {
  return std::u16string();
}

void CruxConfirmInfoBarDelegate::SetCheckboxChecked(bool checked) {}

bool CruxConfirmInfoBarDelegate::InterceptClosing() {
  return false;
}

bool CruxConfirmInfoBarDelegate::ShouldSupportMultiLine() const {
  return false;
}

size_t CruxConfirmInfoBarDelegate::GetMaxLines() const {
  // Return 0 to indicate that there is no limit on the number of lines.
  return 0;
}
