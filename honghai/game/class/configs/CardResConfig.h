#pragma once
#ifndef __CARD_RES_CONFIG_H__
#define __CARD_RES_CONFIG_H__

#include <string>

/*
 CardResConfig: 牌面资源路径常量
 资源目录（相对 Resources）:
  - res/card_general.png
  - res/number/<big/small>_<red/black>_<A|2|...|K>.png
  - res/suits/club.png, diamond.png, heart.png, spade.png
*/
namespace CardResConfig {
    static const std::string kResRoot = "res/";
    static const std::string kCardGeneral = "res/card_general.png";
    static const std::string kNumberDir = "res/number/";
    static const std::string kSuitDir = "res/suits/";
   
    static const std::string kSuitClub = "club.png";
    static const std::string kSuitDiamond = "diamond.png";
    static const std::string kSuitHeart = "heart.png";
    static const std::string kSuitSpade = "spade.png";
}

#endif
