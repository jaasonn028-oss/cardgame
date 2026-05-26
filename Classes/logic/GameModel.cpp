#include "GameModel.h"
#include <algorithm>
#include <ctime>
#include <cstdlib>

GameModel::GameModel() : baseCardId(-1) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

GameModel::~GameModel() {}

void GameModel::initGame() {
    cards.clear();
    history.clear();
    baseCardId = -1;

    initMainCards();
    initHandCards();
}

void GameModel::initMainCards() {
    // 设计一个可连续匹配的牌局：5→6→7→8→9→10→J→Q→K
    struct CardInfo { int number; Suit suit; };
    std::vector<std::vector<CardInfo>> groups = {
        {{6, Suit::Spade}, {4, Suit::Club}},      // 堆0: 顶部6可匹配5, 底部4可匹配5(备选)
        {{7, Suit::Club}, {9, Suit::Diamond}},     // 堆1: 顶部7可匹配6, 底部9可匹配8
        {{10, Suit::Club}, {11, Suit::Spade}},     // 堆2: 顶部10可匹配9, 底部J可匹配10
        {{12, Suit::Club}, {13, Suit::Diamond}}    // 堆3: 顶部Q可匹配J, 底部K可匹配Q
    };

    const float startX = 120.0f;
    const float startY = 1300.0f;
    const float groupGap = 250.0f;
    const float stackOffset = 40.0f;

    int id = 0;
    for (int g = 0; g < 4; g++) {
        float gx = startX + g * groupGap;
        for (int s = 0; s < (int)groups[g].size(); s++) {
            CardData card;
            card.id = id++;
            card.number = groups[g][s].number;
            card.suit = groups[g][s].suit;
            card.groupId = g;
            card.stackIndex = s;
            card.x = gx;
            card.y = startY - s * stackOffset;
            card.originX = card.x;
            card.originY = card.y;
            card.state = CardState::FaceUp;
            cards.push_back(card);
        }
    }
}

void GameModel::initHandCards() {
    const float baseY = 300.0f;
    const float leftX = 200.0f;
    const float midX = 400.0f;
    const float rightX = 700.0f;

    // 左侧手牌1: 3♣（可用于展示匹配失败，因为3和5差2）
    CardData hand1;
    hand1.id = (int)cards.size();
    hand1.number = 3;
    hand1.suit = Suit::Club;
    hand1.groupId = -1;
    hand1.stackIndex = 0;
    hand1.x = leftX;
    hand1.y = baseY;
    hand1.originX = leftX;
    hand1.originY = baseY;
    hand1.state = CardState::FaceUp;
    cards.push_back(hand1);

    // 左侧手牌2: 8♥（可用于展示翻牌替换，然后继续匹配9）
    CardData hand2;
    hand2.id = (int)cards.size();
    hand2.number = 8;
    hand2.suit = Suit::Heart;
    hand2.groupId = -1;
    hand2.stackIndex = 1;
    hand2.x = midX;
    hand2.y = baseY;
    hand2.originX = midX;
    hand2.originY = baseY;
    hand2.state = CardState::FaceUp;
    cards.push_back(hand2);

    // 基准牌: 5♣
    CardData base;
    base.id = (int)cards.size();
    base.number = 5;
    base.suit = Suit::Club;
    base.groupId = -2;
    base.stackIndex = 0;
    base.x = rightX;
    base.y = baseY;
    base.originX = rightX;
    base.originY = baseY;
    base.state = CardState::FaceUp;
    cards.push_back(base);
    baseCardId = base.id;
}

const CardData* GameModel::getBaseCard() const {
    for (const auto& card : cards) {
        if (card.id == baseCardId) return &card;
    }
    return nullptr;
}

CardData* GameModel::findCardById(int id) {
    for (auto& card : cards) {
        if (card.id == id) return &card;
    }
    return nullptr;
}

std::vector<int> GameModel::getTopCardsPerGroup() const {
    std::vector<int> topCards(4, -1);
    std::vector<int> maxIndex(4, -1);

    for (const auto& card : cards) {
        if (card.groupId >= 0 && card.groupId < 4 && card.state != CardState::Removed) {
            if (card.stackIndex > maxIndex[card.groupId]) {
                maxIndex[card.groupId] = card.stackIndex;
                topCards[card.groupId] = card.id;
            }
        }
    }
    return topCards;
}

std::vector<int> GameModel::getHandCardIds() const {
    std::vector<int> handIds;
    for (const auto& card : cards) {
        if (card.groupId == -1 && card.state != CardState::Removed) {
            handIds.push_back(card.id);
        }
    }
    return handIds;
}

bool GameModel::isNumberAdjacent(int a, int b) const {
    return std::abs(a - b) == 1;
}

bool GameModel::handCardToBase(int cardId) {
    CardData* card = findCardById(cardId);
    CardData* base = findCardById(baseCardId);

    if (!card || !base || card->groupId != -1) {
        return false;
    }

    ActionRecord record;
    record.type = ActionType::HandToBase;
    record.cardId = cardId;
    record.previousBaseId = baseCardId;
    record.fromX = card->x;
    record.fromY = card->y;
    record.toX = base->x;
    record.toY = base->y;
    record.previousGroupId = card->groupId;
    record.previousStackIndex = card->stackIndex;
    history.push_back(record);

    card->x = base->x;
    card->y = base->y;
    card->groupId = -2;
    card->stackIndex = 0;

    base->state = CardState::Removed;
    baseCardId = cardId;

    return true;
}

bool GameModel::mainCardMatchBase(int cardId) {
    CardData* card = findCardById(cardId);
    CardData* base = findCardById(baseCardId);

    if (!card || !base || card->groupId < 0) {
        return false;
    }

    std::vector<int> topCards = getTopCardsPerGroup();
    bool isTop = false;
    for (int id : topCards) {
        if (id == cardId) {
            isTop = true;
            break;
        }
    }
    if (!isTop) return false;

    if (!isNumberAdjacent(card->number, base->number)) {
        return false;
    }

    ActionRecord record;
    record.type = ActionType::MainToBase;
    record.cardId = cardId;
    record.previousBaseId = baseCardId;
    record.fromX = card->x;
    record.fromY = card->y;
    record.toX = base->x;
    record.toY = base->y;
    record.previousGroupId = card->groupId;
    record.previousStackIndex = card->stackIndex;
    history.push_back(record);

    card->x = base->x;
    card->y = base->y;
    card->groupId = -2;
    card->stackIndex = 0;

    base->state = CardState::Removed;
    baseCardId = cardId;

    return true;
}

bool GameModel::canUndo() const {
    return !history.empty();
}

bool GameModel::undo() {
    if (history.empty()) return false;

    ActionRecord record = history.back();
    history.pop_back();

    CardData* card = findCardById(record.cardId);
    CardData* oldBase = findCardById(record.previousBaseId);

    if (!card) return false;

    card->x = record.fromX;
    card->y = record.fromY;
    card->groupId = record.previousGroupId;
    card->stackIndex = record.previousStackIndex;

    if (oldBase) {
        oldBase->state = CardState::FaceUp;
        oldBase->x = record.toX;
        oldBase->y = record.toY;
        oldBase->groupId = -2;
        baseCardId = record.previousBaseId;
    }

    return true;
}

void GameModel::recordAction(const ActionRecord& record) {
    history.push_back(record);
}
