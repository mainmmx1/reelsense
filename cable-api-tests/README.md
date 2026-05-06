# ReelSense / Wire Pulse API Take-Home Assignment

C++17 implementation of a strongly-tested client for the ReelSense / Wire Pulse Cable Type REST API.

This project was developed as a take-home engineering assignment with focus on:

- clean architecture
- transport abstraction
- deterministic testing
- strong request/response modeling
- documented REST error handling
- JSON serialization correctness
- maintainable test design

The implementation intentionally uses a mock transport layer instead of real HTTP calls in order to maximize determinism, isolation, and reproducibility of the test suite.

---

# Current Status

```text
All tests passed (195 assertions in 12 test cases)
```

The project:

- builds successfully
- passes all tests
- validates documented API behavior
- validates request payloads
- validates response parsing
- validates authorization handling
- validates REST error propagation

---

# Development Environment

The project was developed and tested under:

- Windows 11
- VSCode
- WSL Ubuntu 24.04

Compiler and tooling:

- GCC 13.3
- CMake 3.28

---

# Tech Stack

- C++17
- CMake
- Catch2
- nlohmann/json

---

# Project Structure

```text
include/
├── ApiException.hpp
├── CableType.hpp
├── CableTypeClient.hpp
├── IHttpClient.hpp
└── MockHttpClient.hpp

src/
├── CableTypeClient.cpp
└── MockHttpClient.cpp

tests/
└── CableTypeTests.cpp
```

---

# Implemented API Operations

## Create Cable Type

```http
POST /cable/type
```

## Get Cable Type By ID

```http
GET /cable/type/id/{id}
```

## Get Cable Type By Identifier

```http
GET /cable/type/identifier/{identifier}
```

## Update Cable Type

```http
PUT /cable/type/id/{id}
```

## Delete Cable Type

```http
DELETE /cable/type/id/{id}
```

---

# Authentication Support

The implementation supports Bearer token authorization as required by the API documentation.

Authorization header format:

```http
Authorization: Bearer <JWT token>
```

Example:

```cpp
MockHttpClient mock;

CableTypeClient client(
    mock,
    "example.jwt.token"
);
```

Authorization headers are injected automatically into all outgoing requests when a bearer token is configured.

If the token is empty, the Authorization header is omitted completely.

The behavior is fully covered by unit tests.

---

# HTTP Transport Architecture

## IHttpClient Abstraction

The API client depends only on the `IHttpClient` interface.

This allows:

- transport-independent business logic
- easy mocking
- deterministic testing
- isolation from networking implementation details
- clean separation of concerns

The transport abstraction exposes:

```cpp
post(...)
get(...)
put(...)
del(...)
```

Each operation supports:

- URL
- request body
- request headers

---

# Mock Transport Design

## MockHttpClient

The test suite uses a custom mock transport implementation.

The mock transport supports:

- response stubbing
- request expectation verification
- request body verification
- request header verification
- deterministic error simulation

This approach allows the tests to validate the actual serialized HTTP payloads rather than only checking high-level object state.

---

# Request / Response Serialization

The implementation uses `nlohmann/json` for:

- request serialization
- response deserialization
- payload verification

The tests validate:

- nested object serialization
- optional field handling
- request payload correctness
- response parsing correctness

The payload verification compares parsed JSON objects instead of raw strings in order to avoid formatting-related false negatives.

---

# Validation Rules

## rotationFrequency.unit

Supported values:

- `d`
- `w`
- `m`

Invalid values throw:

```cpp
std::invalid_argument
```

Validation occurs before request serialization and before transport invocation.

---

# Error Handling

The API documentation defines REST error payloads in the form:

```json
{
  "code": 404,
  "cause": "Not Found"
}
```

The implementation propagates documented API errors using `ApiException`.

---

# ApiException

`ApiException` includes:

- HTTP status
- parsed API error code
- parsed API cause
- raw response body

Example:

```cpp
try {
    client.get("missing-id");
} catch (const ApiException& ex) {
    std::cout << ex.status;
    std::cout << ex.code;
    std::cout << ex.cause;
    std::cout << ex.body;
}
```

The implementation safely handles malformed error bodies without throwing secondary exceptions during exception construction.

---

# Test Design Philosophy

The project intentionally uses deterministic unit tests with mocked transport instead of real integration tests.

Goals:

- deterministic execution
- fast feedback loop
- stable test behavior
- isolated API validation
- reproducible results
- no dependency on external infrastructure

This makes the test suite reliable and suitable for CI environments.

---

# Test Coverage

The project includes coverage for:

- happy-path CRUD operations
- documented REST error responses
- request serialization
- response deserialization
- nested model serialization
- validation logic
- authorization header handling
- mock transport verification
- API exception payload propagation

---

# Fixture-Based Tests

The final test suite uses shared fixtures and reusable helpers in order to reduce duplication and improve maintainability.

Refactors performed:

- shared `CableTypeClientFixture`
- reusable documented error verification helper
- centralized test constants
- reusable error response builders

---

# Authorization Tests

Covered scenarios:

## Positive Authorization Case

Verifies that:

```http
Authorization: Bearer <token>
```

is sent when a bearer token is configured.

## Negative Authorization Case

Verifies that the Authorization header is completely omitted when no bearer token is provided.

---

# Documented Error Verification

The tests validate:

- exception type
- HTTP status propagation
- API error code propagation
- API cause propagation
- raw body propagation

This ensures that the client correctly preserves documented API error information.

---

# Test Statistics

```text
All tests passed (195 assertions in 12 test cases)
```

---

# Detailed Test Breakdown

| Test Case | Assertions |
|---|---:|
| Create CableType | 9 |
| Authorization header is sent when bearer token is configured | 3 |
| Authorization header is not sent when bearer token is empty | 3 |
| Invalid rotationFrequency unit | 3 |
| Create documented errors | 56 |
| Get CableType | 3 |
| Get CableType documented errors | 40 |
| Get by identifier | 3 |
| Get by identifier documented errors | 30 |
| Update CableType | 4 |
| Delete CableType | 2 |
| Delete documented errors | 39 |
| TOTAL | 195 |

---

# Build Instructions

## Configure

```bash
cmake -S . -B build
```

## Build

```bash
cmake --build build
```

## Run Tests

```bash
cd build
./tests
```

Expected output:

```text
All tests passed (195 assertions in 12 test cases)
```

---

# Dependency Notes

## Catch2

Used for:

- unit testing
- assertions
- exception verification
- fixture-based tests

## nlohmann/json

Used for:

- JSON serialization
- JSON deserialization
- JSON payload verification
- error payload parsing

---

# Design Decisions

## Why Mock Transport Instead Of Real HTTP?

For a take-home assignment, mock-based transport testing provides several important advantages:

- deterministic behavior
- reproducible results
- no network dependency
- no external API dependency
- stable test execution
- isolated client verification
- fast execution speed

This keeps the focus on correctness of the API client implementation itself.

---

# Final Notes

The final implementation provides:

- complete CRUD API client
- transport abstraction
- bearer authorization support
- deterministic mock transport testing
- documented REST error handling
- validation logic
- reusable test infrastructure
- fixture-based tests
- reusable documented error verification helpers
- payload-level verification
- strong exception validation

The project builds successfully and all tests pass cleanly.
