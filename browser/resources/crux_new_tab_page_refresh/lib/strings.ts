/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import { getLocale } from '$web-common/locale'
import '$web-common/strings'

import {
  CruxNewsStrings,
  CruxNewTabPageStrings,
  CruxRewardsStrings,
  CruxOmniboxStrings,
} from 'gen/components/grit/crux_components_webui_strings'

declare global {
  interface Strings {
    CruxNewTabPageStrings: typeof CruxNewTabPageStrings
    CruxRewardsStrings: typeof CruxRewardsStrings
    CruxOmniboxStrings: typeof CruxOmniboxStrings
  }
}

export type StringKey =
  | CruxNewTabPageStrings
  | CruxNewsStrings
  | CruxRewardsStrings
  | CruxOmniboxStrings

export function getString(key: StringKey) {
  return getLocale(key)
}
