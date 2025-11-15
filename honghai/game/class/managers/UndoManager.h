#pragma once
#include "cocos2d.h"
#include "CardView.h"
#include <stack>
#include <functional>

class UndoManager {
public:
    struct UndoRecord {
        CardView* replacedCard;    // 被替换走的牌
        cocos2d::Vec2 replacedCardOriginalPos;

        CardView* replacedByCard;  // 替换的牌
        cocos2d::Vec2 replacedByCardOriginalPos;
    };

    UndoManager();
    ~UndoManager();

    // 压入一条回退记录
    void pushUndo(const UndoRecord& record);

    // 弹出一条回退记录，返回是否成功
    bool popUndo(UndoRecord& outRecord);

    // 是否有可回退记录
    bool canUndo() const;

    // 清空所有记录
    void clear();

private:
    std::stack<UndoRecord> _undoStack;
};
