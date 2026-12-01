/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_INFOBARS_CORE_CRUX_CONFIRM_INFOBAR_DELEGATE_H_
#define CRUX_COMPONENTS_INFOBARS_CORE_CRUX_CONFIRM_INFOBAR_DELEGATE_H_

#include <cstddef>
#include <string>

#include "components/infobars/core/confirm_infobar_delegate.h"

class CruxConfirmInfoBarDelegate : public ConfirmInfoBarDelegate {
 public:
  CruxConfirmInfoBarDelegate(const CruxConfirmInfoBarDelegate&) = delete;
  CruxConfirmInfoBarDelegate& operator=(const CruxConfirmInfoBarDelegate&) =
      delete;
  ~CruxConfirmInfoBarDelegate() override;

  virtual bool HasCheckbox() const;
  virtual std::u16string GetCheckboxText() const;
  virtual void SetCheckboxChecked(bool checked);
  // Returns true when delegate wants to intercept closing.
  // Then closing will be cancelled and delegate should remove infobar
  // after doing something.
  virtual bool InterceptClosing();
  virtual bool ShouldSupportMultiLine() const;
  virtual size_t GetMaxLines() const;

 protected:
  CruxConfirmInfoBarDelegate();
};

#endif  // CRUX_COMPONENTS_INFOBARS_CORE_CRUX_CONFIRM_INFOBAR_DELEGATE_H_
