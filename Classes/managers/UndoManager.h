//处理卡片相关的具体逻辑
#ifndef UNDO_MANAGER_H
#define UNDO_MANAGER_H

#include "models/UndoModel.h"
#include <vector>
#include <stack>
#include <unordered_map>

class UndoManager
{
public:
    // 记录一次操作
    void recordAction(const std::vector<CardModel*>& cards)
    {
        std::vector<UndoRecord> actionRecords;
        actionRecords.reserve(cards.size());

        for (auto* card : cards)
        {
            actionRecords.push_back({
                card->getId(),
                card->getFace(),
                card->getSuit(),
                card->getPosition(),
                card->getZone()
                });
        }
        history_.push(actionRecords);
    }

    // 撤销最近一次操作
    bool undo(std::unordered_map<int, CardModel*>& cardMap)
    {
        if (history_.empty())
            return false;

        auto lastAction = history_.top();
        history_.pop();

        for (auto& record : lastAction)
        {
            auto it = cardMap.find(record.cardId);
            if (it != cardMap.end())
            {
                CardModel* card = it->second;
                card->setFace(record.face);
                card->setSuit(record.suit);
                card->setPosition(record.position.x, record.position.y);
                card->setZone(record.zone);
            }
        }

        return true;
    }

    // 判断是否有可撤销操作
    bool canUndo() const
    {
        return !history_.empty();
    }

    // 清空历史记录
    void clear()
    {
        while (!history_.empty())
            history_.pop();
    }

private:
    std::stack<std::vector<UndoRecord>> history_; // 一次操作可以涉及多张牌
};

#endif // UNDO_MANAGER_H
