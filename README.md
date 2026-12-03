# Blackjack

A Blackjack game written in C++ using [raylib](https://www.raylib.com/), rewritten from my original [Python implementation](https://github.com/MatejGardos/Blackjack).

Supports both native desktop and web builds using Emscripten.

## Features

- Blackjack gameplay with deck, hand and bankroll management.
- Mouse and keyboard controls.
- Rebindable keybindings.
- Native desktop and browser builds.

## Build and run

### Desktop

Requires CMake and a C++ compiler.

```sh
cmake -B build
cmake --build build
./build/blackjack
```

The `assets/` directory is copied next to the executable during the build.

### Tests

Run the unit tests using CTest:

```sh
ctest --test-dir build
```

Tests use Catch2 and don't require raylib to be linked.

### Web (Emscripten)

Requires an installed Emscripten SDK.

```sh
emcmake cmake -B build-web
cmake --build build-web
```

To run the browser build locally, serve the generated files over HTTP:

```sh
cd build-web
python3 -m http.server 8080
```

Then open `http://localhost:8080` in your browser.

Tests are disabled for Emscripten builds.

## Controls

Every action has a corresponding hotkey, displayed on its button.

- **Mouse click** – Activate buttons.
- **Tab / Arrow keys** – Move focus between buttons.
- **Enter** – Activate the focused button.
- **Esc** – Open the keybindings menu.
- **KEYS button** – Rebind controls.

## Project structure

Public headers are located in `include/`, with their corresponding implementations in `src/`. Both directories follow the same subdirectory structure.

```text
include/                  src/
├── core/                 ├── core/
├── graphics/             ├── graphics/
├── ui/                   ├── ui/
│   ├── logic/            │   ├── logic/
│   ├── widgets/          │   ├── widgets/
│   └── screens/          │   └── screens/
├── platform.hpp          ├── platform.cpp
└── app.hpp               ├── app.cpp
                          └── main.cpp

tests/
├── core/ 
└── ui/
```

### Modules

- **core/** – Game rules and state management, independent of raylib.
- **graphics/** – Sprite-sheet renderers for cards and chips.
- **ui/logic/** – UI decisions that don't require raylib, making them suitable for unit testing.
- **ui/widgets/** – Reusable raylib components.
- **ui/screens/** – Game screens and menus.
- **platform.cpp** – Platform-specific functionality.
- **app.cpp** – Connects the application components together.
- **main.cpp** – Creates the window and starts the application.
- **tests/** – Catch2 unit tests mirroring `core/` and `ui/logic/`.

## Platform abstraction

Platform-specific code is isolated in `platform.cpp`.

The only `#ifdef __EMSCRIPTEN__` directives in the project are located there. This keeps the rest of the application platform-independent and makes adding support for another platform easier.

## Credits

Card and chip artwork: [Pixel Poker Cards by IvoryRed](https://ivoryred.itch.io/pixel-poker-cards).

## License

This project is licensed under the [MIT License](LICENSE).

Card and chip artwork is not covered by this license and remains subject to the original asset license.
