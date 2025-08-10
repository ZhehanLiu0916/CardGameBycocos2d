#ifndef CARD_MODEL_H
#define CARD_MODEL_H

#include <string>
#include "cocos2d.h"

// 移除这行，避免循环引用
// #include "configs/LevelConfig.h"  

// 花色类型
enum CardSuitType
{
    CST_NONE = -1,
    CST_CLUBS,      // 梅花
    CST_DIAMONDS,   // 方块
    CST_HEARTS,     // 红桃
    CST_SPADES,     // 黑桃
    CST_NUM_CARD_SUIT_TYPES
};

// 正面类型
enum CardFaceType
{
    CFT_NONE = -1,
    CFT_ACE,
    CFT_TWO,
    CFT_THREE,
    CFT_FOUR,
    CFT_FIVE,
    CFT_SIX,
    CFT_SEVEN,
    CFT_EIGHT,
    CFT_NINE,
    CFT_TEN,
    CFT_JACK,
    CFT_QUEEN,
    CFT_KING,
    CFT_NUM_CARD_FACE_TYPES
};


// 卡牌所在区域
enum class CardZone
{
    Unknown = -1,  // 未知区域
    Playfield,     // 主牌区
    Stack,         // 备用牌堆
    Hand           // 手牌区
};

class CardModel
{
public:
    // 添加默认构造函数
    CardModel() : 
        id_(-1),
        face_(CFT_NONE),
        suit_(CST_NONE),
        position_(cocos2d::Vec2::ZERO),
        zone_(CardZone::Unknown) {
    }
    
    // 修复第一个构造函数，添加所有成员变量的初始化
    CardModel(CardFaceType face, CardSuitType suit, const cocos2d::Vec2& pos) :
        id_(-1),  // 添加默认ID初始化
        face_(face),
        suit_(suit),
        position_(pos),
        zone_(CardZone::Unknown) {  // 添加默认区域初始化
    }
    
    CardModel(int id, CardFaceType face, CardSuitType suit, const cocos2d::Vec2& pos, CardZone zone)
        : id_(id),
        face_(face),
        suit_(suit),
        position_(pos),
        zone_(zone){}


    // Getter
    int getId() const { return id_; }
    CardFaceType getFace() const { return face_; }
    CardSuitType getSuit() const { return suit_; }
    const cocos2d::Vec2& getPosition() const { return position_; }
    CardZone getZone() const { return zone_; }

    // Setter
    void setFace(CardFaceType face) { face_ = face; }
    void setSuit(CardSuitType suit) { suit_ = suit; }
    void setPosition(float x, float y) { position_ = { x, y }; }
    void setZone(CardZone zone) { zone_ = zone; }

private:
    int id_;                // 卡片唯一标识符
    CardFaceType face_;     // 牌面
    CardSuitType suit_;     // 花色
    cocos2d::Vec2 position_{cocos2d::Vec2::ZERO}; // 屏幕位置
    CardZone zone_;         // 卡片所在区域
};

#endif // CARD_MODEL_H
