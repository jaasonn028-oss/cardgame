#include "CardSprite.h"

USING_NS_CC;

CardSprite::CardSprite() : cardId(0), touchEnabled(true) {}

CardSprite::~CardSprite() {}

CardSprite* CardSprite::create(const CardData& data) {
    CardSprite* sprite = new CardSprite();
    if (sprite && sprite->initWithData(data)) {
        sprite->autorelease();
        return sprite;
    }
    CC_SAFE_DELETE(sprite);
    return nullptr;
}

bool CardSprite::initWithData(const CardData& data) {
    if (!Sprite::initWithFile("card_general.png")) {
        return false;
    }

    cardId = data.id;
    setPosition(Vec2(data.x, data.y));
    createCardFace(data);

    return true;
}

void CardSprite::createCardFace(const CardData& data) {
    // 添加数字
    std::string numberStr;
    switch (data.number) {
        case 1:  numberStr = "A"; break;
        case 11: numberStr = "J"; break;
        case 12: numberStr = "Q"; break;
        case 13: numberStr = "K"; break;
        default: numberStr = std::to_string(data.number); break;
    }

    // 根据花色选择颜色
    std::string color = (data.suit == Suit::Heart || data.suit == Suit::Diamond) ? "red" : "black";
    std::string numberFile = "number/big_" + color + "_" + numberStr + ".png";

    auto numberSprite = Sprite::create(numberFile);
    if (numberSprite) {
        numberSprite->setPosition(Vec2(getContentSize().width / 2, getContentSize().height / 2));
        addChild(numberSprite);
    }

    // 添加花色
    std::string suitFile;
    switch (data.suit) {
        case Suit::Heart:   suitFile = "suits/heart.png"; break;
        case Suit::Diamond: suitFile = "suits/diamond.png"; break;
        case Suit::Club:    suitFile = "suits/club.png"; break;
        case Suit::Spade:   suitFile = "suits/spade.png"; break;
    }

    auto suitSprite = Sprite::create(suitFile);
    if (suitSprite) {
        suitSprite->setPosition(Vec2(getContentSize().width * 0.75f, getContentSize().height * 0.25f));
        suitSprite->setScale(0.5f);
        addChild(suitSprite);
    }
}

void CardSprite::moveTo(float x, float y, std::function<void()> callback) {
    auto moveAction = MoveTo::create(0.3f, Vec2(x, y));
    if (callback) {
        auto callbackAction = CallFunc::create(callback);
        runAction(Sequence::create(moveAction, callbackAction, nullptr));
    } else {
        runAction(moveAction);
    }
}

void CardSprite::shake() {
    auto shakeLeft = MoveBy::create(0.05f, Vec2(-10, 0));
    auto shakeRight = MoveBy::create(0.05f, Vec2(10, 0));
    auto shakeSeq = Sequence::create(shakeLeft, shakeRight, shakeLeft, shakeRight, nullptr);
    runAction(shakeSeq);
}

void CardSprite::setTouchable(bool enabled) {
    touchEnabled = enabled;
    setOpacity(enabled ? 255 : 128);
}
