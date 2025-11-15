#pragma once
#include "cocos2d.h"
#include "CardView.h"
#include "UndoManager.h"
#include "GameView.h"

class GameController : public cocos2d::Node {
public:
    CREATE_FUNC(GameController);

    virtual bool init() override;

    void startGame();

    // 牌点击回调
    void onCardClicked(CardView* card);

    // 回退按钮点击回调
    void onUndoClicked();

    void GameController::resetCardZOrders();

private:
    // 牌堆容器
    cocos2d::Vector<CardView*> _mainCards;  // 主牌堆6张
    cocos2d::Vector<CardView*> _handCards;  // 手牌区2张 (左叠一张，右叠一张)

    CardView* _handTopCard; // 当前手牌顶部牌指针

    UndoManager _undoManager;

    GameView* _gameView;

    // 初始化牌，布局主牌和手牌
    void initCards();

    // 判断数字差1，无花色限制
    bool canMatch(CardView* mainCard, CardView* handTopCard);

    // 执行替换动画，记录Undo，替换手牌顶部牌
    void replaceHandTopCard(CardView* newCard);

    // 执行回退操作
    void undoReplace();
};
