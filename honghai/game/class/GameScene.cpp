#include "GameScene.h"
#include "GameController.h"

USING_NS_CC;

Scene* GameScene::createScene() {
    auto scene = Scene::create();
    auto layer = GameScene::create();
    scene->addChild(layer);
    return scene;
}

bool GameScene::init() {
    if (!Layer::init()) return false;

    auto gameController = GameController::create();
    this->addChild(gameController);
    gameController->startGame(); 

    return true;
}
