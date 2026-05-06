#pragma once

#include "CableType.hpp"
#include "IHttpClient.hpp"

#include <string>

class CableTypeClient {
  IHttpClient &http;
  std::string bearerToken;

  Headers authHeaders() const;

public:
  explicit CableTypeClient(IHttpClient &client);
  CableTypeClient(IHttpClient &client, std::string bearerToken);

  CableType create(const CreateCableTypeRequest &request);
  CableType get(const std::string &id);
  CableType getByIdentifier(const std::string &identifier);
  CableType update(const std::string &id, const CableType &cable);
  void remove(const std::string &id);
};