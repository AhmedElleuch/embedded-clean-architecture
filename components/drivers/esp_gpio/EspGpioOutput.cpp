#include "EspGpioOutput.hpp"

Err EspGpioOutput::init(gpio_num_t pin)
{
    pin_   = pin;
    state_ = false;

    gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << pin,
        .mode         = GPIO_MODE_OUTPUT,
        .pull_up_en   = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type    = GPIO_INTR_DISABLE,
    };

    if (gpio_config(&cfg) != ESP_OK) return Err::Fail;

    gpio_set_level(pin_, 0);
    return Err::Ok;
}

void EspGpioOutput::set(bool state)
{
    state_ = state;
    gpio_set_level(pin_, state ? 1 : 0);
}

void EspGpioOutput::toggle()
{
    set(!state_);
}
