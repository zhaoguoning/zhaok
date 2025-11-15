#ifndef __CARD_MODEL_H__
#define __CARD_MODEL_H__
#include "cocos2d.h"

/*
 CardModel: 代表一张卡牌的模型
 id: 唯一标识
 face: 0..12 (ACE..KING)
 suit: 0..3 (clubs..spades)
 */
class CardModel {
public:
    int id;
    int face;
    int suit;
    cocos2d::Vec2 originalPos; // 初始位置（用于撤回）
    cocos2d::Vec2 currentPos;
    bool faceUp;
    bool removed;

    CardModel() : id(-1), face(-1), suit(-1), faceUp(true), removed(false) {}
};

#endif 
