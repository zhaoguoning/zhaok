#ifndef __STACK_VIEW_H__
#define __STACK_VIEW_H__
#include "cocos2d.h"
#include <functional>
#include "ui/CocosGUI.h"

class StackView : public cocos2d::Node {
public:
    using CardClickCallback = std::function<void(int)>;
    using UndoClickCallback = std::function<void()>;

    static StackView* create();
    virtual bool init() override;

    void setLeftCardNode(cocos2d::Node* node);
    void setTopCardNode(cocos2d::Node* node);
    void setOnCardClick(CardClickCallback cb) { _cardClickCb = cb; }
    void setOnUndoClick(UndoClickCallback cb) { _undoCb = cb; }

    cocos2d::Node* getTopNode();
private:
    cocos2d::Node* _left = nullptr;
    cocos2d::Node* _top = nullptr;
    cocos2d::ui::Button* _undoBtn = nullptr;
    CardClickCallback _cardClickCb;
    UndoClickCallback _undoCb;
};

#endif 

