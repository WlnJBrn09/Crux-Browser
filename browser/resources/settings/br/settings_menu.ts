/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import {injectStyle} from '//resources/crux/lit_overriding.js'
import {css} from '//resources/lit/v3_0/lit.rollup.js'

import {SettingsMenuElement} from '../settings_menu/settings_menu.js'
import 'chrome://resources/crux/leo.bundle.js'

injectStyle(SettingsMenuElement, css`
  :host {
    --crux-settings-menu-margin-v: 24px;
    --crux-settings-menu-padding: 24px;
    --settings-nav-item-color: var(--leo-color-text-secondary) !important;
    position: sticky;
    top: var(--crux-settings-menu-margin-v);
    margin: 0 !important;
    min-width: 172px;
    overflow-y: auto;
    padding: 12px 24px !important;
  }
  .cr-nav-menu-item {
    min-height: 20px !important;
    box-sizing: content-box !important;
    overflow: visible !important;

    --iron-icon-width: 20px;
    --iron-icon-height: 20px;
    --iron-icon-fill-color: currentColor;
  }

  .cr-nav-menu-item:hover {
    background: color-mix(in srgb, currentColor 5%, transparent) !important;
  }

  /* The selected page gets a neutral pill, the same monochrome language as
     the new tab page, rather than a brand colour. */
  .cr-nav-menu-item[selected] {
    --iron-icon-fill-color: var(--leo-color-text-primary);

    color: var(--leo-color-text-primary) !important;
    background: color-mix(in srgb, currentColor 8%, transparent) !important;
  }

  .cr-nav-menu-item:focus {
    outline: none !important;
  }

  .cr-nav-menu-item cr-ripple {
    display: none !important;
  }

  .menu-separator {
    margin: 4px -24px !important;
  }

  @media (prefers-color-scheme: dark) {
    :host {
      --settings-nav-item-color: var(--leo-color-text-primary) !important;
      border-color: transparent !important;
    }
  }

  a[href] {
    font-weight: 500 !important;
    margin: 0 0 2px 0 !important;
    padding: 8px 10px !important;
    border-radius: var(--leo-radius-m) !important;
    position: relative !important;
    --cr-selectable-focus_-_outline: var(--crux-focus-outline) !important;
  }

  /* Group headings: small, muted and monospace, so the menu reads as a
     directory rather than a flat list. */
  .crux-menu-group {
    font-family: var(--leo-typography-font-family-mono, ui-monospace,
        monospace);
    font-size: 11px;
    letter-spacing: 0.08em;
    text-transform: uppercase;
    color: var(--leo-color-text-tertiary);
    padding: 0 10px;
    margin: 20px 0 6px;
  }

  .crux-menu-group:first-child {
    margin-top: 0;
  }

  a[href]:focus-visible {
    box-shadow: 0 0 0 4px rgba(160, 165, 235, 1) !important;
    outline: none !important;
    border-radius: 6px !important;
  }

  a:hover {
    color: var(--leo-color-text-primary) !important;
  }

  cr-icon, leo-icon {
    margin-inline-end: 12px !important;
    width: 20px;
    height: 20px;
  }


  #about-menu {
    display: flex;
    flex-direction: row;
    align-items: flex-start;
    justify-content: flex-start;
    color: var(--leo-color-text-tertiary) !important;
    margin: 20px 0 0 0 !important;
    text-decoration: none !important;
  }
  .crux-about-graphic {
    flex: 0;
    display: flex;
    align-items: center;
    justify-content: flex-start;
    align-self: stretch;
    margin-right: var(--leo-spacing-xl);
  }
  .crux-about-menu-link-text{
    font-size: 14px !important;
    font-weight: 500 !important;
    color: var(--leo-color-text-secondary) !important;
  }
  .crux-about-meta {
    flex: 1;
  }
  .crux-about-item {
    display: block;
  }
`)
