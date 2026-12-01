/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/batch_dleq_proof.h"

#include <sstream>

#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/blinded_token.h"  // IWYU pragma: keep
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/public_key.h"  // IWYU pragma: keep
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/signed_token.h"  // IWYU pragma: keep
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/signing_key.h"  // IWYU pragma: keep
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/blinded_token_test_util.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/challenge_bypass_ristretto_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/public_key_test_util.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/signed_token_test_util.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/signing_key_test_util.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/token_test_util.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/unblinded_token_test_util.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/token.h"  // IWYU pragma: keep
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/unblinded_token.h"  // IWYU pragma: keep
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsBatchDLEQProofTest : public test::TestBase {};

TEST_F(CruxAdsBatchDLEQProofTest, FailToInitialize) {
  // Arrange
  const cbr::BatchDLEQProof batch_dleq_proof;

  // Act & Assert
  EXPECT_FALSE(batch_dleq_proof.has_value());
}

TEST_F(CruxAdsBatchDLEQProofTest, FailToInitializeWithEmptyBase64) {
  // Arrange
  const cbr::BatchDLEQProof batch_dleq_proof("");

  // Act & Assert
  EXPECT_FALSE(batch_dleq_proof.has_value());
}

TEST_F(CruxAdsBatchDLEQProofTest, FailToInitializeWithInvalidBase64) {
  // Arrange
  const cbr::BatchDLEQProof batch_dleq_proof(cbr::test::kInvalidBase64);

  // Act & Assert
  EXPECT_FALSE(batch_dleq_proof.has_value());
}

TEST_F(CruxAdsBatchDLEQProofTest, FailToInitializeWithInvalidBlindedTokens) {
  // Arrange
  const cbr::BatchDLEQProof batch_dleq_proof(
      cbr::test::GetInvalidBlindedTokens(), cbr::test::GetSignedTokens(),
      cbr::test::GetSigningKey());

  // Act & Assert
  EXPECT_FALSE(batch_dleq_proof.has_value());
}

TEST_F(CruxAdsBatchDLEQProofTest, FailToInitializeWithInvalidSignedTokens) {
  // Arrange
  const cbr::BatchDLEQProof batch_dleq_proof(
      cbr::test::GetBlindedTokens(), cbr::test::GetInvalidSignedTokens(),
      cbr::test::GetSigningKey());

  // Act & Assert
  EXPECT_FALSE(batch_dleq_proof.has_value());
}

TEST_F(CruxAdsBatchDLEQProofTest, FailToInitializeWithInvalidSigningKey) {
  // Arrange
  const cbr::BatchDLEQProof batch_dleq_proof(cbr::test::GetBlindedTokens(),
                                             cbr::test::GetSignedTokens(),
                                             cbr::test::GetInvalidSigningKey());

  // Act & Assert
  EXPECT_FALSE(batch_dleq_proof.has_value());
}

TEST_F(CruxAdsBatchDLEQProofTest, DecodeBase64) {
  // Act
  const cbr::BatchDLEQProof batch_dleq_proof =
      cbr::BatchDLEQProof::DecodeBase64(cbr::test::kBatchDLEQProofBase64);

  // Assert
  EXPECT_TRUE(batch_dleq_proof.has_value());
}

TEST_F(CruxAdsBatchDLEQProofTest, FailToDecodeEmptyBase64) {
  // Act
  const cbr::BatchDLEQProof batch_dleq_proof =
      cbr::BatchDLEQProof::DecodeBase64("");

  // Assert
  EXPECT_FALSE(batch_dleq_proof.has_value());
}

TEST_F(CruxAdsBatchDLEQProofTest, FailToDecodeInvalidBase64) {
  // Act
  const cbr::BatchDLEQProof batch_dleq_proof =
      cbr::BatchDLEQProof::DecodeBase64(cbr::test::kInvalidBase64);

  // Assert
  EXPECT_FALSE(batch_dleq_proof.has_value());
}

TEST_F(CruxAdsBatchDLEQProofTest, EncodeBase64) {
  // Arrange
  const cbr::BatchDLEQProof batch_dleq_proof(cbr::test::kBatchDLEQProofBase64);

  // Act & Assert
  EXPECT_EQ(cbr::test::kBatchDLEQProofBase64, batch_dleq_proof.EncodeBase64());
}

TEST_F(CruxAdsBatchDLEQProofTest, FailToEncodeBase64WhenUninitialized) {
  // Arrange
  const cbr::BatchDLEQProof batch_dleq_proof;

  // Act & Assert
  EXPECT_FALSE(batch_dleq_proof.EncodeBase64());
}

