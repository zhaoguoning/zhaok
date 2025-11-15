#ifndef __GAME_MODEL_FROM_LEVEL_GENERATOR_H__
#define __GAME_MODEL_FROM_LEVEL_GENERATOR_H__

#include "LevelConfig.h"
#include "GameModel.h"

class GameModelFromLevelGenerator {
public:
    
    static GameModel generate(const LevelConfig& cfg);
};

#endif 