/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_adaptive_captcha/crux_adaptive_captcha_service.h"

#include <algorithm>
#include <utility>

#include "base/check.h"
#include "crux/components/crux_adaptive_captcha/pref_names.h"
#include "crux/components/crux_adaptive_captcha/server_util.h"
#include "build/build_config.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/prefs/pref_service.h"
#include "services/network/public/cpp/shared_url_loader_factory.h"
#include "third_party/abseil-cpp/absl/strings/str_format.h"

namespace {

std::string GetScheduledCaptchaUrl(const std::string& payment_id,
                                   const std::string& captcha_id) {
  DCHECK(!payment_id.empty());
  DCHECK(!captcha_id.empty());

  const std::string path =
      absl::StrFormat("/v3/captcha/%s/%s", payment_id, captcha_id);
  return crux_adaptive_captcha::ServerUtil::GetInstance()->GetServerUrl(path);
}

}  // namespace

namespace crux_adaptive_captcha {

constexpr int kScheduledCaptchaMaxFailedAttempts = 10;

net::NetworkTrafficAnnotationTag kAnnotationTag =
    net::DefineNetworkTrafficAnnotation("crux_adaptive_captcha_service", R"(
        semantics {
          sender:
            "Crux Adaptive Captcha service"
          description:
            "Fetches CAPTCHA data from Crux."
          trigger:
            "The Crux service indicates that it's time to solve a CAPTCHA."
          data: "Crux CAPTCHA data."
          destination: WEBSITE
        }
        policy {
          cookies_allowed: NO
          setting:
            "This feature cannot be disabled by settings."
          policy_exception_justification:
            "Not implemented."
        })");

CruxAdaptiveCaptchaService::CruxAdaptiveCaptchaService(
    PrefService* prefs,
    scoped_refptr<network::SharedURLLoaderFactory> url_loader_factory,
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
    crux_rewards::RewardsService* rewards_service,
#endif
    std::unique_ptr<CruxAdaptiveCaptchaDelegate> delegate)
    : prefs_(prefs),
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
      rewards_service_(rewards_service),
#endif
      delegate_(std::move(delegate)),
      api_request_helper_(kAnnotationTag, url_loader_factory),
      get_captcha_challenge_(
          std::make_unique<GetAdaptiveCaptchaChallenge>(&api_request_helper_))
#if BUILDFLAG(IS_ANDROID)
      ,
      attest_android_(std::make_unique<AttestAndroid>(url_loader_factory))
#endif
{
  DCHECK(prefs);
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  DCHECK(rewards_service);
  rewards_service_->AddObserver(this);
#endif
}

CruxAdaptiveCaptchaService::~CruxAdaptiveCaptchaService() {
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  rewards_service_->RemoveObserver(this);
#endif
}

void CruxAdaptiveCaptchaService::GetScheduledCaptcha(
    const std::string& payment_id,
    OnGetAdaptiveCaptchaChallenge callback) {
  get_captcha_challenge_->Request(payment_id, std::move(callback));
}

bool CruxAdaptiveCaptchaService::GetScheduledCaptchaInfo(
    std::string* url,
    bool* max_attempts_exceeded) {
  DCHECK(url);
  DCHECK(max_attempts_exceeded);

  const std::string payment_id =
      prefs_->GetString(prefs::kScheduledCaptchaPaymentId);
  const std::string captcha_id = prefs_->GetString(prefs::kScheduledCaptchaId);
  if (payment_id.empty() || captcha_id.empty()) {
    return false;
  }

  const int failed_attempts =
      prefs_->GetInteger(prefs::kScheduledCaptchaFailedAttempts);

  *url = GetScheduledCaptchaUrl(payment_id, captcha_id);
  *max_attempts_exceeded =
      failed_attempts >= kScheduledCaptchaMaxFailedAttempts;

  return true;
}

void CruxAdaptiveCaptchaService::UpdateScheduledCaptchaResult(bool result) {
  if (!result) {
    const int failed_attempts =
        prefs_->GetInteger(prefs::kScheduledCaptchaFailedAttempts) + 1;
    prefs_->SetInteger(
        prefs::kScheduledCaptchaFailedAttempts,
        std::min(failed_attempts, kScheduledCaptchaMaxFailedAttempts));
    if (failed_attempts >= kScheduledCaptchaMaxFailedAttempts) {
      prefs_->SetBoolean(prefs::kScheduledCaptchaPaused, true);
    }
    return;
  }

  ClearScheduledCaptcha();
}

void CruxAdaptiveCaptchaService::ShowScheduledCaptcha(
    const std::string& payment_id,
    const std::string& captcha_id) {
  if (prefs_->GetBoolean(prefs::kScheduledCaptchaPaused)) {
    return;
  }

  prefs_->SetString(prefs::kScheduledCaptchaPaymentId, payment_id);
  prefs_->SetString(prefs::kScheduledCaptchaId, captcha_id);

  if (delegate_) {
    delegate_->ShowScheduledCaptcha(payment_id, captcha_id);
    return;
  }
}

void CruxAdaptiveCaptchaService::SnoozeScheduledCaptcha() {
  prefs_->SetString(prefs::kScheduledCaptchaPaymentId, "");
  prefs_->SetString(prefs::kScheduledCaptchaId, "");
}

void CruxAdaptiveCaptchaService::ClearScheduledCaptcha() {
  prefs_->SetInteger(prefs::kScheduledCaptchaFailedAttempts, 0);
  prefs_->SetString(prefs::kScheduledCaptchaPaymentId, "");
  prefs_->SetString(prefs::kScheduledCaptchaId, "");
  prefs_->SetBoolean(prefs::kScheduledCaptchaPaused, false);
}

#if BUILDFLAG(IS_ANDROID)
void CruxAdaptiveCaptchaService::StartAttestation(
    const std::string& payment_id,
    AttestAndroid::OnStartAttestation callback) {
  attest_android_->StartAttestation(payment_id, std::move(callback));
}

void CruxAdaptiveCaptchaService::AttestPaymentId(
    const std::string& payment_id,
    const std::string& captcha_id,
    const std::string& integrity_token,
    const std::string& unique_value,
    const std::string& package_name,
    AttestAndroid::OnAttestResult callback) {
  attest_android_->AttestPaymentId(payment_id, captcha_id, integrity_token,
                                   unique_value, package_name,
                                   std::move(callback));
}
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
void CruxAdaptiveCaptchaService::OnCompleteReset(const bool success) {
  ClearScheduledCaptcha();
}
#endif

// static
void CruxAdaptiveCaptchaService::RegisterProfilePrefs(
    PrefRegistrySimple* registry) {
  registry->RegisterStringPref(prefs::kScheduledCaptchaId, "");
  registry->RegisterStringPref(prefs::kScheduledCaptchaPaymentId, "");
  registry->RegisterIntegerPref(prefs::kScheduledCaptchaSnoozeCount, 0);
  registry->RegisterIntegerPref(prefs::kScheduledCaptchaFailedAttempts, 0);
  registry->RegisterBooleanPref(prefs::kScheduledCaptchaPaused, false);
}

}  // namespace crux_adaptive_captcha
