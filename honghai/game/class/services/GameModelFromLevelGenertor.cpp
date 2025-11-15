#include "GameModelFromLevelGenerator.h"

GameModel GameModelFromLevelGenerator::generate(const LevelConfig& cfg) {
    GameModel gm;
    // 主牌区
    int idx = 0;
    for (auto& lc : cfg.playfield) {
        CardModel cm;
        cm.id = gm.nextCardId();
        cm.face = lc.face;
        cm.suit = lc.suit;
        cm.currentPos = lc.pos;
        cm.originalPos = lc.pos;
        cm.faceUp = true;
        gm.cards[cm.id] = cm;
        gm.playfieldIds.push_back(cm.id);
        idx++;
    }

    //手牌区
    CardModel left; left.id = gm.nextCardId(); left.face = 0; left.suit = 2;
    left.currentPos = cocos2d::Vec2(200, 300); left.originalPos = left.currentPos;
    gm.cards[left.id] = left; gm.handLeftId = left.id;
    //手牌区顶牌
    CardModel top; top.id = gm.nextCardId(); top.face = 3; top.suit = 0; // club 4 -> face 3
    top.currentPos = cocos2d::Vec2(400, 300); top.originalPos = top.currentPos;
    gm.cards[top.id] = top; gm.handTopId = top.id;

    for (auto& lc : cfg.stack) {
        CardModel s; s.id = gm.nextCardId(); s.face = lc.face; s.suit = lc.suit;
        s.currentPos = cocos2d::Vec2(900, 200); s.originalPos = s.currentPos;
        gm.cards[s.id] = s; gm.stackIds.push_back(s.id);
    }

    return gm;
}
