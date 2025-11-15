#ifndef __PLAYFIELD_VIEW_H__
#define __PLAYFIELD_VIEW_H__
#include "cocos2d.h"
#include <functional>

class PlayFieldView : public cocos2d::Node {
public:
    using CardClickCallback = std::function<void(int)>;

    static PlayFieldView* create();
    virtual bool init() override;

    void addCardView(cocos2d::Node* cardView, int cardId);
    void setOnCardClick(CardClickCallback cb) { _cardClickCb = cb; }

    cocos2d::Node* getCardNodeById(int cardId);
private:
    std::unordered_map<int, cocos2d::Node*> _cardNodes;
    CardClickCallback _cardClickCb;
};

#endif 

