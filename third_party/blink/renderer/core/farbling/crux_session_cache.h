/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_FARBLING_CRUX_SESSION_CACHE_H_
#define CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_FARBLING_CRUX_SESSION_CACHE_H_

#include <memory>
#include <optional>
#include <string_view>

#include "base/containers/span.h"
#include "crux/components/crux_shields/core/common/farbling_prng.h"
#include "crux/third_party/blink/renderer/bindings/core/webgl/webgl_farbled_extension_handler.h"
#include "crux/third_party/blink/renderer/crux_farbling_constants.h"
#include "crux/third_party/blink/renderer/platform/crux_audio_farbling_helper.h"
#include "components/content_settings/core/common/content_settings_types.h"
#include "third_party/blink/public/common/user_agent/user_agent_metadata.h"
#include "third_party/blink/renderer/core/core_export.h"
#include "third_party/blink/renderer/core/execution_context/execution_context.h"
#include "third_party/blink/renderer/core/frame/dom_window.h"
#include "third_party/blink/renderer/platform/wtf/hash_map.h"
#include "third_party/blink/renderer/platform/wtf/text/atomic_string.h"

namespace blink {
class WebContentSettingsClient;
}  // namespace blink

namespace crux {

using blink::DOMWindow;
using blink::ExecutionContext;
using blink::GarbageCollected;
using blink::MakeGarbageCollected;
using blink::Supplement;

enum FarbleKey : uint64_t {
  kNone,
  kWindowInnerWidth,
  kWindowInnerHeight,
  kWindowScreenX,
  kWindowScreenY,
  kPointerScreenX,
  kPointerScreenY,
  kKeyCount
};

CORE_EXPORT blink::WebContentSettingsClient* GetContentSettingsClientFor(
    ExecutionContext* context);
CORE_EXPORT CruxFarblingLevel
GetCruxFarblingLevelFor(ExecutionContext* context,
                         ContentSettingsType webcompat_settings_type,
                         CruxFarblingLevel default_value);
// TODO(https://github.com/brave/brave-browser/issues/58021): Remove this helper
// once the MAXIMUM ("strict") farbling mode is removed; it currently returns
// true if the farbling level is MAXIMUM.
CORE_EXPORT bool IsStrictFingerprintingEnabled(
    ExecutionContext* context,
    ContentSettingsType webcompat_settings_type);
CORE_EXPORT bool AllowFontFamily(ExecutionContext* context,
                                 const blink::AtomicString& family_name);
CORE_EXPORT int FarbleInteger(ExecutionContext* context,
                              crux::FarbleKey key,
                              int spoof_value,
                              int min_value,
                              int max_value);
CORE_EXPORT bool BlockScreenFingerprinting(ExecutionContext* context,
                                           bool early = false);
CORE_EXPORT int FarbledPointerScreenCoordinate(const DOMWindow* view,
                                               FarbleKey key,
                                               int client_coordinate,
                                               int true_screen_coordinate);
// Returns `metadata` with the "Crux" brand renamed to "Google Chrome" when the
// top frame is on the crux-checks.txt list, so that navigator.userAgentData
// matches the Sec-CH-UA headers the browser rewrites for those sites.
CORE_EXPORT blink::UserAgentMetadata MaybeHideCruxBrand(
    ExecutionContext* context,
    blink::UserAgentMetadata metadata);

class CORE_EXPORT CruxSessionCache final
    : public GarbageCollected<CruxSessionCache>,
      public Supplement<ExecutionContext> {
 public:
  static const char kSupplementName[];

  explicit CruxSessionCache(ExecutionContext&);
  ~CruxSessionCache() = default;

  static CruxSessionCache& From(ExecutionContext&);
  static void Init();

  CruxFarblingLevel GetCruxFarblingLevel(
      ContentSettingsType webcompat_settings_type);
  void FarbleAudioChannel(base::span<float> dst);
  void PerturbPixels(base::span<uint8_t> data);
  blink::String GenerateRandomString(std::string_view seed,
                                     blink::wtf_size_t length);
  blink::String FarbledUserAgent(blink::String real_user_agent);
  int FarbledInteger(FarbleKey key,
                     int spoof_value,
                     int min_random_offset,
                     int max_random_offset);
  bool AllowFontFamily(blink::WebContentSettingsClient* settings,
                       const blink::AtomicString& family_name);
  bool ShouldHideCruxBrand() const {
    return default_shields_settings_->hide_crux_brand;
  }
  crux_shields::FarblingPRNG MakePseudoRandomGenerator(
      FarbleKey key = FarbleKey::kNone);
  std::optional<blink::CruxAudioFarblingHelper> GetAudioFarblingHelper();
  // Returns a non owning reference to the underlying webgl/webgl2 handler.
  // Callers must not delete it. If a prior call to create this was already made
  // then this method will crash, otherwise handler is created and its
  // non-owning reference is returned. If you are only looking to  get a
  // prviously created handler then call the getter method
  // get_webgl_farbled_extension_handler.
  blink::WebGLFarbledExtensionHandler* CreateWebGLFarbledExtensionHandler(
      const bool is_webgl2);

  // Returns a non owning reference to the underlying webgl/webgl2 handler if
  // it's already created. Callers must not delete it.
  blink::WebGLFarbledExtensionHandler* get_webgl_farbled_extension_handler(
      bool is_webgl2) {
    return is_webgl2 ? webgl2_farbled_extension_handler_.get()
                     : webgl_farbled_extension_handler_.get();
  }

 private:
  void PerturbPixelsInternal(base::span<uint8_t> data);

  blink::HashMap<FarbleKey, int> farbled_integers_;
  crux_shields::mojom::ShieldsSettingsPtr default_shields_settings_;
  std::optional<blink::CruxAudioFarblingHelper> audio_farbling_helper_;
  // A handler to farble the webgl supported extensions.
  std::unique_ptr<blink::WebGLFarbledExtensionHandler>
      webgl_farbled_extension_handler_;
  // A handler to farble the webgl2 supported extensions.
  std::unique_ptr<blink::WebGLFarbledExtensionHandler>
      webgl2_farbled_extension_handler_;
  blink::HashMap<ContentSettingsType, CruxFarblingLevel> farbling_levels_;
};

}  // namespace crux

#endif  // CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_FARBLING_CRUX_SESSION_CACHE_H_
