/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import { color, font } from '@brave/nala/tokens/css/variables'
import { scoped } from '$web-common/scoped_css'

export const narrowBreakpoint = '900px'
export const threeColumnBreakpoint = '1275px'
export const horizontalContentPadding = 24

export const style = scoped.css`
  & {
    --search-transition-duration: 120ms;
    --zen-bg: #f5f5f3;
    --zen-fg: #141518;
    --zen-muted: rgba(20, 21, 24, 0.54);
    --zen-hairline: rgba(20, 21, 24, 0.1);
    --zen-hairline-strong: rgba(20, 21, 24, 0.24);
    --zen-surface: rgba(20, 21, 24, 0.04);
    --zen-input-bg: #ffffff;

    @media (prefers-color-scheme: dark) {
      color-scheme: dark;
      --zen-bg: #0e0f11;
      --zen-fg: #eceef2;
      --zen-muted: rgba(236, 238, 242, 0.48);
      --zen-hairline: rgba(236, 238, 242, 0.1);
      --zen-hairline-strong: rgba(236, 238, 242, 0.24);
      --zen-surface: rgba(236, 238, 242, 0.05);
      --zen-input-bg: #15171b;
    }
  }

  .zen-canvas {
    container-type: inline-size;
    position: relative;
    z-index: 2;
    min-height: 100vh;
    background: var(--zen-bg);
    color: var(--zen-fg);
    display: flex;
    flex-direction: column;
    align-items: center;
    justify-content: center;
    padding: 32px ${horizontalContentPadding}px;
  }

  .focus-stack {
    width: 100%;
    max-width: 640px;
    display: flex;
    flex-direction: column;
    align-items: center;
    gap: 24px;

    > * {
      transition:
        opacity var(--search-transition-duration),
        transform var(--search-transition-duration),
        visibility var(--search-transition-duration) allow-discrete;

      .search-box-expanded & {
        opacity: 0;
        transform: translateY(-4px);
        visibility: hidden;
      }
    }
  }

  .settings {
    --leo-icon-size: 16px;

    position: fixed;
    z-index: 3;
    inset-block-start: 16px;
    inset-inline-end: 16px;

    padding: 7px;
    border-radius: 3px;
    border: 1px solid transparent;
    color: var(--zen-muted);
    transition: color 120ms, border-color 120ms, background 120ms;

    &:hover {
      color: var(--zen-fg);
      border-color: var(--zen-hairline);
      background: var(--zen-surface);
      cursor: pointer;
    }
  }

  .clock {
    padding: 4px 8px;
    font-family: ui-monospace, 'JetBrains Mono', 'Fira Code', monospace;
    font-variant-numeric: tabular-nums;
    color: var(--zen-fg);
    opacity: 0.94;

    .clock-stack {
      display: flex;
      flex-direction: column;
      align-items: center;
      gap: 6px;
    }

    .clock-date {
      font-size: 11px;
      font-weight: 500;
      letter-spacing: 0.14em;
      text-transform: uppercase;
      color: var(--zen-muted);
    }

    .clock-time {
      font-size: 56px;
      font-weight: 400;
      letter-spacing: -0.04em;
      line-height: 1;
      display: flex;
      align-items: baseline;
      gap: 6px;
    }

    .day-period {
      font-size: 12px;
      font-weight: 500;
      letter-spacing: 0.08em;
      text-transform: uppercase;
      color: var(--zen-muted);
    }
  }

  .searchbox-container {
    width: 100%;

    .search-box-expanded & {
      opacity: 1;
      transform: none;
      visibility: visible;
    }
  }

  .shortcut-bar {
    display: flex;
    flex-wrap: wrap;
    justify-content: center;
    gap: 14px;
    color: var(--zen-muted);
    font-family: ui-monospace, 'JetBrains Mono', 'Fira Code', monospace;
    font-size: 11px;
    letter-spacing: 0.02em;
  }

  .shortcut-item {
    display: inline-flex;
    align-items: center;
    gap: 6px;

    kbd {
      padding: 2px 5px;
      border-radius: 2px;
      border: 1px solid var(--zen-hairline);
      background: var(--zen-surface);
      color: var(--zen-fg);
      font-family: inherit;
      font-size: 10px;
      line-height: 1.2;
    }
  }

  .topsites-container {
    width: 100%;
    padding-top: 12px;
    border-top: 1px solid var(--zen-hairline);
    display: flex;
    justify-content: center;

    &:empty {
      display: none;
    }
  }
`

style.passthrough.css`
  .allow-background-pointer-events {
    /* This element will allow pointer events to target the background. */
    pointer-events: none;

    /* But children will not (unless they explicitly allow it). */
    > :not(.allow-background-pointer-events) {
      pointer-events: auto;
    }

    /* And not when a popover is open. When a popover is open and the background
       contains an interactive iframe, pointer events on a background iframe
       will not "light-dismiss" the popover. */
    :scope:has(:popover-open) & {
      pointer-events: auto;
    }
  }

  & {
    font: ${font.default.regular};
    color: ${color.text.primary};
    interpolate-size: allow-keywords;
  }

  button {
    margin: 0;
    padding: 0;
    background: 0;
    border: none;
    text-align: unset;
    width: unset;
    font: inherit;
    cursor: pointer;

    &:disabled {
      cursor: default;
    }
  }

  h2 {
    font: ${font.heading.h2};
    margin: 0;
  }

  h3 {
    font: ${font.heading.h3};
    margin: 0;
  }

  h4 {
    font: ${font.heading.h4};
    margin: 0;
  }

  p {
    margin: 0;
  }

  dialog, [popover] {
    border: none;
    color: inherit;
    margin: 0;
    padding: 0;
    background: none;

    &::backdrop {
      background-color: transparent;
    }
  }

  .popover-menu {
    padding: 4px;
    border-radius: 8px;
    border: solid 1px ${color.divider.subtle};
    background: ${color.container.background};
    box-shadow: 0 1px 0 0 rgba(0, 0, 0, 0.05);
    display: flex;
    flex-direction: column;
    gap: 4px;
    min-width: 180px;

    .divider {
      height: 1px;
      background: ${color.divider.subtle};
    }

    button, a {
      --leo-icon-size: 20px;
      padding: 8px 24px 8px 8px;
      border-radius: 4px;
      display: flex;
      align-items: center;
      gap: 16px;
      color: inherit;
      text-decoration: none;

      &:hover, &.highlight {
        background: ${color.container.highlight};
      }
    }
  }

  .skeleton {
    --self-animation-color: rgba(0, 0, 0, 0.1);

    background: rgba(255, 255, 255, 0.25);
    position: relative;
    overflow: hidden;
    opacity: .7;

    animation: skeleton-fade-in 1s ease-in-out both 250ms;

    @media (prefers-color-scheme: dark) {
      --self-animation-color: rgba(255, 255, 255, 0.1);
    }
  }

  .skeleton:after {
    content: '';
    position: absolute;
    transform: translateX(-100%);
    inset: 0;
    background: linear-gradient(
      90deg, transparent, var(--self-animation-color), transparent);
    animation: skeleton-background-cycle 2s linear 0.5s infinite;
  }

  @keyframes skeleton-fade-in {
    0% { opacity: 0; }
    100% { opacity: .7; }
  }

  @keyframes skeleton-background-cycle {
    0% { transform: translateX(-100%); }
    50% { transform: translateX(100%); }
    100% { transform: translateX(100%); }
  }
`
