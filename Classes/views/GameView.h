#pragma once
#ifndef GAME_VIEW_H
#define GAME_VIEW_H

#include "cocos2d.h"
#include "models/CardModel.h"
#include "views/CardView.h"
#include <functional>

class GameView : public cocos2d::Scene
{
public:
    // 创建场景
    static cocos2d::Scene* createScene();

    // 初始化场景
    virtual bool init() override;

    // 初始化卡牌组
    void initCardDeck();

    // 将 Playfield 中卡牌移至 Hand 区
    void movePlayfieldToHand();

    // 将 Stack 中卡牌移至 Hand 区
    void moveStackToHand();

    // 将所有卡牌回退到原状态
    void resetCardsToOriginalState();

    // 添加卡牌到视图
    void addCardView(CardView* cardView, CardZone zone);

    // 设置撤销按钮回调
    void setUndoCallback(const std::function<void()>& callback);

    void initializeCards();


    // 设置卡牌点击回调
    void setCardClickCallback(const std::function<void(CardModel*)>& callback) {
    _cardClickCallback = callback;
    }

    // 获取手牌区位置
    cocos2d::Vec2 getHandPosition() const;

    // 手动释放
    virtual ~GameView();

    CREATE_FUNC(GameView);
    

private:
    // 卡牌列表（可按区分开存储）
    std::vector<CardView*> _playfieldCards;
    std::vector<CardView*> _stackCards;
    std::vector<CardView*> _handCards;

    // 记录卡牌初始位置，用于回退
    std::unordered_map<CardView*, cocos2d::Vec2> _originalPositions;

    // 卡牌点击回调
    std::function<void(CardModel*)> _cardClickCallback;
        
    // 撤销按钮回调
    std::function<void()> _undoCallback;

    // 区域位置
    cocos2d::Vec2 _handPosition;
    cocos2d::Vec2 _playfieldPosition;
    cocos2d::Vec2 _stackPosition;

    // 工具：创建一张卡片
    CardView* createCardView(const CardModel& model, const cocos2d::Vec2& position);
};

#endif // GAME_VIEW_H
