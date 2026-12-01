// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/components/crux_user_agent/browser/crux_user_agent_component_installer.h"

#include <stdint.h>

#include <array>
#include <memory>
#include <string>
#include <vector>

#include "base/files/file_path.h"
#include "base/functional/bind.h"
#include "crux/components/crux_component_updater/browser/crux_on_demand_updater.h"
#include "crux/components/crux_user_agent/browser/crux_user_agent_exceptions.h"
#include "crux/components/crux_user_agent/common/features.h"
#include "components/component_updater/component_installer.h"
#include "components/component_updater/component_updater_service.h"

using crux_component_updater::CruxOnDemandUpdater;

namespace crux_user_agent {

namespace {

inline constexpr char kCruxUserAgentExceptionsComponentName[] =
    "Crux User Agent Exceptions";
inline constexpr char kCruxUserAgentExceptionsComponentId[] =
    "nlpaeekllejnmhoonlpcefpfnpbajbpe";
// This is the SHA-256 of the crux-user-agent component's public key.
// Derived from crypto::SHA256.
inline constexpr std::array<uint8_t, 32>
    kCruxUserAgentExceptionsComponentPublicKeySHA256 = {
        0xdb, 0xf0, 0x44, 0xab, 0xb4, 0x9d, 0xc7, 0xee, 0xdb, 0xf2, 0x45,
        0xf5, 0xdf, 0x10, 0x91, 0xf4, 0xc0, 0x9c, 0x90, 0x92, 0x52, 0xa0,
        0x93, 0xfa, 0xb2, 0x23, 0x06, 0xb1, 0x96, 0x3b, 0x41, 0x35};

class CruxUserAgentComponentInstallerPolicy
    : public component_updater::ComponentInstallerPolicy {
 public:
  CruxUserAgentComponentInstallerPolicy();
  ~CruxUserAgentComponentInstallerPolicy() override;

  CruxUserAgentComponentInstallerPolicy(
      const CruxUserAgentComponentInstallerPolicy&) = delete;
  CruxUserAgentComponentInstallerPolicy& operator=(
      const CruxUserAgentComponentInstallerPolicy&) = delete;

  // component_updater::ComponentInstallerPolicy
  bool SupportsGroupPolicyEnabledComponentUpdates() const override;
  bool RequiresNetworkEncryption() const override;
  update_client::CrxInstaller::Result OnCustomInstall(
      const base::DictValue& manifest,
      const base::FilePath& install_dir) override;
  void OnCustomUninstall() override;
  bool VerifyInstallation(const base::DictValue& manifest,
                          const base::FilePath& install_dir) const override;
  void ComponentReady(const base::Version& version,
                      const base::FilePath& path,
                      base::DictValue manifest) override;
  base::FilePath GetRelativeInstallDir() const override;
  void GetHash(std::vector<uint8_t>* hash) const override;
  std::string GetName() const override;
  update_client::InstallerAttributes GetInstallerAttributes() const override;
  bool IsCruxComponent() const override;
};

CruxUserAgentComponentInstallerPolicy::
    CruxUserAgentComponentInstallerPolicy() = default;

CruxUserAgentComponentInstallerPolicy::
    ~CruxUserAgentComponentInstallerPolicy() = default;

bool CruxUserAgentComponentInstallerPolicy::
    SupportsGroupPolicyEnabledComponentUpdates() const {
  return true;
}

bool CruxUserAgentComponentInstallerPolicy::RequiresNetworkEncryption() const {
  return false;
}

update_client::CrxInstaller::Result
CruxUserAgentComponentInstallerPolicy::OnCustomInstall(
    const base::DictValue& manifest,
    const base::FilePath& install_dir) {
  return update_client::CrxInstaller::Result(0);
}

void CruxUserAgentComponentInstallerPolicy::OnCustomUninstall() {}

void CruxUserAgentComponentInstallerPolicy::ComponentReady(
    const base::Version& version,
    const base::FilePath& path,
    base::DictValue manifest) {
  CruxUserAgentExceptions::GetInstance()->OnComponentReady(path);
}

bool CruxUserAgentComponentInstallerPolicy::VerifyInstallation(
    const base::DictValue& manifest,
    const base::FilePath& install_dir) const {
  return true;
}

base::FilePath CruxUserAgentComponentInstallerPolicy::GetRelativeInstallDir()
    const {
  return base::FilePath::FromUTF8Unsafe(kCruxUserAgentExceptionsComponentId);
}

void CruxUserAgentComponentInstallerPolicy::GetHash(
    std::vector<uint8_t>* hash) const {
  hash->assign(kCruxUserAgentExceptionsComponentPublicKeySHA256.begin(),
               kCruxUserAgentExceptionsComponentPublicKeySHA256.end());
}

std::string CruxUserAgentComponentInstallerPolicy::GetName() const {
  return kCruxUserAgentExceptionsComponentName;
}

update_client::InstallerAttributes
CruxUserAgentComponentInstallerPolicy::GetInstallerAttributes() const {
  return update_client::InstallerAttributes();
}

bool CruxUserAgentComponentInstallerPolicy::IsCruxComponent() const {
  return true;
}

}  // namespace

void RegisterCruxUserAgentComponent(
    component_updater::ComponentUpdateService* cus) {
  // In test, |cus| could be nullptr.
  if (!base::FeatureList::IsEnabled(
          crux_user_agent::features::kUseCruxUserAgent) ||
      !cus) {
    return;
  }

  auto installer = base::MakeRefCounted<component_updater::ComponentInstaller>(
      std::make_unique<CruxUserAgentComponentInstallerPolicy>());
  installer->Register(
      // After Register, run the callback with component id.
      cus, base::BindOnce([]() {
        crux_component_updater::CruxOnDemandUpdater::GetInstance()
            ->EnsureInstalled(kCruxUserAgentExceptionsComponentId);
      }));
}

}  // namespace crux_user_agent
