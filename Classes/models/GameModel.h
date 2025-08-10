#ifndef GAME_MODEL_H
#define GAME_MODEL_H

#include "CardModel.h"
#include "UndoModel.h"
#include "configs/LevelConfig.h"
#include <vector>
#include <optional>

class GameModel {
public:
    GameModel() = default;

    // 加载关卡配置，自动生成唯一id
    void loadLevelConfig(const LevelConfig& config) {
        _playfield.clear();
        _stackfield.clear();
        _hand.clear();
        _undoModel.clear();
        _nextCardId = 1;

        // 复制 playfield 卡牌
        for (const auto& card : config.getPlayfield()) {
            _playfield.push_back(card);
        }

        // 复制 stack 卡牌
        for (const auto& card : config.getStack()) {
            _stackfield.push_back(card);
        }

        // 初始化UI相关状态
        _currentHandFace = CFT_NONE;
        _currentZOrder = 10;
        _playfieldCardsLeft = static_cast<int>(_playfield.size());
    }

    // 获取卡牌列表
    const std::vector<CardModel>& getPlayfield() const { return _playfield; }
    const std::vector<CardModel>& getStackfield() const { return _stackfield; }
    const std::vector<CardModel>& getHand() const { return _hand; }

    // 获取撤销管理器
    UndoModel& getUndoModel() { return _undoModel; }

    // 根据id查找卡牌指针（可修改）
    CardModel* getCardById(int id) {
        for (auto& card : _playfield)
            if (card.getId() == id) return &card;
        for (auto& card : _stackfield)
            if (card.getId() == id) return &card;
        for (auto& card : _hand)
            if (card.getId() == id) return &card;
        return nullptr;
    }

    // 增删卡牌接口
    void addCardToPlayfield(const CardModel& card) {
        _playfield.push_back(card);
        _playfieldCardsLeft++;
    }
    void removeCardFromPlayfield(int id) {
        for (auto it = _playfield.begin(); it != _playfield.end(); ++it) {
            if (it->getId() == id) {
                _playfield.erase(it);
                _playfieldCardsLeft--;
                break;
            }
        }
    }

    void addCardToStackfield(const CardModel& card) {
        _stackfield.push_back(card);
    }
    void removeCardFromStackfield(int id) {
        for (auto it = _stackfield.begin(); it != _stackfield.end(); ++it) {
            if (it->getId() == id) {
                _stackfield.erase(it);
                break;
            }
        }
    }

    void addCardToHand(const CardModel& card) {
        _hand.push_back(card);
    }
    void removeCardFromHand(int id) {
        for (auto it = _hand.begin(); it != _hand.end(); ++it) {
            if (it->getId() == id) {
                _hand.erase(it);
                break;
            }
        }
    }

    // 卡牌移动（记录撤销点）
    void moveCard(int id, float x, float y, CardZone newZone) {
        CardModel* card = getCardById(id);
        if (!card) return;

        // 记录当前状态
        _undoModel.recordState(*card);

        // 修改
        card->setPosition(x, y);
        card->setZone(newZone);
    }

    // 撤销上一步操作（静默模式）
    void undoLast() {
        if (!_undoModel.canUndo())
            return; // 无操作记录，静默返回

        UndoRecord last = _undoModel.topRecord();
        CardModel* card = getCardById(last.cardId);
        if (card) {
            _undoModel.undo(*card);
        }
    }

    // UI状态字段的 Getter 和 Setter
    CardFaceType getCurrentHandFace() const { return _currentHandFace; }
    void setCurrentHandFace(CardFaceType face) { _currentHandFace = face; }

    int getCurrentZOrder() const { return _currentZOrder; }
    void incrementZOrder() { _currentZOrder++; }

    int getPlayfieldCardsLeft() const { return _playfieldCardsLeft; }
    void setPlayfieldCardsLeft(int left) { _playfieldCardsLeft = left; }
    void decrementPlayfieldCardsLeft() { if (_playfieldCardsLeft > 0) _playfieldCardsLeft--; }
    void incrementPlayfieldCardsLeft() { _playfieldCardsLeft++; }

private:
    std::vector<CardModel> _playfield;   // 主牌区
    std::vector<CardModel> _stackfield;  // 备用牌堆
    std::vector<CardModel> _hand;        // 手牌区

    UndoModel _undoModel;                 // 撤销管理

    int _nextCardId = 1;                  // 全局唯一ID生成器

    // UI 相关状态
    CardFaceType _currentHandFace = CFT_NONE;
    int _currentZOrder = 10;
    int _playfieldCardsLeft = 0;
};

#endif // GAME_MODEL_H
