/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/common/extensions/crux_extensions_api_provider.h"

#include <string_view>

#include "crux/common/extensions/api/api_features.h"
#include "crux/common/extensions/api/behavior_features.h"
#include "crux/common/extensions/api/generated_schemas.h"
#include "crux/common/extensions/api/grit/crux_api_resources.h"
#include "crux/common/extensions/api/manifest_features.h"
#include "extensions/common/features/json_feature_provider_source.h"
#include "extensions/common/permissions/permissions_info.h"

namespace extensions {

CruxExtensionsAPIProvider::CruxExtensionsAPIProvider() = default;
CruxExtensionsAPIProvider::~CruxExtensionsAPIProvider() = default;

void CruxExtensionsAPIProvider::AddAPIFeatures(FeatureProvider* provider) {
  AddCruxAPIFeatures(provider);
}

void CruxExtensionsAPIProvider::AddManifestFeatures(
    FeatureProvider* provider) {
  AddCruxManifestFeatures(provider);
}

void CruxExtensionsAPIProvider::AddPermissionFeatures(
    FeatureProvider* provider) {
}

void CruxExtensionsAPIProvider::AddBehaviorFeatures(
    FeatureProvider* provider) {
  // No crux-specific behavior features.
}

void CruxExtensionsAPIProvider::AddAPIJSONSources(
    JSONFeatureProviderSource* json_source) {
  json_source->LoadJSON(IDR_CRUX_EXTENSION_API_FEATURES);
}

bool CruxExtensionsAPIProvider::IsAPISchemaGenerated(const std::string& name) {
  return api::CruxGeneratedSchemas::IsGenerated(name);
}

std::string_view CruxExtensionsAPIProvider::GetAPISchema(
    const std::string& name) {
  return api::CruxGeneratedSchemas::Get(name);
}

void CruxExtensionsAPIProvider::RegisterPermissions(
    PermissionsInfo* permissions_info) {
  // No crux-specific permissions.
}

void CruxExtensionsAPIProvider::RegisterManifestHandlers(
    ManifestHandlerRegistry* registry) {
  // No crux-specific manifest handlers.
}

}  // namespace extensions
