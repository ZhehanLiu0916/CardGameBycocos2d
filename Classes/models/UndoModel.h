#ifndef UNDO_MODEL_H
#define UNDO_MODEL_H

#include "CardModel.h"
#include <stack>

// 单次回退记录
struct UndoRecord
{
    int cardId;
    CardFaceType face;
    CardSuitType suit;
    const cocos2d::Vec2& position;
    CardZone zone;
};

// Undo 管理器（使用栈存储历史记录）
class UndoModel
{
public:
    // 记录卡牌当前状态
    void recordState(const CardModel& card)
    {
        history_.push({
            card.getId(),
            card.getFace(),
            card.getSuit(),
            card.getPosition(),
            card.getZone()
            });
    }

    // 撤销最近一次操作
    bool undo(CardModel& card)
    {
        if (history_.empty())
            return false;

        UndoRecord last = history_.top();
        history_.pop();

        if (last.cardId != card.getId())
            return false; // 防止错误还原

        card.setFace(last.face);
        card.setSuit(last.suit);
        card.setPosition(last.position.x, last.position.y);
        card.setZone(last.zone);

        return true;
    }

    // 获取栈顶记录接口
    const UndoRecord& topRecord() const {
        return history_.top();
    }

    // 清空历史记录
    void clear()
    {
        while (!history_.empty())
            history_.pop();
    }

    // 判断是否有可撤销操作
    bool canUndo() const
    {
        return !history_.empty();
    }

private:
    std::stack<UndoRecord> history_; // 历史记录栈
};

#endif // UNDO_MODEL_H
