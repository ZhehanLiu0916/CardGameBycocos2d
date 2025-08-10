// 卡牌ui资源配置
#ifndef CARD_RES_CONFIG_H
#define CARD_RES_CONFIG_H

#include <string>
#include <unordered_map>
#include "LevelConfig.h"

class CardResConfig
{
public:
    // 获取背景图路径（所有卡牌共用）
    static const std::string& GetCardBackgroundPath();

    // 获取花色图标路径
    static std::string GetSuitIconPath(CardSuitType suit);

    // 获取正面数值图标路径（大图 or 小图）
    static std::string GetFaceIconPath(CardFaceType face, CardSuitType suit, bool isBig);

private:
    static const std::string cardBackgroundPath;

    static std::string SuitToString(CardSuitType suit);
    static std::string FaceToString(CardFaceType face);
    static std::string GetColorBySuit(CardSuitType suit);  // 返回 "red" 或 "black"
};


#endif // CARD_RES_CONFIG_H
