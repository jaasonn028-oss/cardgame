#pragma once

// 花色枚举
enum class Suit {
    Spade,    // 黑桃
    Heart,    // 红心
    Club,     // 梅花
    Diamond   // 方块
};

// 牌面状态
enum class CardState {
    FaceUp,     // 翻开（正面朝上）
    FaceDown,   // 覆盖（背面朝上）
    Removed     // 已消除
};

// 单张牌的纯数据
struct CardData {
    int id;             // 唯一标识
    int number;         // 数字 (1=A, 2-10, 11=J, 12=Q, 13=K)
    Suit suit;          // 花色
    CardState state;    // 当前状态
    int groupId;        // 所在牌堆组ID (0-3)，-1表示手牌区
    int stackIndex;     // 在堆中的位置 (0=顶部)
    float x, y;         // 当前坐标
    float originX, originY; // 原始坐标（用于回退）

    CardData()
        : id(0), number(1), suit(Suit::Spade)
        , state(CardState::FaceUp), groupId(-1), stackIndex(0)
        , x(0), y(0), originX(0), originY(0) {}
};
