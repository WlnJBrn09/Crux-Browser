/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_wallet/browser/cardano/cardano_provider_impl.h"

#include <memory>
#include <optional>
#include <utility>
#include <vector>

#include "base/test/bind.h"
#include "base/test/scoped_feature_list.h"
#include "base/test/task_environment.h"
#include "base/test/test_future.h"
#include "crux/components/crux_wallet/browser/crux_wallet_service.h"
#include "crux/components/crux_wallet/browser/cardano/cardano_wallet_service.h"
#include "crux/components/crux_wallet/browser/keyring_service.h"
#include "crux/components/crux_wallet/browser/pref_names.h"
#include "crux/components/crux_wallet/browser/test_utils.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "crux/components/crux_wallet/common/features.h"
#include "crux/components/crux_wallet/common/test_utils.h"
#include "components/grit/crux_components_strings.h"
#include "components/sync_preferences/testing_pref_service_syncable.h"
#include "services/network/public/cpp/weak_wrapper_shared_url_loader_factory.h"
#include "services/network/test/test_url_loader_factory.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "ui/base/l10n/l10n_util.h"

using base::test::TestFuture;
using testing::_;

namespace crux_wallet {

namespace {

class MockCruxWalletProviderDelegate : public CruxWalletProviderDelegate {
 public:
  MockCruxWalletProviderDelegate() = default;
  ~MockCruxWalletProviderDelegate() override {}

  MOCK_METHOD0(IsTabVisible, bool());
  MOCK_METHOD1(ShowPanel, void(const url::Origin&));
  MOCK_METHOD0(ShowWalletBackup, void());
  MOCK_METHOD0(UnlockWallet, void());
  MOCK_METHOD0(WalletInteractionDetected, void());
  MOCK_METHOD2(ShowAccountCreation,
               void(mojom::CoinType type, const url::Origin& origin));
  MOCK_METHOD4(RequestPermissions,
               void(mojom::CoinType type,
                    const std::vector<std::string>& accounts,
                    const url::Origin& origin,
                    RequestPermissionsCallback));
  MOCK_METHOD2(IsAccountAllowed,
               bool(mojom::CoinType type, const std::string& account));
  MOCK_METHOD2(GetAllowedAccounts,
               std::optional<std::vector<std::string>>(
                   mojom::CoinType type,
                   const std::vector<std::string>& accounts));
  MOCK_METHOD1(IsPermissionDenied, bool(mojom::CoinType type));
  MOCK_METHOD1(AddSolanaConnectedAccount, void(const std::string& account));
  MOCK_METHOD1(RemoveSolanaConnectedAccount, void(const std::string& account));
  MOCK_METHOD1(IsSolanaAccountConnected, bool(const std::string& account));
};

}  // namespace

class CardanoProviderImplUnitTest : public testing::Test {
 public:
  CardanoProviderImplUnitTest() = default;
  ~CardanoProviderImplUnitTest() override = default;

  void SetUp() override {
    RegisterLocalStatePrefs(local_state_.registry());
    RegisterProfilePrefs(prefs_.registry());
    RegisterProfilePrefsForMigration(prefs_.registry());
    crux_wallet_service_ = std::make_unique<CruxWalletService>(
        url_loader_factory_.GetSafeWeakWrapper(),
        TestCruxWalletServiceDelegate::Create(), &prefs_, &local_state_);
    provider_ = std::make_unique<CardanoProviderImpl>(
        *crux_wallet_service_, base::BindLambdaForTesting([]() {
          std::unique_ptr<CruxWalletProviderDelegate> result =
              std::make_unique<
                  testing::NiceMock<MockCruxWalletProviderDelegate>>();
          return result;
        }),
        url::Origin::Create(GURL("https://brave.com")));
  }

  void CreateWallet() {
    AccountUtils(keyring_service())
        .CreateWallet(kMnemonicAbandonAbandon, kTestWalletPassword);
  }

  mojom::AccountInfoPtr AddAccount() {
    return keyring_service()->AddAccountSync(
        mojom::CoinType::ADA, mojom::KeyringId::kCardanoMainnet, "New Account");
  }

  void UnlockWallet() {
    TestFuture<bool> future;
    keyring_service()->Unlock("crux", future.GetCallback());
    ASSERT_TRUE(future.Get());
  }

  CardanoProviderImpl* provider() { return provider_.get(); }

  MockCruxWalletProviderDelegate* delegate() {
    return static_cast<MockCruxWalletProviderDelegate*>(
        provider()->delegate());
  }

  CruxWalletService* crux_wallet_service() {
    return crux_wallet_service_.get();
  }

  KeyringService* keyring_service() {
    return crux_wallet_service_->keyring_service();
  }

