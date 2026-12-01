/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import * as React from 'react'

import { useCruxNews } from '../../../../../components/crux_news/browser/resources/shared/Context'
import OptIn from '../../../../../components/crux_news/browser/resources/OptIn'
import NewsPage from '../../../../../components/crux_news/browser/resources/Page'
import CustomizeModal from '../../../../../components/crux_news/browser/resources/customize/Modal'
import { useNewTabState } from '../../context/new_tab_context'

import { style } from './news_feed.style'

export function NewsFeed() {
  const cruxNews = useCruxNews()
  const newsFeatureEnabled = useNewTabState((s) => s.newsFeatureEnabled)
  const [shouldRenderNews, setShouldRenderNews] = React.useState(false)

  React.useEffect(() => {
    setTimeout(() => setShouldRenderNews(true), 1000)
  }, [])

  if (!newsFeatureEnabled) {
    return null
  }

  return (
    <>
      {cruxNews.isShowOnNTPPrefEnabled && (
        <div data-css-scope={style.scope}>
          {cruxNews.isOptInPrefEnabled ? (
            shouldRenderNews && <NewsPage />
          ) : (
            <OptIn />
          )}
        </div>
      )}
      {cruxNews.customizePage && <CustomizeModal />}
    </>
  )
}

export default NewsFeed
