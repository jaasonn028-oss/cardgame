#pragma once
#include "cocos2d.h"
#include "../data/CardData.h"
#include <functional>

class CardSprite : public cocos2d::Sprite {
public:
    CardSprite();
    ~CardSprite();

    // 创建牌精灵
    static CardSprite* create(const CardData& data);

    // 初始化
    bool initWithData(const CardData& data);

    // 移动动画
    void moveTo(float x, float y, std::function<void()> callback = nullptr);

    // 匹配失败震动
    void shake();

    // 获取牌ID
    int getCardId() const { return cardId; }

    // 设置可点击
    void setTouchable(bool enabled);

private:
    int cardId;
    bool touchEnabled;

    // 创建牌面显示
    void createCardFace(const CardData& data);
};
