#include "GameView.h"
#include "CardView.h"
#include "ui/CocosGUI.h"
#include "cocos2d.h"
USING_NS_CC;
cocos2d::Scene* GameView::createScene()
{
    return GameView::create();
}

bool GameView::init()
{
    if (!Scene::init())
    {
        return false;
    }

    // 1. 设计游戏窗口大小和分辨率
    auto glview = Director::getInstance()->getOpenGLView();
    if (!glview)
    {
        glview = GLViewImpl::create("Card Game");
        Director::getInstance()->setOpenGLView(glview);
    }
    glview->setFrameSize(540, 1040);
    glview->setDesignResolutionSize(540, 1040, ResolutionPolicy::NO_BORDER);

    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    // 2. 创建 Playfield 区域 - 褐色
    auto playfieldBg = LayerColor::create(Color4B(139, 69, 19, 255), 540, 750); // 褐色，尺寸调整为一半
    playfieldBg->setAnchorPoint(Vec2::ZERO);
    playfieldBg->setPosition(origin.x, origin.y + 290); // 顶部 750 高度
    this->addChild(playfieldBg, 0);
    
    // 保存 Playfield 区域位置
    _playfieldPosition = Vec2(origin.x + 270, origin.y + 665); // 中心点

    // 3. 创建 Stack 区域 - 紫色
    auto stackBg = LayerColor::create(Color4B(128, 0, 128, 255), 270, 290); // 紫色，宽度减半
    stackBg->setAnchorPoint(Vec2::ZERO);
    stackBg->setPosition(origin.x, origin.y);
    this->addChild(stackBg, 0);
    
    _stackPosition = Vec2(origin.x + 135, origin.y + 145); // 中心点
    
    // 4. 创建 Hand 区域 - 绿色
    auto handBg = LayerColor::create(Color4B(0, 128, 0, 255), 270, 290); // 绿色，与Stack区域同高
    handBg->setAnchorPoint(Vec2::ZERO);
    handBg->setPosition(origin.x + 270, origin.y); // 放在Stack区域右侧
    this->addChild(handBg, 0);
    
    // 设置手牌区位置（在 Stack 区域右侧）
    _handPosition = Vec2(origin.x + 405, origin.y + 145); // 中心点

    // 创建 Undo 按钮
    auto undoLabel = Label::createWithTTF("Undo", "fonts/Marker Felt.ttf", 50);
    undoLabel->setColor(Color3B::BLACK);

    auto undoItem = MenuItemLabel::create(undoLabel, [this](Ref* sender) {
        if (_undoCallback) {
            _undoCallback();
        }
    });

    // 设置位置（右下角）
    undoItem->setPosition(
        origin.x + visibleSize.width - undoLabel->getContentSize().width / 2 - 20,
        origin.y + undoLabel->getContentSize().height / 2 + 20
    );

    auto menu = Menu::create(undoItem, nullptr);
    menu->setPosition(Vec2::ZERO);
    this->addChild(menu, 1);

    // 初始化卡牌
    initializeCards();

    return true;
}

// 添加头文件
#include "configs/LevelConfigLoader.h"

// 修改 initializeCards 方法
void GameView::initializeCards()
{
    CCLOG("GameView::initializeCards - 开始初始化卡牌");
    
    // 从 JSON 文件加载关卡配置
    LevelConfig levelConfig;
    // 修改路径，移除 "Resources/" 前缀
    bool success = LevelConfigLoader::LoadFromFile("Level_1.json", levelConfig);
    
    if (!success) {
        CCLOG("Failed to load level config from JSON file: Level_1.json");
        // 尝试其他路径
        success = LevelConfigLoader::LoadFromFile("res/Level_1.json", levelConfig);
        if (!success) {
            CCLOG("Failed to load level config from alternative path: res/Level_1.json");
            return;
        }
    }
    
    CCLOG("GameView::initializeCards - 成功加载关卡配置，Playfield卡牌: %d, Stack卡牌: %d", 
          levelConfig.getPlayfield().size(), levelConfig.getStack().size());
    
    // 清空现有卡牌
    initCardDeck();
    
    // 创建 Playfield 区域的卡牌
    const auto& playfieldCards = levelConfig.getPlayfield();
    for (const auto& cardModel : playfieldCards) {
        // 调整卡牌位置到当前屏幕尺寸
        Vec2 position = _playfieldPosition;
        position.x = cardModel.getPosition().x * 540 / 1080; // 按比例缩放
        position.y = cardModel.getPosition().y * 750 / 1500 + 290; // 按比例缩放并调整Y偏移
        
        // 创建新的卡牌模型
        CardModel model(
            cardModel.getId(),
            cardModel.getFace(),
            cardModel.getSuit(),
            position,
            CardZone::Playfield
        );
        
        // 创建卡牌视图并添加到场景
        CardView* cardView = createCardView(model, position);
        if (cardView) {
            addCardView(cardView, CardZone::Playfield);
        }
    }
    
    // 创建 Stack 区域的卡牌
    const auto& stackCards = levelConfig.getStack();
    float stackSpacing = 80.0f; // 卡牌间距
    
    for (size_t i = 0; i < stackCards.size(); i++) {
        const auto& cardModel = stackCards[i];
        
        // 计算卡牌位置，水平排列
        Vec2 position = _stackPosition;
        position.x += (i - (stackCards.size() - 1) / 2.0f) * stackSpacing;
        
        // 创建新的卡牌模型
        CardModel model(
            cardModel.getId(),
            cardModel.getFace(),
            cardModel.getSuit(),
            position,
            CardZone::Stack
        );
        
        // 创建卡牌视图并添加到场景
        CardView* cardView = createCardView(model, position);
        if (cardView) {
            addCardView(cardView, CardZone::Stack);
        }
    }
}

