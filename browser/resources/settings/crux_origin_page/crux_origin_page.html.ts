// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import { html, nothing } from 'chrome://resources/lit/v3_0/lit.rollup.js'

import { RestartType } from '../relaunch_mixin_lit.js'
import { SettingsCruxOriginPageElement } from './crux_origin_page.js'

export function getHtml(this: SettingsCruxOriginPageElement) {
  return html`<!--_html_template_start_-->
    ${this.isPurchased_
      ? html`
          <div
            class="${this.getOriginRestartPaddingClass_(this.showRestartToast_)}"
            @policy-value-changed="${this.onPolicyValueChanged_}"
          >
            <settings-section
              id="origin"
              page-title="$i18n{cruxOriginTitle}"
            >
              <div>
                <div class="settings-box first">
                  <div class="flex">
                    <div class="label primary-title">
                      $i18n{cruxOriginOnboardingHeadingTitle}
                    </div>
                    <div class="label secondary secondary-title">
                      <p>$i18n{cruxOriginOnboardingDescription}</p>
                    </div>
                  </div>
                </div>

                <if expr="enable_crux_rewards">
                  <div class="cr-row title">
                    $i18n{cruxOriginSectionAdsTitle}
                  </div>

                  <origin-toggle-button
                    id="toggleRewardsButton"
                    policy-key="CruxRewardsDisabled"
                    inverted
                    label="$i18n{cruxOriginRewardsToggleTitle}"
                    icon="product-bat-outline"
                  >
                  </origin-toggle-button>
                </if>

                <div class="cr-row title">
                  $i18n{cruxOriginSectionAnalyticsTitle}
                </div>

                <origin-toggle-button
                  id="toggleP3AButton"
                  policy-key="CruxP3AEnabled"
                  label="$i18n{cruxOriginP3AToggleTitle}"
                  sub-label="$i18n{cruxOriginCrossProfileSubLabel}"
                  icon="bar-chart"
                >
                </origin-toggle-button>

                <origin-toggle-button
                  id="toggleStatsReportingButton"
                  policy-key="CruxStatsPingEnabled"
                  label="$i18n{cruxOriginStatsReportingToggleTitle}"
                  sub-label="$i18n{cruxOriginCrossProfileSubLabel}"
                  icon="bar-chart"
                >
                </origin-toggle-button>

                <if
                  expr="enable_ai_chat or enable_crux_news or enable_speedreader or enable_crux_talk or enable_tor or enable_crux_vpn or enable_crux_wallet or enable_crux_wayback_machine or enable_playlist or enable_email_aliases or enable_psst"
                >
                  <div class="cr-row title">
                    $i18n{cruxOriginSectionFeaturesTitle}
                  </div>
                </if>

                <if expr="enable_ai_chat">
                  <origin-toggle-button
                    id="toggleLeoAiButton"
                    policy-key="CruxAIChatEnabled"
                    label="$i18n{cruxOriginLeoAiToggleTitle}"
                    icon="leo-chat"
                  >
                  </origin-toggle-button>
                </if>

                <if expr="enable_local_ai">
                  <origin-toggle-button
                    id="toggleLocalAiButton"
                    policy-key="CruxLocalAIEnabled"
                    label="$i18n{cruxOriginLocalAiToggleTitle}"
                    sub-label="$i18n{cruxOriginCrossProfileSubLabel}"
                    icon="leo-local"
                  >
                  </origin-toggle-button>
                </if>

                <if expr="enable_crux_news">
                  <origin-toggle-button
                    id="toggleNewsButton"
                    policy-key="CruxNewsDisabled"
                    inverted
                    label="$i18n{cruxOriginNewsToggleTitle}"
                    icon="rss"
                  >
                  </origin-toggle-button>
                </if>

                <if expr="enable_speedreader">
                  <origin-toggle-button
                    id="toggleSpeedreaderButton"
                    policy-key="CruxSpeedreaderEnabled"
                    label="$i18n{cruxOriginSpeedReaderToggleTitle}"
                    icon="product-speedreader"
                  >
                  </origin-toggle-button>
                </if>

                <if expr="enable_playlist">
                  ${this.isPlaylistFeatureEnabled_
                    ? html`
                        <origin-toggle-button
                          id="togglePlaylistButton"
                          policy-key="CruxPlaylistEnabled"
                          label="$i18n{cruxOriginPlaylistToggleTitle}"
                          icon="product-playlist"
                        >
                        </origin-toggle-button>
                      `
                    : nothing}
                </if>

                <if expr="enable_crux_talk">
                  <origin-toggle-button
                    id="toggleTalkButton"
                    policy-key="CruxTalkDisabled"
                    inverted
                    label="$i18n{cruxOriginTalkToggleTitle}"
                    icon="video-camera"
                  >
                  </origin-toggle-button>
                </if>

                <if expr="enable_tor">
                  <origin-toggle-button
                    id="toggleTorWindowsButton"
                    policy-key="TorDisabled"
                    inverted
                    label="$i18n{cruxOriginTorWindowsToggleTitle}"
                    sub-label="$i18n{cruxOriginCrossProfileSubLabel}"
                    icon="product-tor"
                  >
                  </origin-toggle-button>
                </if>

                <if expr="enable_crux_vpn">
                  <origin-toggle-button
                    id="toggleVpnButton"
                    policy-key="CruxVPNDisabled"
                    inverted
                    label="$i18n{cruxOriginVpnToggleTitle}"
                    icon="product-vpn"
                  >
                  </origin-toggle-button>
                </if>

                <if expr="enable_crux_wallet">
                  <origin-toggle-button
                    id="toggleWalletButton"
                    policy-key="CruxWalletDisabled"
                    inverted
                    label="$i18n{cruxOriginWalletToggleTitle}"
                    icon="crypto-wallets"
                  >
                  </origin-toggle-button>
                </if>

                <if expr="enable_crux_wayback_machine">
                  <origin-toggle-button
                    id="toggleWaybackMachineButton"
                    policy-key="CruxWaybackMachineEnabled"
                    label="$i18n{cruxOriginWaybackMachineToggleTitle}"
                    icon="window-404"
                  >
                  </origin-toggle-button>
                </if>

                <if expr="enable_email_aliases">
                  <origin-toggle-button
                    id="toggleEmailAliasesButton"
                    policy-key="EmailAliasesEnabled"
                    label="$i18n{cruxEmailAliasesToggleTitle}"
                    icon="email-shield"
                  >
                  </origin-toggle-button>
                </if>

                <if expr="enable_psst">
                  ${this.isPsstEnabled_
                    ? html`
                        <origin-toggle-button
                          id="togglePsstButton"
                          policy-key="PsstEnabled"
                          label="$i18n{cruxPsstToggleTitle}"
                          sub-label="$i18n{cruxPsstToggleSubLabel}"
                          icon="psst"
                        >
                        </origin-toggle-button>
                      `
                    : nothing}
                </if>

                <if expr="enable_web_discovery">
                  <origin-toggle-button
                    id="toggleWebDiscoveryProjectButton"
                    policy-key="CruxWebDiscoveryEnabled"
                    label="$i18n{cruxOriginWebDiscoveryProjectToggleTitle}"
                    icon="crux-icon-search"
                  >
                  </origin-toggle-button>
                </if>

                <cr-link-row
                  id="resetToDefaults"
                  class="hr"
                  label="$i18n{cruxOriginResetToDefaultsTitle}"
                  @click="${this.onResetToDefaultsClick_}"
                  start-icon="refresh"
                >
                </cr-link-row>
              </div>
            </settings-section>
          </div>
          ${this.showRestartToast_
            ? html`
                <div id="needsRestart">
                  <div class="flex-container">
                    <div class="flex restart-notice">
                      $i18n{cruxOriginRestartNotice}
                    </div>
                    <div class="flex">
                      <leo-button
                        id="restartButton"
                        kind="filled"
                        @click="${this.onRestartClick_}"
                      >
                        $i18n{relaunchButtonLabel}
                      </leo-button>
                    </div>
                  </div>
                </div>
              `
            : nothing}
          ${this.shouldShowRelaunchDialog
            ? html`
                <relaunch-confirmation-dialog
                  .restartType="${RestartType.RESTART}"
                  @close="${this.onRelaunchDialogClose}"
                >
                </relaunch-confirmation-dialog>
              `
            : nothing}
        `
      : html`<settings-crux-origin-onboarding></settings-crux-origin-onboarding>`}
    <!--_html_template_end_-->`
}
