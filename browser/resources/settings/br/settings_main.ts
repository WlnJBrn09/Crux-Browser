// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

// Registers the page elements that the settings_main.html lit_mangler adds to
// the view manager.
import '../crux_content_page/content_page_index.js'
import '../getting_started_page/getting_started_page_index.js'
import '../crux_origin_page/crux_origin_page.js'
import '../crux_mouse_page/crux_mouse_page.js'
import '../default_crux_shields_page/shields_page_index.js'
import '../crux_default_extensions_page/crux_extensions_page_index.js'
import '../crux_sync_page/crux_sync_page_index.js'
import '../crux_system_page/crux_system_page_index.js'

// <if expr="enable_ai_chat">
import '../crux_leo_assistant_page/crux_leo_assistant_page_index.js'
// </if>

// <if expr="enable_crux_wallet">
import '../crux_wallet_page/wallet_page_index.js'
// </if>
