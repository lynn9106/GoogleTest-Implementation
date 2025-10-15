#include <gtest/gtest.h>
#include "calculator.h"
#include <stdexcept>

struct ThrowingLogger : ILogger {
  void info(const std::string&) override {
    throw std::runtime_error("sink broken");
  }
};

TEST(CalculatorDeathTest, TerminateWhenLoggerThrowsInNoexceptLogging) {
  EXPECT_DEATH(
    {
      ThrowingLogger bad;   
      Calculator c(&bad);     // 傳入會丟例外的 logger
      c.LogInfoNoexcept("must terminate here");  // std::terminate()
      std::_Exit(0); // 不會到這裡
    },""  );
}