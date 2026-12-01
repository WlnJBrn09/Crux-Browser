/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/sync/service/crux_sync_auth_manager.h"

#include <memory>

#include "base/strings/strcat.h"
#include "base/test/task_environment.h"
#include "base/time/time.h"
#include "crux/components/crux_sync/network_time_helper.h"
#include "crux/components/constants/crux_services_key.h"
#include "crux/components/constants/network_constants.h"
#include "components/signin/public/identity_manager/account_managed_status_finder_outcome.h"
#include "components/signin/public/identity_manager/identity_test_environment.h"
#include "components/sync/engine/sync_credentials.h"
#include "services/network/test/test_url_loader_factory.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace syncer {

namespace {

constexpr char kSyncCode[] =
    "badge unique kiwi orient spring venue piano "
    "lake admit ill roof brother grant hour better "
    "proud cabbage fee slow economy wage final fox cancel";

constexpr char kAccessToken[] =
    "MzEzMjMzMzQzNTM2Mzd8MDBGNkExNjgxODkxQzU5RDZGMEYwNkVDQ0VGQzBFMTQ3QjA2NDE2RD"
    "EzNzE0QkQ3MzE3ODJGRjE1NUZFNjMxMTNBNTE2Qzk2NTFFM0ZGQTEyRDhDMzcyQTcyNUZEMzZG"
    "RjE3QUIxMDRDNDVBNTcyMDVCRkIwNjUwRjgxQ0MyMDl8NTAyMDQyMjcwQzgxNDUyNDdFRDcwQT"
    "E4Rjg3MDIyQTM5ODg2OTAwQUIzNkYyRkZGNjU1NjM1REJFNTE2NzY1RQ==";

constexpr char kAccountId[] =
    "502042270C8145247ED70A18F87022A39886900AB36F2FFF655635DBE516765E";

constexpr char kAccountEmail[] =
    "502042270C8145247ED70A18F87022A3 "
    "9886900AB36F2FFF655635DBE516765E @brave.com";

class MockDelegate : public SyncAuthManager::Delegate {
 public:
  MockDelegate() = default;
  ~MockDelegate() override = default;

  MOCK_METHOD(void, SyncAuthAccountStateChanged, (), (override));
  MOCK_METHOD(void, SyncAuthCredentialsChanged, (), (override));
};

class CruxSyncAuthManagerTest : public testing::Test {
 protected:
  CruxSyncAuthManagerTest() : identity_env_(&test_url_loader_factory_) {}

  ~CruxSyncAuthManagerTest() override = default;

  void TearDown() override {
    // Undo SetNetworkTime(); the helper is a process-wide singleton.
    crux_sync::NetworkTimeHelper::GetInstance()->SetNetworkTimeForTest(
        base::Time());
  }

  std::unique_ptr<CruxSyncAuthManager> CreateAuthManager() {
    return std::make_unique<CruxSyncAuthManager>(
        identity_env_.identity_manager(), &delegate_);
  }

  void SetNetworkTime() {
    crux_sync::NetworkTimeHelper::GetInstance()->SetNetworkTimeForTest(
        base::Time::FromMillisecondsSinceUnixEpoch(1234567));
  }

  MockDelegate& delegate() { return delegate_; }

