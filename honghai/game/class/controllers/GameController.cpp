#include "GameController.h"

USING_NS_CC;

bool GameController::init() {
    if (!Node::init()) return false;

    // 创建 GameView，添加到场景
    _gameView = GameView::create();
    this->addChild(_gameView);

    // 绑定回退按钮点击事件
    _gameView->setUndoCallback(CC_CALLBACK_0(GameController::onUndoClicked, this));

    return true;
}

void GameController::startGame() {
    initCards();
}

void GameController::initCards() {
    // 清理之前的牌
    for (auto card : _mainCards) card->removeFromParent();
    for (auto card : _handCards) card->removeFromParent();
    _mainCards.clear();
    _handCards.clear();
    _undoManager.clear();
    _handTopCard = nullptr;

    Vec2 leftBasePos(250, 1500);
    Vec2 rightBasePos(900, 1500);
    float overlapY = 20.0f;

    // 左边叠牌（底->顶）：梅花K，梅花3，方片3
    auto card1 = CardView::create(CFT_KING, CST_CLUBS);
    card1->setPosition(leftBasePos);
    card1->setAnchorPoint(Vec2(0.5f, 0.5f));
    this->addChild(card1);
    _mainCards.pushBack(card1);

    auto card2 = CardView::create(CFT_THREE, CST_CLUBS);
    card2->setAnchorPoint(Vec2(0.5f, 0.5f));
    card2->setPosition(card1->getPosition() + Vec2(card1->getContentSize().width * 0.5f, -card1->getContentSize().height * 0.5f));
    this->addChild(card2);
    _mainCards.pushBack(card2);

    auto card3 = CardView::create(CFT_THREE, CST_DIAMONDS);
    card3->setAnchorPoint(Vec2(0.5f, 0.5f));
    card3->setPosition(card2->getPosition() + Vec2(card2->getContentSize().width * 0.5f, -card2->getContentSize().height * 0.5f));
    this->addChild(card3);
    _mainCards.pushBack(card3);

    // 右边叠牌（底->顶）：梅花3，黑桃2，梅花3
    auto card4 = CardView::create(CFT_THREE, CST_CLUBS);
    card4->setPosition(rightBasePos);
    card4->setAnchorPoint(Vec2(0.5f, 0.5f));
    this->addChild(card4);
    _mainCards.pushBack(card4);

    auto card5 = CardView::create(CFT_TWO, CST_SPADES);
    card5->setAnchorPoint(Vec2(0.5f, 0.5f));
    card5->setPosition(card4->getPosition() + Vec2(-card4->getContentSize().width * 0.5f, -card4->getContentSize().height * 0.5f));
    this->addChild(card5);
    _mainCards.pushBack(card5);

    auto card6 = CardView::create(CFT_THREE, CST_CLUBS);
    card6->setAnchorPoint(Vec2(0.5f, 0.5f));
    card6->setPosition(card5->getPosition() + Vec2(-card5->getContentSize().width * 0.5f, -card5->getContentSize().height * 0.5f));
    this->addChild(card6);
    _mainCards.pushBack(card6);

    // 绑定主牌点击回调
    for (auto card : _mainCards) {
        card->setClickCallback(CC_CALLBACK_1(GameController::onCardClicked, this));
    }

    // 手牌区：左侧叠牌（梅花3底，红桃A顶），右侧梅花4
    Vec2 handLeftBasePos(300, 500);

    auto handLeftBase = CardView::create(CFT_THREE, CST_CLUBS);
    handLeftBase->setPosition(handLeftBasePos);
    handLeftBase->setAnchorPoint(Vec2(0.5f, 0.5f));
    this->addChild(handLeftBase);
    _handCards.pushBack(handLeftBase);

    auto handLeftTop = CardView::create(CFT_ACE, CST_HEARTS);
    handLeftTop->setAnchorPoint(Vec2(0.5,0.5f));
    handLeftTop->setPosition(handLeftBasePos + Vec2(handLeftBase->getContentSize().width * 0.5f - 5, 0));
    this->addChild(handLeftTop);
    _handCards.pushBack(handLeftTop);

    Vec2 handRightPos(800, 500);
    auto handRight = CardView::create(CFT_FOUR, CST_CLUBS);
    handRight->setPosition(handRightPos);
    this->addChild(handRight);
    _handCards.pushBack(handRight);

    _handTopCard = handRight;

    // 绑定手牌点击回调
    for (auto card : _handCards) {
        card->setClickCallback(CC_CALLBACK_1(GameController::onCardClicked, this));
    }

    // 更新视图
    _gameView->showMainCards(_mainCards);
    _gameView->showHandCards(_handCards);

    // 初始化后重置Z轴顺序
    resetCardZOrders();
}

