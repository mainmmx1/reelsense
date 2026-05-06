#include <catch2/catch_test_macros.hpp>

#include <functional>
#include <stdexcept>
#include <string>
#include <vector>

#include "ApiException.hpp"
#include "CableTypeClient.hpp"
#include "MockHttpClient.hpp"

namespace {

constexpr const char *CableTypeId = "6822ae53fd796ff83f09f0ad";
constexpr const char *CableTypeIdentifier = "gql-test-ct";

class CableTypeClientFixture {
protected:
  MockHttpClient mock;
  CableTypeClient client{mock};
};

struct ErrorCase {
  int status;
  std::string cause;
};

std::string errorResponseBody(const ErrorCase &errorCase) {
  return R"({"code":)" + std::to_string(errorCase.status) + R"(,"cause":")" +
         errorCase.cause + R"("})";
}

void verifyDocumentedErrors(MockHttpClient &mock, const std::string &key,
                            const std::vector<ErrorCase> &cases,
                            const std::function<void()> &action) {
  for (const auto &errorCase : cases) {
    const auto responseBody = errorResponseBody(errorCase);

    mock.when(key, {errorCase.status, responseBody});

    try {
      action();
      FAIL("Expected ApiException");
    } catch (const ApiException &ex) {
      REQUIRE(ex.status == errorCase.status);
      REQUIRE(ex.code == errorCase.status);
      REQUIRE(ex.cause == errorCase.cause);
      REQUIRE(ex.body == responseBody);
    }

    REQUIRE_NOTHROW(mock.verify());
  }
}

} // namespace

TEST_CASE_METHOD(CableTypeClientFixture, "Create CableType") {
  mock.when("POST /cable/type", {200,
                                 R"({
            "id": "1",
            "identifier": "gql-test-ct",
            "catid": "gql-test-ct",
            "type": "Power Cable",
            "specification": "600V 4C",
            "description": "Cable type created from integration test",
            "application": "ReelSense test",
            "airGap": 0.25
        })"});

  mock.expect("POST /cable/type",
              R"({
            "identifier": "gql-test-ct",
            "catid": "gql-test-ct",
            "customer": {
                "id": "customer-1",
                "code": "RS"
            },
            "currentPrice": {
                "value": 125.50,
                "unit": "USD"
            },
            "diameter": {
                "published": {
                    "value": 1.25,
                    "unit": "in"
                },
                "actual": {
                    "value": 1.30,
                    "unit": "in"
                }
            },
            "material": {
                "aluminum": 0.0,
                "copper": 100.0,
                "weight": {
                    "net": {
                        "value": 250.0,
                        "unit": "Lbs/MFT"
                    },
                    "calculated": {
                        "value": 255.0,
                        "unit": "Lbs/MFT"
                    }
                }
            },
            "conductor": {
                "number": 4,
                "size": {
                    "value": 2.0,
                    "unit": "AWG"
                }
            },
            "insulation": {
                "type": "XLPE",
                "shield": "Copper tape",
                "jacket": "PVC",
                "thickness": {
                    "value": 0.045,
                    "unit": "in"
                }
            },
            "voltage": {
                "value": 600.0,
                "unit": "V"
            },
            "rotationFrequency": {
                "value": 1.0,
                "unit": "w"
            },
            "manufacturer": {
                "id": "manufacturer-1",
                "name": "Test Manufacturer"
            },
            "properties": [
                {
                    "name": "source",
                    "value": "integration-test"
                },
                {
                    "name": "sample",
                    "value": true
                }
            ],
            "type": "Power Cable",
            "specification": "600V 4C",
            "description": "Cable type created from integration test",
            "application": "ReelSense test",
            "airGap": 0.25
        })");

  CreateCableTypeRequest request;
  request.identifier = CableTypeIdentifier;
  request.catid = CableTypeIdentifier;
  request.customer = CustomerRef{"customer-1", "RS"};
  request.currentPrice = Currency{125.50, "USD"};
  request.diameter = Diameter{Measurement{1.25, "in"}, Measurement{1.30, "in"}};
  request.material = Material{
      0.0, 100.0,
      Weight{Measurement{250.0, "Lbs/MFT"}, Measurement{255.0, "Lbs/MFT"}}};
  request.conductor = Conductor{4, Measurement{2.0, "AWG"}};
  request.insulation =
      Insulation{"XLPE", "Copper tape", "PVC", Measurement{0.045, "in"}};
  request.voltage = Measurement{600.0, "V"};
  request.rotationFrequency = Measurement{1.0, "w"};
  request.manufacturer = ManufacturerRef{"manufacturer-1", "Test Manufacturer"};
  request.properties = std::vector<Property>{
      Property{"source", "integration-test"}, Property{"sample", true}};
  request.type = "Power Cable";
  request.specification = "600V 4C";
  request.description = "Cable type created from integration test";
  request.application = "ReelSense test";
  request.airGap = 0.25;

  auto result = client.create(request);

  REQUIRE(result.id == "1");
  REQUIRE(result.identifier == CableTypeIdentifier);
  REQUIRE(result.catid.value() == CableTypeIdentifier);
  REQUIRE(result.type.value() == "Power Cable");
  REQUIRE(result.specification.value() == "600V 4C");
  REQUIRE(result.description.value() ==
          "Cable type created from integration test");
  REQUIRE(result.application.value() == "ReelSense test");
  REQUIRE(result.airGap.value() == 0.25);

  REQUIRE_NOTHROW(mock.verify());
}

