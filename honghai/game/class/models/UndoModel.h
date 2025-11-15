#ifndef __UNDO_MODEL_H__
#define __UNDO_MODEL_H__
#include "cocos2d.h"

 //UndoModel: 记录一次可撤销操作
struct UndoModel {
    int movedCardId;
    int replacedCardId;
    cocos2d::Vec2 fromPos;
    cocos2d::Vec2 toPos;
};
#endif 