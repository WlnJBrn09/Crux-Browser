/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/extensions/crux_component_loader.h"

#include <string>
#include <utility>

#include "base/check.h"
#include "base/check_op.h"
#include "base/command_line.h"
#include "base/feature_list.h"
#include "base/functional/bind.h"
#include "base/json/json_reader.h"
#include "crux/components/crux_extension/grit/crux_extension.h"
#include "crux/components/constants/crux_switches.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/web_discovery/buildflags/buildflags.h"
#include "chrome/browser/extensions/extension_service.h"
#include "chrome/browser/profiles/profile.h"
#include "components/prefs/pref_service.h"
#include "extensions/browser/extension_registry.h"
#include "extensions/browser/extension_system.h"
#include "extensions/common/constants.h"
#include "extensions/common/mojom/manifest.mojom.h"
#include "ui/base/resource/resource_bundle.h"

#if BUILDFLAG(ENABLE_WEB_DISCOVERY_NATIVE)
#include "crux/components/web_discovery/common/features.h"
#endif

namespace extensions {

CruxComponentLoader::CruxComponentLoader(Profile* profile)
    : ComponentLoader(profile),
      profile_(profile),
      profile_prefs_(profile->GetPrefs()) {
  pref_change_registrar_.Init(profile_prefs_);
#if BUILDFLAG(ENABLE_WEB_DISCOVERY)
  pref_change_registrar_.Add(
      kWebDiscoveryEnabled,
      base::BindRepeating(&CruxComponentLoader::UpdateCruxExtension,
                          base::Unretained(this)));
#endif
}

CruxComponentLoader::~CruxComponentLoader() = default;

void CruxComponentLoader::AddDefaultComponentExtensions(
    bool skip_session_components) {
  ComponentLoader::AddDefaultComponentExtensions(skip_session_components);
  UpdateCruxExtension();
}

bool CruxComponentLoader::UseCruxExtensionBackgroundPage() {
#if BUILDFLAG(ENABLE_WEB_DISCOVERY)
  bool native_enabled = false;
#if BUILDFLAG(ENABLE_WEB_DISCOVERY_NATIVE)
  native_enabled = base::FeatureList::IsEnabled(
      web_discovery::features::kCruxWebDiscoveryNative);
#endif
  return !native_enabled && profile_prefs_->GetBoolean(kWebDiscoveryEnabled);
#else
  return false;
#endif  // BUILDFLAG(ENABLE_WEB_DISCOVERY)
}

void CruxComponentLoader::UpdateCruxExtension() {
  const base::CommandLine& command_line =
      *base::CommandLine::ForCurrentProcess();
  if (command_line.HasSwitch(switches::kDisableCruxExtension)) {
    return;
  }

  base::FilePath crux_extension_path(FILE_PATH_LITERAL(""));
  crux_extension_path =
      crux_extension_path.Append(FILE_PATH_LITERAL("crux_extension"));
  auto& resource_bundle = ui::ResourceBundle::GetSharedInstance();
  std::optional<base::DictValue> manifest = base::JSONReader::ReadDict(
      resource_bundle.LoadDataResourceString(IDR_CRUX_EXTENSION),
      base::JSON_PARSE_CHROMIUM_EXTENSIONS);
  CHECK(manifest) << "invalid Crux Extension manifest";

  // The background page is a conditional. Replace MAYBE_background in the
  // manifest to "background" or remove it.
  auto background_value = manifest->Extract("MAYBE_background");
  if (UseCruxExtensionBackgroundPage() && background_value) {
    manifest->Set("background", std::move(*background_value));
  }

  extensions::ExtensionRegistry* registry =
      extensions::ExtensionRegistry::Get(profile_);
  const Extension* current_extension =
      registry->GetInstalledExtension(crux_extension_id);

  if (current_extension) {
    const auto* current_manifest = current_extension->manifest();
    if (current_manifest && *current_manifest->value() == *manifest) {
      return;  // Skip reload, nothing is actually changed.
    }
    Remove(crux_extension_id);
  }

  const auto id = Add(std::move(*manifest), crux_extension_path);
  CHECK_EQ(id, crux_extension_id);
}

}  // namespace extensions
