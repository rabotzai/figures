# Figures

An extensible C++20 console application for creating and managing 2D geometric figures (triangles, circles, and rectangles).

Supports perimeter calculation, polymorphic cloning, serialization, random generation, and file operations.

The project focuses on **software architecture, object-oriented design, extensibility, and automated testing**.

## Architecture

| Component | Responsibility |
|---|---|
| Domain Model | Immutable figures and geometric operations |
| Factory | Object creation from strings, streams, and random generation |
| Abstract Factory | Selection of figure creation strategies |
| Figure Registry | Registration of new figure types without modifying existing factories |
| Application | User interaction and figure collection management |

**Design Patterns:** Factory, Abstract Factory, Prototype, Singleton.

**Principles:** OOP, SOLID, RAII, immutability, separation of concerns.

**Tech Stack:** C++20, STL, CMake, GoogleTest, CTest.

## Project Structure

```text
figures/
├── include/
│   ├── figures.hpp
│   ├── factory.hpp
│   ├── abstract_factory.hpp
│   ├── figure_registry.hpp
│   └── app.hpp
├── src/
│   ├── figures.cpp
│   ├── factory.cpp
│   ├── abstract_factory.cpp
│   ├── figure_registry.cpp
│   ├── app.cpp
│   └── main.cpp
├── tests/
│   ├── figures_tests.cpp
│   ├── factory_tests.cpp
│   ├── abstract_factory_tests.cpp
│   ├── registry_extension_tests.cpp
│   └── app_tests.cpp
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Build & Run

**Requirements:** C++20-compatible compiler, CMake 3.20+.

```bash
cmake -S . -B build
cmake --build build
./build/app
```

## Testing

Automated tests cover geometric operations, validation, factories, registry extensibility, and application behavior.

```bash
ctest --test-dir build --output-on-failure
```

GoogleTest is automatically fetched by CMake when testing is enabled.
