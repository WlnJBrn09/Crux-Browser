// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import * as CruxNews from 'gen/crux/components/crux_news/common/crux_news.mojom.m.js'
// Provide access to all the generated types
export * from 'gen/crux/components/crux_news/common/crux_news.mojom.m.js'

// Provide easy access to types which mojom functions return but aren't
// defined as a struct.
export type Publishers = Record<string, CruxNews.Publisher>
export type Channels = Record<string, CruxNews.Channel>

declare global {
  interface Window {
    // In Storybook there's no Mojo backend, so a mock controller is registered
    // here for getCruxNewsController() to return instead of a real connection.
    storybookCruxNewsController?: CruxNews.CruxNewsControllerRemote
  }
}

// Create singleton connection to browser interface
let cruxNewsControllerInstance: CruxNews.CruxNewsControllerRemote

export default function getCruxNewsController () {
  // Make connection on first call (not in module root, so that storybook
  // doesn't try to connect, or pages which use exported types
  // but ultimately don't fetch any data.
  if (!cruxNewsControllerInstance) {
    // In Storybook, we have a mocked CruxNewsController because none of the
    // mojo apis are available.
    cruxNewsControllerInstance = window.storybookCruxNewsController || CruxNews.CruxNewsController.getRemote()
  }
  return cruxNewsControllerInstance
}

// The listener wrappers (configuration/channels/publishers/feed) bind a Mojo
// pipe to receive updates pushed from the browser. That isn't possible without
// a real backend, which is absent both in unit tests and in Storybook (where a
// mock controller stands in). Callers use this to skip binding in those cases.
export function canBindMojoListeners () {
  return process.env.NODE_ENV !== 'test' && !window.storybookCruxNewsController
}

export const isPublisherEnabled = (publisher: CruxNews.Publisher) => {
  if (!publisher) return false

  // Direct Sources are enabled if they're available.
  if (publisher.type === CruxNews.PublisherType.DIRECT_SOURCE) return true

  // Publishers enabled via channel are not shown in the sidebar.
  return publisher.userEnabledStatus === CruxNews.UserEnabled.ENABLED
}

export const isDirectFeed = (publisher: CruxNews.Publisher) => {
  if (!publisher) return false
  return publisher.type === CruxNews.PublisherType.DIRECT_SOURCE
}
