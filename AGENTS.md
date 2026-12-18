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

Keep headers in `include/` and their implementations in `src/`, preserving the same subfolder structure. For example: `include/core/Map.hpp` and `src/core/Map.cpp`.

## Code Conventions

- Write code, identifiers, and comments in English.
- Use `snake_case` for variables and functions, for example `current_player` and `calculate_score`.
- Use `PascalCase` for class names, for example `GameState`.
- Prefix private variable names with `_`, for example `_territories`.
- Use `PascalCase` for file names and choose `.hpp` or `.cpp` according to the file's role. The entry point remains `main.cpp`.
- Write every repository Markdown (`.md`) file in English.
- Prefer clear, correct code. Measure performance when optimizing, and avoid making code harder to understand without a good reason.

## Project Scope

This repository is for study. Changes should help its contributors practice algorithms, graphs, engines, and artificial intelligence. Keep the simulation reusable and separate from console interaction to make experimentation easier.
