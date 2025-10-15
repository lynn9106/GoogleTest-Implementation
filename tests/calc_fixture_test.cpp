#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "calculator.h"
#include <vector>
#include <string>
#include <sstream>

class CalcFixture : public ::testing::Test {
protected:
  static std::vector<std::pair<double,double>> testing_pairs; // (x, exp(x)) 對，讓 Exp / Log 共用

  static void SetUpTestSuite() {    // 共用資源
    const std::vector<double> xs = {-1.0, -0.5, 0.0, 0.5, 1.0, 2.0};
    testing_pairs.clear();
    testing_pairs.reserve(xs.size());
    for (double x : xs) {
      testing_pairs.emplace_back(x, std::exp(x));  // (x, e^x)
    }
  }

  static void TearDownTestSuite() {
    testing_pairs.clear();
  }

  void SetUp() override {
    calc = Calculator{}; // 每個 Test 都有全新實例，保證隔離
  }

  // 自訂 assertion helper
  ::testing::AssertionResult AlmostEqual(double a, double b, double tol = 1e-10) {
    if (std::fabs(a - b) <= tol) return ::testing::AssertionSuccess();
    return ::testing::AssertionFailure() << "diff=" << std::fabs(a - b)
                                        << " > tol=" << tol << " (a=" << a << ", b=" << b << ")";
  }

  Calculator calc;
};

std::vector<std::pair<double,double>> CalcFixture::testing_pairs;


// Testing

// Exp / Log 基本驗證: 用同一份表，同時驗證 Exp 與 Log
TEST_F(CalcFixture, ExpBasic) {
  for (auto [x, ex] : testing_pairs) {
    EXPECT_TRUE(AlmostEqual(calc.Exp(x), ex)) << "x=" << x;
  }
}

TEST_F(CalcFixture, LogBasic) {
  for (auto [x, ex] : testing_pairs) {
    EXPECT_TRUE(AlmostEqual(calc.Log(ex), x)) << "exp(x)=" << ex << " (x=" << x << ")";
  }
}

// 例外測試
TEST_F(CalcFixture, Exceptions) {
  EXPECT_THROW(calc.Exp(std::numeric_limits<double>::infinity()), std::runtime_error);
  EXPECT_THROW(calc.Log(0.0), std::runtime_error);     // -Inf → domain error (1)
  EXPECT_THROW(calc.Log(-1.0), std::runtime_error);    // NaN  → domain error (2)
}

// Mean：單一測資
TEST_F(CalcFixture, Mean_SingleCase) {
  std::vector<double> data{1.0, 2.0, 3.0};   
  const double got = calc.Mean(data);  
  EXPECT_TRUE(AlmostEqual(got, 2.0, 1e-12))
      << "Mean({1,2,3}) should be 2.0 but got " << got
      << " (Using custom AlmostEqual message)";
}

// Mean：多筆測資 + SCOPED_TRACE 
TEST_F(CalcFixture, Mean_MultiCases_WithScopedTrace) {
  struct Case { std::vector<double> v; double expect; };
  std::vector<Case> cases = {
    {{5.0}, 5.0},                     // 單一元素
    {{1.0, 3.0}, 2.0},                // 兩元素
    {{2.0, 4.0, 6.0, 8.0}, 5.0},      // 多元素
  };

  for (size_t i = 0; i < cases.size(); ++i) {
    SCOPED_TRACE(testing::Message() << "Case index=" << i); // 失敗時會印出
    const double got = calc.Mean(cases[i].v);
    EXPECT_TRUE(AlmostEqual(got, cases[i].expect, 1e-12))
        << "input size=" << cases[i].v.size();
  }
}