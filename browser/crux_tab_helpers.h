// Copyright (c) 2017 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_CRUX_TAB_HELPERS_H_
#define CRUX_BROWSER_CRUX_TAB_HELPERS_H_

namespace content {
class WebContents;
}

namespace crux {

// Attaches Crux's tab helpers to `web_contents`. Do not add tab-scoped
// features here: they belong in CruxTabFeatures (see ARCH-074 in
// docs/best-practices/architecture.md). A helper belongs here only if it must
// also be attached to WebContents that are not tabs.
void AttachTabHelpers(content::WebContents* web_contents);

// Note: These TabHelpers are related to privacy and should be attached even to
// background WebContents, which aren't displayed to the user. As such, these
// TabHelpers must not depend on being displayed in a tab. They are also
// attached to WebContents that are not tabs (e.g. by AI chat for associated
// content), which is why they cannot be owned by CruxTabFeatures.
void AttachPrivacySensitiveTabHelpers(content::WebContents* web_contents);

}  // namespace crux

#endif  // CRUX_BROWSER_CRUX_TAB_HELPERS_H_