void GameView::initCardDeck()
{
    // 清空现有卡牌
    for (auto card : _playfieldCards) {
        card->removeFromParent();
    }
    for (auto card : _stackCards) {
        card->removeFromParent();
    }
    for (auto card : _handCards) {
        card->removeFromParent();
    }
    
    _playfieldCards.clear();
    _stackCards.clear();
    _handCards.clear();
    _originalPositions.clear();
}

void GameView::resetCardsToOriginalState()
{
    // 将所有卡牌恢复到初始位置
    for (auto& pair : _originalPositions) {
        CardView* cardView = pair.first;
        Vec2 originalPos = pair.second;
        
        // 使用动画移动回原位
        cardView->runAction(MoveTo::create(0.3f, originalPos));
    }
}

void GameView::addCardView(CardView* cardView, CardZone zone)
{
    if (!cardView) return;
    
    // 添加到场景
    this->addChild(cardView);
    
    // 记录原始位置
    _originalPositions[cardView] = cardView->getPosition();
    
    // 根据区域分类存储
    switch (zone) {
        case CardZone::Playfield:
            _playfieldCards.push_back(cardView);
            break;
        case CardZone::Stack:
            _stackCards.push_back(cardView);
            break;
        case CardZone::Hand:
            _handCards.push_back(cardView);
            break;
        default:
            break;
    }
}

void GameView::setUndoCallback(const std::function<void()>& callback)
{
    _undoCallback = callback;
}

cocos2d::Vec2 GameView::getHandPosition() const
{
    return _handPosition;
}

CardView* GameView::createCardView(const CardModel& model, const cocos2d::Vec2& position)
{
    // 创建卡牌视图
    CardView* cardView = CardView::create(const_cast<CardModel&>(model));
    if (cardView) {
        cardView->setPosition(position);
        
        // 设置点击回调
        cardView->setClickCallback([this, cardView]() {
            CCLOG("Card clicked: id=%d, face=%d, suit=%d", 
                  cardView->getModel()->getId(),
                  static_cast<int>(cardView->getModel()->getFace()),
                  static_cast<int>(cardView->getModel()->getSuit()));
            
            // 通知 GameController 处理卡牌点击事件
            if (_cardClickCallback) {
                _cardClickCallback(cardView->getModel());
            }
        });
        
        // 记录原始位置
        _originalPositions[cardView] = position;
    } else {
        CCLOG("Failed to create CardView for card id=%d", model.getId());
    }
    return cardView;
}

void GameView::movePlayfieldToHand()
{
    // 这个方法会在 Playfield 卡牌移动到 Hand 区域时被调用
    // 添加移动卡牌到手牌区的动画效果
    if (!_playfieldCards.empty()) {
        auto lastCard = _playfieldCards.back();
        _playfieldCards.pop_back();
        
        // 添加到手牌区
        _handCards.push_back(lastCard);
        
        // 使用动画移动到手牌区
        lastCard->runAction(MoveTo::create(0.3f, _handPosition));
    }
}

void GameView::moveStackToHand()
{
    // 这个方法会在 Stack 卡牌移动到 Hand 区域时被调用
    // 添加移动卡牌到手牌区的动画效果
    if (!_stackCards.empty()) {
        auto lastCard = _stackCards.back();
        _stackCards.pop_back();
        
        // 添加到手牌区
        _handCards.push_back(lastCard);
        
        // 使用动画移动到手牌区
        lastCard->runAction(MoveTo::create(0.3f, _handPosition));
    }
}

GameView::~GameView()
{
    // 清理资源
    _playfieldCards.clear();
    _stackCards.clear();
    _handCards.clear();
    _originalPositions.clear();
}
