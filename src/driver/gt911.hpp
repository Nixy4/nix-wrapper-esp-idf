#pragma once

#include "esp_lcd_touch_gt911.h"

#include "middleware/touch.hpp"

namespace wrapper
{

class Gt911 : public I2cTouch
{
   public:
    using I2cTouch::I2cTouch;  // Inherit constructor

    bool Init(const I2cBus& bus, const I2cTouchConfig& config);
};

}  // namespace wrapper
