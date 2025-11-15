#include "PlayFieldView.h"
USING_NS_CC;

PlayFieldView* PlayFieldView::create() {
    PlayFieldView* p = new (std::nothrow) PlayFieldView();
    if (p && p->init()) { p->autorelease(); return p; }
    CC_SAFE_DELETE(p);
    return nullptr;
}

bool PlayFieldView::init() {
    if (!Node::init()) return false;
    auto bg = LayerColor::create(Color4B(60, 150, 60, 255), 1080, 1500);
    bg->setAnchorPoint(Vec2(0.5f, 0.5f));
    bg->setPosition(Vec2(540, 1300)); 
    addChild(bg);
    return true;
}

void PlayFieldView::addCardView(Node* cardView, int cardId) {
    _cardNodes[cardId] = cardView;
    addChild(cardView);
}

Node* PlayFieldView::getCardNodeById(int cardId) {
    if (_cardNodes.count(cardId)) return _cardNodes[cardId];
    return nullptr;
}
