#include "CableTypeClient.hpp"
#include "ApiException.hpp"

#include <stdexcept>
#include <utility>

namespace {

bool isValidRotationFrequencyUnit(const std::string &unit) {
  return unit == "d" || unit == "w" || unit == "m";
}

void validateCreateCableTypeRequest(const CreateCableTypeRequest &request) {
  if (!request.rotationFrequency.has_value()) {
    return;
  }

  const auto &unit = request.rotationFrequency->unit;

  if (!isValidRotationFrequencyUnit(unit)) {
    throw std::invalid_argument(
        "rotationFrequency.unit must be one of: d, w, m");
  }
}

} // namespace

CableTypeClient::CableTypeClient(IHttpClient &client) : http(client) {}

CableTypeClient::CableTypeClient(IHttpClient &client, std::string bearerToken)
    : http(client), bearerToken(std::move(bearerToken)) {}

Headers CableTypeClient::authHeaders() const {
  if (bearerToken.empty()) {
    return {};
  }

  return {{"Authorization", "Bearer " + bearerToken}};
}

CableType CableTypeClient::create(const CreateCableTypeRequest &request) {
  validateCreateCableTypeRequest(request);

  auto body = nlohmann::json(request).dump();

  auto res = http.post("/cable/type", body, authHeaders());

  if (res.status != 200) {
    throw ApiException(res.status, res.body);
  }

  return nlohmann::json::parse(res.body).get<CableType>();
}

CableType CableTypeClient::get(const std::string &id) {
  auto res = http.get("/cable/type/id/" + id, authHeaders());

  if (res.status != 200) {
    throw ApiException(res.status, res.body);
  }

  return nlohmann::json::parse(res.body).get<CableType>();
}

CableType CableTypeClient::getByIdentifier(const std::string &identifier) {
  auto res = http.get("/cable/type/identifier/" + identifier, authHeaders());

  if (res.status != 200) {
    throw ApiException(res.status, res.body);
  }

  return nlohmann::json::parse(res.body).get<CableType>();
}

CableType CableTypeClient::update(const std::string &id,
                                  const CableType &cable) {
  auto body = nlohmann::json(cable).dump();

  auto res = http.put("/cable/type/id/" + id, body, authHeaders());

  if (res.status != 200) {
    throw ApiException(res.status, res.body);
  }

  return nlohmann::json::parse(res.body).get<CableType>();
}

void CableTypeClient::remove(const std::string &id) {
  auto res = http.del("/cable/type/id/" + id, authHeaders());

  if (res.status != 200) {
    throw ApiException(res.status, res.body);
  }
}