#pragma once

#include <actor/UniqueID.h>

#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>

/*
BalloonMgr::clearBalloonInfo()
BalloonMgr::setItemID(UniqueID)
BalloonMgr::isItemFromBalloonExsitMaxNum_()
BalloonMgr::execute()
BalloonMgr::isModeItemBalloonCreateAvailable_()
BalloonMgr::checkPlayerMutated()
BalloonMgr::isBalloonExistAlready_()
BalloonMgr::countNormalModePlayerNum_(int*)
BalloonMgr::createItemBalloon_()
BalloonMgr::checkIsBalloonProtectArea(sead::BoundBox2<float> const&)
BalloonMgr::checkIsBalloonProtectArea(sead::Vector3<float> const*, sead::Vector3<float> const*, sead::Vector3<float> const*, sead::Vector3<float> const*)
BalloonMgr::checkIsBalloonProtectArea(sead::Vector2<float> const*, sead::Vector2<float> const*, sead::Vector2<float> const*, sead::Vector2<float> const*)
*/

class BalloonMgr
{
    // createInstance()                             Address: 0x024B8E64
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D159C
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024B9824
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D15A0
    // SingletonDisposer_::vtbl                     Address: 0x100B6B08
    SEAD_SINGLETON_DISPOSER(BalloonMgr)

public:
    enum BalloonAppearType
    {
        
    };

public:
    // Address: 0x024B8D7C
    BalloonMgr();

    void onDemo()
    {
        mIsActive = false;
    }

    void offDemo()
    {
        mIsActive = true;
    }

    bool isEnableRevivalBallon() const
    {
        switch (_20)
        {
        default:
            return true;
        case 1:
        case 2:
            return false;
        }
    }

    // Address: 0x024B953C
    void createRevivalBalloon(const sead::Vector3f& pos, BalloonAppearType type, s32 player_no) const;

protected:
    u32     _10;
    u32     _14;
    u32     _18;
    u8      _1c;
    u8      _1d;
    bool    mIsShadowkunCaught;
    bool    mIsActive;
    u32     _20;
    u32     _24;
    sead::SafeArray<
        UniqueID,
        5
    >       mBalloonItemID;
};
static_assert(sizeof(BalloonMgr) == 0x3C, "BalloonMgr size mismatch");
