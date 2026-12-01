/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "base/compiler_specific.h"
#include "crux/components/crux_shields/core/common/farbling_prng.h"
#include "crux/third_party/blink/renderer/core/farbling/crux_session_cache.h"
#include "third_party/blink/renderer/modules/mediastream/media_device_info.h"

using blink::ExecutionContext;
using blink::MediaDeviceInfoVector;

namespace crux {

using crux_shields::FarblingPRNG;

void FarbleMediaDevices(ExecutionContext* context,
                        MediaDeviceInfoVector* media_devices) {
  // |media_devices| is guaranteed not to be null here.
  if (media_devices->size() <= 2) {
    return;
  }
  if (GetCruxFarblingLevelFor(
          context, ContentSettingsType::CRUX_WEBCOMPAT_MEDIA_DEVICES,
          CruxFarblingLevel::OFF) == CruxFarblingLevel::OFF) {
    return;
  }
  // Shuffle the list of devices pseudo-randomly, based on the
  // domain+session key, starting with the second device.
  FarblingPRNG prng =
      CruxSessionCache::From(*context).MakePseudoRandomGenerator();
  MediaDeviceInfoVector::iterator it_begin = media_devices->begin();
  UNSAFE_TODO(std::shuffle(++it_begin, media_devices->end(), prng));
}

}  // namespace crux

#define CRUX_MEDIA_DEVICES_DEVICES_ENUMERATED                        \
  if (ExecutionContext* context =                                     \
          ExecutionContext::From(result_tracker->GetScriptState())) { \
    crux::FarbleMediaDevices(context, &media_devices);               \
  }

#include <third_party/blink/renderer/modules/mediastream/media_devices.cc>
#undef CRUX_MEDIA_DEVICES_DEVICES_ENUMERATED
