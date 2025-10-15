#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "calculator.h"

using ::testing::_;
using ::testing::InSequence;
using ::testing::StrEq;

class MockLogger : public ILogger {
public:
  MOCK_METHOD(void, info, (const std::string&), (override));
};

TEST(CalculatorMock, LogsOnCallsInOrder) {
  MockLogger logger;
  Calculator c(&logger);

  { InSequence seq; // 驗證呼叫順序
    EXPECT_CALL(logger, info(StrEq("Exp called"))).Times(1);
    EXPECT_CALL(logger, info(StrEq("Log called"))).Times(1);
  }

  (void)c.Exp(0.5);
  (void)c.Log(1.0);
}

TEST(CalculatorMock, NoLoggerNoCalls) {
  Calculator c(nullptr); // 未注入 logger → 不應呼叫
  // 這裡不設 EXPECT_CALL，即便呼叫 Exp/Log 也不會觸發任何 logging
  EXPECT_NO_THROW(c.Exp(0.1));
  EXPECT_NO_THROW(c.Log(1.0));
}
