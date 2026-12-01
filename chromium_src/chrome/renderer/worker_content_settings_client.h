/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_CHROMIUM_SRC_CHROME_RENDERER_WORKER_CONTENT_SETTINGS_CLIENT_H_
#define CRUX_CHROMIUM_SRC_CHROME_RENDERER_WORKER_CONTENT_SETTINGS_CLIENT_H_

#include "third_party/blink/public/platform/web_content_settings_client.h"

class WorkerContentSettingsClient_CruxImpl;

#define EnsureContentSettingsManager()          \
  EnsureContentSettingsManager_NotUsed();       \
  friend WorkerContentSettingsClient_CruxImpl; \
  void EnsureContentSettingsManager()

#define WorkerContentSettingsClient WorkerContentSettingsClient_ChromiumImpl

#include <chrome/renderer/worker_content_settings_client.h>  // IWYU pragma: export

#undef EnsureContentSettingsManager
#undef WorkerContentSettingsClient

class WorkerContentSettingsClient_CruxImpl
    : public WorkerContentSettingsClient_ChromiumImpl {
 public:
  explicit WorkerContentSettingsClient_CruxImpl(
      content::RenderFrame* render_frame);
  ~WorkerContentSettingsClient_CruxImpl() override;

  // WebContentSettingsClient:
  std::unique_ptr<blink::WebContentSettingsClient> Clone() override;
  crux_shields::mojom::ShieldsSettingsPtr GetCruxShieldsSettings(
      ContentSettingsType webcompat_settings_type) override;
  blink::WebSecurityOrigin GetEphemeralStorageOriginSync() override;
  bool HasContentSettingsRules() const override;

 private:
  WorkerContentSettingsClient_CruxImpl(
      const WorkerContentSettingsClient_CruxImpl& other);

  void EnsureShieldsSettings();

  crux_shields::mojom::ShieldsSettingsPtr shields_settings_;
};

using WorkerContentSettingsClient = WorkerContentSettingsClient_CruxImpl;

#endif  // CRUX_CHROMIUM_SRC_CHROME_RENDERER_WORKER_CONTENT_SETTINGS_CLIENT_H_
