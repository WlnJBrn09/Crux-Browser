// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_USER_AGENT_BROWSER_CRUX_USER_AGENT_COMPONENT_INSTALLER_H_
#define CRUX_COMPONENTS_CRUX_USER_AGENT_BROWSER_CRUX_USER_AGENT_COMPONENT_INSTALLER_H_

namespace component_updater {
class ComponentUpdateService;
}  // namespace component_updater

namespace crux_user_agent {

// Registers the CruxUserAgent component with the component updater.
void RegisterCruxUserAgentComponent(
    component_updater::ComponentUpdateService* cus);

}  // namespace crux_user_agent

#endif  // CRUX_COMPONENTS_CRUX_USER_AGENT_BROWSER_CRUX_USER_AGENT_COMPONENT_INSTALLER_H_
