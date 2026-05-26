#pragma once
#include "cocos2d.h"
#include "../logic/GameModel.h"
#include "CardSprite.h"
#include <map>

class GameScene : public cocos2d::Scene {
public:
    GameScene();
    ~GameScene();

    static GameScene* create();
    bool init();

    // 刷新界面
    void refreshUI();

private:
    GameModel* model;
    std::map<int, CardSprite*> cardSprites;  // 牌ID -> 精灵映射
    cocos2d::MenuItemLabel* undoButton;       // 回退按钮

    // 初始化UI
    void initUI();

    // 创建主牌区
    void createMainArea();

    // 创建手牌区
    void createHandArea();

    // 创建回退按钮
    void createUndoButton();

    // 点击事件处理
    void onCardClicked(int cardId);

    // 回退按钮点击
    void onUndoClicked();

    // 更新回退按钮状态
    void updateUndoButton();
};
