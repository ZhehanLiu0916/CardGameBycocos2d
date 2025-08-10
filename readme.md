# CardGame

## 项目概述

这是一个基于 Cocos2d-x 引擎开发的卡牌游戏，包含完整的卡牌模型、视图、控制器架构，支持关卡配置加载、卡牌交互、撤销操作等核心功能。

## 项目结构

```plaintext
Classes/
├── configs/              # 配置相关类
│   ├── LevelConfig.h     # 关卡配置数据结构
│   ├── CardResConfig.h   # 卡牌资源配置
│   ├── CardResConfig.cpp
│   ├── LevelConfigLoader.h # 关卡配置加载器
│   └── LevelConfigLoader.cpp
├── controllers/          # 控制器类
│   ├── CardController.h  # 卡牌控制器
│   └── GameController.cpp # 游戏控制器
├── models/               # 数据模型类
│   ├── CardModel.h       # 卡牌数据模型
│   ├── GameModel.h       # 游戏数据模型
│   └── UndoModel.h       # 撤销操作模型
├── services/             # 服务类
│   ├── GameModelFromLevelGenerator.h # 从关卡配置生成游戏模型
│   └── GameModelFromLevelGenerator.cpp
├── views/                # 视图类
│   ├── CardView.h        # 卡牌视图
│   ├── CardView.cpp
│   ├── GameView.h        # 游戏场景视图
│   └── GameView.cpp
├── HelloWorldScene.h     # 主菜单场景
├── HelloWorldScene.cpp
└── AppDelegate.cpp       # 应用入口
```

## 核心功能

1. **卡牌系统**
   - 支持四种花色（梅花、方块、红桃、黑桃）
   - 支持 13 种牌面（A-K）
   - 卡牌资源自动加载与显示
2. **游戏区域**
   - 主牌区（Playfield）：主要游戏区域
   - 备用牌堆（Stack）：存放备用卡牌
   - 手牌区（Hand）：玩家当前持有的卡牌
3. **交互功能**
   - 卡牌点击响应
   - 卡牌移动动画
   - 撤销操作（Undo）支持
4. **关卡系统**
   - 从 JSON 文件加载关卡配置
   - 支持不同关卡的卡牌布局定义

## 类功能说明

### 数据模型

- `CardModel`：存储卡牌的基本信息（ID、花色、牌面、位置、所在区域）
- `GameModel`：管理游戏中所有卡牌的状态和交互逻辑
- `UndoModel`：记录操作历史，支持撤销功能

### 视图

- `CardView`：负责卡牌的渲染和触摸交互
- `GameView`：管理游戏场景布局和各区域卡牌显示

### 控制器

- `CardController`：连接卡牌模型和视图，处理卡牌交互逻辑
- `GameController`：游戏主控制器，协调各组件工作

### 配置与服务

- `LevelConfig`：存储关卡配置数据
- `CardResConfig`：管理卡牌资源路径
- `GameModelFromLevelGenerator`：将关卡配置转换为游戏模型

## 游戏流程

1. 启动游戏，进入主菜单（HelloWorldScene）
2. 点击 "Start Game" 按钮进入游戏场景
3. 游戏加载 Level_1.json 配置文件初始化卡牌
4. 玩家可点击卡牌进行交互，支持移动卡牌到不同区域
5. 点击 "Undo" 按钮可撤销上一步操作

## 资源说明

卡牌相关资源存放于`res/`目录下：

- 卡牌背景：`res/card_general.png`
- 花色图标：`res/suit/`目录下
- 牌面数字：`res/number/`目录下（区分大小和颜色）