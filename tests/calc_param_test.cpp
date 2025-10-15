#include <gtest/gtest.h>
#include "calculator.h"

struct ExpCase { double in; double expect; };
class ExpParamTest : public ::testing::TestWithParam<ExpCase> {};
TEST_P(ExpParamTest, Works) {
  Calculator c;
  const auto p = GetParam();
  EXPECT_NEAR(c.Exp(p.in), p.expect, 1e-10);
}
INSTANTIATE_TEST_SUITE_P(Basic, ExpParamTest,
  ::testing::Values(
    ExpCase{0.0, 1.0},
    ExpCase{1.0, std::exp(1.0)},
    ExpCase{-1.0, std::exp(-1.0)}
));

struct LogCase { double in; double expect; };
class LogParamTest : public ::testing::TestWithParam<LogCase> {};
TEST_P(LogParamTest, Works) {
  Calculator c;
  const auto p = GetParam();
  EXPECT_NEAR(c.Log(p.in), p.expect, 1e-10);
}
INSTANTIATE_TEST_SUITE_P(Basic, LogParamTest,
  ::testing::Values(
    LogCase{1.0, 0.0},
    LogCase{std::exp(1.0), 1.0},
    LogCase{std::exp(3.0), 3.0}
));
