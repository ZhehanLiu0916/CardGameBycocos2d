#include "LevelConfigLoader.h"
#include "cocos2d.h"
#include "json/document.h"
#include "json/filereadstream.h"
#include <fstream>
#include <iostream>

// 工具函数：安全地从 int 转成枚举（超出范围则返回 NONE）
static CardFaceType ToCardFaceType(int value)
{
	if (value >= CFT_ACE && value < CFT_NUM_CARD_FACE_TYPES)
		return static_cast<CardFaceType>(value);
	return CFT_NONE;
}

static CardSuitType ToCardSuitType(int value)
{
	if (value >= CST_CLUBS && value < CST_NUM_CARD_SUIT_TYPES)
		return static_cast<CardSuitType>(value);
	return CST_NONE;
}


bool LevelConfigLoader::LoadFromFile(const std::string& filePath, LevelConfig& outConfig)
{
	// 使用 rapidjson 打开并解析文件
	FILE* fp = nullptr;
	errno_t err;
	err = fopen_s(&fp, filePath.c_str(), "rb");  // 正确使用 fopen_s
	if (err != 0 || !fp)
	{
		std::cerr << "无法打开关卡配置文件: " << filePath << std::endl;
		return false;
	}

	char readBuffer[65536];
	rapidjson::FileReadStream is(fp, readBuffer, sizeof(readBuffer));
	rapidjson::Document doc;
	doc.ParseStream(is);
	fclose(fp);

	if (doc.HasParseError())
	{
		std::cerr << "JSON 解析错误: " << doc.GetParseError() << std::endl;
		return false;
	}
	
	//清空旧数据
	outConfig.playfield.clear();
	outConfig.stack.clear();

	// 解析 Playfield
	if (doc.HasMember("Playfield") && doc["Playfield"].IsArray())
	{
		const rapidjson::Value& playfield = doc["Playfield"];
		for (rapidjson::SizeType i = 0; i < playfield.Size(); i++)
		{
			const rapidjson::Value& cardJson = playfield[i];
			
			int id = cardJson.HasMember("Id") ? cardJson["Id"].GetInt() : -1;
			CardFaceType face = ToCardFaceType(cardJson["CardFace"].GetInt());
			CardSuitType suit = ToCardSuitType(cardJson["CardSuit"].GetInt());
			float x = cardJson["Position"]["x"].GetFloat();
			float y = cardJson["Position"]["y"].GetFloat();

			CardModel card(id, face, suit, { x, y }, CardZone::Playfield);
			outConfig.playfield.push_back(card);
		}
	}

	// 解析 Stack
	if (doc.HasMember("Stack") && doc["Stack"].IsArray())
	{
		const rapidjson::Value& stack = doc["Stack"];
		for (rapidjson::SizeType i = 0; i < stack.Size(); i++)
		{
			const rapidjson::Value& cardJson = stack[i];
			
			int id = cardJson.HasMember("Id") ? cardJson["Id"].GetInt() : -1;
			CardFaceType face = ToCardFaceType(cardJson["CardFace"].GetInt());
			CardSuitType suit = ToCardSuitType(cardJson["CardSuit"].GetInt());
			float x = cardJson["Position"]["x"].GetFloat();
			float y = cardJson["Position"]["y"].GetFloat();

			CardModel card(id, face, suit, { x, y }, CardZone::Stack);
			outConfig.stack.push_back(card);
		}
	}
	return true;
}