 private:
  base::test::TaskEnvironment task_environment_;
  network::TestURLLoaderFactory test_url_loader_factory_;
  signin::IdentityTestEnvironment identity_env_;
  testing::NiceMock<MockDelegate> delegate_;
};

TEST_F(CruxSyncAuthManagerTest, IgnoresEventsIfNotRegistered) {
  EXPECT_CALL(delegate(), SyncAuthAccountStateChanged).Times(0);
  EXPECT_CALL(delegate(), SyncAuthCredentialsChanged).Times(0);
  auto auth_manager = CreateAuthManager();

  // Fire some auth events. We haven't called RegisterForAuthNotifications, so
  // none of this should result in any callback calls.
  auth_manager->DeriveSigningKeys(kSyncCode);
  // Without RegisterForAuthNotifications, the active account should always be
  // reported as empty.
  EXPECT_TRUE(
      auth_manager->GetActiveAccountInfo().account_info.account_id.empty());
}

TEST_F(CruxSyncAuthManagerTest, GetAccessToken) {
  EXPECT_CALL(delegate(), SyncAuthAccountStateChanged).Times(1);
  EXPECT_CALL(delegate(), SyncAuthCredentialsChanged).Times(1);
  auto auth_manager = CreateAuthManager();

  SetNetworkTime();
  auth_manager->RegisterForAuthNotifications();
  auth_manager->DeriveSigningKeys(kSyncCode);
  auth_manager->ConnectionOpened();

  const std::string kCruxServerKeyHeaderString = base::StrCat(
      {kCruxServicesKeyHeader, ": ", BUILDFLAG(CRUX_SERVICES_KEY)});

  ASSERT_EQ(auth_manager->GetCredentials().access_token_info.token,
            base::StrCat({kAccessToken, "\r\n", kCruxServerKeyHeaderString}));

  EXPECT_TRUE(auth_manager->GetActiveAccountInfo().is_sync_consented);
  EXPECT_EQ(auth_manager->GetActiveAccountInfo().account_info.account_id,
            CoreAccountId::FromString(kAccountId));
  EXPECT_EQ(auth_manager->GetActiveAccountInfo().account_info.email,
            kAccountEmail);
}

TEST_F(CruxSyncAuthManagerTest, Reset) {
  EXPECT_CALL(delegate(), SyncAuthAccountStateChanged).Times(2);
  EXPECT_CALL(delegate(), SyncAuthCredentialsChanged).Times(1);
  auto auth_manager = CreateAuthManager();

  SetNetworkTime();
  auth_manager->RegisterForAuthNotifications();
  auth_manager->DeriveSigningKeys(kSyncCode);
  auth_manager->ConnectionOpened();

  auth_manager->ResetKeys();
  EXPECT_TRUE(auth_manager->GetCredentials().access_token_info.token.empty());
  EXPECT_FALSE(auth_manager->GetActiveAccountInfo().is_sync_consented);
  EXPECT_TRUE(
      auth_manager->GetActiveAccountInfo().account_info.account_id.empty());
}

TEST_F(CruxSyncAuthManagerTest, ManagedStatusResolvedForFakeAccount) {
  auto auth_manager = CreateAuthManager();

  auth_manager->RegisterForAuthNotifications();
  // Before any account exists, the managed status is unresolved.
  EXPECT_TRUE(
      auth_manager->GetActiveAccountInfo().account_info.account_id.empty());
  EXPECT_EQ(auth_manager->GetActiveAccountInfo().managed_status,
            signin::AccountManagedStatusFinderOutcome::kPending);

  auth_manager->DeriveSigningKeys(kSyncCode);

  // Crux's fake @brave.com account has no refresh token, so
  // AccountManagedStatusFinder can never resolve it.
  // StartDeterminingAccountType must therefore force a resolved (non-managed)
  // consumer status; otherwise the status stays kPending and the
  // SyncServiceImpl gates block sync startup forever (upstream removed
  // kSyncDetermineAccountManagedStatus, crrev.com/c/8130725).
  EXPECT_FALSE(
      auth_manager->GetActiveAccountInfo().account_info.account_id.empty());
  EXPECT_EQ(auth_manager->GetActiveAccountInfo().managed_status,
            signin::AccountManagedStatusFinderOutcome::kConsumerWellKnown);
}

TEST_F(CruxSyncAuthManagerTest, MalformedSyncCode) {
  EXPECT_CALL(delegate(), SyncAuthAccountStateChanged).Times(0);
  EXPECT_CALL(delegate(), SyncAuthCredentialsChanged).Times(0);
  auto auth_manager = CreateAuthManager();

  SetNetworkTime();
  auth_manager->RegisterForAuthNotifications();

  auth_manager->DeriveSigningKeys("");
  EXPECT_TRUE(
      auth_manager->GetActiveAccountInfo().account_info.account_id.empty());

  auth_manager->DeriveSigningKeys("crux5566");
  EXPECT_TRUE(
      auth_manager->GetActiveAccountInfo().account_info.account_id.empty());
}

}  // namespace

}  // namespace syncer
