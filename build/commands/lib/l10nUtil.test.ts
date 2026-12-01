// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import fs from 'node:fs'
import os from 'node:os'
import path from 'node:path'
import l10nUtil from './l10nUtil.ts'

let root: string

function write(
  relativePath: string,
  parts: string[],
  tag = 'grit-part',
): string {
  const filePath = path.join(root, relativePath)
  fs.mkdirSync(path.dirname(filePath), { recursive: true })
  const partTags = parts.map((part) => `<part file="${part}" />`).join('')
  fs.writeFileSync(filePath, `<${tag}>${partTags}</${tag}>`, 'utf8')
  return filePath
}

beforeEach(() => {
  root = fs.mkdtempSync(path.join(os.tmpdir(), 'l10n-util-'))
})

afterEach(() => {
  fs.rmSync(root, { recursive: true, force: true })
})

test('deletes the Crux copies of the parts upstream dropped', () => {
  const mapping = {
    [write('chromium/kept.grdp', [])]: write('crux/kept.grdp', []),
    [write('chromium/sub.grdp', [])]: write('crux/sub.grdp', ['dropped.grdp']),
    [write('chromium/other.grdp', [])]: write('crux/moved.grdp', []),
    // New upstream: no Crux copy yet.
    [write('chromium/new.grdp', [])]: path.join(root, 'crux/new.grdp'),
    [write('chromium/x.grd', ['kept.grdp', 'sub.grdp', 'new.grdp'], 'grit')]:
      write(
        'crux/x.grd',
        ['kept.grdp', 'sub.grdp', 'gone.grdp', 'moved.grdp'],
        'grit',
      ),
  }
  write('crux/dropped.grdp', [])
  write('crux/gone.grdp', ['gone_child.grdp'])
  write('crux/gone_child.grdp', [])

  const removed = l10nUtil.getRemovedGRDParts(mapping)
  expect([...removed.entries()]).toEqual([
    [path.join(root, 'crux/sub.grdp'), new Set(['dropped.grdp'])],
    [path.join(root, 'crux/x.grd'), new Set(['gone.grdp', 'moved.grdp'])],
  ])

  const deleted = l10nUtil.deleteRemovedGRDParts(removed, mapping)
  expect(deleted.sort()).toEqual(
    ['crux/dropped.grdp', 'crux/gone.grdp', 'crux/gone_child.grdp'].map(
      (p) => path.join(root, p),
    ),
  )
  // Still written by the mapping, from another upstream file.
  expect(fs.existsSync(path.join(root, 'crux/moved.grdp'))).toBe(true)
  expect(fs.existsSync(path.join(root, 'crux/kept.grdp'))).toBe(true)
})
