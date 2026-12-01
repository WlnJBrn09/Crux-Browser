/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/url_sanitizer/core/browser/url_sanitizer_component_installer.h"

#include <utility>

#include "base/command_line.h"
#include "base/functional/bind.h"
#include "base/task/thread_pool.h"
#include "crux/components/crux_component_updater/browser/dat_file_util.h"
#include "crux/components/crux_component_updater/browser/local_data_files_service.h"

using crux_component_updater::LocalDataFilesObserver;
using crux_component_updater::LocalDataFilesService;

namespace {
constexpr const char kCleanURLsConfigFileVersion[] = "1";
constexpr const char kCleanURLsConfigFile[] = "clean-urls.json";
constexpr const char kCleanURLsPermissionsConfigFile[] =
    "clean-urls-permissions.json";

crux::URLSanitizerComponentInstaller::RawConfig LoadRawConfig(
    const base::FilePath& resource_dir) {
  crux::URLSanitizerComponentInstaller::RawConfig config;
  config.matchers = crux_component_updater::GetDATFileAsString(
      resource_dir.AppendASCII(kCleanURLsConfigFile));
  config.permissions = crux_component_updater::GetDATFileAsString(
      resource_dir.AppendASCII(kCleanURLsPermissionsConfigFile));
  return config;
}

}  // namespace

namespace crux {

URLSanitizerComponentInstaller::RawConfig::RawConfig() = default;
URLSanitizerComponentInstaller::RawConfig::RawConfig(const RawConfig&) =
    default;
URLSanitizerComponentInstaller::RawConfig::RawConfig(RawConfig&&) = default;
URLSanitizerComponentInstaller::RawConfig&
URLSanitizerComponentInstaller::RawConfig::operator=(RawConfig&&) = default;
URLSanitizerComponentInstaller::RawConfig::~RawConfig() = default;

URLSanitizerComponentInstaller::URLSanitizerComponentInstaller(
    LocalDataFilesService* local_data_files_service)
    : LocalDataFilesObserver(local_data_files_service) {}

URLSanitizerComponentInstaller::~URLSanitizerComponentInstaller() = default;

void URLSanitizerComponentInstaller::LoadDirectlyFromResourcePath() {
  base::ThreadPool::PostTaskAndReplyWithResult(
      FROM_HERE, {base::MayBlock()},
      base::BindOnce(&LoadRawConfig, resource_dir_),
      base::BindOnce(&URLSanitizerComponentInstaller::OnRawConfigReady,
                     weak_factory_.GetWeakPtr()));
}

void URLSanitizerComponentInstaller::AddObserver(Observer* observer) {
  observers_.AddObserver(observer);
  // If we have a config loaded before observation was added, provide
  // the current config to the observer.
  if (current_config_) {
    observer->OnConfigReady(*current_config_);
  }
}

void URLSanitizerComponentInstaller::RemoveObserver(Observer* observer) {
  observers_.RemoveObserver(observer);
}

void URLSanitizerComponentInstaller::OnRawConfigReady(RawConfig config) {
  for (Observer& observer : observers_) {
    observer.OnConfigReady(config);
  }
  current_config_ = std::move(config);
}

void URLSanitizerComponentInstaller::OnComponentReady(
    const std::string& component_id,
    const base::FilePath& install_dir,
    const std::string& manifest) {
  resource_dir_ = install_dir.AppendASCII(kCleanURLsConfigFileVersion);
  LoadDirectlyFromResourcePath();
}

}  // namespace crux
