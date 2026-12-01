/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ACCOUNT_CRUX_ACCOUNT_ENCRYPTION_H_
#define CRUX_COMPONENTS_CRUX_ACCOUNT_CRUX_ACCOUNT_ENCRYPTION_H_

#include <string>

#include "base/functional/callback.h"
#include "base/memory/raw_ref.h"
#include "components/os_crypt/async/common/encryptor.h"

namespace crux_account {

// Encrypts/decrypts Crux Account data via `os_crypt_async::Encryptor`, with
// base64-encoded ciphertext so values can safely round-trip through prefs/JSON.
// The encryptor is held by `raw_ref` and must outlive this instance.
// `SetOSCryptCallbacksForTesting()` allows tests to stub the underlying
// OSCrypt primitives directly, e.g. to inject failures.
class CruxAccountEncryption {
 public:
  using OSCryptCallback =
      base::RepeatingCallback<bool(const std::string&, std::string*)>;

  static void SetOSCryptCallbacksForTesting(OSCryptCallback encrypt_callback,
                                            OSCryptCallback decrypt_callback);

  explicit CruxAccountEncryption(const os_crypt_async::Encryptor& encryptor);

  CruxAccountEncryption(const CruxAccountEncryption&) = delete;
  CruxAccountEncryption& operator=(const CruxAccountEncryption&) = delete;

  std::string Encrypt(const std::string& plain_text) const;
  std::string Decrypt(const std::string& base64) const;

 private:
  static OSCryptCallback& EncryptCallbackForTesting();
  static OSCryptCallback& DecryptCallbackForTesting();

  const raw_ref<const os_crypt_async::Encryptor> encryptor_;
};

}  // namespace crux_account

#endif  // CRUX_COMPONENTS_CRUX_ACCOUNT_CRUX_ACCOUNT_ENCRYPTION_H_