  CardanoWalletService* cardano_wallet_service() {
    return crux_wallet_service_->GetCardanoWalletService();
  }

 private:
  base::test::TaskEnvironment task_environment_;
  base::test::ScopedFeatureList feature_list_{
      features::kCruxWalletCardanoFeature};

  base::ScopedTempDir temp_dir_;
  sync_preferences::TestingPrefServiceSyncable prefs_;
  sync_preferences::TestingPrefServiceSyncable local_state_;
  network::TestURLLoaderFactory url_loader_factory_;
  std::unique_ptr<CruxWalletService> crux_wallet_service_;

  std::unique_ptr<CardanoProviderImpl> provider_;
};

TEST_F(CardanoProviderImplUnitTest, Enable_PermissionApproved) {
  CreateWallet();
  UnlockWallet();
  auto added_account = AddAccount();

  ON_CALL(*delegate(), GetAllowedAccounts(_, _))
      .WillByDefault(
          [&](mojom::CoinType coin, const std::vector<std::string>& accounts) {
            EXPECT_EQ(coin, mojom::CoinType::ADA);
            EXPECT_EQ(accounts.size(), 1u);
            EXPECT_EQ(accounts[0], added_account->account_id->unique_key);
            return std::vector<std::string>(
                {added_account->account_id->unique_key});
          });

  ON_CALL(*delegate(), RequestPermissions(_, _, _, _))
      .WillByDefault(
          [&](mojom::CoinType coin, const std::vector<std::string>& accounts,
              const url::Origin& origin,
              MockCruxWalletProviderDelegate::RequestPermissionsCallback
                  callback) {
            EXPECT_EQ(origin.GetURL(), GURL("https://brave.com"));
            EXPECT_EQ(coin, mojom::CoinType::ADA);
            EXPECT_EQ(accounts.size(), 1u);
            EXPECT_EQ(accounts[0], added_account->account_id->unique_key);
            std::move(callback).Run(
                mojom::RequestPermissionsError::kNone,
                std::vector<std::string>(
                    {added_account->account_id->unique_key}));
          });

  ON_CALL(*delegate(), IsTabVisible()).WillByDefault([&]() { return true; });

  EXPECT_CALL(*delegate(), WalletInteractionDetected()).Times(1);

  TestFuture<mojo::PendingRemote<mojom::CardanoApi>,
             mojom::CardanoProviderErrorBundlePtr>
      future;
  provider()->Enable(future.GetCallback());
  EXPECT_TRUE(future.Get<0>());
  EXPECT_FALSE(future.Get<1>());
}

TEST_F(CardanoProviderImplUnitTest, IsEnabled) {
  CreateWallet();
  UnlockWallet();
  auto added_account = AddAccount();

  ON_CALL(*delegate(), GetAllowedAccounts(_, _))
      .WillByDefault(
          [&](mojom::CoinType coin, const std::vector<std::string>& accounts) {
            EXPECT_EQ(coin, mojom::CoinType::ADA);
            EXPECT_EQ(accounts.size(), 1u);
            EXPECT_EQ(accounts[0], added_account->account_id->unique_key);
            return std::vector<std::string>(
                {added_account->account_id->unique_key});
          });

  ON_CALL(*delegate(), IsTabVisible()).WillByDefault([&]() { return true; });

  TestFuture<bool> future;
  provider()->IsEnabled(future.GetCallback());
  EXPECT_TRUE(future.Take());
}

TEST_F(CardanoProviderImplUnitTest, IsEnabled_AllowedAccountsFailed) {
  CreateWallet();
  UnlockWallet();
  auto added_account = AddAccount();

  ON_CALL(*delegate(), GetAllowedAccounts(_, _))
      .WillByDefault(
          [&](mojom::CoinType coin, const std::vector<std::string>& accounts) {
            return std::nullopt;
          });

  ON_CALL(*delegate(), IsTabVisible()).WillByDefault([&]() { return true; });

  TestFuture<bool> future;
  provider()->IsEnabled(future.GetCallback());
  EXPECT_FALSE(future.Take());
}

TEST_F(CardanoProviderImplUnitTest, IsEnabled_TabNotVisible) {
  CreateWallet();
  UnlockWallet();
  auto added_account = AddAccount();

  ON_CALL(*delegate(), GetAllowedAccounts(_, _))
      .WillByDefault(
          [&](mojom::CoinType coin, const std::vector<std::string>& accounts) {
            EXPECT_EQ(coin, mojom::CoinType::ADA);
            EXPECT_EQ(accounts.size(), 1u);
            EXPECT_EQ(accounts[0], added_account->account_id->unique_key);
            return std::vector<std::string>(
                {added_account->account_id->unique_key});
          });

  ON_CALL(*delegate(), IsTabVisible()).WillByDefault([&]() { return false; });

  TestFuture<bool> future;
  provider()->IsEnabled(future.GetCallback());
  EXPECT_FALSE(future.Take());
}

TEST_F(CardanoProviderImplUnitTest, IsEnabled_WalletNotCreated) {
  ON_CALL(*delegate(), IsTabVisible()).WillByDefault([&]() { return true; });

  TestFuture<bool> future;
  provider()->IsEnabled(future.GetCallback());
  EXPECT_FALSE(future.Take());
}

TEST_F(CardanoProviderImplUnitTest, IsEnabled_AccountNotCreated) {
  CreateWallet();
  UnlockWallet();

  ON_CALL(*delegate(), IsTabVisible()).WillByDefault([&]() { return true; });

  TestFuture<bool> future;
  provider()->IsEnabled(future.GetCallback());
  EXPECT_FALSE(future.Take());
}

TEST_F(CardanoProviderImplUnitTest, IsEnabled_NoAllowedAccounts) {
  CreateWallet();
  UnlockWallet();
  auto added_account = AddAccount();

  ON_CALL(*delegate(), GetAllowedAccounts(_, _))
      .WillByDefault(
          [&](mojom::CoinType coin, const std::vector<std::string>& accounts) {
            EXPECT_EQ(coin, mojom::CoinType::ADA);
            EXPECT_EQ(accounts.size(), 1u);
            EXPECT_EQ(accounts[0], added_account->account_id->unique_key);
            return std::vector<std::string>();
          });

  ON_CALL(*delegate(), IsTabVisible()).WillByDefault([&]() { return true; });

  TestFuture<bool> future;
  provider()->IsEnabled(future.GetCallback());
  EXPECT_FALSE(future.Take());
}

TEST_F(CardanoProviderImplUnitTest, IsEnabled_WalletLocked) {
  CreateWallet();
  // Account exists, so the locked state is what makes IsEnabled return false.
  auto added_account = AddAccount();
  ASSERT_TRUE(added_account);
  keyring_service()->Lock();

  // The lock check short-circuits before the permissions are queried.
  EXPECT_CALL(*delegate(), GetAllowedAccounts(_, _)).Times(0);

  ON_CALL(*delegate(), IsTabVisible()).WillByDefault([&]() { return true; });

  TestFuture<bool> future;
  provider()->IsEnabled(future.GetCallback());
  EXPECT_FALSE(future.Take());
}

TEST_F(CardanoProviderImplUnitTest, Enable_OnWalletUnlock_PermissionApproved) {
  CreateWallet();
  auto added_account = AddAccount();

  ON_CALL(*delegate(), GetAllowedAccounts(_, _))
      .WillByDefault(
          [&](mojom::CoinType coin, const std::vector<std::string>& accounts) {
            EXPECT_EQ(coin, mojom::CoinType::ADA);
            EXPECT_EQ(accounts.size(), 1u);
            EXPECT_EQ(accounts[0], added_account->account_id->unique_key);
            return std::vector<std::string>(
                {added_account->account_id->unique_key});
          });

  ON_CALL(*delegate(), IsTabVisible()).WillByDefault([&]() { return true; });

  keyring_service()->Lock();

  TestFuture<mojo::PendingRemote<mojom::CardanoApi>,
             mojom::CardanoProviderErrorBundlePtr>
      first_future;
  provider()->Enable(first_future.GetCallback());

  {
    // Request will be rejected because it is still waiting for wallet unlock.
    TestFuture<mojo::PendingRemote<mojom::CardanoApi>,
               mojom::CardanoProviderErrorBundlePtr>
        future;
    provider()->Enable(future.GetCallback());
    EXPECT_FALSE(future.Get<0>());
    EXPECT_TRUE(future.Get<1>());
  }

  ON_CALL(*delegate(), RequestPermissions(_, _, _, _))
      .WillByDefault(
          [&](mojom::CoinType coin, const std::vector<std::string>& accounts,
              const url::Origin& origin,
              MockCruxWalletProviderDelegate::RequestPermissionsCallback
                  callback) {
            EXPECT_EQ(origin.GetURL(), GURL("https://brave.com"));
            EXPECT_EQ(coin, mojom::CoinType::ADA);
            EXPECT_EQ(accounts.size(), 1u);
            EXPECT_EQ(accounts[0], added_account->account_id->unique_key);
            std::move(callback).Run(
                mojom::RequestPermissionsError::kNone,
                std::vector<std::string>(
                    {added_account->account_id->unique_key}));
          });

  UnlockWallet();

  EXPECT_TRUE(first_future.Get<0>());
  EXPECT_FALSE(first_future.Get<1>());
}

// The provider isn't injected without a wallet, but the request must still fail
// cleanly if one is reset while a page holds a provider.
TEST_F(CardanoProviderImplUnitTest, NoWallet) {
  ON_CALL(*delegate(), IsTabVisible()).WillByDefault([&]() { return true; });
  EXPECT_CALL(*delegate(), WalletInteractionDetected()).Times(1);
  // Without a wallet there is nothing to create an account in or to ask
  // permissions for.
  EXPECT_CALL(*delegate(), ShowAccountCreation(_, _)).Times(0);
  EXPECT_CALL(*delegate(), RequestPermissions(_, _, _, _)).Times(0);

  base::test::TestFuture<mojo::PendingRemote<mojom::CardanoApi>,
                         mojom::CardanoProviderErrorBundlePtr>
      future;
  provider()->Enable(future.GetCallback());

  EXPECT_FALSE(future.Get<0>());
  EXPECT_EQ(future.Get<1>(),
            mojom::CardanoProviderErrorBundle::New(
                -3, l10n_util::GetStringUTF8(IDS_WALLET_USER_REJECTED_REQUEST),
                nullptr));
}

TEST_F(CardanoProviderImplUnitTest, AccCreation) {
  CreateWallet();

  ON_CALL(*delegate(), IsTabVisible()).WillByDefault([&]() { return true; });
  EXPECT_CALL(*delegate(), ShowAccountCreation(
                               testing::Eq(mojom::CoinType::ADA), testing::_))
      .Times(1);
  EXPECT_CALL(*delegate(), WalletInteractionDetected()).Times(1);

  base::test::TestFuture<mojo::PendingRemote<mojom::CardanoApi>,
                         mojom::CardanoProviderErrorBundlePtr>
      future;
  provider()->Enable(future.GetCallback());

  EXPECT_FALSE(future.Get<0>());
  EXPECT_TRUE(future.Get<1>());
}

TEST_F(CardanoProviderImplUnitTest,
       EnableFails_OnWalletUnlock_PermissionDenied) {
  CreateWallet();
  UnlockWallet();
  auto added_account = AddAccount();

  ON_CALL(*delegate(), GetAllowedAccounts(_, _))
      .WillByDefault(
          [&](mojom::CoinType coin, const std::vector<std::string>& accounts) {
            EXPECT_EQ(coin, mojom::CoinType::ADA);
            EXPECT_EQ(accounts.size(), 1u);
            EXPECT_EQ(accounts[0], added_account->account_id->unique_key);
            return std::vector<std::string>();
          });

  ON_CALL(*delegate(), IsTabVisible()).WillByDefault([&]() { return true; });

  ON_CALL(*delegate(), RequestPermissions(_, _, _, _))
      .WillByDefault(
          [&](mojom::CoinType coin, const std::vector<std::string>& accounts,
              const url::Origin& origin,
              MockCruxWalletProviderDelegate::RequestPermissionsCallback
                  callback) {
            EXPECT_EQ(origin.GetURL(), GURL("https://brave.com"));
            EXPECT_EQ(coin, mojom::CoinType::ADA);
            EXPECT_EQ(accounts.size(), 1u);
            EXPECT_EQ(accounts[0], added_account->account_id->unique_key);
            std::move(callback).Run(mojom::RequestPermissionsError::kInternal,
                                    std::vector<std::string>());
          });

  TestFuture<mojo::PendingRemote<mojom::CardanoApi>,
             mojom::CardanoProviderErrorBundlePtr>
      future;
  provider()->Enable(future.GetCallback());
  EXPECT_FALSE(future.Get<0>());
  EXPECT_TRUE(future.Get<1>());
}

TEST_F(CardanoProviderImplUnitTest, EnableFails_OnWalletUnlock_TabNotActive) {
  CreateWallet();
  UnlockWallet();
  auto added_account = AddAccount();

  ON_CALL(*delegate(), GetAllowedAccounts(_, _))
      .WillByDefault(
          [&](mojom::CoinType coin, const std::vector<std::string>& accounts) {
            EXPECT_EQ(coin, mojom::CoinType::ADA);
            EXPECT_EQ(accounts.size(), 1u);
            EXPECT_EQ(accounts[0], added_account->account_id->unique_key);
            return std::vector<std::string>();
          });

  ON_CALL(*delegate(), IsTabVisible()).WillByDefault([&]() { return false; });

  TestFuture<mojo::PendingRemote<mojom::CardanoApi>,
             mojom::CardanoProviderErrorBundlePtr>
      future;
  provider()->Enable(future.GetCallback());
  EXPECT_FALSE(future.Get<0>());
  EXPECT_TRUE(future.Get<1>());
}

}  // namespace crux_wallet
