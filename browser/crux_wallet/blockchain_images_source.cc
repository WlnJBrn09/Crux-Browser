/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_wallet/blockchain_images_source.h"

#include <utility>

#include "base/files/file_path.h"
#include "crux/components/crux_wallet/browser/blockchain_images_source_base.h"
#include "crux/components/crux_wallet/browser/crux_wallet_constants.h"
#include "chrome/browser/profiles/profile.h"
#include "content/public/browser/browser_thread.h"

namespace crux_wallet {

namespace {

base::FilePath GetBasePath(Profile* profile) {
  return profile->GetPath().DirName().AppendASCII(
      crux_wallet::kWalletBaseDirectory);
}

}  // namespace

BlockchainImagesSource::BlockchainImagesSource(Profile* profile)
    : BlockchainImagesSourceBase(GetBasePath(profile)) {}

std::string BlockchainImagesSource::GetSource() {
  return kImageSourceHost;
}

void BlockchainImagesSource::StartDataRequest(
    const GURL& url,
    const content::WebContents::Getter& wc_getter,
    GotDataCallback callback) {
  DCHECK_CURRENTLY_ON(content::BrowserThread::UI);
  const std::string path = URLDataSource::URLToRequestPath(url);
  StartDataRequestForPath(path, std::move(callback));
}

std::string BlockchainImagesSource::GetMimeType(const GURL& url) {
  return GetMimeTypeForPath(URLToRequestPath(url));
}

bool BlockchainImagesSource::AllowCaching() {
  return true;
}

}  // namespace crux_wallet
