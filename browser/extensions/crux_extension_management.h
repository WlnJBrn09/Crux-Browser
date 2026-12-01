/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_EXTENSIONS_CRUX_EXTENSION_MANAGEMENT_H_
#define CRUX_BROWSER_EXTENSIONS_CRUX_EXTENSION_MANAGEMENT_H_

#include "base/scoped_observation.h"
#include "chrome/browser/extensions/extension_management.h"
#include "components/prefs/pref_change_registrar.h"
#include "extensions/browser/extension_registry.h"
#include "extensions/browser/extension_registry_observer.h"

namespace extensions {

class CruxExtensionManagement : public ExtensionManagement,
                                 public ExtensionRegistryObserver {
 public:
  explicit CruxExtensionManagement(Profile* profile);
  CruxExtensionManagement(const CruxExtensionManagement&) = delete;
  CruxExtensionManagement& operator=(const CruxExtensionManagement&) = delete;
  ~CruxExtensionManagement() override;

 private:
  void OnTorDisabledChanged();
  void OnTorPluggableTransportChanged();
  void Cleanup(content::BrowserContext* browser_context);

  PrefChangeRegistrar local_state_pref_change_registrar_;

  base::ScopedObservation<ExtensionRegistry, ExtensionRegistryObserver>
      extension_registry_observer_{this};
};

}  // namespace extensions

#endif  // CRUX_BROWSER_EXTENSIONS_CRUX_EXTENSION_MANAGEMENT_H_
