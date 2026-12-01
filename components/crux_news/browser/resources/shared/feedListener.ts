// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import {
  CruxNewsControllerRemote,
  FeedListenerInterface,
  FeedListenerReceiver
} from 'gen/crux/components/crux_news/common/crux_news.mojom.m'
import getCruxNewsController, { canBindMojoListeners } from './api'

export const addFeedListener = (listener: (feedHash: string) => void) =>
  new (class implements FeedListenerInterface {
    #receiver = new FeedListenerReceiver(this)
    #controller: CruxNewsControllerRemote

    constructor() {
      this.#controller = getCruxNewsController()

      if (canBindMojoListeners()) {
        this.#controller.addFeedListener(
          this.#receiver.$.bindNewPipeAndPassRemote()
        )
      }
    }

    onUpdateAvailable(feedHash: string): void {
      listener(feedHash)
    }
  })()
