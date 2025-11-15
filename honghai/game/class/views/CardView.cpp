#include "CardView.h"
#include "ui/CocosGUI.h"

USING_NS_CC;

static const std::string kResourcePath = "res/";

// 辅助函数：获取数字对应字符串
static std::string faceToString(CardFaceType face) {
    switch (face) {
    case CFT_ACE: return "A";
    case CFT_TWO: return "2";
    case CFT_THREE: return "3";
    case CFT_FOUR: return "4";
    case CFT_FIVE: return "5";
    case CFT_SIX: return "6";
    case CFT_SEVEN: return "7";
    case CFT_EIGHT: return "8";
    case CFT_NINE: return "9";
    case CFT_TEN: return "10";
    case CFT_JACK: return "J";
    case CFT_QUeen: return "Q";
    case CFT_KING: return "K";
    default: return "";
    }
}

// 是否红色花色
static bool isRedSuit(CardSuitType suit) {
    return (suit == CST_HEARTS || suit == CST_DIAMONDS);
}

// 花色对应资源文件名
static std::string suitToFileName(CardSuitType suit) {
    switch (suit) {
    case CST_CLUBS: return "suits/club.png";
    case CST_DIAMONDS: return "suits/diamond.png";
    case CST_HEARTS: return "suits/heart.png";
    case CST_SPADES: return "suits/spade.png";
    default: return "";
    }
}

CardView* CardView::create(CardFaceType face, CardSuitType suit) {
    CardView* ret = new CardView();
    if (ret && ret->init(face, suit)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool CardView::init(CardFaceType face, CardSuitType suit) {
    if (!Sprite::init()) {
        return false;
    }

    _cardFace = face;
    _cardSuit = suit;
    _isSelected = false;

    // 牌底图
    _cardBaseSprite = Sprite::create(kResourcePath + "card_general.png");
    if (!_cardBaseSprite) return false;
    this->addChild(_cardBaseSprite);

    this->setContentSize(_cardBaseSprite->getContentSize());

    // 中间大数字（big_red_ or big_black_）
    std::string bigNumberPrefix = isRedSuit(_cardSuit) ? "number/big_red_" : "number/big_black_";
    std::string bigNumberFile = bigNumberPrefix + faceToString(_cardFace) + ".png";
    _bigNumberSprite = Sprite::create(kResourcePath + bigNumberFile);
    if (_bigNumberSprite) {
        _bigNumberSprite->setPosition(_cardBaseSprite->getContentSize() / 2);
        _cardBaseSprite->addChild(_bigNumberSprite);
    }

    // 左上角小数字（small_red_ or small_black_）
    std::string smallNumberPrefix = isRedSuit(_cardSuit) ? "number/small_red_" : "number/small_black_";
    std::string smallNumberFile = smallNumberPrefix + faceToString(_cardFace) + ".png";
    _smallNumberSprite = Sprite::create(kResourcePath + smallNumberFile);
    if (_smallNumberSprite) {
        _smallNumberSprite->setAnchorPoint(Vec2(0, 1));
        _smallNumberSprite->setPosition(Vec2(10, _cardBaseSprite->getContentSize().height - 10));
        _cardBaseSprite->addChild(_smallNumberSprite);
    }

    // 右上角花色图
    std::string suitFile = suitToFileName(_cardSuit);
    _suitSprite = Sprite::create(kResourcePath + suitFile);
    if (_suitSprite) {
        _suitSprite->setAnchorPoint(Vec2(1, 1));
        _suitSprite->setPosition(Vec2(_cardBaseSprite->getContentSize().width - 10, _cardBaseSprite->getContentSize().height - 10));
        _cardBaseSprite->addChild(_suitSprite);
    }

    // 触摸监听
    _touchListener = EventListenerTouchOneByOne::create();
    _touchListener->setSwallowTouches(true);
    _touchListener->onTouchBegan = [this](Touch* touch, Event* event) {
        Vec2 locationInNode = this->convertToNodeSpace(touch->getLocation());
        Size s = this->getContentSize();
        Rect rect = Rect(0, 0, s.width, s.height);
        if (rect.containsPoint(locationInNode)) {
            if (_clickCallback) {
                _clickCallback(this);
            }
            return true;
        }
        return false;
        };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(_touchListener, this);

    return true;
}

void CardView::setClickCallback(const ClickCallback& callback) {
    _clickCallback = callback;
}

void CardView::select() {
    if (!_isSelected) {
        _isSelected = true;
        this->setScale(1.1f);
    }
}

void CardView::unselect() {
    if (_isSelected) {
        _isSelected = false;
        this->setScale(1.0f);
    }
}

void CardView::setSelected(bool selected) {
    if (selected) {
        select();
    }
    else {
        unselect();
    }
}

void CardView::moveTo(const Vec2& destPos, float duration, const std::function<void()>& onComplete) {
    auto moveAction = MoveTo::create(duration, destPos);
    if (onComplete) {
        auto sequence = Sequence::create(moveAction, CallFunc::create(onComplete), nullptr);
        this->runAction(sequence);
    }
    else {
        this->runAction(moveAction);
    }
}