TEST_CASE("Authorization header is sent when bearer token is configured") {
  MockHttpClient mock;

  mock.when("GET /cable/type/id/123", {200,
                                       R"({
            "id": "123",
            "identifier": "secured-cable"
        })"});

  mock.expect("GET /cable/type/id/123",
              Headers{{"Authorization", "Bearer test.jwt.token"}});

  CableTypeClient client(mock, "test.jwt.token");

  auto result = client.get("123");

  REQUIRE(result.id == "123");
  REQUIRE(result.identifier == "secured-cable");

  REQUIRE_NOTHROW(mock.verify());
}

TEST_CASE_METHOD(
    CableTypeClientFixture,
    "Authorization header is not sent when bearer token is empty") {
  mock.when("GET /cable/type/id/123", {200,
                                       R"({
            "id": "123",
            "identifier": "public-cable"
        })"});

  mock.expect("GET /cable/type/id/123", Headers{});

  auto result = client.get("123");

  REQUIRE(result.id == "123");
  REQUIRE(result.identifier == "public-cable");

  REQUIRE_NOTHROW(mock.verify());
}

TEST_CASE_METHOD(CableTypeClientFixture,
                 "Create CableType - invalid rotationFrequency unit throws "
                 "invalid_argument") {
  const std::vector<std::string> invalidUnits = {"day", "x", ""};

  for (const auto &invalidUnit : invalidUnits) {
    CreateCableTypeRequest request;
    request.identifier = CableTypeIdentifier;
    request.rotationFrequency = Measurement{1.0, invalidUnit};

    REQUIRE_THROWS_AS(client.create(request), std::invalid_argument);
  }
}

TEST_CASE_METHOD(
    CableTypeClientFixture,
    "Create CableType - documented error responses throw ApiException") {
  const std::vector<ErrorCase> cases = {{400, "Bad Request"},
                                        {401, "Unauthorized"},
                                        {403, "Forbidden"},
                                        {404, "Not Found"},
                                        {409, "Conflict"},
                                        {412, "Precondition Failed"},
                                        {417, "Expectation Failed"},
                                        {422, "Unprocessable Entity"},
                                        {424, "Failed Dependency"},
                                        {500, "Internal Server Error"},
                                        {507, "Insufficient Storage"}};

  mock.expect("POST /cable/type", R"({"identifier":"gql-test-ct"})");

  verifyDocumentedErrors(mock, "POST /cable/type", cases, [&]() {
    CreateCableTypeRequest request;
    request.identifier = CableTypeIdentifier;

    client.create(request);
  });
}

TEST_CASE_METHOD(CableTypeClientFixture, "Get CableType") {
  mock.when(
      "GET /cable/type/id/6822ae53fd796ff83f09f0ad",
      {200, R"({"id":"6822ae53fd796ff83f09f0ad","identifier":"gql-test-ct"})"});

  mock.expect("GET /cable/type/id/6822ae53fd796ff83f09f0ad");

  auto result = client.get(CableTypeId);

  REQUIRE(result.id == CableTypeId);
  REQUIRE(result.identifier == CableTypeIdentifier);

  REQUIRE_NOTHROW(mock.verify());
}

