/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import { getLocale } from '$web-common/locale'
import { CruxWelcomePageStrings } from 'gen/components/grit/crux_components_webui_strings'

type StringKey = keyof typeof CruxWelcomePageStrings

export const getString = <(key: StringKey) => string>getLocale
