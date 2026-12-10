#pragma once

#include <system/LineNodeMgr.h>

#include <heap/seadDisposer.h>
#include <math/seadVector.h>

class ObjBgBase;
class BgUnitCode;

/*
! is this mTouchDrcCheckNoDamageList or mTouchDrcHoldList?
BgCollisionMgr::entryDrcBlockObjBg(ObjBgBase*)
BgCollisionMgr::isEntryDrcBlockObjBg(ObjBgBase*) const
BgCollisionMgr::releaseDrcBlockObjBg(ObjBgBase*)

! is this mTouchDrcCheckNoDamageList or mTouchDrcHoldList?
* also notice the typo here, that must stay to be accurate
BgCollisionMgr::entryDrcThouch(ObjBgBase*)
BgCollisionMgr::isEntryDrcTouch(ObjBgBase const*) const
BgCollisionMgr::releaseDrcThouch(ObjBgBase*)
*/

class BgCollisionMgr
{
    // createInstance()                             Address: 0x02192460
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101C9360
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x021931F0
    // SingletonDisposer_::sStaticDisposer          Address: 0x101C9364
    // SingletonDisposer_::vtbl                     Address: 0x100415AC
    SEAD_SINGLETON_DISPOSER(BgCollisionMgr)

public:
    // Address: 0x02192308
    BgCollisionMgr();

    // Address: 0x0219269C
    void entryObjBg(ObjBgBase* bg_collision);
    // Address: 0x0219282C
    void releaseObjBg(ObjBgBase* bg_collision);
    // Address: 0x021924E0
    bool isEntryObjBg(ObjBgBase* bg_collision) const;

    // Address: 0x02192558
    void entryReviseObjBg(ObjBgBase* bg_collision);
    // Address: 0x02192760
    void releaseReviseObjBg(ObjBgBase* bg_collision);
    // Address: 0x0219251C
    bool isEntryReviseObjBg(ObjBgBase* bg_collision) const;

    // Address: 0x02192658
    void entryNoReviseObjBg(ObjBgBase* bg_collision);
    // Address: 0x021927E8
    void releaseNoReviseObjBg(ObjBgBase* bg_collision);
    // Address: 0x0219261C
    bool isEntryNoReviseObjBg(ObjBgBase* bg_collision) const;

    // Address: 0x021925D8
    void entryCoinObjBg(ObjBgBase* bg_collision);
    // Address: 0x021927A4
    void releaseCoinObjBg(ObjBgBase* bg_collision);
    // Address: 0x0219259C
    bool isEntryCoinObjBg(ObjBgBase* bg_collision) const;

    // Address: 0x02192A9C
    void entryRopeObjBg(ObjBgBase* bg_collision);
    // Address: 0x02192AE0
    void releaseRopeObjBg(ObjBgBase* bg_collision);
    // Address: 0x02192A60
    bool isEntryRopeObjBg(ObjBgBase* bg_collision) const;

    const LineNodeMgr<ObjBgBase>& getObjList() const
    {
        return mObjList;
    }

    const LineNodeMgr<ObjBgBase>& getReviseObjList() const
    {
        return mReviseObjList;
    }

    const LineNodeMgr<ObjBgBase>& getNoReviseObjList() const
    {
        return mNoReviseObjList;
    }

    const LineNodeMgr<ObjBgBase>& getCoinObjList() const
    {
        return mCoinObjList;
    }

    const LineNodeMgr<ObjBgBase>& getRopeObjList() const
    {
        return mRopeObjList;
    }

    // Address: 0x02192DD0
    void beforeCalc();

    // Address: 0x021928F0
    bool switchObjBgList(ObjBgBase* obj_bg, const BgUnitCode& prev, const BgUnitCode& now);
    
    // Address: 0x02192e84
    void drcTouchStart(const sead::Vector2f&, f32);

    // Address: 0x02193070
    void drcTouchKeep(const sead::Vector2f&, f32);

    // Address:: 0x02193170
    void drcTouchEnd();

protected:
    LineNodeMgr<ObjBgBase>    mObjList;
    LineNodeMgr<ObjBgBase>    mReviseObjList;
    LineNodeMgr<ObjBgBase>    mNoReviseObjList;
    LineNodeMgr<ObjBgBase>    mCoinObjList;
    LineNodeMgr<ObjBgBase>    mRopeObjList;
    LineNodeMgr<ObjBgBase>    mTouchDrcCheckNoDamageList;
    LineNodeMgr<ObjBgBase>    mTouchDrcHoldList;
};
static_assert(sizeof(BgCollisionMgr) == 0x64, "BgCollisionMgr size mismatch");
