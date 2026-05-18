#include "EspLogger.hpp"
#include "esp_log.h"

void EspLogger::info (const char *tag, const char *msg) { ESP_LOGI(tag, "%s", msg); }
void EspLogger::warn (const char *tag, const char *msg) { ESP_LOGW(tag, "%s", msg); }
void EspLogger::error(const char *tag, const char *msg) { ESP_LOGE(tag, "%s", msg); }
