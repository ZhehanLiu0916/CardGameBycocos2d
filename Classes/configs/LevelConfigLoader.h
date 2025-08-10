//关卡配置类
#pragma once
#ifndef LEVEL_CONFIG_LOADER_H


#include "models/CardModel.h"
#include "LevelConfig.h"
#include <string>

class LevelConfigLoader
{
public:
    // 从文件加载
    static bool LoadFromFile(const std::string& filePath, LevelConfig& outConfig);

private:
    // 禁止实例化
    LevelConfigLoader() = delete;
};
#endif // LEVEL_CONFIG_LOADER_H
