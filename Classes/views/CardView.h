//卡牌视图
#ifndef CARD_VIEW_H
#define CARD_VIEW_H

#include "cocos2d.h"
#include "models/CardModel.h"
#include "configs/CardResConfig.h"

class CardView : public cocos2d::Node
{
public:
    static CardView* create(CardModel& model);

    bool init(CardModel& model);


    // 设置选中状态（可选的视觉反馈）
    void setSelected(bool selected);

    // 获取当前关联的卡牌数据
    CardModel* getModel() const { return model_; }

    //点击回调类型和设置接口
    using ClickCallback = std::function<void()>;
    void setClickCallback(const ClickCallback& callback) { clickCallback_ = callback; }
private:
    CardModel* model_ = nullptr;   // 关联的卡牌数据

    cocos2d::Sprite* bgSprite_ = nullptr;     // 背景牌面
    cocos2d::Sprite* suitSprite_ = nullptr;   // 花色
    cocos2d::Label* numberLabel_ = nullptr;   // 数字

    bool selected_ = false; // 是否被选中

    ClickCallback clickCallback_;  // 点击回调

    // 触摸事件相关
    bool onTouchBegan(cocos2d::Touch* touch, cocos2d::Event* event);
    void onTouchEnded(cocos2d::Touch* touch, cocos2d::Event* event);

    // 视觉更新辅助
    void updatePositionFromModel();
};

#endif // CARD_VIEW_H