bool GameController::canMatch(CardView* mainCard, CardView* handTopCard) {
    int diff = abs((int)mainCard->getCardFace() - (int)handTopCard->getCardFace());
    return diff == 1;
}

void GameController::onCardClicked(CardView* card) {
    CCLOG("GameController received click on card face=%d suit=%d", (int)card->getCardFace(), (int)card->getCardSuit());
    if (_handCards.contains(card)) {
        // 只允许左侧叠加牌（红桃A）替换顶部牌，忽略底牌和顶部牌点击
        if (card == _handCards.at(1)) {  // 左侧叠牌索引1是红桃A
            replaceHandTopCard(card);
        }
        return;
    }
    if (_mainCards.contains(card)) {
        if (canMatch(card, _handTopCard)) {
            replaceHandTopCard(card);
        }
        return;
    }
}

void GameController::replaceHandTopCard(CardView* newCard) {
    if (newCard == _handTopCard) return;

    UndoManager::UndoRecord record;
    record.replacedCard = _handTopCard;
    record.replacedCardOriginalPos = _handTopCard->getPosition();
    record.replacedByCard = newCard;
    record.replacedByCardOriginalPos = newCard->getPosition();
    _undoManager.pushUndo(record);

    Vec2 topCardPos = _handTopCard->getPosition();


    if (newCard->getParent() != _gameView->getHandCardContainer()) {
        if (newCard->getParent()) {
            newCard->removeFromParent();
        }
        _gameView->getHandCardContainer()->addChild(newCard);
    }

    // 设置新牌在最高层
    newCard->setLocalZOrder(1000); // 确保最顶

    newCard->setVisible(true);
    newCard->setOpacity(255);

    // 平移到旧牌位置
    newCard->moveTo(topCardPos, 0.3f, nullptr);

    // 旧牌隐藏，但位置不变
    _handTopCard->setVisible(false);

    // 更新当前顶部牌指针
    _handTopCard = newCard;

    // 重新显示手牌，保持顺序
    _gameView->showHandCards(_handCards);
}


void GameController::onUndoClicked() {
    if (!_undoManager.canUndo()) return;
    undoReplace();
}

void GameController::undoReplace() {
    UndoManager::UndoRecord record;
    if (!_undoManager.popUndo(record)) return;

    record.replacedByCard->moveTo(record.replacedByCardOriginalPos, 0.3f, nullptr);
    record.replacedCard->setVisible(true);
    record.replacedCard->moveTo(record.replacedCardOriginalPos, 0.3f, nullptr);

    _handTopCard = record.replacedCard;

    _gameView->showHandCards(_handCards);

    // 回退后重置Z轴顺序
    resetCardZOrders();
}
void GameController::resetCardZOrders() {
    // 左右主牌区，假设前3张左边，后3张右边
    for (int i = 0; i < _mainCards.size(); ++i) {
        _mainCards.at(i)->setLocalZOrder(i);
    }

    // 手牌区叠放顺序
    if (_handCards.size() >= 3) {
        _handCards.at(0)->setLocalZOrder(0); // 左侧底牌
        _handCards.at(1)->setLocalZOrder(1); // 左侧顶牌（红桃A）
        _handCards.at(2)->setLocalZOrder(2); // 右侧单牌（梅花4）
    }
}