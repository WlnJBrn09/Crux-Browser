/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_CHROMIUM_SRC_COMPONENTS_REGIONAL_CAPABILITIES_REGIONAL_CAPABILITIES_SERVICE_H_
#define CRUX_CHROMIUM_SRC_COMPONENTS_REGIONAL_CAPABILITIES_REGIONAL_CAPABILITIES_SERVICE_H_

#include "crux/components/search_engines/crux_prepopulated_engines.h"

#define GetRegionalPrepopulatedEngines \
  GetRegionalPrepopulatedEngines();    \
  TemplateURLPrepopulateData::CruxPrepopulatedEngineID GetRegionalDefaultEngine

#include <components/regional_capabilities/regional_capabilities_service.h>  // IWYU pragma: export
#undef GetRegionalPrepopulatedEngines

#endif  // CRUX_CHROMIUM_SRC_COMPONENTS_REGIONAL_CAPABILITIES_REGIONAL_CAPABILITIES_SERVICE_H_
