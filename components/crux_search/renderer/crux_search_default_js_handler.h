// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_SEARCH_RENDERER_CRUX_SEARCH_DEFAULT_JS_HANDLER_H_
#define CRUX_COMPONENTS_CRUX_SEARCH_RENDERER_CRUX_SEARCH_DEFAULT_JS_HANDLER_H_

#include <memory>
#include <string>

#include "base/memory/raw_ptr.h"
#include "crux/components/crux_search/common/crux_search_default.mojom.h"
#include "content/public/renderer/render_frame.h"
#include "content/public/renderer/render_frame_observer.h"
#include "mojo/public/cpp/bindings/remote.h"
#include "v8/include/v8.h"

namespace crux_search {

// TODO(petemill): rename this to CruxSearchFrameJSHandler
class CruxSearchDefaultJSHandler {
 public:
  CruxSearchDefaultJSHandler(content::RenderFrame* render_frame,
                              bool can_always_set_default);
  CruxSearchDefaultJSHandler(const CruxSearchDefaultJSHandler&) = delete;
  CruxSearchDefaultJSHandler& operator=(const CruxSearchDefaultJSHandler&) =
      delete;
  ~CruxSearchDefaultJSHandler();

  void AddJavaScriptObjectToFrame(v8::Local<v8::Context> context);
  void ResetRemote(content::RenderFrame* render_frame);

 private:
  // Adds a function to the provided object.
  template <typename Sig>
  void BindFunctionToObject(v8::Isolate* isolate,
                            v8::Local<v8::Object> javascript_object,
                            const std::string& name,
                            const base::RepeatingCallback<Sig>& callback);
  void BindFunctionsToObject(v8::Isolate* isolate,
                             v8::Local<v8::Context> context);
  bool EnsureConnected();

  // A function to be called from JS
  v8::Local<v8::Promise> GetCanSetDefaultSearchProvider(v8::Isolate* isolate);
  void SetIsDefaultSearchProvider(v8::Isolate* isolate);

  void OnCanSetDefaultSearchProvider(
      std::unique_ptr<v8::Global<v8::Promise::Resolver>> promise_resolver,
      v8::Isolate* isolate,
      std::unique_ptr<v8::Global<v8::Context>> context_old,
      const bool response);

  raw_ptr<content::RenderFrame> render_frame_ = nullptr;
  const bool can_always_set_default_ = false;
  mojo::Remote<crux_search::mojom::CruxSearchDefault> crux_search_default_;
};

}  // namespace crux_search

#endif  // CRUX_COMPONENTS_CRUX_SEARCH_RENDERER_CRUX_SEARCH_DEFAULT_JS_HANDLER_H_
