// Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.
#include "crux/browser/autofill/personal_details.h"

#include "base/base64.h"
#include "base/json/json_reader.h"
#include "base/json/json_writer.h"
#include "base/strings/strcat.h"
#include "base/strings/string_number_conversions.h"
#include "base/strings/string_split.h"
#include "base/strings/utf_string_conversions.h"
#include "base/time/time.h"
#include "components/os_crypt/async/common/encryptor.h"
#include "components/prefs/pref_service.h"
#include "crux/components/constants/pref_names.h"

namespace crux {
namespace {
bool ValidDetails(const base::DictValue& details) {
  if (details.size() > 11) {
    return false;
  }
  for (const auto [key, value] : details) {
    if (!value.is_string() || value.GetString().size() > 4096) {
      return false;
    }
  }
  const auto* date = details.FindString("dob");
  if (!date || date->empty()) {
    return true;
  }
  const auto parts = base::SplitString(*date, "-", base::KEEP_WHITESPACE,
                                       base::SPLIT_WANT_ALL);
  if (parts.size() != 3 || date->size() != 10) {
    return false;
  }
  base::Time::Exploded exploded{};
  if (!base::StringToInt(parts[0], &exploded.year) ||
      !base::StringToInt(parts[1], &exploded.month) ||
      !base::StringToInt(parts[2], &exploded.day_of_month)) {
    return false;
  }
  base::Time time;
  return base::Time::FromUTCExploded(exploded, &time);
}

constexpr char kFillScript[] = R"JS(function(data) {
  const split = value => (value || '').split(';').map(s => s.trim()).filter(Boolean);
  const phones = split(data.phones), emails = split(data.emails);
  const name = (data.name || '').trim().split(/\s+/);
  const date = (data.dob || '').split('-');
  const values = {name:data.name, 'given-name':name[0],
    'family-name':name.length > 1 ? name.at(-1) : '',
    'additional-name':name.length > 2 ? name.slice(1,-1).join(' ') : '',
    'street-address':[data.address1,data.address2].filter(Boolean).join('\n'),
    'address-line1':data.address1, 'address-line2':data.address2,
    'address-level2':data.city, 'address-level1':data.region,
    'postal-code':data.postal, country:data.country, 'country-name':data.country,
    bday:data.dob, 'bday-year':date[0], 'bday-month':date[1], 'bday-day':date[2]};
  const root = document.activeElement?.closest('form') || document;
  let phone = 0, email = 0;
  for (const field of root.querySelectorAll('input, textarea, select')) {
    if (field.disabled || field.readOnly || field.type === 'password' ||
        field.type === 'hidden' || !field.checkVisibility({checkOpacity:true, checkVisibilityCSS:true}) || field.value ||
        field.autocomplete === 'off') continue;
    const token = (field.autocomplete || '').trim().split(/\s+/).at(-1);
    // Credentials and one-time codes remain with the password manager.
    if (['username','current-password','new-password','one-time-code'].includes(token)) continue;
    let value = values[token];
    if (token === 'tel' || field.type === 'tel') value = phones[Math.min(phone++, phones.length - 1)];
    if (token === 'email' || field.type === 'email') value = emails[Math.min(email++, emails.length - 1)];
    if (!value) continue;
    if (field instanceof HTMLSelectElement) {
      const option = [...field.options].find(o => o.value.toLowerCase() === value.toLowerCase() ||
          o.text.toLowerCase() === value.toLowerCase() ||
          (/^bday-(day|month)$/.test(token) && Number(o.value) === Number(value)));
      if (!option) continue;
      value = option.value;
    }
    const proto = field instanceof HTMLSelectElement ? HTMLSelectElement.prototype :
        field instanceof HTMLTextAreaElement ? HTMLTextAreaElement.prototype : HTMLInputElement.prototype;
    Object.getOwnPropertyDescriptor(proto, 'value').set.call(field, value);
    field.dispatchEvent(new Event('input', {bubbles:true}));
    field.dispatchEvent(new Event('change', {bubbles:true}));
  }
})JS";
}  // namespace

std::optional<base::DictValue> LoadPersonalDetails(
    const PrefService& prefs,
    const os_crypt_async::Encryptor& encryptor) {
  const auto& encoded = prefs.GetString(kLocalAutofillDetails);
  if (encoded.empty()) {
    return base::DictValue();
  }
  std::string encrypted, plaintext;
  if (!base::Base64Decode(encoded, &encrypted) ||
      !encryptor.DecryptString(encrypted, &plaintext)) {
    return std::nullopt;
  }
  auto details = base::JSONReader::ReadDict(plaintext, base::JSON_PARSE_RFC);
  if (!details || !ValidDetails(*details)) {
    return std::nullopt;
  }
  return details;
}

bool SavePersonalDetails(PrefService& prefs,
                         const os_crypt_async::Encryptor& encryptor,
                         const base::DictValue& details) {
  if (!encryptor.IsEncryptionAvailable() || !ValidDetails(details)) {
    return false;
  }
  auto json = base::WriteJson(details);
  std::string encrypted;
  if (!json || !encryptor.EncryptString(*json, &encrypted)) {
    return false;
  }
  prefs.SetString(kLocalAutofillDetails, base::Base64Encode(encrypted));
  return true;
}

std::u16string PersonalDetailsFillScript(const base::DictValue& details) {
  return base::UTF8ToUTF16(base::StrCat(
      {"(", kFillScript, ")(", base::WriteJson(details).value_or("{}"), ");"}));
}
}  // namespace crux
