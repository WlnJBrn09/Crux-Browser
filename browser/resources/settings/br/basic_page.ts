// Copyright (c) 2020 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import '../crux_appearance_page/sidebar.js'
import '../crux_appearance_page/tabs.js'
import '../crux_content_page/content.js'
import '../crux_content_page/playlist.js'
// <if expr="enable_speedreader">
import '../crux_content_page/speedreader.js'
// </if>
import '../crux_data_collection_page/crux_data_collection_page.js'
import '../crux_default_extensions_page/crux_default_extensions_page.js'
import '../crux_new_tab_page/crux_new_tab_page.js'
import '../crux_origin_page/crux_origin_page.js'
import '../crux_mouse_page/crux_mouse_page.js'
import '../crux_search_engines_page/crux_search_engines_page.js'
import '../crux_sync_page/crux_sync_page_index.js'
import '../crux_sync_page/crux_sync_manage_devices_page.js'
// <if expr="enable_tor">
import '../crux_tor_page/crux_tor_subpage.js'
// </if>
// <if expr="enable_crux_wallet">
import '../crux_wallet_page/crux_wallet_page.js'
import '../crux_web3_domains_page/crux_web3_domains_page.js'
// </if>
import '../default_crux_shields_page/default_crux_shields_page.js'
import '../getting_started_page/getting_started.js'
import '../social_blocking_page/social_blocking_page.js'

// <if expr="enable_ai_chat">
import '../crux_leo_assistant_page/crux_leo_assistant_page.js'
import '../crux_leo_assistant_page/model_list_section.js'
import '../crux_leo_assistant_page/personalization.js'
// </if>

// <if expr="enable_containers">
import '../crux_content_page/containers.js'
// </if>
// <if expr="enable_traffic_control">
import '../crux_content_page/traffic_control.js'
// </if>
