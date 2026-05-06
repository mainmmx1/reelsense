#pragma once

#include <map>
#include <string>

using Headers = std::map<std::string, std::string>;

struct HttpResponse {
  int status;
  std::string body;
};

class IHttpClient {
public:
  virtual ~IHttpClient() = default;

  virtual HttpResponse post(const std::string &url, const std::string &body,
                            const Headers &headers = {}) = 0;

  virtual HttpResponse get(const std::string &url,
                           const Headers &headers = {}) = 0;

  virtual HttpResponse put(const std::string &url, const std::string &body,
                           const Headers &headers = {}) = 0;

  virtual HttpResponse del(const std::string &url,
                           const Headers &headers = {}) = 0;
};