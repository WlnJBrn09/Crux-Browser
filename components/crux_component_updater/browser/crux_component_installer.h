/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_COMPONENT_UPDATER_BROWSER_CRUX_COMPONENT_INSTALLER_H_
#define CRUX_COMPONENTS_CRUX_COMPONENT_UPDATER_BROWSER_CRUX_COMPONENT_INSTALLER_H_

#include <array>
#include <cstdint>
#include <string>
#include <vector>

#include "base/component_export.h"
#include "base/containers/span.h"
#include "base/files/file_path.h"
#include "base/functional/callback.h"
#include "base/values.h"
#include "crux/components/crux_component_updater/browser/crux_component.h"
#include "components/component_updater/component_installer.h"
#include "components/update_client/update_client.h"
#include "crypto/hash.h"

namespace crux_component_updater {

class COMPONENT_EXPORT(CRUX_COMPONENT_UPDATER) CruxComponentInstallerPolicy
    : public component_updater::ComponentInstallerPolicy {
 public:
  CruxComponentInstallerPolicy(
      const std::string& name,
      base::span<const uint8_t, crypto::hash::kSha256Size> public_key_sha256,
      CruxComponent::ReadyCallback ready_callback);

  CruxComponentInstallerPolicy(const CruxComponentInstallerPolicy&) = delete;
  CruxComponentInstallerPolicy& operator=(
      const CruxComponentInstallerPolicy&) = delete;

  ~CruxComponentInstallerPolicy() override;

 private:
  // The following methods override ComponentInstallerPolicy
  bool VerifyInstallation(const base::DictValue& manifest,
                          const base::FilePath& install_dir) const override;
  bool SupportsGroupPolicyEnabledComponentUpdates() const override;
  bool RequiresNetworkEncryption() const override;
  update_client::CrxInstaller::Result OnCustomInstall(
      const base::DictValue& manifest,
      const base::FilePath& install_dir) override;
  void OnCustomUninstall() override;
  void ComponentReady(const base::Version& version,
                      const base::FilePath& install_dir,
                      base::DictValue manifest) override;
  base::FilePath GetRelativeInstallDir() const override;
  void GetHash(std::vector<uint8_t>* hash) const override;
  std::string GetName() const override;
  update_client::InstallerAttributes GetInstallerAttributes() const override;
  bool IsCruxComponent() const override;

  std::string name_;
  std::array<uint8_t, crypto::hash::kSha256Size> public_key_sha256_ = {};
  CruxComponent::ReadyCallback ready_callback_;
};

}  // namespace crux_component_updater

#endif  // CRUX_COMPONENTS_CRUX_COMPONENT_UPDATER_BROWSER_CRUX_COMPONENT_INSTALLER_H_
