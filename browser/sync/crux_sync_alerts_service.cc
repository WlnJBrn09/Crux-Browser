/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/sync/crux_sync_alerts_service.h"

#include "base/check.h"
#include "crux/browser/infobars/crux_sync_account_deleted_infobar_delegate.h"
#include "crux/components/crux_sync/crux_sync_prefs.h"
#include "crux/components/sync/service/crux_sync_service_impl.h"
#include "build/build_config.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/sync/sync_service_factory.h"
#include "components/infobars/content/content_infobar_manager.h"

#if BUILDFLAG(IS_ANDROID)
#include "base/android/jni_android.h"
#include "crux/build/android/jni_headers/CruxSyncAccountDeletedInformer_jni.h"
#else
#include "crux/browser/infobars/sync_cannot_run_infobar_delegate.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface_iterator.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"
#endif

using syncer::CruxSyncServiceImpl;
using syncer::SyncService;

CruxSyncAlertsService::CruxSyncAlertsService(Profile* profile)
    : profile_(profile) {
  if (SyncServiceFactory::IsSyncAllowed(profile)) {
    SyncService* service = SyncServiceFactory::GetForProfile(profile_);

    if (service) {
      DCHECK(!sync_service_observer_.IsObservingSource(service));
      sync_service_observer_.AddObservation(service);
    }
  }
}

CruxSyncAlertsService::~CruxSyncAlertsService() {}

void CruxSyncAlertsService::OnStateChanged(SyncService* service) {
  // Use profile prefs directly for boolean checks — safe regardless of whether
  // |service| is a CruxSyncServiceImpl or a test double (e.g.
  // TestSyncService).
  crux_sync::Prefs prefs(profile_->GetPrefs());

  if (prefs.IsSyncAccountDeletedNoticePending()) {
    ShowInfobar();
  }

#if !BUILDFLAG(IS_ANDROID)
  if (!prefs.IsFailedDecryptSeedNoticeDismissed() &&
      !prefs.GetEncryptedSeed().empty()) {
    // Only cast to CruxSyncServiceImpl here, after the early returns above
    // have already guarded us. In tests without a sync chain configured,
    // GetEncryptedSeed() is empty and we never reach this point.
    auto* crux_sync_service = static_cast<CruxSyncServiceImpl*>(service);
    auto seed = crux_sync_service->GetSeed();
    if (!seed.has_value() &&
        seed.error() ==
            syncer::CruxSyncServiceImpl::GetSeedStatusEnum::kDecryptFailed) {
      ShowSyncCannotRunInfobar();
    }
  }
#endif
}

void CruxSyncAlertsService::OnSyncShutdown(SyncService* sync_service) {
  if (sync_service_observer_.IsObservingSource(sync_service)) {
    sync_service_observer_.RemoveObservation(sync_service);
  }
}

void CruxSyncAlertsService::ShowSyncCannotRunInfobar() {
#if !BUILDFLAG(IS_ANDROID)
  BrowserWindowInterface* browser =
      GetLastActiveBrowserWindowInterfaceWithAnyProfile();
  if (browser) {
    content::WebContents* active_web_contents =
        browser->GetTabStripModel()->GetActiveWebContents();
    if (active_web_contents) {
      infobars::ContentInfoBarManager* infobar_manager =
          infobars::ContentInfoBarManager::FromWebContents(active_web_contents);
      if (infobar_manager) {
        SyncCannotRunInfoBarDelegate::Create(infobar_manager, browser);
      }
    }
  }
#endif
}

void CruxSyncAlertsService::ShowInfobar() {
#if BUILDFLAG(IS_ANDROID)
  JNIEnv* env = base::android::AttachCurrentThread();
  Java_CruxSyncAccountDeletedInformer_show(env);
#else
  BrowserWindowInterface* browser =
      GetLastActiveBrowserWindowInterfaceWithAnyProfile();
  if (browser) {
    content::WebContents* active_web_contents =
        browser->GetTabStripModel()->GetActiveWebContents();
    if (active_web_contents) {
      CruxSyncAccountDeletedInfoBarDelegate::Create(active_web_contents,
                                                     profile_);
    }
  }
#endif
}
