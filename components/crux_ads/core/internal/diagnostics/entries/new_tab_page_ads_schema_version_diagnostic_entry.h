/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_DIAGNOSTICS_ENTRIES_NEW_TAB_PAGE_ADS_SCHEMA_VERSION_DIAGNOSTIC_ENTRY_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_DIAGNOSTICS_ENTRIES_NEW_TAB_PAGE_ADS_SCHEMA_VERSION_DIAGNOSTIC_ENTRY_H_

#include <optional>
#include <string>

#include "crux/components/crux_ads/core/internal/diagnostics/entries/diagnostic_entry_interface.h"

namespace crux_ads {

class NewTabPageAdsSchemaVersionDiagnosticEntry final
    : public DiagnosticEntryInterface {
 public:
  NewTabPageAdsSchemaVersionDiagnosticEntry() = default;
  explicit NewTabPageAdsSchemaVersionDiagnosticEntry(int schema_version);

  // DiagnosticEntryInterface:
  DiagnosticEntryType GetType() const override;
  std::string GetName() const override;
  std::string GetValue() const override;

 private:
  std::optional<int> schema_version_;
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_DIAGNOSTICS_ENTRIES_NEW_TAB_PAGE_ADS_SCHEMA_VERSION_DIAGNOSTIC_ENTRY_H_
