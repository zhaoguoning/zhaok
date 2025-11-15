#pragma once
#include "cocos2d.h"
#include "ui/CocosGUI.h"
#include "CardView.h"

class GameView : public cocos2d::Node {
public:
    CREATE_FUNC(GameView);

    virtual bool init() override;

    // 设置回退按钮点击回调
    void setUndoCallback(const std::function<void()>& callback);

    // 显示主牌堆牌
    void showMainCards(const cocos2d::Vector<CardView*>& cards);

    // 显示手牌区牌
    void showHandCards(const cocos2d::Vector<CardView*>& cards);

    cocos2d::Node* getHandCardContainer() const { return _handCardContainer; }
    cocos2d::Node* getMainCardContainer() const { return _mainCardContainer; }

private:
    cocos2d::Node* _mainCardContainer;
    cocos2d::Node* _handCardContainer;

    cocos2d::ui::Button* _undoButton;

    std::function<void()> _undoCallback;
};