TEST_F(CruxAdsBatchDLEQProofTest, Verify) {
  // Arrange
  cbr::BatchDLEQProof batch_dleq_proof(cbr::test::kBatchDLEQProofBase64);

  // Act & Assert
  EXPECT_TRUE(batch_dleq_proof.Verify(cbr::test::GetBlindedTokens(),
                                      cbr::test::GetSignedTokens(),
                                      cbr::test::GetPublicKey()));
}

TEST_F(CruxAdsBatchDLEQProofTest, FailToVerifyWhenUninitialized) {
  // Arrange
  cbr::BatchDLEQProof batch_dleq_proof;

  // Act & Assert
  EXPECT_FALSE(batch_dleq_proof.Verify(cbr::test::GetBlindedTokens(),
                                       cbr::test::GetSignedTokens(),
                                       cbr::test::GetPublicKey()));
}

TEST_F(CruxAdsBatchDLEQProofTest, FailToVerifyWithInvalidBlindedTokens) {
  // Arrange
  cbr::BatchDLEQProof batch_dleq_proof(cbr::test::kBatchDLEQProofBase64);

  // Act & Assert
  EXPECT_FALSE(batch_dleq_proof.Verify(cbr::test::GetInvalidBlindedTokens(),
                                       cbr::test::GetSignedTokens(),
                                       cbr::test::GetPublicKey()));
}

TEST_F(CruxAdsBatchDLEQProofTest, FailToVerifyWithInvalidSignedTokens) {
  // Arrange
  cbr::BatchDLEQProof batch_dleq_proof(cbr::test::kBatchDLEQProofBase64);

  // Act & Assert
  EXPECT_FALSE(batch_dleq_proof.Verify(cbr::test::GetBlindedTokens(),
                                       cbr::test::GetInvalidSignedTokens(),
                                       cbr::test::GetPublicKey()));
}

TEST_F(CruxAdsBatchDLEQProofTest, FailToVerifyWithMismatchingPublicKey) {
  // Arrange
  cbr::BatchDLEQProof batch_dleq_proof(cbr::test::kBatchDLEQProofBase64);

  // Act & Assert
  EXPECT_FALSE(batch_dleq_proof.Verify(cbr::test::GetBlindedTokens(),
                                       cbr::test::GetSignedTokens(),
                                       cbr::test::GetMismatchingPublicKey()));
}

TEST_F(CruxAdsBatchDLEQProofTest, FailToVerifyWithInvalidPublicKey) {
  // Arrange
  cbr::BatchDLEQProof batch_dleq_proof(cbr::test::kBatchDLEQProofBase64);

  // Act & Assert
  EXPECT_FALSE(batch_dleq_proof.Verify(cbr::test::GetBlindedTokens(),
                                       cbr::test::GetSignedTokens(),
                                       cbr::test::GetInvalidPublicKey()));
}

TEST_F(CruxAdsBatchDLEQProofTest, VerifyAndUnblind) {
  // Arrange
  cbr::BatchDLEQProof batch_dleq_proof(cbr::test::kBatchDLEQProofBase64);

  // Act & Assert
  EXPECT_EQ(cbr::test::GetUnblindedTokens(),
            batch_dleq_proof.VerifyAndUnblind(
                cbr::test::GetTokens(), cbr::test::GetBlindedTokens(),
                cbr::test::GetSignedTokens(), cbr::test::GetPublicKey()));
}

TEST_F(CruxAdsBatchDLEQProofTest, FailToVerifyAndUnblindWhenUninitialized) {
  // Arrange
  cbr::BatchDLEQProof batch_dleq_proof;

  // Act & Assert
  EXPECT_FALSE(batch_dleq_proof.VerifyAndUnblind(
      cbr::test::GetTokens(), cbr::test::GetBlindedTokens(),
      cbr::test::GetSignedTokens(), cbr::test::GetPublicKey()));
}

TEST_F(CruxAdsBatchDLEQProofTest, FailToVerifyAndUnblindWithInvalidTokens) {
  // Arrange
  cbr::BatchDLEQProof batch_dleq_proof(cbr::test::kBatchDLEQProofBase64);

  // Act & Assert
  EXPECT_FALSE(batch_dleq_proof.VerifyAndUnblind(
      cbr::test::GetInvalidTokens(), cbr::test::GetBlindedTokens(),
      cbr::test::GetSignedTokens(), cbr::test::GetPublicKey()));
}

