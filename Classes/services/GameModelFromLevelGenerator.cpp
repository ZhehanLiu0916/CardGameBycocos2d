#include "GameModelFromLevelGenerator.h"

GameModel GameModelFromLevelGenerator::generateGameModelFromLevelConfig(LevelConfig& levelConfig)
{
    GameModel model;

    int nextId = 1; // 全局唯一ID

    // 加载playfield
    for (const auto& cfgCard : levelConfig.playfield)
    {
        CardModel card(
            nextId++,
            cfgCard.getFace(),
            cfgCard.getSuit(),
            cfgCard.getPosition(),
            CardZone::Playfield
        );
        model.addCardToPlayfield(card);
    }

    // 加载stack
    for (const auto& cfgCard : levelConfig.stack)
    {
        CardModel card(
            nextId++,
            cfgCard.getFace(),
            cfgCard.getSuit(),
            cfgCard.getPosition(),
            CardZone::Stack
        );
        model.addCardToStackfield(card);
    }

    // 初始化 UI 状态
    model.setCurrentHandFace(CFT_NONE);
    // model 的 ZOrder 初始值已经在构造函数里设好了
    model.setPlayfieldCardsLeft(static_cast<int>(levelConfig.playfield.size()));

    return model;
}

