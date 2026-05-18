#pragma once

#include "ports/IGpioOutput.hpp"
#include "error.hpp"
#include "driver/gpio.h"

class EspGpioOutput : public IGpioOutput {
public:
    explicit EspGpioOutput() = default;

    Err  init  (gpio_num_t pin);
    void set   (bool state) override;
    void toggle()           override;

private:
    gpio_num_t pin_   = GPIO_NUM_NC;
    bool       state_ = false;
};
