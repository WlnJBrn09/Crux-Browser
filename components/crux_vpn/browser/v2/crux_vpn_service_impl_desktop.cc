/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include <memory>
#include <optional>
#include <string>
#include <utility>

#include "base/functional/bind.h"
#include "base/notimplemented.h"
#include "base/types/expected.h"
#include "crux/components/crux_vpn/browser/v2/api/crux_vpn_api_client.h"
#include "crux/components/crux_vpn/browser/v2/crux_vpn_service_impl.h"
#include "crux/components/crux_vpn/browser/v2/purchased_state_manager.h"
#include "crux/components/crux_vpn/common/crux_vpn_constants.h"
#include "crux/components/crux_vpn/common/crux_vpn_utils.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/mojom/browser_agent.mojom.h"
#include "crux/components/version_info/version_info.h"
#include "components/version_info/version_info.h"
#include "third_party/icu/source/i18n/unicode/timezone.h"

namespace crux_vpn::v2 {
namespace {
std::string GetTimeZoneName() {
  std::unique_ptr<icu::TimeZone> zone(icu::TimeZone::createDefault());
  icu::UnicodeString id;
  zone->getID(id);
  std::string current_time_zone;
  id.toUTF8String<std::string>(current_time_zone);
  return current_time_zone;
}

// Bridges the endpoint client's typed result to the mojom
// (bool success, string response) contract used by CreateSupportTicket.
void RunCreateSupportTicketCallback(
    CruxVpnServiceImpl::CreateSupportTicketCallback callback,
    base::expected<std::string, std::string> result) {
  const bool success = result.has_value();
  std::move(callback).Run(success,
                          success ? std::string() : std::move(result).error());
}
}  // namespace

bool CruxVpnServiceImpl::IsConnected() const {
  return connection_state_ == mojom::ConnectionState::CONNECTED &&
         IsPurchased();
}

void CruxVpnServiceImpl::ToggleConnection() {
  if (connection_state_ == mojom::ConnectionState::CONNECTED ||
      connection_state_ == mojom::ConnectionState::CONNECTING) {
    Disconnect();
  } else {
    Connect();
  }
}

mojom::ConnectionState CruxVpnServiceImpl::GetConnectionState() const {
  return connection_state_;
}

std::string CruxVpnServiceImpl::GetLastConnectionError() const {
  return last_connection_error_;
}

void CruxVpnServiceImpl::RecordWidgetUsageMetrics(bool new_usage) {
  NOTIMPLEMENTED();
}

void CruxVpnServiceImpl::GetConnectionState(
    GetConnectionStateCallback callback) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  std::move(callback).Run(connection_state_);
}

void CruxVpnServiceImpl::Connect() {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  if (auto* host = GetConnectedBrowserHost()) {
    host->Connect();
  } else {
    VLOG(1) << __func__ << ": agent not available";
  }
}

void CruxVpnServiceImpl::Disconnect() {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  if (auto* host = GetConnectedBrowserHost()) {
    host->Disconnect();
  } else {
    VLOG(1) << __func__ << ": agent not available";
  }
}

void CruxVpnServiceImpl::GetSelectedRegion(
    GetSelectedRegionCallback callback) {
  // TODO(https://github.com/brave/brave-browser/issues/54624)
  NOTIMPLEMENTED();
  std::move(callback).Run(mojom::Region::New());
}

void CruxVpnServiceImpl::SetSelectedRegion(mojom::RegionPtr region) {
  // TODO(https://github.com/brave/brave-browser/issues/54624)
  NOTIMPLEMENTED();
}

void CruxVpnServiceImpl::ClearSelectedRegion() {
  // TODO(https://github.com/brave/brave-browser/issues/54624)
  NOTIMPLEMENTED();
}

void CruxVpnServiceImpl::GetProductUrls(GetProductUrlsCallback callback) {
  std::move(callback).Run(mojom::ProductUrls::New(
      kFeedbackUrl, kAboutUrl, GetManageUrl(GetCurrentEnvironment())));
}

void CruxVpnServiceImpl::CreateSupportTicket(
    const std::string& email,
    const std::string& subject,
    const std::string& body,
    CreateSupportTicketCallback callback) {
  if (!api_client_) {
    std::move(callback).Run(false, {});
    return;
  }
  std::optional<std::string> subscriber_credential =
      purchased_state_manager_
          ? purchased_state_manager_->GetSubscriberCredential()
          : std::nullopt;

  api_client_->CreateSupportTicket(
      base::BindOnce(&RunCreateSupportTicketCallback, std::move(callback)),
      email, subject, body, subscriber_credential.value_or(""),
      GetTimeZoneName());
}

void CruxVpnServiceImpl::GetSupportData(GetSupportDataCallback callback) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  std::string last_hostname;
#if BUILDFLAG(ENABLE_CRUX_VPN_V2_APPS)
  if (agent_state_) {
    last_hostname = agent_state_->last_hostname;
  }
