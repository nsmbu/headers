#pragma once

#include <host_io/IHioNode.h>
#include <scroll/ScrollCustom.h>
#include <scroll/ZoomType.h>
#include <utility/Direction.h>

#include <heap/seadDisposer.h>
#include <math/seadBoundBox.h>

/*
BgScrollMgr::reflect_()
BgScrollMgr::updateCache_()
BgScrollMgr::initialize(unsigned char, unsigned char, unsigned char)
BgScrollMgr::pushLimitCtrl(LimitControl const&)
BgScrollMgr::validateLimitSpeedKun(bool)
BgScrollMgr::pushZoomCtrl(ZoomControl const&)
BgScrollMgr::setAutoScrollCtrl(AutoScrollControl const&)
BgScrollMgr::secondInit()
BgScrollMgr::calc(bool)
BgScrollMgr::calcCore_()
BgScrollMgr::getMaxZoomForMapper() const
BgScrollMgr::addVisiblePosX(float)
BgScrollMgr::addVisiblePosY(float)
BgScrollMgr::getAutoScrollStat() const
BgScrollMgr::isValidCoinEditKey() const
BgScrollMgr::validateCoinEditKey()
BgScrollMgr::invalidateCoinEditKey()
*/

class ZoomAdjuster;

class BgScrollMgr : public IHioNode
{
    // createInstance()                             Address: 0x029A60E4
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101E7C54
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x029A6E90
    // SingletonDisposer_::sStaticDisposer          Address: 0x101E7C58
    // SingletonDisposer_::vtbl                     Address: 0x1017B6B0
    SEAD_SINGLETON_DISPOSER(BgScrollMgr)

public:
    // Address: 0x029A5EA8
    BgScrollMgr();

    f32 getZoom() const { return mZoom; }

    const sead::BoundBox2f& getScrollBound() const { return mScroll; }
    const sead::BoundBox2f& getScreenRect() const { return mScreen; }
    const sead::BoundBox2f& getScreenRectPrev() const { return mScreenPrev; }
    const sead::BoundBox2f& getScreenRectDefault() const { return mScreenDefault; }

    f32 getScreenWidth() const { return mScreenWidth; }
    f32 getScreenHeight() const { return mScreenHeight; }
    f32 getScreenLeft() const { return mScreenLeft; }
    f32 getScreenCenterX() const { return mScreenCenterX; }
    f32 getScreenRight() const { return mScreenRight; }
    f32 getScreenTop() const { return mScreenTop; }
    f32 getScreenCenterY() const { return mScreenCenterY; }
    f32 getScreenBottom() const { return mScreenBottom; }

    ScrollCustom& getScrollEffectMgr() { return mScrollEffectMgr; }
    const ScrollCustom& getScrollEffectMgr() const { return mScrollEffectMgr; }

    // Address: 0x029A6400
    Dir getScrollDirMain() const;

    // Address: 0x029A6D40
    f32 calcDistantViewModelPosY3D() const;

    // Address: 0x029A6DC4
    bool isStartDemo() const;

    // Address: 0x029A6DE0
    ZoomType getNowZoomType() const;

    // Address: 0x029A6E24
    Dir getScrollDirSub() const;

    // Address: 0x029A6E40
    void releaseLimitForAppearDemo();

protected:
    f32                 mZoom;
    f32                 mZoomPrev;
    sead::BoundBox2f    mScroll;
    sead::BoundBox2f    mScreen;
    sead::BoundBox2f    mScreenPrev;
    sead::BoundBox2f    mScreenZoom;        // Same center as mScreen, but size is determined by mZoom
    sead::BoundBox2f    mScreenDefault;     // Same center as mScreen, but size is (796.44, 448)
    f32                 mScreenWidth;       // In world space
    f32                 mScreenHeight;      // ^^^
    f32                 mScreenLeft;        // ^^^
    f32                 mScreenCenterX;     // ^^^
    f32                 mScreenRight;       // ^^^
    f32                 mScreenTop;         // ^^^
    f32                 mScreenCenterY;     // ^^^
    f32                 mScreenBottom;      // ^^^
    sead::BoundBox2f    mScreenBg;          // Same as mScreen, but Y is inverted
    sead::BoundBox2f    mScreenBgPrev;
    void*               mScrollInfo;
    void*               mMaxStopMgr;
    void*               mZoomAreaMgr;
    void*               mKyokaiVelMgr;
    ZoomAdjuster*       mZoomAdjuster;
    void*               _bc;
    void*               _c0;
    void*               mAutoScrollMgr;
    void*               mConfigMgr;
    u32                 mScrollLimitInfo[0x2c / sizeof(u32)];
    ScrollCustom     mScrollEffectMgr;
};
static_assert(sizeof(BgScrollMgr) == 0x14C, "BgScrollMgr size mismatch");
