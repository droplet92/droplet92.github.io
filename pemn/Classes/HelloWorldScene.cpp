#include "HelloWorldScene.h"

USING_NS_CC;

Scene* HelloWorld::createScene()
{
    return HelloWorld::create();
}

constexpr auto tileSize = 50.f;

bool HelloWorld::init()
{
    //////////////////////////////
    if (!Scene::init())
        return false;

    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    /////////////////////////////
    auto keyboardListener = EventListenerKeyboard::create();
    //keyboardListener->onKeyPressed = CC_CALLBACK_2(HelloWorld::onKeyPressed, this);
    keyboardListener->onKeyReleased = CC_CALLBACK_2(HelloWorld::onKeyReleased, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(keyboardListener, this);

    /////////////////////////////
    int numRows = ceil(visibleSize.height / tileSize);
    int numCols = ceil(visibleSize.width / tileSize);

    for (int row = 0; row < numRows; ++row)
    {
        for (int col = 0; col < numCols; ++col)
        {
            if (auto tileSprite = Sprite::create("note1.png"))
            {
                tileSprite->setPosition(Vec2{ tileSize / 2 + col * tileSize, tileSize / 2 + row * tileSize });
                addChild(tileSprite, -1);
                notes.push_back(tileSprite);
            }
        }
    }

    /////////////////////////////
    if (sprite = Sprite::create("pacman1.png"))
    {
        sprite->setPosition(origin + Vec2{ -tileSize, tileSize * 2.5f });
        addChild(sprite);
    }
    if (auto animation = Animation::create())
    {
        animation->addSpriteFrameWithFile("pacman2.png");
        animation->addSpriteFrameWithFile("pacman1.png");
        animation->setDelayPerUnit(0.2f);

        if (auto animate = Animate::create(animation))
            sprite->runAction(RepeatForever::create(animate));
    }
    scheduleUpdate();
    return true;
}

void HelloWorld::menuCloseCallback(Ref* pSender)
{
    Director::getInstance()->end();
}

static bool isColliding(Sprite* sprite1, Sprite* sprite2)
{
    Rect rect1 = sprite1->getBoundingBox();
    Rect rect2 = sprite2->getBoundingBox();
    return rect1.intersectsRect(rect2);
}

void HelloWorld::update(float delta)
{
    static constexpr float speed = 150.f;
    sprite->setPosition(sprite->getPosition() + velocity * speed * delta);

    for (auto note : notes)
        if (isColliding(sprite, note))
        {
            if (auto animation = Animation::create())
            {
                animation->addSpriteFrameWithFile("note2.png");
                animation->addSpriteFrameWithFile("note1.png");
                animation->setDelayPerUnit(5.f);

                if (auto animate = Animate::create(animation))
                {
                    note->runAction(Repeat::create(animate, 1));
                }
            }
            //note->setTexture("note2.png");
        }

    //if (auto visibleSize = Director::getInstance()->getVisibleSize();
    //    sprite->getPositionX() > visibleSize.width + tileSize)
    //{
    //    //if (auto animation = Animation::create())
    //    //{
    //    //    animation->addSpriteFrameWithFile("note2.png");
    //    //    animation->addSpriteFrameWithFile("note1.png");
    //    //    animation->setDelayPerUnit(1.f);

    //    //    if (auto animate = Animate::create(animation))
    //    //    {
    //    //        sprite->runAction(Repeat::create(animate, 1));
    //    //    }
    //    //}
    //    Director::getInstance()->replaceScene(HelloWorld::createScene());
    //}
}

void HelloWorld::onKeyReleased(EventKeyboard::KeyCode keyCode, Event* event)
{
    switch (keyCode) {
    case EventKeyboard::KeyCode::KEY_SPACE:
        velocity.x = 1.f;
        break;
    }
}
