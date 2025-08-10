//处理卡片相关的具体逻辑
#ifndef CARD_CONTROLLER_H
#define CARD_CONTROLLER_H

#include "models/CardModel.h"
#include "views/CardView.h"
#include "models/UndoModel.h"
#include <unordered_map>

class CardController
{
public:
    CardController() = default;
    ~CardController() {
        // 清理视图指针
        for (auto& kv : cardViews_) {
            kv.second->removeFromParent();
        }
        cardViews_.clear();
    }

    // 创建并绑定一张卡牌的Model与View
    CardView* createCard(CardModel& model, cocos2d::Node* parentNode) {
        CCLOG("CardController::createCard - Creating card with id=%d, face=%d, suit=%d, zone=%d", 
              model.getId(), static_cast<int>(model.getFace()), 
              static_cast<int>(model.getSuit()), static_cast<int>(model.getZone()));
              
        CardView* view = CardView::create(model);
        if (view) {
            // 保存引用
            cardModels_[model.getId()] = &model;
            cardViews_[model.getId()] = view;

            // 设置点击回调（这里以lambda方式，触发选牌逻辑）
            view->setClickCallback([this, modelId = model.getId()]() {
                CCLOG("CardView click callback triggered for card id=%d", modelId);
                this->onCardClicked(modelId);
            });

            parentNode->addChild(view);
        } else {
            CCLOG("CardController::createCard - Failed to create CardView for card id=%d", model.getId());
        }
        return view;
    }

    // 响应卡牌点击事件
    void onCardClicked(int cardId) {
        CCLOG("CardController::onCardClicked - Card clicked with id=%d", cardId);
        
        auto modelIt = cardModels_.find(cardId);
        if (modelIt == cardModels_.end()) {
            CCLOG("CardController::onCardClicked - Card model not found for id=%d", cardId);
            return;
        }
    
        CardModel* model = modelIt->second;
        if (!model) {
            CCLOG("CardController::onCardClicked - Card model is null for id=%d", cardId);
            return;
        }
        
        CCLOG("CardController::onCardClicked - Card details: id=%d, face=%d, suit=%d, zone=%d", 
              model->getId(), static_cast<int>(model->getFace()), 
              static_cast<int>(model->getSuit()), static_cast<int>(model->getZone()));
        
        // 记录当前状态（用于撤销）
        undoModel_.recordState(*model);
        
        // 如果设置了外部点击回调，则调用它
        if (cardClickCallback_) {
            CCLOG(u8"调用外部回调处理卡牌点击: id=%d, zone=%d", 
                  model->getId(), static_cast<int>(model->getZone()));
            cardClickCallback_(model);
            return; // 重要：确保在调用外部回调后直接返回，不执行后面的默认逻辑
        }
        
        // 否则使用默认处理逻辑
        // 这里可以写更复杂的游戏逻辑，比如切换卡牌选中状态，移动卡牌等
        // 示例：简单切换zone，模拟移动牌堆到手牌
        if (model->getZone() == CardZone::Stack) {
            CCLOG(u8"stack牌堆点击触发");
            model->setZone(CardZone::Hand);
            // 你需要同时更新model的位置，和对应view的位置
            model->setPosition(400, 400); // 举例新位置
            updateViewPosition(cardId);
        }
        else if (model->getZone() == CardZone::Playfield) {
            CCLOG(u8"Playfield牌堆点击触发");
            model->setZone(CardZone::Hand);
            model->setPosition(400, 400);
            updateViewPosition(cardId);
        }
    }

    // 设置卡牌点击回调
    void setCardClickCallback(const std::function<void(CardModel*)>& callback) {
        cardClickCallback_ = callback;
    }

    // 根据模型位置更新视图位置
    void updateViewPosition(int cardId) {
        CCLOG("CardController::updateViewPosition - Updating position for card id=%d", cardId);
        
        auto viewIt = cardViews_.find(cardId);
        auto modelIt = cardModels_.find(cardId);
        
        if (viewIt == cardViews_.end()) {
            CCLOG("CardController::updateViewPosition - Card view not found for id=%d", cardId);
            return;
        }
        
        if (modelIt == cardModels_.end()) {
            CCLOG("CardController::updateViewPosition - Card model not found for id=%d", cardId);
            return;
        }
        
        if (viewIt != cardViews_.end() && modelIt != cardModels_.end()) {
            cocos2d::Vec2 pos = modelIt->second->getPosition();
            CCLOG("CardController::updateViewPosition - Moving card id=%d to position (%.2f, %.2f)", 
                  cardId, pos.x, pos.y);
            viewIt->second->setPosition(pos);
        }
    }

    // 执行撤销操作
    void undo() {
        // 需要撤销最近一个动作
        // 每次undo只针对一个卡牌
        if (!undoModel_.canUndo())
            return;

        const UndoRecord& last = undoModel_.topRecord();
        auto modelIt = cardModels_.find(last.cardId);
        if (modelIt == cardModels_.end()) return;

        CardModel* model = modelIt->second;

        if (undoModel_.undo(*model)) {
            updateViewPosition(model->getId());
        }
    }

private:
    std::unordered_map<int, CardModel*> cardModels_;
    std::unordered_map<int, CardView*> cardViews_;
    
    UndoModel undoModel_;
    
    // 卡牌点击回调
    std::function<void(CardModel*)> cardClickCallback_;
};

#endif // CARD_CONTROLLER_H
