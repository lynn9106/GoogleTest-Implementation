#include "calculator.h"
#include <cmath>
#include <limits>
#include <cstdlib>
#include <numeric> 

Calculator::Calculator(ILogger* logger) : logger_(logger) {}

double Calculator::Exp(double x) const {
  if (!std::isfinite(x)) throw std::runtime_error("unsupported operand type");
  double r = std::exp(x);
  if (std::isinf(r) && r > 0) throw std::runtime_error("overflow");
  if (logger_) logger_->info("Exp called");
  return r;
}

double Calculator::Log(double x) const {
  if (!std::isfinite(x)) throw std::runtime_error("unsupported operand type");
  double r = std::log(x);
  if (std::isinf(r) && r < 0) throw std::runtime_error("math domain error (1)");
  if (std::isnan(r))        throw std::runtime_error("math domain error (2)");
  if (logger_) logger_->info("Log called");
  return r;
}

double Calculator::Mean(const std::vector<double>& v) const {
  if (v.empty()) throw std::invalid_argument("empty input");
  const double sum = std::accumulate(v.begin(), v.end(), 0.0);
  // return sum / static_cast<double>(v.size() - 1); // 錯誤實作
  return sum / static_cast<double>(v.size());
}

void Calculator::LogInfoNoexcept(const std::string& msg) noexcept {
  if (logger_) {
    logger_->info(msg);
  }
}