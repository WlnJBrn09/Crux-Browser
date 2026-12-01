/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_component_updater/browser/crux_component_installer.h"

#include <utility>

#include "base/files/file_path.h"
#include "base/files/file_util.h"
#include "base/json/json_string_value_serializer.h"
#include "base/values.h"
#include "base/version.h"
#include "components/crx_file/id_util.h"
#include "components/update_client/update_client.h"
#include "components/update_client/update_client_errors.h"

namespace {
using Result = update_client::CrxInstaller::Result;
using InstallError = update_client::InstallError;
}  // namespace

namespace {

std::string GetManifestString(const base::DictValue& manifest) {
  std::string manifest_json;
  JSONStringValueSerializer serializer(&manifest_json);
  serializer.set_pretty_print(true);
  if (!serializer.Serialize(manifest)) {
    return "";
  }
  return manifest_json;
}

}  // namespace

namespace crux_component_updater {

CruxComponentInstallerPolicy::CruxComponentInstallerPolicy(
    const std::string& name,
    base::span<const uint8_t, crypto::hash::kSha256Size> public_key_sha256,
    CruxComponent::ReadyCallback ready_callback)
    : name_(name), ready_callback_(std::move(ready_callback)) {
  base::span(public_key_sha256_).copy_from(public_key_sha256);
}

CruxComponentInstallerPolicy::~CruxComponentInstallerPolicy() = default;

bool CruxComponentInstallerPolicy::VerifyInstallation(
    const base::DictValue& manifest,
    const base::FilePath& install_dir) const {
  return base::PathExists(
      install_dir.Append(FILE_PATH_LITERAL("manifest.json")));
}

bool CruxComponentInstallerPolicy::SupportsGroupPolicyEnabledComponentUpdates()
    const {
  return false;
}

bool CruxComponentInstallerPolicy::RequiresNetworkEncryption() const {
  return false;
}

update_client::CrxInstaller::Result
CruxComponentInstallerPolicy::OnCustomInstall(
    const base::DictValue& manifest,
    const base::FilePath& install_dir) {
  return Result(InstallError::NONE);
}

void CruxComponentInstallerPolicy::OnCustomUninstall() {}

void CruxComponentInstallerPolicy::ComponentReady(
    const base::Version& version,
    const base::FilePath& install_dir,
    base::DictValue manifest) {
  ready_callback_.Run(install_dir, GetManifestString(manifest));
}

base::FilePath CruxComponentInstallerPolicy::GetRelativeInstallDir() const {
  return base::FilePath::FromUTF8Unsafe(
      crx_file::id_util::GenerateIdFromHash(public_key_sha256_));
}

void CruxComponentInstallerPolicy::GetHash(std::vector<uint8_t>* hash) const {
  hash->assign_range(public_key_sha256_);
}

std::string CruxComponentInstallerPolicy::GetName() const {
  return name_;
}

update_client::InstallerAttributes
CruxComponentInstallerPolicy::GetInstallerAttributes() const {
  return update_client::InstallerAttributes();
}

bool CruxComponentInstallerPolicy::IsCruxComponent() const {
  return true;
}

}  // namespace crux_component_updater
