#include "GameScene.h"
#include "../data/CardData.h"

USING_NS_CC;

GameScene::GameScene() : model(nullptr), undoButton(nullptr) {}

GameScene::~GameScene() {
    delete model;
}

GameScene* GameScene::create() {
    GameScene* scene = new GameScene();
    if (scene && scene->init()) {
        scene->autorelease();
        return scene;
    }
    CC_SAFE_DELETE(scene);
    return nullptr;
}

bool GameScene::init() {
    if (!Scene::init()) {
        return false;
    }

    model = new GameModel();
    model->initGame();

    initUI();
    refreshUI();

    return true;
}

void GameScene::initUI() {
    // 背景
    auto bg = LayerColor::create(Color4B(50, 50, 50, 255));
    addChild(bg, -1);

    createMainArea();
    createHandArea();
    createUndoButton();
}

void GameScene::createMainArea() {
    // 主牌区背景
    auto mainBg = LayerColor::create(Color4B(139, 90, 43, 255), 1080, 1500);
    mainBg->setPosition(Vec2(0, 580));
    addChild(mainBg, 0);

    // 创建主牌区精灵
    for (const auto& card : model->getAllCards()) {
        if (card.groupId >= 0) {  // 主牌区的牌
            auto sprite = CardSprite::create(card);
            addChild(sprite, 10 + card.stackIndex);
            cardSprites[card.id] = sprite;

            // 添加点击事件
            auto listener = EventListenerTouchOneByOne::create();
            listener->setSwallowTouches(true);
            listener->onTouchBegan = [this, id = card.id](Touch* touch, Event* event) {
                auto sprite = cardSprites[id];
                if (sprite && sprite->getBoundingBox().containsPoint(touch->getLocation())) {
                    onCardClicked(id);
                    return true;
                }
                return false;
            };
            _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, sprite);
        }
    }
}

void GameScene::createHandArea() {
    // 手牌区背景
    auto handBg = LayerColor::create(Color4B(128, 0, 128, 255), 1080, 580);
    handBg->setPosition(Vec2(0, 0));
    addChild(handBg, 0);

    // 创建手牌区精灵
    for (const auto& card : model->getAllCards()) {
        if (card.groupId < 0 && card.state != CardState::Removed) {
            auto sprite = CardSprite::create(card);
            addChild(sprite, 20);
            cardSprites[card.id] = sprite;

            // 添加点击事件
            auto listener = EventListenerTouchOneByOne::create();
            listener->setSwallowTouches(true);
            listener->onTouchBegan = [this, id = card.id](Touch* touch, Event* event) {
                auto sprite = cardSprites[id];
                if (sprite && sprite->getBoundingBox().containsPoint(touch->getLocation())) {
                    onCardClicked(id);
                    return true;
                }
                return false;
            };
            _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, sprite);
        }
    }
}

void GameScene::createUndoButton() {
    auto label = Label::createWithSystemFont("Undo", "Arial", 40);
    undoButton = MenuItemLabel::create(label, [this](Ref* sender) {
        onUndoClicked();
    });
    undoButton->setPosition(Vec2(900, 200));

    auto menu = Menu::create(undoButton, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 30);

    updateUndoButton();
}

void GameScene::onCardClicked(int cardId) {
    const CardData* card = model->findCardById(cardId);
    if (!card) return;

    if (card->groupId == -1) {
        // 手牌区牌：执行翻牌替换
        if (model->handCardToBase(cardId)) {
            refreshUI();
        }
    } else if (card->groupId >= 0) {
        // 主牌区牌：尝试匹配
        if (model->mainCardMatchBase(cardId)) {
            refreshUI();
        } else {
            // 匹配失败，震动
            auto sprite = cardSprites[cardId];
            if (sprite) {
                sprite->shake();
            }
        }
    }
}

void GameScene::onUndoClicked() {
    if (model->canUndo()) {
        model->undo();
        refreshUI();
    }
}

void GameScene::refreshUI() {
    // 更新所有精灵位置
    for (const auto& card : model->getAllCards()) {
        auto sprite = cardSprites[card.id];
        if (sprite) {
            if (card.state == CardState::Removed) {
                sprite->setVisible(false);
            } else {
                sprite->setVisible(true);
                sprite->runAction(MoveTo::create(0.2f, Vec2(card.x, card.y)));
            }
        }
    }

    updateUndoButton();
}

void GameScene::updateUndoButton() {
    if (undoButton) {
        undoButton->setEnabled(model->canUndo());
        undoButton->setOpacity(model->canUndo() ? 255 : 128);
    }
}
