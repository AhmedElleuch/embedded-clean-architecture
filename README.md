# esp32-base-template

A clean architecture template for ESP32 firmware using ESP-IDF.

**The one rule: business logic never depends on hardware or RTOS.**

Ports (abstract interfaces) define the boundary. Drivers implement them. Components use them. Nothing leaks across.

---

## C or C++?

This template works in both. **C++ is recommended.**

| | C | C++ |
|---|---|---|
| Port pattern | struct of function pointers | pure virtual class |
| Null safety | manual NULL guards | constructor references |
| Driver binding | first-member cast trick | inheritance |
| Test stubs | counter structs | subclasses |
| Test framework | custom assert macros | GTest |

The architecture is identical in both languages — the same layers, same rules, same dependency direction. C++ just removes the boilerplate and makes the pattern harder to break by accident.

The `main` branch uses **C++17**. If your team or toolchain requires C, the same design applies with structs of function pointers — the C version of each file is documented in the [wiki](../../wiki).

---

## Features

- Clean Architecture with dependency inversion — swap ESP-IDF for any other framework by rewriting only the drivers
- C++17 with pure virtual interfaces — no function-pointer casting tricks
- Host-side unit tests with [GTest](https://github.com/google/googletest) — no hardware needed to run tests
- RTOS abstraction — FreeRTOS today, Zephyr tomorrow, same component code
- Error handling convention built in — `Err` enum, init always returns a result
- `Indicator` component included as a working example (fault / working / connected blink pattern)

---

## Requirements

| Tool | Version |
|---|---|
| ESP-IDF | 5.x |
| CMake | 3.16+ |
| GCC / Clang | C++17 support |
| Python | 3.8+ (ESP-IDF dependency) |

---

## Quick start

```bash
git clone https://github.com/robocare/esp32-base-template.git
cd esp32-base-template

# Build and flash
idf.py set-target esp32
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor

# Run tests on your PC (no hardware needed)
cd test
cmake -B build -S .
cmake --build build
ctest --test-dir build
```

---

## Architecture

```
┌──────────────────────────────────────────────┐
│                  main.cpp                    │  composition root — wires everything
├──────────────────────┬───────────────────────┤
│    components  (Indicator, ...)              │  business logic — no ESP-IDF, no FreeRTOS
├──────────────────────┴───────────────────────┤
│           domain/ports  (interfaces)         │  pure abstract C++ classes
├──────────────┬───────────────────────────────┤
│   drivers    │  EspGpioOutput  EspLogger  FreeRtosAdapter  ...
└──────────────┴───────────────────────────────┘
                       ↑ ESP-IDF / FreeRTOS headers live here only
```

**Dependency rule:**

```
main  →  components  →  domain/ports  ←  drivers
```

---

## Directory structure

```
esp32-base-template/
├── components/
│   ├── domain/
│   │   ├── error.hpp              ← Err enum class
│   │   └── ports/
│   │       ├── ILogger.hpp
│   │       ├── IGpioOutput.hpp
│   │       └── IRtos.hpp
│   │
│   ├── indicator/                 ← example component
│   │   ├── Indicator.hpp/.cpp
│   │   └── CMakeLists.txt
│   │
│   └── drivers/
│       ├── esp_logger/            ← ILogger       → ESP_LOG*
│       ├── esp_gpio/              ← IGpioOutput   → gpio_set_level
│       └── freertos_rtos/         ← IRtos         → FreeRTOS
│
├── main/main.cpp                  ← entry point, wires drivers into components
├── test/
│   ├── CMakeLists.txt             ← GTest, builds on host
│   └── test_indicator.cpp
├── sdkconfig.defaults
└── LICENSE
```

---

## How the port pattern works

Define an interface in `domain/ports/`:

```cpp
class IGpioOutput {
public:
    virtual ~IGpioOutput() = default;
    virtual void set   (bool state) = 0;
    virtual void toggle()           = 0;
};
```

Implement it in a driver:

```cpp
class EspGpioOutput : public IGpioOutput {
public:
    Err  init  (gpio_num_t pin);
    void set   (bool state) override;
    void toggle()           override;
};
```

Inject it into a component via constructor:

```cpp
class Indicator {
public:
    explicit Indicator(IGpioOutput &led);  // never sees EspGpioOutput
};
```

Wire everything in `main.cpp`:

```cpp
static EspGpioOutput ledGpio;
ledGpio.init(GPIO_NUM_2);

static Indicator indicator(ledGpio);
```

---

## Error handling convention

| `Err` value | Meaning |
|---|---|
| `Err::Ok` | Success |
| `Err::Fail` | Hardware failure |
| `Err::InvalidArg` | Bad argument |
| `Err::NotInit` | Used before init |
| `Err::Timeout` | Operation timed out |

- `init()` methods always return `Err` — always check it
- Operation methods (`set`, `toggle`, `delayMs`) return `void`
- `main.cpp` halts on critical init failure

---

## Test-Driven Development

This template is designed for TDD from the start. The clean architecture makes it natural — components depend only on interfaces, so they can be tested in complete isolation on your PC before any hardware exists.

**The TDD cycle for embedded:**

```
1. Write a failing test for the behavior you want
2. Implement the minimum code to make it pass
3. Refactor
4. Repeat — never write a component without a test first
```

The key insight: because business logic never imports ESP-IDF, **your test binary never needs a microcontroller**. You test the logic, stub the hardware. The hardware drivers are too simple to need testing — they're just thin wrappers over vendor APIs.

### Test frameworks

| Language | Framework | When to use |
|---|---|---|
| C++ | [Google Test (GTest)](https://github.com/google/googletest) | Recommended — fixtures, rich assertions, automatic test discovery |
| C++ | [Catch2](https://github.com/catchorg/Catch2) | Alternative — header-only, BDD-style `GIVEN/WHEN/THEN` |
| C / C++ | [Unity](https://github.com/ThrowTheSwitch/Unity) | Lightweight, single `.c` file, common in embedded teams |
| C | Custom assert macros | Minimal projects with no external dependencies |

This repo ships with **both GTest and Unity** — both fetched automatically by CMake, both run with a single `ctest` command.

### How stubs work

Stubs are subclasses of port interfaces. They record calls instead of touching hardware:

```cpp
class GpioStub : public IGpioOutput {
public:
    void set(bool state) override { lastState = state; setCount++; }
    void toggle()        override { toggleCount++; }
    void reset()         { lastState = false; setCount = 0; toggleCount = 0; }

    bool lastState   = false;
    int  setCount    = 0;
    int  toggleCount = 0;
};

class IndicatorTest : public ::testing::Test {
protected:
    GpioStub  led;
    Indicator ind{led};
    void SetUp() override { led.reset(); }
};

TEST_F(IndicatorTest, FaultKeepsLedOn) {
    ind.setState(Indicator::State::Fault);
    ind.tick();
    EXPECT_TRUE(led.lastState);
    EXPECT_EQ(led.toggleCount, 0);
}
```

### Running tests

```bash
cd test
cmake -B build -S .        # first run — downloads GTest automatically
cmake --build build
ctest --test-dir build
```

### TDD rules for this project

- Write the test before the implementation
- Every new component must have a `test_<Component>.cpp`
- Every bug fix must start with a test that reproduces the bug
- A test that requires hardware is not a unit test — move hardware interaction to a driver

---

## Adding a new peripheral

1. Define interface in `domain/ports/IFoo.hpp`
2. Implement in `drivers/esp_foo/EspFoo.hpp/.cpp`
3. Inject in `main.cpp`
4. Write tests with a stub in `test/test_foo.cpp`

## Adding a new component

- Include only from `domain/ports/` and `error.hpp`
- Take dependencies as `IFoo &` in the constructor
- `CMakeLists.txt` lists only `domain` in `REQUIRES`

## Porting to another RTOS or MCU

Only `drivers/` and `main.cpp` need to change. All components remain untouched.

---

## Author

**Ahmed Elleuch** — Industrial IoT & Embedded Systems

Production firmware and IoT infrastructure, from PCB to cloud dashboard.
Available for architecture reviews, system design, and consulting on IoT deployments at scale.

📧 [a.elleuchahmed@gmail.com](mailto:a.elleuchahmed@gmail.com)

---

## License

MIT — see [LICENSE](LICENSE).
