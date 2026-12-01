/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADAPTIVE_CAPTCHA_CRUX_ADAPTIVE_CAPTCHA_SERVICE_H_
#define CRUX_COMPONENTS_CRUX_ADAPTIVE_CAPTCHA_CRUX_ADAPTIVE_CAPTCHA_SERVICE_H_

#include <memory>
#include <string>

#include "base/memory/raw_ptr.h"
#include "crux/components/api_request_helper/api_request_helper.h"
#include "crux/components/crux_adaptive_captcha/crux_adaptive_captcha_delegate.h"
#include "crux/components/crux_adaptive_captcha/get_adaptive_captcha_challenge.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "build/build_config.h"
#include "components/keyed_service/core/keyed_service.h"

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/components/crux_rewards/content/rewards_service.h"
#include "crux/components/crux_rewards/content/rewards_service_observer.h"
#endif

#if BUILDFLAG(IS_ANDROID)
#include "crux/components/crux_adaptive_captcha/android/attest_android.h"
#endif

namespace network {
class SharedURLLoaderFactory;
}  // namespace network

class PrefRegistrySimple;
class PrefService;

namespace crux_adaptive_captcha {
// This manages the adaptive captcha functionality. Adaptive captchas provide a
// mechanism for the server to provide new types of captchas without requiring
// client changes.
class CruxAdaptiveCaptchaService : public KeyedService
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
    ,
                                    public crux_rewards::RewardsServiceObserver
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)
{
 public:
  CruxAdaptiveCaptchaService(
      PrefService* prefs,
      scoped_refptr<network::SharedURLLoaderFactory> url_loader_factory,
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
      crux_rewards::RewardsService* rewards_service,
#endif
      std::unique_ptr<CruxAdaptiveCaptchaDelegate> delegate);
  ~CruxAdaptiveCaptchaService() override;

  CruxAdaptiveCaptchaService(const CruxAdaptiveCaptchaService&) = delete;
  CruxAdaptiveCaptchaService& operator=(const CruxAdaptiveCaptchaService&) =
      delete;

  static void RegisterProfilePrefs(PrefRegistrySimple* registry);

  // Retrieves the captcha scheduled for the given |payment_id|, if
  // any. If there is a scheduled captcha that the user must solve in
  // order to proceed, |callback| will return the captcha id;
  // otherwise, |callback| will return the empty string.
  void GetScheduledCaptcha(const std::string& payment_id,
                           OnGetAdaptiveCaptchaChallenge callback);

  // Gets the metadata associated with the currently scheduled captcha.
  bool GetScheduledCaptchaInfo(std::string* url, bool* max_attempts_exceeded);

  // Updates the result for the currently scheduled captcha.
  void UpdateScheduledCaptchaResult(bool result);

  // Shows the scheduled captcha with the given |payment_id| and |captcha_id|.
  void ShowScheduledCaptcha(const std::string& payment_id,
                            const std::string& captcha_id);

  // Snoozes the captcha.
  void SnoozeScheduledCaptcha();

  // Clears the currently scheduled captcha, if any.
  void ClearScheduledCaptcha();

#if BUILDFLAG(IS_ANDROID)
  // Android device-attestation captcha flow. The Play Integrity token is
  // obtained on the Java side between StartAttestation and AttestPaymentId.
  void StartAttestation(const std::string& payment_id,
                        AttestAndroid::OnStartAttestation callback);
  void AttestPaymentId(const std::string& payment_id,
                       const std::string& captcha_id,
                       const std::string& integrity_token,
                       const std::string& unique_value,
                       const std::string& package_name,
                       AttestAndroid::OnAttestResult callback);
#endif

 private:
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  // crux_rewards::RewardsServiceObserver:
  void OnCompleteReset(const bool success) override;
#endif

  raw_ptr<PrefService> prefs_ = nullptr;
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  raw_ptr<crux_rewards::RewardsService> rewards_service_ =
      nullptr;  // NOT OWNED
#endif
  std::unique_ptr<CruxAdaptiveCaptchaDelegate> delegate_;
  api_request_helper::APIRequestHelper api_request_helper_;
  std::unique_ptr<GetAdaptiveCaptchaChallenge> get_captcha_challenge_;
#if BUILDFLAG(IS_ANDROID)
  std::unique_ptr<AttestAndroid> attest_android_;
#endif
};

}  // namespace crux_adaptive_captcha

#endif  // CRUX_COMPONENTS_CRUX_ADAPTIVE_CAPTCHA_CRUX_ADAPTIVE_CAPTCHA_SERVICE_H_
