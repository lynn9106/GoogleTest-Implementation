#pragma once
#include <stdexcept>
#include <string>
#include <vector>
#include <iostream>

struct ILogger {
  virtual ~ILogger() = default;
  virtual void info(const std::string& msg) = 0;
};

struct ConsoleLogger : public ILogger {
  void info(const std::string& msg) override { std::cout << "[INFO] " << msg << "\n"; }
};

class Calculator {
public:
  explicit Calculator(ILogger* logger = nullptr);
  double Exp(double x) const;
  double Log(double x) const;
  double Mean(const std::vector<double>& v) const;
  void LogInfoNoexcept(const std::string& msg) noexcept;
private:
  ILogger* logger_;
};
