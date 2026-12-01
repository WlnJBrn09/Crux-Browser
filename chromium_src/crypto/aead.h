/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_CHROMIUM_SRC_CRYPTO_AEAD_H_
#define CRUX_CHROMIUM_SRC_CRYPTO_AEAD_H_

// DO NOT use OverrideNonceLength, this can only be called from
// PasswordEncryptor::DecryptForImporter
#define NonceLength                    \
  OverrideNonceLength(size_t length) { \
    nonce_length_ = length;            \
    return length;                     \
  }                                    \
                                       \
 private:                              \
  size_t nonce_length_ = 0;            \
                                       \
 public:                               \
  size_t NonceLength

#include <crypto/aead.h>  // IWYU pragma: export

#undef NonceLength

#endif  // CRUX_CHROMIUM_SRC_CRYPTO_AEAD_H_
