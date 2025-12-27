#include "AppDelegate.h"
#include "HelloWorldScene.h"
#include "scenes/GameScene.h"

// #define USE_AUDIO_ENGINE 1//音频
// #define USE_SIMPLE_AUDIO_ENGINE 1

#if USE_AUDIO_ENGINE && USE_SIMPLE_AUDIO_ENGINE
#error "Don't use AudioEngine and SimpleAudioEngine at the same time. Please just select one in your game!"
#endif

#if USE_AUDIO_ENGINE
#include "audio/include/AudioEngine.h"
using namespace cocos2d::experimental;
#elif USE_SIMPLE_AUDIO_ENGINE
#include "audio/include/SimpleAudioEngine.h"
using namespace CocosDenshion;
#endif

USING_NS_CC;

static cocos2d::Size designResolutionSize = cocos2d::Size(480, 320);
static cocos2d::Size smallResolutionSize = cocos2d::Size(480, 320);
static cocos2d::Size mediumResolutionSize = cocos2d::Size(1024, 768);
static cocos2d::Size largeResolutionSize = cocos2d::Size(2048, 1536);

AppDelegate::AppDelegate()
{
}

AppDelegate::~AppDelegate()
{
#if USE_AUDIO_ENGINE
    AudioEngine::end();
#elif USE_SIMPLE_AUDIO_ENGINE
    SimpleAudioEngine::end();
#endif
}

//OPENGl配置
void AppDelegate::initGLContextAttrs()
{
    // 设置 OpenGL 上下文属性：红色、绿色、蓝色、透明度、深度、存档、多重采样次数
    GLContextAttrs glContextAttrs = { 8, 8, 8, 8, 24, 8, 0 };
    GLView::setGLContextAttrs(glContextAttrs);
}

// 如果想使用包管理器来安装更多软件包，
// 请勿修改或删除此功能
static int register_all_packages()
{
    return 0; //flag for packages manager
}

//游戏启动入口,重点
bool AppDelegate::applicationDidFinishLaunching() {
    // 初始化导演类
    auto director = Director::getInstance(); // 获取导演单例
    auto glview = director->getOpenGLView();// 获取OpenGL视图
    if (!glview) {
        glview = GLViewImpl::createWithRect("CardGame", cocos2d::Rect(0, 0, 1080, 2080), 0.5);//窗口
        director->setOpenGLView(glview);
    }

    // 设置设计分辨率
    glview->setDesignResolutionSize(1080, 2080, ResolutionPolicy::FIXED_WIDTH);

    // 开启FPS显示
    director->setDisplayStats(true);

    // 设置FPS. 默认是1/60秒
    director->setAnimationInterval(1.0f / 60);

    // 创建游戏场景并运行
    auto scene = GameScene::create();
    director->runWithScene(scene);

    return true;
}

// 当应用程序处于非活动状态（后台）时，此功能将会被调用。
void AppDelegate::applicationDidEnterBackground() {
    Director::getInstance()->stopAnimation();   //暂停动画
    // 暂停所有音频
   // AudioEngine::pauseAll();
#if USE_AUDIO_ENGINE
    AudioEngine::pauseAll();
#elif USE_SIMPLE_AUDIO_ENGINE
    SimpleAudioEngine::getInstance()->pauseBackgroundMusic();
    SimpleAudioEngine::getInstance()->pauseAllEffects();
#endif
}

// 当应用程序再次处于激活状态（前台）时，此功能将会被调用。
void AppDelegate::applicationWillEnterForeground() {
    Director::getInstance()->startAnimation(); // 恢复动画
    // 恢复所有音频
   // AudioEngine::resumeAll();

#if USE_AUDIO_ENGINE
    AudioEngine::resumeAll();
#elif USE_SIMPLE_AUDIO_ENGINE
    SimpleAudioEngine::getInstance()->resumeBackgroundMusic();
    SimpleAudioEngine::getInstance()->resumeAllEffects();
#endif
}