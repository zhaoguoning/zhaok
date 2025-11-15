#ifndef __CARD_CONTROLLER_H__
#define __CARD_CONTROLLER_H__
#include "cocos2d.h"

namespace controllers {
    class CardController {
    public:
        CardController() {}
        static bool canMatchByFace(int faceA, int faceB) {
            return abs(faceA - faceB) == 1;
        }
    };
}

#endif 
