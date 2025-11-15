#include "Helpers.h"
#include <cstdarg>
#include <vector>
#include <cstdio>

namespace utils {

    std::string fmt(const char* fmt, ...) {
        va_list ap;
        va_start(ap, fmt);
        char buf[512];
        vsnprintf(buf, sizeof(buf), fmt, ap);
        va_end(ap);
        return std::string(buf);
    }

    //Æ«ÒÆÁ¿
    cocos2d::Vec2 offsetForIndex(int idx, float dx, float dy) {
        return cocos2d::Vec2(dx * idx, -dy * idx);
    }

} 
