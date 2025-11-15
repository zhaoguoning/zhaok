#include "StackView.h"
#include "ui/CocosGUI.h"
USING_NS_CC;
using namespace ui;

StackView* StackView::create() {
    StackView* p = new (std::nothrow) StackView();
    if (p && p->init()) { p->autorelease(); return p; }
    CC_SAFE_DELETE(p);
    return nullptr;
}

bool StackView::init() {
    if (!Node::init()) return false;
    auto bg = LayerColor::create(Color4B(40, 40, 40, 255), 1080, 580);
    bg->setAnchorPoint(Vec2(0.5f, 0.5f));
    bg->setPosition(Vec2(540, 300));
    addChild(bg);

    //»ØÍË
    _undoBtn = Button::create();
    _undoBtn->setTitleText("Undo");
    _undoBtn->setContentSize(Size(200, 80));
    _undoBtn->setPosition(Vec2(900, 240));
    _undoBtn->setAnchorPoint(Vec2(0.5f, 0.5f));
    addChild(_undoBtn);

    _undoBtn->addClickEventListener([this](Ref*) {
        if (_undoCb) _undoCb();
        });
    return true;
}

void StackView::setLeftCardNode(Node* node) {
    if (_left) { _left->removeFromParent(); }
    _left = node;
    if (_left) {
        _left->setPosition(Vec2(300, 300));
        addChild(_left);
    }
}

void StackView::setTopCardNode(Node* node) {
    if (_top) { _top->removeFromParent(); }
    _top = node;
    if (_top) {
        _top->setPosition(Vec2(450, 300));
        addChild(_top);
    }
}

Node* StackView::getTopNode() {
    return _top;
}
