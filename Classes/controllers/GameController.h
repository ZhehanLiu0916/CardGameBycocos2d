//处理游戏控制相关的具体逻辑
#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include "cocos2d.h"
#include "models/GameModel.h"
#include "views/GameView.h"
#include "controllers/CardController.h"
#include "configs/LevelConfigLoader.h"
#include "services/GameModelFromLevelGenerator.h"

class GameController
{
public:
    GameController();
    ~GameController();

    // 初始化游戏
    bool init(GameView* view);

    // 从JSON文件加载关卡
    bool loadLevelFromFile(const std::string& filePath);

    // 处理卡牌点击事件
    void handleCardClick(CardModel* cardModel);

    // 处理Playfield区卡牌点击
    void handlePlayfieldCardClick(CardModel* cardModel);

    // 处理Stack区卡牌点击
    void handleStackCardClick(CardModel* cardModel);

    // 处理撤销操作
    void handleUndo();

    // 获取当前手牌区顶部卡牌
    CardModel* getTopHandCard() const;

    // 移动卡牌到手牌区
    void moveCardToHand(CardModel* cardModel);

    // 检查两张卡是否可以匹配（点数差1）
    bool canMatch(CardModel* card1, CardModel* card2) const;



    // 加载关卡配置
    void loadLevel(const LevelConfig& config);

    // 获取游戏模型
    GameModel* getGameModel() { return &gameModel_; }

    // 获取卡牌控制器
    CardController* getCardController() { return cardController_; }

private:
    GameModel gameModel_;                // 游戏数据模型
    GameView* gameView_ = nullptr;       // 游戏视图
    CardController* cardController_ = nullptr; // 卡牌控制器
    
    // 初始化游戏场景
    void initGameScene();
    
    // 创建卡牌视图
    void createCardViews();
};

#endif // GAME_CONTROLLER_H