//关卡配置类
#ifndef LEVEL_CONFIG_H
#define LEVEL_CONFIG_H

#include "cocos2d.h"
#include "models/CardModel.h"
#include <vector>
#include <string>

// 整个关卡配置
class LevelConfig
{
public:  // 将构造函数改为公共
    LevelConfig() = default;
    const std::vector<CardModel>& getPlayfield() const { return playfield; }
    const std::vector<CardModel>& getStack() const { return stack; }

    std::vector<CardModel> playfield; // 桌面牌
    std::vector<CardModel> stack;     // 牌堆

private:

};

#endif // LEVEL_CONFIG_H
