#pragma once
#include "../data/CardData.h"
#include "../data/ActionRecord.h"
#include <vector>

class GameModel {
public:
    GameModel();
    ~GameModel();

    // 初始化游戏（设置初始牌局）
    void initGame();

    // 获取当前基准牌（底牌堆顶部）
    const CardData* getBaseCard() const;

    // 手牌区翻牌替换：点击手牌区某张牌，平移到基准位
    // 返回 true 表示操作成功
    bool handCardToBase(int cardId);

    // 主牌区匹配：点击主牌区牌与基准牌匹配
    // 返回 true 表示匹配成功
    bool mainCardMatchBase(int cardId);

    // 判断数字是否相邻（差1）
    bool isNumberAdjacent(int a, int b) const;

    // 获取所有牌（供视图层渲染）
    const std::vector<CardData>& getAllCards() const { return cards; }

    // 获取主牌区每堆顶部牌ID
    std::vector<int> getTopCardsPerGroup() const;

    // 获取手牌区牌ID列表
    std::vector<int> getHandCardIds() const;

    // 回退相关
    bool canUndo() const;
    bool undo();

    // 根据ID查找牌
    CardData* findCardById(int id);

private:
    std::vector<CardData> cards;           // 所有牌
    std::vector<ActionRecord> history;     // 操作历史
    int baseCardId;                        // 当前基准牌ID

    // 初始化主牌区（4组堆叠）
    void initMainCards();

    // 初始化手牌区
    void initHandCards();

    // 记录操作
    void recordAction(const ActionRecord& record);
};
