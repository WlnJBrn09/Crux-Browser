/* Copyright 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_IMPORTER_CRUX_IN_PROCESS_IMPORTER_BRIDGE_H_
#define CRUX_BROWSER_IMPORTER_CRUX_IN_PROCESS_IMPORTER_BRIDGE_H_

#include <string>

#include "crux/common/importer/crux_importer_bridge.h"
#include "chrome/browser/importer/in_process_importer_bridge.h"

class CruxInProcessImporterBridge : public InProcessImporterBridge,
                                     public CruxImporterBridge {
 public:
  using InProcessImporterBridge::InProcessImporterBridge;

  CruxInProcessImporterBridge(const CruxInProcessImporterBridge&) = delete;
  CruxInProcessImporterBridge operator=(
      const CruxInProcessImporterBridge&) = delete;

  // CruxImporterBridge overrides:
  void SetCreditCard(const std::u16string& name_on_card,
                     const std::u16string& expiration_month,
                     const std::u16string& expiration_year,
                     const std::u16string& decrypted_card_number,
                     const std::string& origin) override;

 private:
  ~CruxInProcessImporterBridge() override;
};

#endif  // CRUX_BROWSER_IMPORTER_CRUX_IN_PROCESS_IMPORTER_BRIDGE_H_