TEST_F(CruxAdsBatchDLEQProofTest,
       FailToVerifyAndUnblindWithInvalidBlindedTokens) {
  // Arrange
  cbr::BatchDLEQProof batch_dleq_proof(cbr::test::kBatchDLEQProofBase64);

  // Act & Assert
  EXPECT_FALSE(batch_dleq_proof.VerifyAndUnblind(
      cbr::test::GetTokens(), cbr::test::GetInvalidBlindedTokens(),
      cbr::test::GetSignedTokens(), cbr::test::GetPublicKey()));
}

TEST_F(CruxAdsBatchDLEQProofTest,
       FailToVerifyAndUnblindWithInvalidSignedTokens) {
  // Arrange
  cbr::BatchDLEQProof batch_dleq_proof(cbr::test::kBatchDLEQProofBase64);

  // Act & Assert
  EXPECT_FALSE(batch_dleq_proof.VerifyAndUnblind(
      cbr::test::GetTokens(), cbr::test::GetBlindedTokens(),
      cbr::test::GetInvalidSignedTokens(), cbr::test::GetPublicKey()));
}

TEST_F(CruxAdsBatchDLEQProofTest,
       FailToVerifyAndUnblindWithMismatchingPublicKey) {
  // Arrange
  cbr::BatchDLEQProof batch_dleq_proof(cbr::test::kBatchDLEQProofBase64);

  // Act & Assert
  EXPECT_FALSE(batch_dleq_proof.VerifyAndUnblind(
      cbr::test::GetTokens(), cbr::test::GetBlindedTokens(),
      cbr::test::GetSignedTokens(), cbr::test::GetMismatchingPublicKey()));
}

TEST_F(CruxAdsBatchDLEQProofTest, FailToVerifyAndUnblindWithInvalidPublicKey) {
  // Arrange
  cbr::BatchDLEQProof batch_dleq_proof(cbr::test::kBatchDLEQProofBase64);

  // Act & Assert
  EXPECT_FALSE(batch_dleq_proof.VerifyAndUnblind(
      cbr::test::GetTokens(), cbr::test::GetBlindedTokens(),
      cbr::test::GetSignedTokens(), cbr::test::GetInvalidPublicKey()));
}

TEST_F(CruxAdsBatchDLEQProofTest, IsEqual) {
  // Arrange
  const cbr::BatchDLEQProof batch_dleq_proof(cbr::test::kBatchDLEQProofBase64);

  // Act & Assert
  EXPECT_EQ(batch_dleq_proof, batch_dleq_proof);
}

TEST_F(CruxAdsBatchDLEQProofTest, IsEqualWhenUninitialized) {
  // Arrange
  const cbr::BatchDLEQProof batch_dleq_proof;

  // Act & Assert
  EXPECT_EQ(batch_dleq_proof, batch_dleq_proof);
}

TEST_F(CruxAdsBatchDLEQProofTest, IsEmptyBase64Equal) {
  // Arrange
  const cbr::BatchDLEQProof batch_dleq_proof("");

  // Act & Assert
  EXPECT_EQ(batch_dleq_proof, batch_dleq_proof);
}

TEST_F(CruxAdsBatchDLEQProofTest, IsInvalidBase64Equal) {
  // Arrange
  const cbr::BatchDLEQProof batch_dleq_proof(cbr::test::kInvalidBase64);

  // Act & Assert
  EXPECT_EQ(batch_dleq_proof, batch_dleq_proof);
}

TEST_F(CruxAdsBatchDLEQProofTest, IsNotEqual) {
  // Arrange
  const cbr::BatchDLEQProof batch_dleq_proof(cbr::test::kBatchDLEQProofBase64);

  // Act & Assert
  const cbr::BatchDLEQProof another_batch_dleq_proof(cbr::test::kInvalidBase64);
  EXPECT_NE(another_batch_dleq_proof, batch_dleq_proof);
}

TEST_F(CruxAdsBatchDLEQProofTest, OutputStream) {
  // Arrange
  const cbr::BatchDLEQProof batch_dleq_proof(cbr::test::kBatchDLEQProofBase64);

  // Act
  std::stringstream ss;
  ss << batch_dleq_proof;

  // Assert
  EXPECT_EQ(cbr::test::kBatchDLEQProofBase64, ss.str());
}

TEST_F(CruxAdsBatchDLEQProofTest, OutputStreamWhenUninitialized) {
  // Arrange
  const cbr::BatchDLEQProof batch_dleq_proof;

  // Act
  std::stringstream ss;
  ss << batch_dleq_proof;

  // Assert
  EXPECT_THAT(ss.str(), ::testing::IsEmpty());
}

}  // namespace crux_ads
