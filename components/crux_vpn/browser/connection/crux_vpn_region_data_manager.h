/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_VPN_BROWSER_CONNECTION_CRUX_VPN_REGION_DATA_MANAGER_H_
#define CRUX_COMPONENTS_CRUX_VPN_BROWSER_CONNECTION_CRUX_VPN_REGION_DATA_MANAGER_H_

#include <memory>
#include <string>
#include <vector>

#include "base/functional/callback_forward.h"
#include "base/memory/raw_ptr.h"
#include "base/memory/scoped_refptr.h"
#include "crux/components/crux_vpn/browser/api/crux_vpn_api_request.h"
#include "crux/components/crux_vpn/common/mojom/crux_vpn.mojom.h"
#include "services/network/public/cpp/shared_url_loader_factory.h"

class PrefService;

namespace crux_vpn {

class CruxVPNRegionDataManager {
 public:
  CruxVPNRegionDataManager(
      scoped_refptr<network::SharedURLLoaderFactory> url_loader_factory,
      PrefService* local_prefs);
  ~CruxVPNRegionDataManager();
  CruxVPNRegionDataManager(const CruxVPNRegionDataManager&) = delete;
  CruxVPNRegionDataManager& operator=(const CruxVPNRegionDataManager&) =
      delete;

  const std::vector<mojom::RegionPtr>& GetRegions() const;
  bool IsRegionDataReady() const;
  std::string GetSelectedRegion() const;
  void FetchRegionDataIfNeeded();
  void FetchRegions();

  void set_selected_region_changed_callback(
      base::RepeatingCallback<void(const std::string&)> callback) {
    selected_region_changed_callback_ = callback;
  }

  void set_region_data_ready_callback(
      base::RepeatingCallback<void(bool)> callback) {
    region_data_ready_callback_ = callback;
  }
  void SetSelectedRegion(std::string_view name);
  std::string GetDeviceRegion() const;
  std::string GetRegionPrecisionForName(const std::string& name) const;

 private:
  friend class CruxVpnServiceImplV1Test;
  friend class SystemVPNConnectionAPIUnitTest;

  std::string GetCountryRegionNameFrom(const std::string& country_iso) const;
  void SetDeviceRegion(std::string_view name);

  void SetFallbackDeviceRegion();
  void SetDeviceRegionWithTimezone(const base::ListValue& timezons_value);

  void OnFetchRegionList(const std::string& region_list, bool success);
  bool ParseAndStoreRegionList(const base::ListValue& region_value);
  void OnFetchTimezones(const std::string& timezones_list, bool success);

  // Notify it's ready when |regions_| is not empty.
  std::string GetCurrentTimeZone();
  void NotifyRegionDataReady() const;

  // For testing only.
  std::string test_timezone_;

  std::vector<mojom::RegionPtr> regions_;

  // Only not null when region_data fetching is in-progress.
  scoped_refptr<network::SharedURLLoaderFactory> url_loader_factory_;
  raw_ptr<PrefService> local_prefs_ = nullptr;
  std::unique_ptr<CruxVpnAPIRequest> api_request_;
  base::RepeatingCallback<void(const std::string&)>
      selected_region_changed_callback_;
  base::RepeatingCallback<void(bool)> region_data_ready_callback_;
};

}  // namespace crux_vpn

#endif  // CRUX_COMPONENTS_CRUX_VPN_BROWSER_CONNECTION_CRUX_VPN_REGION_DATA_MANAGER_H_
