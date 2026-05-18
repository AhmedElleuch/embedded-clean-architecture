#include "Indicator.hpp"

Indicator::Indicator(IGpioOutput &led)
    : led_(led), state_(State::Working), ticks_(0)
{
    led_.set(false);
}

Err Indicator::setState(State state)
{
    if (state_ != state) {
        state_ = state;
        ticks_ = 0;
    }
    return Err::Ok;
}

Err Indicator::tick()
{
    ticks_++;

    switch (state_) {

        case State::Fault:
            led_.set(true);
            ticks_ = 0;
            break;

        case State::Working:
            if (ticks_ >= kSlowTicks) {
                led_.toggle();
                ticks_ = 0;
            }
            break;

        case State::Connected:
            if (ticks_ >= kFastTicks) {
                led_.toggle();
                ticks_ = 0;
            }
            break;
    }
    return Err::Ok;
}
