#pragma once

#include "IHttpClient.hpp"

#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

struct ExpectedCall {
  std::string key;
  std::optional<std::string> expectedBody;
  std::optional<Headers> expectedHeaders;
  bool called = false;
};

class MockHttpClient : public IHttpClient {
public:
  std::map<std::string, HttpResponse> responses;
  std::vector<ExpectedCall> expectations;

  void when(const std::string &key, const HttpResponse &response);

  void expect(const std::string &key);
  void expect(const std::string &key, const std::string &expectedBody);
  void expect(const std::string &key, const Headers &expectedHeaders);
  void expect(const std::string &key, const std::string &expectedBody,
              const Headers &expectedHeaders);

  void verify();

  HttpResponse post(const std::string &url, const std::string &body,
                    const Headers &headers = {}) override;

  HttpResponse get(const std::string &url,
                   const Headers &headers = {}) override;

  HttpResponse put(const std::string &url, const std::string &body,
                   const Headers &headers = {}) override;

  HttpResponse del(const std::string &url,
                   const Headers &headers = {}) override;

private:
  void markCalled(const std::string &key,
                  const std::optional<std::string> &actualBody = std::nullopt,
                  const Headers &actualHeaders = {});
};