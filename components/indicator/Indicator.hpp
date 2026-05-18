#pragma once

#include "ports/IGpioOutput.hpp"
#include "error.hpp"

class Indicator {
public:
    enum class State { Fault, Working, Connected };

    static constexpr int kTickMs    = 100;
    static constexpr int kSlowTicks = 5;
    static constexpr int kFastTicks = 1;

    explicit Indicator(IGpioOutput &led);

    Err setState(State state);
    Err tick();

private:
    IGpioOutput &led_;
    State        state_;
    int          ticks_;
};
