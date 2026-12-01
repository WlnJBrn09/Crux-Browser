// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_PERMISSIONS_CONTEXTS_CRUX_GOOGLE_SIGN_IN_PERMISSION_CONTEXT_H_
#define CRUX_COMPONENTS_PERMISSIONS_CONTEXTS_CRUX_GOOGLE_SIGN_IN_PERMISSION_CONTEXT_H_

#include "components/permissions/content_setting_permission_context_base.h"
#include "content/public/browser/browser_context.h"

namespace permissions {

class CruxGoogleSignInPermissionContext
    : public ContentSettingPermissionContextBase {
 public:
  // using ContentSettingPermissionContextBase::RequestPermission;
  explicit CruxGoogleSignInPermissionContext(
      content::BrowserContext* browser_context);
  ~CruxGoogleSignInPermissionContext() override;

  CruxGoogleSignInPermissionContext(
      const CruxGoogleSignInPermissionContext&) = delete;
  CruxGoogleSignInPermissionContext& operator=(
      const CruxGoogleSignInPermissionContext&) = delete;

 private:
  bool IsRestrictedToSecureOrigins() const override;
};

}  // namespace permissions

#endif  // CRUX_COMPONENTS_PERMISSIONS_CONTEXTS_CRUX_GOOGLE_SIGN_IN_PERMISSION_CONTEXT_H_
