/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_EXTENSIONS_API_CRUX_TALK_API_H_
#define CRUX_BROWSER_EXTENSIONS_API_CRUX_TALK_API_H_

#include <map>
#include <string>

#include "extensions/browser/extension_function.h"

class Profile;

namespace extensions {
namespace api {

class CruxTalkIsSupportedFunction : public ExtensionFunction {
 public:
  DECLARE_EXTENSION_FUNCTION("cruxTalk.isSupported", UNKNOWN)

 protected:
  ~CruxTalkIsSupportedFunction() override {}
  ResponseAction Run() override;
};

}  // namespace api
}  // namespace extensions

#endif  // CRUX_BROWSER_EXTENSIONS_API_CRUX_TALK_API_H_
