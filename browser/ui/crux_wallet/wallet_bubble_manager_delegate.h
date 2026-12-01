/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_CRUX_WALLET_WALLET_BUBBLE_MANAGER_DELEGATE_H_
#define CRUX_BROWSER_UI_CRUX_WALLET_WALLET_BUBBLE_MANAGER_DELEGATE_H_

#include <memory>

class GURL;

namespace content {
class WebContents;
}  // namespace content

namespace views {
class Widget;
}  // namespace views

namespace crux_wallet {

class WalletBubbleManagerDelegate {
 public:
  // Creates a bubble delegate, or returns nullptr if wallet is not allowed
  // for the context.
  static std::unique_ptr<WalletBubbleManagerDelegate> MaybeCreate(
      content::WebContents* web_contents,
      const GURL& webui_url);

  WalletBubbleManagerDelegate(const WalletBubbleManagerDelegate&) = delete;
  WalletBubbleManagerDelegate& operator=(const WalletBubbleManagerDelegate&) =
      delete;

  virtual ~WalletBubbleManagerDelegate() = default;

  virtual void ShowBubble() = 0;
  virtual void CloseBubble() = 0;
  virtual bool IsShowingBubble() = 0;
  virtual bool IsBubbleClosedForTesting() = 0;
  virtual content::WebContents* GetWebContentsForTesting() = 0;
  virtual views::Widget* GetBubbleWidgetForTesting() = 0;

 protected:
  WalletBubbleManagerDelegate() = default;
};

}  // namespace crux_wallet

#endif  // CRUX_BROWSER_UI_CRUX_WALLET_WALLET_BUBBLE_MANAGER_DELEGATE_H_
