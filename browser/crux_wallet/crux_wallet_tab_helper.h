/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_TAB_HELPER_H_
#define CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_TAB_HELPER_H_

#include <memory>
#include <string>
#include <utility>

#include "base/gtest_prod_util.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "chrome/browser/ui/tabs/contents_observing_tab_feature.h"
#include "mojo/public/cpp/bindings/unique_receiver_set.h"
#include "ui/base/unowned_user_data/scoped_unowned_user_data.h"
#include "url/gurl.h"

static_assert(BUILDFLAG(ENABLE_CRUX_WALLET));

namespace views {
class Widget;
}  // namespace views

namespace content {
class BrowserContext;
class WebContents;

}  // namespace content

namespace tabs {
class TabInterface;
}  // namespace tabs

namespace crux_wallet {

class WalletBubbleManagerDelegate;

// Serves the wallet providers of a tab's frames. Owned by CruxTabFeatures.
class CruxWalletTabHelper : public tabs::ContentsObservingTabFeature {
 public:
  DECLARE_USER_DATA(CruxWalletTabHelper);

  static CruxWalletTabHelper* From(tabs::TabInterface* tab);

  explicit CruxWalletTabHelper(tabs::TabInterface& tab);
  ~CruxWalletTabHelper() override;

  static void BindEthereumProvider(
      content::RenderFrameHost* const frame_host,
      mojo::PendingReceiver<mojom::EthereumProvider> receiver);

  static void BindSolanaProvider(
      content::RenderFrameHost* const frame_host,
      mojo::PendingReceiver<mojom::SolanaProvider> receiver);

  static void BindCardanoProvider(
      content::RenderFrameHost* const frame_host,
      mojo::PendingReceiver<mojom::CardanoProvider> receiver);

  static void BindPolkadotProvider(
      content::RenderFrameHost* const frame_host,
      mojo::PendingReceiver<mojom::PolkadotProvider> receiver);

  // TODO(https://github.com/brave/brave-browser/issues/55073): split this tab
  // helper.
#if !BUILDFLAG(IS_ANDROID)
  void ShowBubble();
  void ShowApproveWalletBubble();
  void CloseBubble();
  bool IsShowingBubble();
  bool IsBubbleClosedForTesting();
  content::WebContents* GetBubbleWebContentsForTesting();
  views::Widget* GetBubbleWidgetForTesting();
  void SetShowBubbleCallbackForTesting(base::OnceClosure callback) {
    show_bubble_callback_for_testing_ = std::move(callback);
  }
  void SetSkipDelegateForTesting(bool skip) {
    skip_delegate_for_testing_ = skip;
  }
#endif

 private:
  FRIEND_TEST_ALL_PREFIXES(CruxWalletTabHelperUnitTest, GetApproveBubbleURL);

  // tabs::ContentsObservingTabFeature:
  void OnDiscardContents(tabs::TabInterface* tab,
                         content::WebContents* old_contents,
                         content::WebContents* new_contents) override;

#if !BUILDFLAG(IS_ANDROID)
  void ShowBubbleImpl(GURL url);
  GURL GetBubbleURL();
  base::OnceClosure show_bubble_callback_for_testing_;
  bool is_showing_bubble_for_testing_ = false;
  bool skip_delegate_for_testing_ = false;
  GURL GetApproveBubbleURL();
  std::unique_ptr<WalletBubbleManagerDelegate> wallet_bubble_manager_delegate_;
#endif

  mojo::UniqueReceiverSet<mojom::EthereumProvider> ethereum_provider_receivers_;
  mojo::UniqueReceiverSet<mojom::SolanaProvider> solana_provider_receivers_;
  mojo::UniqueReceiverSet<mojom::CardanoProvider> cardano_provider_receivers_;
  mojo::UniqueReceiverSet<mojom::PolkadotProvider> polkadot_provider_receivers_;

  ui::ScopedUnownedUserData<CruxWalletTabHelper> scoped_unowned_user_data_;
};

}  // namespace crux_wallet

#endif  // CRUX_BROWSER_CRUX_WALLET_CRUX_WALLET_TAB_HELPER_H_
