#pragma once

#include <nlohmann/json.hpp>

#include <stdexcept>
#include <string>

class ApiException : public std::runtime_error {
public:
  int status;
  std::string body;
  int code;
  std::string cause;

  ApiException(int status, const std::string &body)
      : std::runtime_error("API error: " + std::to_string(status)),
        status(status), body(body), code(status), cause(parseCause(body)) {}

private:
  static std::string parseCause(const std::string &body) {
    try {
      auto json = nlohmann::json::parse(body);

      if (json.contains("cause") && json["cause"].is_string()) {
        return json["cause"].get<std::string>();
      }
    } catch (...) {
      // Keep ApiException construction noexcept-like for malformed error
      // bodies.
    }

    return {};
  }
};