#ifndef __GAME_MODEL_H__
#define __GAME_MODEL_H__
#include "CardModel.h"
#include <vector>
#include <unordered_map>

class GameModel {
public:
   
    std::unordered_map<int, CardModel> cards;

    // 主牌区id
    std::vector<int> playfieldIds;

    
    int handLeftId; //手牌区左边
    int handTopId;  //手牌区顶牌
    
    std::vector<int> stackIds;

    int nextCardId() {
        static int s = 1000;
        return s++;
    }
};
#endif 
