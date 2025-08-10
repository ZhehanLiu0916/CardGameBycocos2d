#include "CardView.h"

USING_NS_CC;

CardView* CardView::create(CardModel& model)
{
    CardView* ret = new (std::nothrow) CardView();
    if (ret && ret->init(model))
    {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool CardView::init(CardModel& model)
{
    if (!Node::init())
        return false;

    // 保存模型引用
    model_ = &model;  // 添加这行，保存模型引用

    auto suit = model.getSuit();
    auto face = model.getFace();
    // 1. 背景
    std::string bgPath = CardResConfig::GetCardBackgroundPath();
    bgSprite_ = Sprite::create(bgPath);
    if (!bgSprite_)
    {
        CCLOGERROR("CardView: Failed to create background sprite for %s", bgPath.c_str());
        return false;
    }
    
    // 修改背景锚点为中心点
    bgSprite_->setAnchorPoint(cocos2d::Vec2(0.5, 0.5));
    
    // 设置卡牌背景缩放比例
    float cardScale = 0.5f;
    bgSprite_->setScale(cardScale);
    
    this->addChild(bgSprite_);

    Size bgSize = bgSprite_->getContentSize();

    // 3. 大数字在牌面中间
    std::string bigNumPath = CardResConfig::GetFaceIconPath(face, suit, true);
    if (FileUtils::getInstance()->isFileExist(bigNumPath)) {
        Sprite* bigNum = Sprite::create(bigNumPath);
        if (bigNum) {
            // 大数字锚点为中心，位置也在中心
            bigNum->setAnchorPoint(Vec2(0.5, 0.5));
            bigNum->setPosition(Vec2(0, 0)); // 相对于背景中心的位置
            bigNum->setScale(cardScale);
            this->addChild(bigNum);
        }
    }

    // 4. 小数字在左上角
    std::string smallNumPath = CardResConfig::GetFaceIconPath(face, suit, false);
    if (FileUtils::getInstance()->isFileExist(smallNumPath)) {
        Sprite* smallNum = Sprite::create(smallNumPath);
        if (smallNum) {
            // 小数字锚点为左上角
            smallNum->setAnchorPoint(Vec2(0, 1));
            // 位置为背景左上角，考虑背景锚点在中心
            smallNum->setPosition(Vec2(-bgSize.width/2 * cardScale + 5, bgSize.height/2 * cardScale - 5));
            smallNum->setScale(cardScale);
            this->addChild(smallNum);
        }
    }

    // 5. 花色在右上角
    std::string suitPath = CardResConfig::GetSuitIconPath(suit);
    if (FileUtils::getInstance()->isFileExist(suitPath)) {
        Sprite* suit = Sprite::create(suitPath);
        if (suit) {
            // 花色锚点为右上角
            suit->setAnchorPoint(Vec2(1, 1));
            // 位置为背景右上角，考虑背景锚点在中心
            suit->setPosition(Vec2(bgSize.width/2 * cardScale - 5, bgSize.height/2 * cardScale - 5));
            suit->setScale(cardScale);
            this->addChild(suit);
        }
    }

    // 初始化位置
    updatePositionFromModel();

    // 触摸监听
    auto listener = EventListenerTouchOneByOne::create();
    listener->onTouchBegan = CC_CALLBACK_2(CardView::onTouchBegan, this);
    listener->onTouchEnded = CC_CALLBACK_2(CardView::onTouchEnded, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    return true;
}



void CardView::updatePositionFromModel()
{
    if (!model_) return;
    this->setPosition(model_->getPosition().x, model_->getPosition().y);
}

void CardView::setSelected(bool selected)
{
    selected_ = selected;
    if (bgSprite_)
    {
        if (selected_)
            bgSprite_->setColor(Color3B::YELLOW); // 选中高亮
        else
            bgSprite_->setColor(Color3B::WHITE);  // 恢复正常
    }
}

bool CardView::onTouchBegan(Touch* touch, Event* event)
{
    Vec2 locationInNode = this->convertToNodeSpace(touch->getLocation());
    Size size = bgSprite_->getContentSize();
    float scale = bgSprite_->getScale();
    
    // 由于背景锚点在中心，需要调整触摸检测区域
    Rect rect(-size.width * scale / 2, -size.height * scale / 2, 
              size.width * scale, size.height * scale);

    if (rect.containsPoint(locationInNode))
    {
        // 只设置高亮，不切换状态
        setSelected(true);
        return true; // 吃掉事件
    }
    return false;
}

void CardView::onTouchEnded(Touch* touch, Event* event)
{
    // 取消高亮
    setSelected(false);
    
    Vec2 locationInNode = this->convertToNodeSpace(touch->getLocation());
    Size size = bgSprite_->getContentSize();
    float scale = bgSprite_->getScale();
    
    Rect rect(-size.width * scale / 2, -size.height * scale / 2, 
              size.width * scale, size.height * scale);
              
    // 确保触摸结束时仍在卡牌区域内
    if (rect.containsPoint(locationInNode))
    {
        CCLOG("Card clicked: id=%d", model_->getId());
        
        // 调用点击回调
        if (clickCallback_)
        {
            clickCallback_();
        }
    }
}
