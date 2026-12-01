/* Copyright 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_UTILITY_IMPORTER_CRUX_EXTERNAL_PROCESS_IMPORTER_BRIDGE_H_
#define CRUX_UTILITY_IMPORTER_CRUX_EXTERNAL_PROCESS_IMPORTER_BRIDGE_H_

#include <string>

#include "crux/common/importer/crux_importer_bridge.h"
#include "crux/common/importer/profile_import.mojom.h"
#include "chrome/utility/importer/external_process_importer_bridge.h"

class CruxExternalProcessImporterBridge : public ExternalProcessImporterBridge,
                                           public CruxImporterBridge {
 public:
  CruxExternalProcessImporterBridge(
      const base::flat_map<uint32_t, std::string>& localized_strings,
      mojo::SharedRemote<chrome::mojom::ProfileImportObserver> observer,
      mojo::SharedRemote<crux::mojom::ProfileImportObserver> crux_observer);

  CruxExternalProcessImporterBridge(
      const CruxExternalProcessImporterBridge&) = delete;
  CruxExternalProcessImporterBridge& operator=(
      const CruxExternalProcessImporterBridge&) = delete;

  void SetCreditCard(const std::u16string& name_on_card,
                     const std::u16string& expiration_month,
                     const std::u16string& expiration_year,
                     const std::u16string& decrypted_card_number,
                     const std::string& origin) override;

 private:
  ~CruxExternalProcessImporterBridge() override;

  mojo::SharedRemote<crux::mojom::ProfileImportObserver> crux_observer_;
};

#endif  // CRUX_UTILITY_IMPORTER_CRUX_EXTERNAL_PROCESS_IMPORTER_BRIDGE_H_
