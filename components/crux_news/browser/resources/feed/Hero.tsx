// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.
import { HeroArticle as Info } from 'gen/crux/components/crux_news/common/crux_news.mojom.m';
import * as React from 'react';
import ArticleMetaRow from './ArticleMetaRow';
import Card, { CruxNewsLink, LargeImage, Title, cruxNewsCardClickHandler } from './Card';
import styled from 'styled-components';
import { spacing } from '@brave/nala/tokens/css/variables';
import { useCruxNews } from '../shared/Context';

interface Props {
  info: Info
  feedDepth?: number
}

const Container = styled(Card)`
  display: flex;
  flex-direction: column;
  gap: ${spacing.s};

  & > ${LargeImage} {
    margin-bottom: ${spacing.l};
  }
`

export default function HeroArticle({ info, feedDepth }: Props) {
  const { reportVisit, openArticlesInNewTab } = useCruxNews()
  return <Container
    onClick={e => {
      cruxNewsCardClickHandler(info.data.url.url, openArticlesInNewTab)(e)
      if (feedDepth !== undefined) {
        reportVisit(feedDepth)
      }
    }}>
    <LargeImage loading='lazy' src={info.data.image.paddedImageUrl?.url ?? info.data.image.imageUrl?.url ?? ''} />
    <ArticleMetaRow article={info.data} />
    <Title>
      <CruxNewsLink
        href={info.data.url.url}
        feedDepth={feedDepth}
      >
        {info.data.title}
      </CruxNewsLink>
    </Title>
  </Container>
}
