#include "linear_algebra.h"
#include "gtest/gtest.h"

TEST(matrix_operation, sanity_check) { ASSERT_TRUE(1 == 1); }
TEST(matrix_operation, failure_cases_no_throw) {
  LA::Matrix<int> matrixA(5, 5, {});
  LA::Matrix<int> matrixB(5, 5, {});
  EXPECT_NO_THROW({ matrixA + matrixB; });
  EXPECT_NO_THROW({ matrixA.normalMultiplication(matrixB); });
}
TEST(matrix_operation, failure_cases_has_throw) {
  LA::Matrix<int> matrixA(5, 5, {});
  LA::Matrix<int> matrixB(5, 6, {});
  EXPECT_ANY_THROW({ matrixA + matrixB; });
  EXPECT_NO_THROW({ matrixA.normalMultiplication(matrixB); });
  EXPECT_ANY_THROW({ matrixB.normalMultiplication(matrixA); });
}
TEST(matrix_initialization, zero_length_data) {
  EXPECT_NO_THROW({ LA::Matrix<int> matrixC(1, 2, {}); });
  EXPECT_NO_THROW({ LA::Matrix<int> matrixC(10, 22, {}); });
  EXPECT_ANY_THROW({ LA::Matrix<int> matrixC(0, 0, {}); });
}
TEST(matrix_initialization, mismatched_length_data) {
  EXPECT_ANY_THROW({ LA::Matrix<int> matrixC(1, 2, {1}); });
  EXPECT_ANY_THROW({ LA::Matrix<int> matrixC(10, 22, {3, 4, 2, 10, 2}); });
  EXPECT_ANY_THROW({ LA::Matrix<int> matrixC(-1, 22, {3, 4, 3}); });
  EXPECT_ANY_THROW({ LA::Matrix<int> matrixC(0, 22, {3, 4, 3}); });
  EXPECT_ANY_THROW({ LA::Matrix<int> matrixC(0, 0, {3, 4, 3}); });
  EXPECT_ANY_THROW({ LA::Matrix<int> matrixC(22, 0, {3, 4, 3}); });
}
TEST(matrix_initialization, matched_length_data) {
  EXPECT_NO_THROW({ LA::Matrix<int> matrixC(1, 2, {1, 2}); });
  EXPECT_NO_THROW({ LA::Matrix<int> matrixC(2, 3, {1, 2, 3, 4, 5, 6}); });
  EXPECT_ANY_THROW({ LA::Matrix<int> matrixC(0, 0, {}); });
}
