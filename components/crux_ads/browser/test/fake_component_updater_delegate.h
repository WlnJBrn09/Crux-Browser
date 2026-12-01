/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_BROWSER_TEST_FAKE_COMPONENT_UPDATER_DELEGATE_H_
#define CRUX_COMPONENTS_CRUX_ADS_BROWSER_TEST_FAKE_COMPONENT_UPDATER_DELEGATE_H_

#include <cstdint>
#include <string>

#include "base/containers/span.h"
#include "base/functional/callback.h"
#include "base/memory/scoped_refptr.h"
#include "base/task/sequenced_task_runner.h"
#include "crux/components/crux_component_updater/browser/crux_component.h"
#include "crypto/sha2.h"

class PrefService;

namespace crux_ads::test {

// Minimal no-op `CruxComponent::Delegate` for use in unit tests that need a
// `ResourceComponent` without a real component updater.
class FakeComponentUpdaterDelegate final
    : public crux_component_updater::CruxComponent::Delegate {
 public:
  FakeComponentUpdaterDelegate();

  FakeComponentUpdaterDelegate(const FakeComponentUpdaterDelegate&) = delete;
  FakeComponentUpdaterDelegate& operator=(const FakeComponentUpdaterDelegate&) =
      delete;

  ~FakeComponentUpdaterDelegate() override;

  void Register(const std::string& /*component_name*/,
                base::span<const uint8_t, crypto::kSHA256Length>
                /*component_public_key_sha256*/,
                base::OnceClosure registered_callback,
                crux_component_updater::CruxComponent::ReadyCallback
                /*ready_callback*/) override;

  bool Unregister(const std::string& /*component_id*/) override;

  void EnsureInstalled(const std::string& /*component_id*/) override {}

  void AddObserver(crux_component_updater::CruxComponent::ComponentObserver*
                   /*observer*/) override {}

  void RemoveObserver(
      crux_component_updater::CruxComponent::ComponentObserver*
      /*observer*/) override {}

  scoped_refptr<base::SequencedTaskRunner> GetTaskRunner() override;

  const std::string& locale() const override;

  PrefService* local_state() override;
};

}  // namespace crux_ads::test

#endif  // CRUX_COMPONENTS_CRUX_ADS_BROWSER_TEST_FAKE_COMPONENT_UPDATER_DELEGATE_H_
