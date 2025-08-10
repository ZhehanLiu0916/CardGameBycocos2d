//将静态配置（LevelConfig）转换为动态运行时数据（GameModel）
#ifndef GAME_MODEL_FROM_LEVEL_GENERATOR_H
#define GAME_MODEL_FROM_LEVEL_GENERATOR_H

#include "models\GameModel.h"
#include "configs\LevelConfig.h"
class GameModelFromLevelGenerator
{
public:


    static GameModel generateGameModelFromLevelConfig(LevelConfig& levelConfig);
    
private:

};

#endif // GAME_MODEL_FROM_LEVEL_GENERATOR_H


