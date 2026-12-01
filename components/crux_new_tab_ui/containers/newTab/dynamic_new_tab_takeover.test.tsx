// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import * as React from 'react'
import { render } from '@testing-library/react'
import * as CruxAds from 'gen/crux/components/crux_ads/core/mojom/crux_ads.mojom.m.js'

import type { RectF } from 'gen/ui/webui/resources/tsc/mojo/ui/gfx/geometry/mojom/geometry.mojom-webui'

import {
  DynamicNewTabTakeover,
  DynamicNewTabTakeoverInfo,
  dispatchDynamicContentMessage,
  DynamicContentMessageCapabilities,
} from './dynamic_new_tab_takeover'

const ntpNewTabTakeoverDynamicContentUrl = 'chrome-untrusted://new-tab-takeover/'
const backgroundInfo: DynamicNewTabTakeoverInfo = {
  url: ntpNewTabTakeoverDynamicContentUrl,
  placementId: 'e1cb0d20-8b6e-4b1e-9c1e-1e6ff5b2f8e7',
  creativeInstanceId: '7f0e2f1d-9c3a-4f2b-8a1d-2e5c7b9f4a3d',
  metricType: CruxAds.NewTabPageAdMetricType.kConfirmation,
  targetUrl: 'https://brave.com'
}

jest.mock('$web-common/loadTimeData', () => ({
  loadTimeData: {
    getString: (key: string) =>
      key === 'ntpNewTabTakeoverDynamicContentUrl'
        ? 'chrome-untrusted://new-tab-takeover/'
        : key
  }
}))

let postMessage: jest.Mock
beforeEach(() => {
  postMessage = jest.fn()
  jest
    .spyOn(HTMLIFrameElement.prototype, 'contentWindow', 'get')
    .mockReturnValue({ postMessage })
})
afterEach(() => {
  jest.restoreAllMocks()
})

function dynamicNewTabTakeover(
  safeArea?: RectF,
  dynamicContentHasLoaded = true
) {
  return (
    <DynamicNewTabTakeover
      dynamicNewTabTakeoverInfo={backgroundInfo}
      dynamicContentHasLoaded={dynamicContentHasLoaded}
      safeArea={safeArea}
      onEventReported={() => {}}
      onLoaded={() => {}}
    />
  )
}

describe('DynamicNewTabTakeover safe area', () => {
  it('posts safe area', () => {
    render(dynamicNewTabTakeover({
      x: 0,
      y: 42,
      width: 360,
      height: 200
    }))

    expect(postMessage).toHaveBeenCalledWith(
      {
        type: 'richMediaSafeRect',
        value: { x: 0, y: 42, width: 360, height: 200 }
      },
      expect.any(String)
    )
  })

  it('does not post safe area when undefined', () => {
    render(dynamicNewTabTakeover(undefined))

    expect(postMessage).not.toHaveBeenCalled()
  })

  it('does not post safe area before dynamic content has loaded', () => {
    render(dynamicNewTabTakeover(
      { x: 0, y: 42, width: 360, height: 200 },
      /* dynamicContentHasLoaded= */ false
    ))

    expect(postMessage).not.toHaveBeenCalled()
  })

  it('posts safe area once dynamic content has loaded', () => {
    const safeArea = { x: 0, y: 42, width: 360, height: 200 }
    const { rerender } = render(dynamicNewTabTakeover(
      safeArea,
      /* dynamicContentHasLoaded= */ false
    ))

    expect(postMessage).not.toHaveBeenCalled()

    rerender(dynamicNewTabTakeover(
      safeArea,
      /* dynamicContentHasLoaded= */ true
    ))

    expect(postMessage).toHaveBeenCalledTimes(1)
    expect(postMessage).toHaveBeenCalledWith(
      {
        type: 'richMediaSafeRect',
        value: safeArea
      },
      expect.any(String)
    )
  })

  it('reposts safe area when it changes', () => {
    const { rerender } = render(dynamicNewTabTakeover({
      x: 0,
      y: 42,
      width: 360,
      height: 200
    }))

    rerender(dynamicNewTabTakeover({
      x: 0,
      y: 42,
      width: 360,
      height: 120
    }))

    expect(postMessage).toHaveBeenCalledTimes(2)
    expect(postMessage).toHaveBeenLastCalledWith(
      {
        type: 'richMediaSafeRect',
        value: { x: 0, y: 42, width: 360, height: 120 }
      },
      expect.any(String)
    )
  })
})

