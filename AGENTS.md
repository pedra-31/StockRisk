# Repository Guidelines

This file explains, in plain language, how to organize and write code in this project.

## Project Structure

- `include/` contains `.hpp` header files.
- `src/` contains `.cpp` implementation files.
- `src/main.cpp` is the console entry point. All player interaction should go through it; keep game rules and simulation logic outside the user interface.
- `core/` contains the generic simulation of a Risk-like game. Each part has a clear responsibility:
  - `Territory`: implementation of one territory.
  - `Map`: graph topology, meaning the territories and their connections.
  - `GameState`: current game state. It should support export and parallel execution, and use territories as components.
  - `GameRules`: game rules.
  - `Risk`: combines `Map`, `GameState`, and `GameRules` to form the game.
- `engine/` is for the engine that evaluates or runs the game.
- `algorithms/` contains general-purpose algorithms, especially those used by the engine and for parameter engineering and tuning.
- `tests/` contains automated tests using the single-header `doctest` framework (`tests/third_party/doctest.h`).
  - `tests/TestMain.cpp` defines the shared `doctest` entry point compiled once and linked into every test binary.
  - `tests/TestHelpers.hpp` holds shared fixtures, state builders, and invariant checkers.
  - Mirror the subfolder structure of `include/` and `src/` (for example, `tests/core/TestMap.cpp`, `tests/algorithms/TestMonteCarloRisk.cpp`, and `tests/engine/`).

Keep headers in `include/`, implementations in `src/`, and tests in `tests/`, preserving the same subfolder structure. For example: `include/core/Map.hpp`, `src/core/Map.cpp`, and `tests/core/TestMap.cpp`.

## Code Conventions

- Write code, identifiers, and comments in English.
- Use `snake_case` for variables and functions, for example `current_player` and `calculate_score`.
- Use `PascalCase` for class names, for example `GameState`.
- Prefix private variable names with `_`, for example `_territories`.
- Use `PascalCase` for file names and choose `.hpp` or `.cpp` according to the file's role. The entry point remains `main.cpp`. Name test files with a `Test` prefix, for example `TestGameState.cpp`.
- Write every repository Markdown (`.md`) file in English.
- Prefer clear, correct code. Measure performance when optimizing, and avoid making code harder to understand without a good reason.

## Testing (Linux)

Tests are built and run per module through `Makefile_linux`, so each component can be compiled and verified independently without linking the entire project.

- Run all test suites: `make -f Makefile_linux test`
- Run a single module suite: `make -f Makefile_linux test-territory` (also available: `test-gamestate`, `test-map`, `test-gamerules`, `test-risk`, `test-montecarlo`)
- Run all test suites with AddressSanitizer and UndefinedBehaviorSanitizer (`-fsanitize=address,undefined`): `make -f Makefile_linux test-san` (or `test-<module>-san` for a single suite)
- When implementing a module, add its `.cpp` source dependencies to the corresponding `*_SRCS` variable in `Makefile_linux` and replace the placeholder `TEST_CASE` in `tests/`.

## Project Scope

This repository is for study. Changes should help its contributors practice algorithms, graphs, engines, and artificial intelligence. Keep the simulation reusable and separate from console interaction to make experimentation easier.
