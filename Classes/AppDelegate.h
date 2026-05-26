#pragma once
#include "cocos2d.h"

class AppDelegate : public cocos2d::Application {
public:
    AppDelegate();
    ~AppDelegate();

    virtual bool applicationDidFinishLaunching();
    virtual void applicationDidEnterBackground();
    virtual void applicationWillEnterForeground();
};
