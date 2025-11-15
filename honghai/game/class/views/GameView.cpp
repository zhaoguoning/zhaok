#include "GameView.h"

USING_NS_CC;

bool GameView::init() {
    if (!Node::init()) return false;

    // 主牌堆容器
    _mainCardContainer = Node::create();
    _mainCardContainer->setPosition(Vec2(0, 0));
    this->addChild(_mainCardContainer);

    // 手牌区容器
    _handCardContainer = Node::create();
    _handCardContainer->setPosition(Vec2(0, 0));
    this->addChild(_handCardContainer);

    // 回退按钮，放右下角 
    _undoButton = ui::Button::create("res/undo_button.png");  
    if (!_undoButton) {
        CCLOG("Undo button resource missing!");
        return false;
    }
    _undoButton->setPosition(Vec2(1000, 150));
    _undoButton->setScale(0.8f);
    this->addChild(_undoButton);

    // 绑定点击事件
    _undoButton->addClickEventListener([this](Ref*) {
        if (_undoCallback) {
            _undoCallback();
        }
        });

    return true;
}

void GameView::setUndoCallback(const std::function<void()>& callback) {
    _undoCallback = callback;
}

void GameView::showMainCards(const cocos2d::Vector<CardView*>& cards) {
    
    for (auto card : cards) {
        if (card->getParent() != _mainCardContainer) {
            if (card->getParent()) {
                card->removeFromParent();
            }
            _mainCardContainer->addChild(card);
        }
    }
}

void GameView::showHandCards(const cocos2d::Vector<CardView*>& cards) {
    
    for (auto card : cards) {
        if (card->getParent() != _handCardContainer) {
            if (card->getParent()) {
                card->removeFromParent();
            }
            _handCardContainer->addChild(card);
        }
    }
}
