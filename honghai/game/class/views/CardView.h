#pragma once
#include "cocos2d.h"

enum CardSuitType
{
    CST_NONE = -1,
    CST_CLUBS,      // 梅花
    CST_DIAMONDS,   // 方块
    CST_HEARTS,     // 红桃
    CST_SPADES,     // 黑桃
    CST_NUM_CARD_SUIT_TYPES
};

enum CardFaceType
{
    CFT_NONE = -1,
    CFT_ACE,
    CFT_TWO,
    CFT_THREE,
    CFT_FOUR,
    CFT_FIVE,
    CFT_SIX,
    CFT_SEVEN,
    CFT_EIGHT,
    CFT_NINE,
    CFT_TEN,
    CFT_JACK,
    CFT_QUeen,
    CFT_KING,
    CFT_NUM_CARD_FACE_TYPES
};

class CardView : public cocos2d::Sprite {
public:
    // 创建函数，传入牌面花色与点数
    static CardView* create(CardFaceType face, CardSuitType suit);

    bool init(CardFaceType face, CardSuitType suit);

    // 获取牌点和花色
    CardFaceType getCardFace() const { return _cardFace; }
    CardSuitType getCardSuit() const { return _cardSuit; }

    // 点击回调注册
    using ClickCallback = std::function<void(CardView*)>;
    void setClickCallback(const ClickCallback& callback);

    // 选中/取消选中
    void select();
    void unselect();
    bool isSelected() const { return _isSelected; }
    void setSelected(bool selected);

    // 平移动画，支持完成回调
    void moveTo(const cocos2d::Vec2& destPos, float duration, const std::function<void()>& onComplete = nullptr);

private:
    CardFaceType _cardFace;
    CardSuitType _cardSuit;

    cocos2d::Sprite* _bigNumberSprite;
    cocos2d::Sprite* _smallNumberSprite;
    cocos2d::Sprite* _suitSprite;
    cocos2d::Sprite* _cardBaseSprite;

    bool _isSelected;

    ClickCallback _clickCallback;

    // 触摸监听
    cocos2d::EventListenerTouchOneByOne* _touchListener;

    void updateVisual();
};
