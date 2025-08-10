/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
 
 http://www.cocos2d-x.org
 
 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:
 
 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.
 
 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.
 ****************************************************************************/

#include "HelloWorldScene.h"
#include "SimpleAudioEngine.h"
#include "views/GameView.h"

USING_NS_CC;

Scene* HelloWorld::createScene()
{
    return HelloWorld::create();
}

// Print useful error message instead of segfaulting when files are not there.
static void problemLoading(const char* filename)
{
    printf("Error while loading: %s\n", filename);
    printf("Depending on how you compiled you might have to add 'Resources/' in front of filenames in HelloWorldScene.cpp\n");
}

// on "init" you need to initialize your instance
bool HelloWorld::init()
{
    //////////////////////////////
    // 1. super init first
    if ( !Scene::init() )
    {
        return false;
    }

    // 设置游戏窗口标题和大小
    auto glview = Director::getInstance()->getOpenGLView();
    if (!glview)
    {
        glview = GLViewImpl::create("Test");
        Director::getInstance()->setOpenGLView(glview);
    }
    glview->setFrameSize(540, 1040);
    glview->setDesignResolutionSize(540, 1040, ResolutionPolicy::NO_BORDER);

    // 创建开始游戏按钮
    auto startButton = MenuItemFont::create("Start Game", CC_CALLBACK_1(HelloWorld::startGame, this));
    
    startButton->setFontSize(60);
    startButton->setColor(Color3B::WHITE);
    
    auto menu = Menu::create(startButton, nullptr);
    menu->setPosition(Director::getInstance()->getVisibleSize() / 2);
    this->addChild(menu);

    return true;
}

void HelloWorld::startGame(Ref* sender)
{
    // 切换到游戏场景
    auto gameScene = GameView::createScene();
    Director::getInstance()->replaceScene(TransitionFade::create(0.5f, gameScene));
}

void HelloWorld::menuCloseCallback(Ref* pSender)
{
    //Close the cocos2d-x game scene and quit the application
    Director::getInstance()->end();
}
