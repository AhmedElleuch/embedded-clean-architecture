#pragma once

class IGpioOutput {
public:
    virtual ~IGpioOutput() = default;
    virtual void set   (bool state) = 0;
    virtual void toggle()           = 0;
};
