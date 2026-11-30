/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import { color, font } from '@brave/nala/tokens/css/variables'
import { scoped } from '$web-common/scoped_css'

export const style = scoped.css`
  .engine-icon {
    --leo-icon-size: var(--search-engine-icon-size, 16px);
    height: var(--leo-icon-size);
    width: var(--leo-icon-size);
    display: block;
  }

  .engine-picker-button {
    padding: 6px;
    border-radius: 3px;
    filter: grayscale(1);
    opacity: 0.55;
    transition: filter 120ms ease, opacity 120ms ease, background-color 120ms ease;

    &:hover {
      filter: none;
      opacity: 1;
      background-color: ${color.container.highlight};
    }

    leo-button {
      display: block;
    }
  }

  leo-menu-item {
    --leo-icon-size: 20px;

    display: flex;
    align-items: center;
    gap: 16px;
    min-width: 180px;

    &[data-customize] {
      font: ${font.components.buttonSmall};
      color: ${color.text.secondary};
      justify-content: center;
    }
  }

  .divider {
    border-top: solid 1px ${color.divider.subtle};
  }
`
