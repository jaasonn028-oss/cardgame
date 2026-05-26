#pragma once

// 操作类型
enum class ActionType {
    HandToBase,     // 手牌区牌移到基准位
    MainToBase      // 主牌区牌匹配移到基准位
};

// 操作记录（用于回退）
struct ActionRecord {
    ActionType type;
    int cardId;             // 操作的牌ID
    int previousBaseId;     // 操作前的基准牌ID
    float fromX, fromY;     // 起始位置
    float toX, toY;         // 目标位置
    int previousGroupId;    // 原来的组ID
    int previousStackIndex; // 原来的堆中位置

    ActionRecord()
        : type(ActionType::HandToBase), cardId(0), previousBaseId(-1)
        , fromX(0), fromY(0), toX(0), toY(0)
        , previousGroupId(-1), previousStackIndex(0) {}
};
