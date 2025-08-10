#include "CardResConfig.h"

const std::string CardResConfig::cardBackgroundPath = "res/card_general.png";

const std::string& CardResConfig::GetCardBackgroundPath()//获取卡牌背景
{
    return cardBackgroundPath;
}

//组装路径
std::string CardResConfig::GetSuitIconPath(CardSuitType suit)
{
    return "res/suit/" + SuitToString(suit) + ".png";
}

std::string CardResConfig::GetFaceIconPath(CardFaceType face, CardSuitType suit, bool isBig)
{
    std::string size = isBig ? "big" : "small";
    std::string color = GetColorBySuit(suit); // "red" or "black"
    std::string faceStr = FaceToString(face);

    return "res/number/" + size + "_" + color + "_" + faceStr + ".png";
}

std::string CardResConfig::SuitToString(CardSuitType suit)
{
    switch (suit)
    {
    case CST_CLUBS:    return "club";
    case CST_DIAMONDS: return "diamond";
    case CST_HEARTS:   return "heart";
    case CST_SPADES:   return "spade";
    default:           return "unknown";
    }
}

std::string CardResConfig::GetColorBySuit(CardSuitType suit)
{
    switch (suit)
    {
    case CST_DIAMONDS:
    case CST_HEARTS:
        return "red";
    case CST_CLUBS:
    case CST_SPADES:
        return "black";
    default:
        return "unknown";
    }
}

std::string CardResConfig::FaceToString(CardFaceType face)
{
    switch (face)
    {
    case CFT_ACE:   return "A";
    case CFT_TWO:   return "2";
    case CFT_THREE: return "3";
    case CFT_FOUR:  return "4";
    case CFT_FIVE:  return "5";
    case CFT_SIX:   return "6";
    case CFT_SEVEN: return "7";
    case CFT_EIGHT: return "8";
    case CFT_NINE:  return "9";
    case CFT_TEN:   return "10";
    case CFT_JACK:  return "J";
    case CFT_QUEEN: return "Q";
    case CFT_KING:  return "K";
    default:        return "unknown";
    }
}
