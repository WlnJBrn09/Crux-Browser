/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/ml/transformation/distribution_transformation.h"

#include <vector>

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/ml/data/text_data.h"
#include "crux/components/crux_ads/core/internal/ml/data/vector_data.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads::ml {

class CruxAdsDistributionTransformationTest : public test::TestBase {};

TEST_F(CruxAdsDistributionTransformationTest, ToDistribution) {
  // Arrange
  constexpr double kTolerance = 1e-6;

  VectorData vector_data({1.0, 2.0, 4.0, 0.03, 0.0});
  std::unique_ptr<Data> data = std::make_unique<VectorData>(vector_data);

  const DistributionTransformation to_distribution;

  // Act
  data = to_distribution.Apply(data);
  ASSERT_EQ(DataType::kVector, data->GetType());
  const VectorData* const transformed_vector_data =
      static_cast<VectorData*>(data.get());
  const std::vector<float> transformed_vector_values =
      transformed_vector_data->GetData();

  // Assert
  ASSERT_THAT(transformed_vector_values, ::testing::SizeIs(5));
  EXPECT_LT(std::fabs(0.14224751 - transformed_vector_values.at(0)),
            kTolerance);
  EXPECT_LT(std::fabs(0.28449502 - transformed_vector_values.at(1)),
            kTolerance);
  EXPECT_LT(std::fabs(0.56899004 - transformed_vector_values.at(2)),
            kTolerance);
  EXPECT_LT(std::fabs(0.00426743 - transformed_vector_values.at(3)),
            kTolerance);
  EXPECT_LT(std::fabs(0.0 - transformed_vector_values.at(4)), kTolerance);
}

TEST_F(CruxAdsDistributionTransformationTest, ZeroVector) {
  // Arrange
  constexpr double kTolerance = 1e-6;

  VectorData vector_data({0, 0, 0, 0, 0});
  std::unique_ptr<Data> data = std::make_unique<VectorData>(vector_data);

  const DistributionTransformation to_distribution;

  // Act
  data = to_distribution.Apply(data);
  ASSERT_EQ(DataType::kVector, data->GetType());
  const VectorData* const transformed_vector_data =
      static_cast<VectorData*>(data.get());
  const std::vector<float> transformed_vector_values =
      transformed_vector_data->GetData();
  ASSERT_THAT(transformed_vector_values, ::testing::SizeIs(5));

  // Assert
  EXPECT_LT(std::fabs(0.0 - transformed_vector_values.at(0)), kTolerance);
  EXPECT_LT(std::fabs(0.0 - transformed_vector_values.at(1)), kTolerance);
  EXPECT_LT(std::fabs(0.0 - transformed_vector_values.at(2)), kTolerance);
  EXPECT_LT(std::fabs(0.0 - transformed_vector_values.at(3)), kTolerance);
  EXPECT_LT(std::fabs(0.0 - transformed_vector_values.at(4)), kTolerance);
}

TEST_F(CruxAdsDistributionTransformationTest, EmptyVector) {
  // Arrange
  VectorData vector_data;
  std::unique_ptr<Data> data = std::make_unique<VectorData>(vector_data);

  const DistributionTransformation to_distribution;

  // Act
  data = to_distribution.Apply(data);
  ASSERT_EQ(DataType::kVector, data->GetType());
  const VectorData* const transformed_vector_data =
      static_cast<VectorData*>(data.get());
  const std::vector<float> transformed_vector_values =
      transformed_vector_data->GetData();

  // Assert
  EXPECT_THAT(transformed_vector_values, ::testing::IsEmpty());
}

TEST_F(CruxAdsDistributionTransformationTest, NonVectorData) {
  // Arrange
  constexpr char kTestString[] = "this is a test string";
  std::unique_ptr<Data> data = std::make_unique<TextData>(kTestString);

  const DistributionTransformation to_distribution;

  // Act
  data = to_distribution.Apply(data);

  // Assert
  EXPECT_FALSE(data);
}

}  // namespace crux_ads::ml
