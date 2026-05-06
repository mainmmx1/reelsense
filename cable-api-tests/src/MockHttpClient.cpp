#include "MockHttpClient.hpp"

#include <nlohmann/json.hpp>

void MockHttpClient::when(const std::string &key,
                          const HttpResponse &response) {
  responses[key] = response;
}

void MockHttpClient::expect(const std::string &key) {
  expectations.push_back({key, std::nullopt, std::nullopt, false});
}

void MockHttpClient::expect(const std::string &key,
                            const std::string &expectedBody) {
  expectations.push_back({key, expectedBody, std::nullopt, false});
}

void MockHttpClient::expect(const std::string &key,
                            const Headers &expectedHeaders) {
  expectations.push_back({key, std::nullopt, expectedHeaders, false});
}

void MockHttpClient::expect(const std::string &key,
                            const std::string &expectedBody,
                            const Headers &expectedHeaders) {
  expectations.push_back({key, expectedBody, expectedHeaders, false});
}

void MockHttpClient::verify() {
  for (const auto &expectation : expectations) {
    if (!expectation.called) {
      throw std::runtime_error("Expected call not made: " + expectation.key);
    }
  }
}

void MockHttpClient::markCalled(const std::string &key,
                                const std::optional<std::string> &actualBody,
                                const Headers &actualHeaders) {
  for (auto &expectation : expectations) {
    if (expectation.key != key) {
      continue;
    }

    expectation.called = true;

    if (expectation.expectedHeaders.has_value() &&
        expectation.expectedHeaders.value() != actualHeaders) {
      throw std::runtime_error("Unexpected headers for call: " + key);
    }

    if (!expectation.expectedBody.has_value()) {
      continue;
    }

    if (!actualBody.has_value()) {
      throw std::runtime_error("Expected body for call: " + key);
    }

    auto expectedJson = nlohmann::json::parse(expectation.expectedBody.value());
    auto actualJson = nlohmann::json::parse(actualBody.value());

    if (expectedJson != actualJson) {
      throw std::runtime_error("Unexpected JSON body for call: " + key +
                               "\nExpected: " + expectedJson.dump() +
                               "\nActual: " + actualJson.dump());
    }
  }
}

HttpResponse MockHttpClient::post(const std::string &url,
                                  const std::string &body,
                                  const Headers &headers) {
  const std::string key = "POST " + url;
  markCalled(key, body, headers);
  return responses[key];
}

HttpResponse MockHttpClient::get(const std::string &url,
                                 const Headers &headers) {
  const std::string key = "GET " + url;
  markCalled(key, std::nullopt, headers);
  return responses[key];
}

HttpResponse MockHttpClient::put(const std::string &url,
                                 const std::string &body,
                                 const Headers &headers) {
  const std::string key = "PUT " + url;
  markCalled(key, body, headers);
  return responses[key];
}

HttpResponse MockHttpClient::del(const std::string &url,
                                 const Headers &headers) {
  const std::string key = "DELETE " + url;
  markCalled(key, std::nullopt, headers);
  return responses[key];
}