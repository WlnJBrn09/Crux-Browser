/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_referrals/browser/android_crux_referrer.h"

#include <utility>

#include "base/android/jni_android.h"
#include "base/android/jni_string.h"
// Must come after all headers that specialize FromJniType() / ToJniType().
#include "crux/components/crux_referrals/browser/jni_headers/CruxReferrer_jni.h"

namespace android_crux_referrer {

CruxReferrer::CruxReferrer() {
  JNIEnv* env = base::android::AttachCurrentThread();
  java_obj_ = Java_CruxReferrer_create(env, reinterpret_cast<intptr_t>(this));
}

CruxReferrer::~CruxReferrer() {
  Java_CruxReferrer_destroy(base::android::AttachCurrentThread(), java_obj_);
}

void CruxReferrer::InitReferrer(InitReferrerCallback init_referrer_callback) {
  init_referrer_callback_ = std::move(init_referrer_callback);
  JNIEnv* env = base::android::AttachCurrentThread();
  return Java_CruxReferrer_initReferrer(env, java_obj_);
}

void CruxReferrer::OnReferrerReady(JNIEnv* env, const std::string& gbraid) {
  // The Java InstallReferrerStateListener can signal readiness more than once
  // (e.g. the referrer setup finishes and then the Play Store service later
  // disconnects), so only run the callback if it hasn't been consumed yet.
  if (init_referrer_callback_) {
    std::move(init_referrer_callback_).Run(gbraid);
  }
}

}  // namespace android_crux_referrer

DEFINE_JNI(CruxReferrer)