#endif
  std::move(callback).Run(
      version_info::GetCruxVersionWithoutChromiumMajorVersion(),
      std::string(version_info::GetOSType()), std::move(last_hostname),
      GetTimeZoneName());
}

void CruxVpnServiceImpl::ResetConnectionState() {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  if (auto* host = GetConnectedBrowserHost()) {
    host->ResetConnectionState();
  } else {
    VLOG(1) << __func__ << ": agent not available";
  }
}

void CruxVpnServiceImpl::EnableAutoReconnect(bool enable) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  if (auto* host = GetConnectedBrowserHost()) {
    host->SetAutoReconnectState(enable);
  } else {
    VLOG(1) << __func__ << ": agent not available";
  }
}

void CruxVpnServiceImpl::GetAutoReconnectState(
    GetAutoReconnectStateCallback callback) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  bool auto_reconnect_available = false;
  bool auto_reconnect_enabled = false;
#if BUILDFLAG(ENABLE_CRUX_VPN_V2_APPS)
  if (agent_state_) {
    auto_reconnect_available = true;
    auto_reconnect_enabled = agent_state_->auto_reconnect_enabled;
  }
#endif
  std::move(callback).Run(auto_reconnect_available, auto_reconnect_enabled);
}

void CruxVpnServiceImpl::EnableSmartProxyRouting(bool enable) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  if (auto* host = GetConnectedBrowserHost()) {
    host->SetSmartProxyRoutingState(enable);
  } else {
    VLOG(1) << __func__ << ": agent not available";
  }
}

void CruxVpnServiceImpl::GetSmartProxyRoutingState(
    GetSmartProxyRoutingStateCallback callback) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  bool smart_proxy_routing_enabled = false;
#if BUILDFLAG(ENABLE_CRUX_VPN_V2_APPS)
  if (agent_state_) {
    smart_proxy_routing_enabled = agent_state_->smart_proxy_routing_enabled;
  }
#endif
  std::move(callback).Run(smart_proxy_routing_enabled);
}

void CruxVpnServiceImpl::AllowLanTraffic(bool allow) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  if (auto* host = GetConnectedBrowserHost()) {
    host->SetAllowLanTrafficState(allow);
  } else {
    VLOG(1) << __func__ << ": agent not available";
  }
}

void CruxVpnServiceImpl::GetAllowLanTraffic(
    GetAllowLanTrafficCallback callback) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  bool allow_lan_traffic_available = false;
  bool allow_lan_traffic_enabled = false;
#if BUILDFLAG(ENABLE_CRUX_VPN_V2_APPS)
  if (agent_state_) {
    allow_lan_traffic_available = agent_state_->allow_lan_traffic_available;
    allow_lan_traffic_enabled = agent_state_->allow_lan_traffic_enabled;
  }
#endif
  std::move(callback).Run(allow_lan_traffic_available,
                          allow_lan_traffic_enabled);
}

void CruxVpnServiceImpl::ReconnectToAgent() {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
#if BUILDFLAG(ENABLE_CRUX_VPN_V2_APPS)
  if (!agent_client_) {
    return;
  }
  VLOG(1) << "Retrying agent connection on user request";
  agent_client_->Reset();
  agent_client_->EnsureConnected();
#endif  // BUILDFLAG(ENABLE_CRUX_VPN_V2_APPS)
}

mojom::BrowserHost* CruxVpnServiceImpl::GetConnectedBrowserHost() {
#if BUILDFLAG(ENABLE_CRUX_VPN_V2_APPS)
  // The getters treat |agent_state_| as an indication that the agent is
  // connected, so the setters should also check the state to avoid inconsistent
  // behavior when the agent is not fully connected.
  if (agent_state_ && agent_client_ && agent_client_->browser_host()) {
    return agent_client_->browser_host();
  }
#endif  // BUILDFLAG(ENABLE_CRUX_VPN_V2_APPS)
  return nullptr;
}

void CruxVpnServiceImpl::UpdateConnectionState(
    mojom::ConnectionState state,
    std::optional<std::string> connection_error) {
  const bool connection_error_changed =
      connection_error.has_value() &&
      *connection_error != last_connection_error_;
  if (connection_state_ == state && !connection_error_changed) {
    return;
  }
  connection_state_ = state;
  if (connection_error) {
    last_connection_error_ = std::move(*connection_error);
  }
  NotifyConnectionStateChanged(state);
}

void CruxVpnServiceImpl::SetConnectionStateForTesting(  // IN-TEST
    mojom::ConnectionState state) {
  UpdateConnectionState(state);
}

void CruxVpnServiceImpl::SetPurchasedStateForTesting(  // IN-TEST
    const std::string& env,
    mojom::PurchasedState state) {
  purchased_state_manager_->SetPurchasedState(env, state);
}

}  // namespace crux_vpn::v2
