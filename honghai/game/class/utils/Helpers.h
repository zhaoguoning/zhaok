#ifndef __HELPERS_H__
#define __HELPERS_H__
#include "cocos2d.h"
#include <string>

namespace utils {
    std::string fmt(const char* fmt, ...);
    cocos2d::Vec2 offsetForIndex(int idx, float dx, float dy);
}
#endif
