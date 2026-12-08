// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import { browserProxyFactory as customizeChromeProxyFactory } from './customize_chrome.mojom-webui.js'

// eslint-disable-next-line
import { CrLitElement, html } from '//resources/lit/v3_0/lit.rollup.js'

export * from './app-chromium.js'

// Suppressing `CrLitElement` linting errors that require the name of the class
// to match the name of the source, as this is an override.
// eslint-disable-next-line
class ClosePanelButtonElement extends CrLitElement {
  static get is() {
    return 'close-panel-button'
  }

  override render() {
    return html`
      <cr-icon-button
        id="closeButton"
        iron-icon="close"
        @click=${this.onClosePanel}
      ></cr-icon-button>
    `
  }

  private onClosePanel() {
    customizeChromeProxyFactory.getInstance().handler.closePanel()
  }
}

declare global {
  interface HTMLElementTagNameMap {
    'close-panel-button': ClosePanelButtonElement
  }
}

customElements.define(ClosePanelButtonElement.is, ClosePanelButtonElement)