describe('dispatchDynamicContentMessage', () => {
  let capabilities: DynamicContentMessageCapabilities

  beforeEach(() => {
    capabilities = {
      onEventReported: jest.fn(),
      onAdEventReported: jest.fn(),
      onOpenCruxSearch: jest.fn(),
      onQueryAutocomplete: jest.fn(),
      onMakeCruxSearchDefault: jest.fn(),
    }
  })

  it('should ignore null or undefined data', () => {
    dispatchDynamicContentMessage(null, capabilities)
    dispatchDynamicContentMessage(undefined, capabilities)

    expect(capabilities.onEventReported).not.toHaveBeenCalled()
  })

  it('should ignore unknown message types', () => {
    dispatchDynamicContentMessage({ type: 'unknownType', value: 'click' }, capabilities)

    expect(capabilities.onEventReported).not.toHaveBeenCalled()
    expect(capabilities.onAdEventReported).not.toHaveBeenCalled()
    expect(capabilities.onOpenCruxSearch).not.toHaveBeenCalled()
    expect(capabilities.onQueryAutocomplete).not.toHaveBeenCalled()
    expect(capabilities.onMakeCruxSearchDefault).not.toHaveBeenCalled()
  })

  describe('richMediaEvent', () => {
    it('should report a click event', () => {
      dispatchDynamicContentMessage(
        { type: 'richMediaEvent', value: 'click' },
        capabilities,
      )

      expect(capabilities.onEventReported).toHaveBeenCalledWith(
        CruxAds.NewTabPageAdEventType.kClicked,
      )
    })

    it('should report an interaction event', () => {
      dispatchDynamicContentMessage(
        { type: 'richMediaEvent', value: 'interaction' },
        capabilities,
      )

      expect(capabilities.onEventReported).toHaveBeenCalledWith(
        CruxAds.NewTabPageAdEventType.kInteraction,
      )
    })

    it('should ignore an unrecognized event value', () => {
      dispatchDynamicContentMessage(
        { type: 'richMediaEvent', value: 'notAnEvent' },
        capabilities,
      )

      expect(capabilities.onEventReported).not.toHaveBeenCalled()
    })
  })

  describe('richMediaOpenCruxSearchWithQuery', () => {
    it('should call onOpenCruxSearch with the query value', () => {
      dispatchDynamicContentMessage(
        { type: 'richMediaOpenCruxSearchWithQuery', value: 'weather' },
        capabilities,
      )

      expect(capabilities.onOpenCruxSearch).toHaveBeenCalledWith('weather')
    })

    it('should report a click event without navigating to the ad destination', () => {
      dispatchDynamicContentMessage(
        { type: 'richMediaOpenCruxSearchWithQuery', value: 'weather' },
        capabilities,
      )

      expect(capabilities.onAdEventReported).toHaveBeenCalledWith(
        CruxAds.NewTabPageAdEventType.kClicked,
      )
      expect(capabilities.onEventReported).not.toHaveBeenCalled()
    })

    it('should ignore a missing value', () => {
      dispatchDynamicContentMessage(
        { type: 'richMediaOpenCruxSearchWithQuery' },
        capabilities,
      )

      expect(capabilities.onOpenCruxSearch).not.toHaveBeenCalled()
    })
  })

  describe('richMediaQueryCruxSearchAutocomplete', () => {
    it('should call onQueryAutocomplete with the query value', () => {
      dispatchDynamicContentMessage(
        { type: 'richMediaQueryCruxSearchAutocomplete', value: 'weath' },
        capabilities,
      )

      expect(capabilities.onQueryAutocomplete).toHaveBeenCalledWith('weath')
    })

    it('should ignore a missing value', () => {
      dispatchDynamicContentMessage(
        { type: 'richMediaQueryCruxSearchAutocomplete' },
        capabilities,
      )

      expect(capabilities.onQueryAutocomplete).not.toHaveBeenCalled()
    })

    it('should call onQueryAutocomplete with an empty string to clear matches', () => {
      dispatchDynamicContentMessage(
        { type: 'richMediaQueryCruxSearchAutocomplete', value: '' },
        capabilities,
      )

      expect(capabilities.onQueryAutocomplete).toHaveBeenCalledWith('')
    })
  })

  describe('richMediaMakeCruxSearchDefault', () => {
    it('should call onMakeCruxSearchDefault', () => {
      dispatchDynamicContentMessage(
        { type: 'richMediaMakeCruxSearchDefault' },
        capabilities,
      )

      expect(capabilities.onMakeCruxSearchDefault).toHaveBeenCalled()
    })
  })

  describe('richMediaHideCruxSearchBox', () => {
    it('should be recognized but have no effect', () => {
      dispatchDynamicContentMessage(
        { type: 'richMediaHideCruxSearchBox' },
        capabilities,
      )

      expect(capabilities.onEventReported).not.toHaveBeenCalled()
      expect(capabilities.onAdEventReported).not.toHaveBeenCalled()
      expect(capabilities.onOpenCruxSearch).not.toHaveBeenCalled()
      expect(capabilities.onQueryAutocomplete).not.toHaveBeenCalled()
      expect(capabilities.onMakeCruxSearchDefault).not.toHaveBeenCalled()
    })
  })
})
