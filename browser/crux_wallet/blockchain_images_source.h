/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_WALLET_BLOCKCHAIN_IMAGES_SOURCE_H_
#define CRUX_BROWSER_CRUX_WALLET_BLOCKCHAIN_IMAGES_SOURCE_H_

#include <string>

#include "crux/components/crux_wallet/browser/blockchain_images_source_base.h"
#include "content/public/browser/url_data_source.h"

class Profile;

namespace crux_wallet {

// This serves background image data.
class BlockchainImagesSource : public content::URLDataSource,
                               public BlockchainImagesSourceBase {
 public:
  explicit BlockchainImagesSource(Profile* profile);

 private:
  // content::URLDataSource overrides:
  std::string GetSource() override;
  void StartDataRequest(const GURL& url,
                        const content::WebContents::Getter& wc_getter,
                        GotDataCallback callback) override;
  std::string GetMimeType(const GURL& url) override;
  bool AllowCaching() override;
};

}  // namespace crux_wallet

#endif  // CRUX_BROWSER_CRUX_WALLET_BLOCKCHAIN_IMAGES_SOURCE_H_