TEST_CASE_METHOD(
    CableTypeClientFixture,
    "Get CableType - documented error responses throw ApiException") {
  const std::vector<ErrorCase> cases = {
      {400, "Bad Request"},        {401, "Unauthorized"},
      {403, "Forbidden"},          {404, "Not Found"},
      {417, "Expectation Failed"}, {422, "Unprocessable Entity"},
      {424, "Failed Dependency"},  {500, "Internal Server Error"}};

  mock.expect("GET /cable/type/id/6822ae53fd796ff83f09f0ad");

  verifyDocumentedErrors(mock, "GET /cable/type/id/6822ae53fd796ff83f09f0ad",
                         cases, [&]() { client.get(CableTypeId); });
}

TEST_CASE_METHOD(CableTypeClientFixture, "Get CableType by identifier") {
  mock.when(
      "GET /cable/type/identifier/gql-test-ct",
      {200, R"({"id":"6822ae53fd796ff83f09f0ad","identifier":"gql-test-ct"})"});

  mock.expect("GET /cable/type/identifier/gql-test-ct");

  auto result = client.getByIdentifier(CableTypeIdentifier);

  REQUIRE(result.id == CableTypeId);
  REQUIRE(result.identifier == CableTypeIdentifier);

  REQUIRE_NOTHROW(mock.verify());
}

TEST_CASE_METHOD(CableTypeClientFixture,
                 "Get CableType by identifier - documented error responses "
                 "throw ApiException") {
  const std::vector<ErrorCase> cases = {
      {401, "Unauthorized"},       {404, "Not Found"},
      {417, "Expectation Failed"}, {422, "Unprocessable Entity"},
      {424, "Failed Dependency"},  {500, "Internal Server Error"}};

  mock.expect("GET /cable/type/identifier/gql-test-ct");

  verifyDocumentedErrors(
      mock, "GET /cable/type/identifier/gql-test-ct", cases,
      [&]() { client.getByIdentifier(CableTypeIdentifier); });
}

TEST_CASE_METHOD(CableTypeClientFixture, "Update CableType") {
  mock.when("PUT /cable/type/id/6822ae53fd796ff83f09f0ad", {200,
                                                            R"({
            "id": "6822ae53fd796ff83f09f0ad",
            "identifier": "gql-test-ct",
            "description": "Updated cable type description"
        })"});

  mock.expect("PUT /cable/type/id/6822ae53fd796ff83f09f0ad",
              R"({
            "id": "6822ae53fd796ff83f09f0ad",
            "identifier": "gql-test-ct",
            "description": "Updated cable type description"
        })");

  CableType input;
  input.id = CableTypeId;
  input.identifier = CableTypeIdentifier;
  input.description = "Updated cable type description";

  auto result = client.update(CableTypeId, input);

  REQUIRE(result.id == CableTypeId);
  REQUIRE(result.identifier == CableTypeIdentifier);
  REQUIRE(result.description.value() == "Updated cable type description");

  REQUIRE_NOTHROW(mock.verify());
}

TEST_CASE_METHOD(CableTypeClientFixture, "Delete CableType") {
  mock.when("DELETE /cable/type/id/6822ae53fd796ff83f09f0ad", {200, "{}"});

  mock.expect("DELETE /cable/type/id/6822ae53fd796ff83f09f0ad");

  REQUIRE_NOTHROW(client.remove(CableTypeId));
  REQUIRE_NOTHROW(mock.verify());
}

TEST_CASE_METHOD(
    CableTypeClientFixture,
    "Delete CableType - documented error responses throw ApiException") {
  const std::vector<ErrorCase> cases = {
      {400, "Bad Request"},        {401, "Unauthorized"},
      {404, "Not Found"},          {412, "Precondition Failed"},
      {417, "Expectation Failed"}, {422, "Unprocessable Entity"},
      {424, "Failed Dependency"},  {500, "Internal Server Error"}};

  mock.expect("DELETE /cable/type/id/6822ae53fd796ff83f09f0ad");

  verifyDocumentedErrors(mock, "DELETE /cable/type/id/6822ae53fd796ff83f09f0ad",
                         cases, [&]() { client.remove(CableTypeId); });
}