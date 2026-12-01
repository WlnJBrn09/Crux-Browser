/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_CRUX_TOOLTIPS_CRUX_TOOLTIP_H_
#define CRUX_BROWSER_UI_CRUX_TOOLTIPS_CRUX_TOOLTIP_H_

#include <string>
#include <utility>

#include "base/check.h"
#include "base/memory/weak_ptr.h"
#include "crux/browser/ui/crux_tooltips/crux_tooltip_attributes.h"
#include "crux/browser/ui/crux_tooltips/crux_tooltip_delegate.h"

namespace crux_tooltips {

class CruxTooltip {
 public:
  // Create a new tooltip with an |id| and |attributes|.  |delegate|
  // will influence the behaviour of this tooltip and receives events
  // on its behalf. The delegate may be omitted
  CruxTooltip(const std::string& id,
               const CruxTooltipAttributes& attributes,
               base::WeakPtr<CruxTooltipDelegate> delegate);
  virtual ~CruxTooltip();

  CruxTooltip(const CruxTooltip&) = delete;
  CruxTooltip& operator=(const CruxTooltip&) = delete;

  const std::string& id() const { return id_; }

  const CruxTooltipAttributes& attributes() const { return attributes_; }
  void set_attributes(const CruxTooltipAttributes& attributes) {
    attributes_ = attributes;
  }

  std::u16string accessible_name() const;

  CruxTooltipDelegate* delegate() const { return delegate_.get(); }

  void set_delegate(base::WeakPtr<CruxTooltipDelegate> delegate) {
    DCHECK(!delegate_);
    delegate_ = std::move(delegate);
  }

  virtual void PerformOkButtonAction() {}
  virtual void PerformCancelButtonAction() {}

 protected:
  std::string id_;
  CruxTooltipAttributes attributes_;

 private:
  base::WeakPtr<CruxTooltipDelegate> delegate_;
};

}  // namespace crux_tooltips

#endif  // CRUX_BROWSER_UI_CRUX_TOOLTIPS_CRUX_TOOLTIP_H_
