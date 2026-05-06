# ReelSense Take-Home Assignment

This repository contains the ReelSense / Wire Pulse API take-home assignment implementation.

The actual C++ project is located in:

```text
cable-api-tests/
```

## Project

See the full project README here:

```text
cable-api-tests/README.md
```

## Build And Run

From the repository root:

```bash
cd cable-api-tests
cmake -S . -B build
cmake --build build
./build/tests
```

Expected result:

```text
All tests passed (195 assertions in 12 test cases)
```

## Tech Stack

- C++17
- CMake
- Catch2
- nlohmann/json

## Implemented Scope

- Cable Type CRUD API client
- Bearer token authorization support
- Mock HTTP transport
- JSON request/response validation
- documented REST error handling
- fixture-based tests
- API exception payload verification
