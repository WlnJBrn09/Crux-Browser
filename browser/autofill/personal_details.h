// Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.
#ifndef CRUX_BROWSER_AUTOFILL_PERSONAL_DETAILS_H_
#define CRUX_BROWSER_AUTOFILL_PERSONAL_DETAILS_H_

#include <optional>
#include <string>

#include "base/values.h"

class PrefService;
namespace os_crypt_async {
class Encryptor;
}

namespace crux {
std::optional<base::DictValue> LoadPersonalDetails(
    const PrefService& prefs,
    const os_crypt_async::Encryptor& encryptor);
bool SavePersonalDetails(PrefService& prefs,
                         const os_crypt_async::Encryptor& encryptor,
                         const base::DictValue& details);
std::u16string PersonalDetailsFillScript(const base::DictValue& details);
}  // namespace crux
#endif  // CRUX_BROWSER_AUTOFILL_PERSONAL_DETAILS_H_
