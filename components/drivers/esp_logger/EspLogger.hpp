#pragma once

#include "ports/ILogger.hpp"

class EspLogger : public ILogger {
public:
    void info (const char *tag, const char *msg) override;
    void warn (const char *tag, const char *msg) override;
    void error(const char *tag, const char *msg) override;
};
