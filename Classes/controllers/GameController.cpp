#include "GameController.h"
#include "configs/LevelConfigLoader.h"
#include "cocos2d.h"

USING_NS_CC;

GameController::GameController()
{
    cardController_ = new CardController();
}

GameController::~GameController()
{
    if (cardController_) {
        delete cardController_;
        cardController_ = nullptr;
    }
}

bool GameController::init(GameView* view)
{
    if (!view) {
        return false;
    }

    gameView_ = view;
    
    // 初始化游戏场景
    initGameScene();
    
    return true;
}

bool GameController::loadLevelFromFile(const std::string& filePath)
{
    // 加载关卡配置
    LevelConfig levelConfig;
    if (LevelConfigLoader::LoadFromFile(filePath, levelConfig) == false) {
        CCLOG("Failed to load level from file: %s", filePath.c_str());
        return false;
    }

    // 将关卡配置加载到游戏模型
    gameModel_.loadLevelConfig(levelConfig);
    
    // 创建卡牌视图
    createCardViews();
    
    return true;
}

void GameController::initGameScene()
{
    if (!gameView_) {
        return;
    }
    
    // 初始化游戏视图
    gameView_->initCardDeck();
    
    // 设置Undo按钮回调
    gameView_->setUndoCallback(CC_CALLBACK_0(GameController::handleUndo, this));
    
    // 设置卡牌点击回调
    gameView_->setCardClickCallback(CC_CALLBACK_1(GameController::handleCardClick, this));
    
    // 设置CardController的回调
    if (cardController_) {
        CCLOG(u8"set CardController callback");
        cardController_->setCardClickCallback(CC_CALLBACK_1(GameController::handleCardClick, this));
    }
}

void GameController::handleCardClick(CardModel* cardModel)
{
    if (!cardModel) {
        return;
    }
    
    CCLOG("GameController::handleCardClick - Card clicked: id=%d, zone=%d", 
          cardModel->getId(), static_cast<int>(cardModel->getZone()));
    
    // 根据卡牌所在区域处理点击事件
    switch (cardModel->getZone()) {
        case CardZone::Playfield:
            handlePlayfieldCardClick(cardModel);
            break;
        case CardZone::Stack:
            handleStackCardClick(cardModel);
            break;
        default:
            break;
    }
}

void GameController::handlePlayfieldCardClick(CardModel* cardModel)
{
    // 获取手牌区顶部卡牌
    CardModel* topHandCard = getTopHandCard();
    
    CCLOG("GameController::handlePlayfieldCardClick - Playfield card: id=%d, face=%d", 
          cardModel->getId(), static_cast<int>(cardModel->getFace()));
    
    if (topHandCard) {
        CCLOG("GameController::handlePlayfieldCardClick - Top hand card: id=%d, face=%d", 
              topHandCard->getId(), static_cast<int>(topHandCard->getFace()));
    } else {
        CCLOG("GameController::handlePlayfieldCardClick - No card in hand");
    }
    
    // 如果手牌区没有卡牌，或者点击的卡牌可以与手牌区顶部卡牌匹配
    if (!topHandCard || canMatch(cardModel, topHandCard)) {
        CCLOG("GameController::handlePlayfieldCardClick - Moving card to hand");
        // 移动卡牌到手牌区
        moveCardToHand(cardModel);
    } else {
        CCLOG("GameController::handlePlayfieldCardClick - Cards don't match");
    }
}

void GameController::handleStackCardClick(CardModel* cardModel)
{
    CCLOG("GameController::handleStackCardClick - Stack card: id=%d", cardModel->getId());
    // 直接移动Stack区卡牌到手牌区
    moveCardToHand(cardModel);
}

void GameController::moveCardToHand(CardModel* cardModel)
{
    if (!cardModel || !cardController_ || !gameView_) {
        return;
    }
    
    CCLOG("GameController::moveCardToHand - Moving card id=%d to hand", cardModel->getId());
    
    // 记录原始状态（用于撤销）
    gameModel_.getUndoModel().recordState(*cardModel);
    
    // 获取原始区域
    CardZone originalZone = cardModel->getZone();
    
    // 计算手牌区位置
    Vec2 handPosition = gameView_->getHandPosition();
    
    // 更新游戏模型
    int cardId = cardModel->getId();
    
    // 从原区域移除并添加到手牌区
    if (originalZone == CardZone::Playfield) {
        gameModel_.removeCardFromPlayfield(cardId);
    } else if (originalZone == CardZone::Stack) {
        gameModel_.removeCardFromStackfield(cardId);
    }
    
    // 移动卡牌（这会更新位置和区域，并记录撤销点）
    gameModel_.moveCard(cardId, handPosition.x, handPosition.y, CardZone::Hand);
    
    // 添加到手牌区
    gameModel_.addCardToHand(*cardModel);
    
    // 更新当前手牌面值
    gameModel_.setCurrentHandFace(cardModel->getFace());
    
    // 更新视图位置
    cardController_->updateViewPosition(cardId);
    
    // 更新游戏视图
    if (originalZone == CardZone::Playfield) {
        CCLOG("Moving from Playfield to Hand");
        gameView_->movePlayfieldToHand();
    } else if (originalZone == CardZone::Stack) {
        CCLOG("Moving from Stack to Hand");
        gameView_->moveStackToHand();
    }
    
    CCLOG("GameController::moveCardToHand - Card moved successfully");
}

void GameController::createCardViews()
{
    if (!gameView_ || !cardController_) {
        return;
    }
    
    // 创建Playfield区卡牌视图
    for (const auto& card : gameModel_.getPlayfield()) {
        cardController_->createCard(const_cast<CardModel&>(card), gameView_);
    }
    
    // 创建Stack区卡牌视图
    for (const auto& card : gameModel_.getStackfield()) {
        cardController_->createCard(const_cast<CardModel&>(card), gameView_);
    }
}


void GameController::handleUndo()
{
    // 使用CardController的undo功能
    if (cardController_) {
        cardController_->undo();
    }
}

CardModel* GameController::getTopHandCard() const
{
    const auto& handCards = gameModel_.getHand();
    if (handCards.empty()) {
        return nullptr;
    }
    
    // 返回手牌区最后一张卡牌（顶部卡牌）
    return const_cast<CardModel*>(&handCards.back());
}

bool GameController::canMatch(CardModel* card1, CardModel* card2) const
{
    if (!card1 || !card2) {
        return false;
    }
    
    // 检查点数差是否为1（无花色要求）
    int face1 = static_cast<int>(card1->getFace());
    int face2 = static_cast<int>(card2->getFace());
    
    return abs(face1 - face2) == 1;
}


void GameController::loadLevel(const LevelConfig& config)
{
    // 将关卡配置加载到游戏模型
    gameModel_.loadLevelConfig(config);
    
    // 创建卡牌视图
    createCardViews();
}


