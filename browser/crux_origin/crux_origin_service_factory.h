/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_ORIGIN_CRUX_ORIGIN_SERVICE_FACTORY_H_
#define CRUX_BROWSER_CRUX_ORIGIN_CRUX_ORIGIN_SERVICE_FACTORY_H_

#include "crux/components/crux_origin/crux_origin_policy_info.h"
#include "chrome/browser/profiles/profile_keyed_service_factory.h"

namespace base {
template <typename T>
class NoDestructor;
}

class Profile;

namespace crux_origin {

class CruxOriginService;

// Factory for CruxOriginService keyed service.
class CruxOriginServiceFactory : public ProfileKeyedServiceFactory {
 public:
  static CruxOriginService* GetForProfile(Profile* profile);
  static CruxOriginServiceFactory* GetInstance();

  CruxOriginServiceFactory(const CruxOriginServiceFactory&) = delete;
  CruxOriginServiceFactory& operator=(const CruxOriginServiceFactory&) =
      delete;

  // Build browser-level policy definitions.
  // This is done in this layer because of all the dependencies needed
  // to gather this information.
  static CruxOriginPolicyMap GetBrowserPolicyDefinitions();

  // Build profile-level policy definitions for a specific profile.
  static CruxOriginPolicyMap GetProfilePolicyDefinitions();

  // Static CruxOrigin-specific metadata for policy preferences.
  // This defines which preferences from kCruxSimplePolicyMap should have
  // CruxOrigin behavior and specifies their CruxOrigin-specific configuration
  // (default values, scope, UI visibility). Used only during initialization
  // to populate CruxOriginPrefInfo structs.
  struct CruxOriginPrefMetadata {
    constexpr CruxOriginPrefMetadata(bool origin_default_value,
                                      bool user_settable)
        : origin_default_value(origin_default_value),
          user_settable(user_settable) {}
    constexpr ~CruxOriginPrefMetadata() = default;

    // Allow copy operations for MakeFixedFlatMap
    constexpr CruxOriginPrefMetadata(const CruxOriginPrefMetadata&) = default;
    constexpr CruxOriginPrefMetadata& operator=(
        const CruxOriginPrefMetadata&) = default;

    constexpr CruxOriginPrefMetadata(CruxOriginPrefMetadata&&) = default;
    constexpr CruxOriginPrefMetadata& operator=(CruxOriginPrefMetadata&&) =
        default;

    bool origin_default_value;
    bool user_settable;
  };

 private:
  friend base::NoDestructor<CruxOriginServiceFactory>;

  CruxOriginServiceFactory();
  ~CruxOriginServiceFactory() override;

  // ProfileKeyedServiceFactory:
  std::unique_ptr<KeyedService> BuildServiceInstanceForBrowserContext(
      content::BrowserContext* context) const override;
  bool ServiceIsCreatedWithBrowserContext() const override;
};

}  // namespace crux_origin

#endif  // CRUX_BROWSER_CRUX_ORIGIN_CRUX_ORIGIN_SERVICE_FACTORY_H_
