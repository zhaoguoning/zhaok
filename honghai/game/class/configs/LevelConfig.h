#ifndef __LEVEL_CONFIG_H__
#define __LEVEL_CONFIG_H__
#include "cocos2d.h"
#include <vector>

struct LevelCardConfig {
    int face; 
    int suit; 
    cocos2d::Vec2 pos;
};

struct LevelConfig {
    std::vector<LevelCardConfig> playfield;
    std::vector<LevelCardConfig> stack;
};

#endif 
