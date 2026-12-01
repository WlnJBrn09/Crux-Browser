/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REFERRALS_BROWSER_ANDROID_CRUX_REFERRER_H_
#define CRUX_COMPONENTS_CRUX_REFERRALS_BROWSER_ANDROID_CRUX_REFERRER_H_

#include <jni.h>

#include <string>

#include "base/android/scoped_java_ref.h"
#include "net/base/completion_once_callback.h"

namespace android_crux_referrer {

using InitReferrerCallback =
    base::OnceCallback<void(const std::string& gbraid)>;

class CruxReferrer {
 public:
  CruxReferrer();
  ~CruxReferrer();

  CruxReferrer(const CruxReferrer&) = delete;
  CruxReferrer& operator=(const CruxReferrer&) = delete;

  void InitReferrer(InitReferrerCallback init_referrer_callback);
  void OnReferrerReady(JNIEnv* env, const std::string& gbraid);

 private:
  base::android::ScopedJavaGlobalRef<jobject> java_obj_;
  InitReferrerCallback init_referrer_callback_;
};

}  // namespace android_crux_referrer

#endif  // CRUX_COMPONENTS_CRUX_REFERRALS_BROWSER_ANDROID_CRUX_REFERRER_H_
