#include "LevelConfigLoader.h"

LevelConfig LevelConfigLoader::loadDefaultLevel() {
    LevelConfig cfg;
    std::vector<cocos2d::Vec2> playPos = {
        {250,1000}, {300,800}, {350,600},
        {850,1000}, {800,800}, {750,600}
    };
   
    int faces[6] = { 12,2,2,2,2,1 };
    int suits[6] = { 0,0,1,0,0,3 };
    for (int i = 0; i < 6; i++) {
        LevelCardConfig lc; lc.face = faces[i]; lc.suit = suits[i]; lc.pos = playPos[i];
        cfg.playfield.push_back(lc);
    }
    
    LevelCardConfig s1; s1.face = 2; s1.suit = 0; s1.pos = { 0,0 };
    LevelCardConfig s2; s2.face = 0; s2.suit = 2; s2.pos = { 0,0 };
    LevelCardConfig s3; s3.face = 3; s3.suit = 0; s3.pos = { 0,0 };
    cfg.stack.push_back(s1); cfg.stack.push_back(s2); cfg.stack.push_back(s3);
    return cfg;
}
