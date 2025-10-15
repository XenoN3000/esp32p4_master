#pragma once

#include <cstdint>

constexpr uint16_t HRES = 720;
constexpr uint16_t VRES = 1280;

namespace Display {
    [[noreturn]]
    void taskHandler(void *pvParameter);
}
