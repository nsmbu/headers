#pragma once

#include <system/LineNodeMgr.h>

#include <heap/seadDisposer.h>
#include <math/seadVector.h>

/*
CollisionMgr::entry_(Collision*)
CollisionMgr::releaseReq_(Collision*)
CollisionMgr::isEntry_(Collision const*) const
CollisionMgr::entryDrcTouch_(Collision*)
CollisionMgr::release_(Collision*)
CollisionMgr::releaseDrcTouch_(Collision*)
CollisionMgr::entryReq_(Collision*)
CollisionMgr::isEntryReq_(Collision const*) const
CollisionMgr::entryLockedDrcThouch_(Collision*)
CollisionMgr::isEntryLockedDrcTouch_(Collision const*) const
CollisionMgr::releaseLockedDrcThouch_(Collision*)
CollisionMgr::isEntryDrcTouch_(Collision const*) const
*/

class Collision;

class CollisionMgr
{
    // createInstance()                             Address: 0x0219DAF4
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101C95D8
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x0219E6B0
    // SingletonDisposer_::sStaticDisposer          Address: 0x101C95DC
    // SingletonDisposer_::vtbl                     Address: 0x10041D68
    SEAD_SINGLETON_DISPOSER(CollisionMgr)

public:
    const LineNodeMgr<Collision>& getActiveList() const
    {
        return mActiveList;
    }

    // Address: 0x0219DC5C
    bool isInActiveList(const Collision* collision_check) const;
    // Address: 0x0219DD08
    void addToActiveList(const Collision* collision_check);
    // Address: 0x0219DF70
    void removeFromActiveList(const Collision* collision_check);

    const LineNodeMgr<Collision>& getCreateList() const
    {
        return mCreateList;
    }

    // Address: 0x0219DD88
    bool isInCreateList(const Collision* collision_check) const;
    // Address: 0x0219E028
    void addToCreateList(const Collision* collision_check);
    // Address: 0x0219DDC4
    void removeFromCreateList(const Collision* collision_check);

    const LineNodeMgr<Collision>& getTouchDrcHoldList() const
    {
        return mTouchDrcHoldList;
    }

    // Address: 0x0219E098
    bool isInTouchDrcHoldList(const Collision* collision_check) const;
    // Address: 0x0219E0D4
    void addToTouchDrcHoldList(const Collision* collision_check);
    // Address: 0x0219E130
    void removeFromTouchDrcHoldList(const Collision* collision_check);

    const LineNodeMgr<Collision>& getTouchDrcCheckList() const
    {
        return mTouchDrcCheckList;
    }

    // Address: 0x0219DC20
    bool isInTouchDrcCheckList(const Collision* collision_check) const;
    // Address: 0x0219DCAC
    void addToTouchDrcCheckList(const Collision* collision_check);
    // Address: 0x0219DEC0
    void removeFromTouchDrcCheckList(const Collision* collision_check);

    void entry(const Collision* collision_check)
    {
        if (!isInActiveList(collision_check) && !isInCreateList(collision_check))
            addToCreateList(collision_check);
    }

    void release(const Collision* collision_check)
    {
        removeFromActiveList(collision_check);
        removeFromCreateList(collision_check);
        removeFromTouchDrcHoldList(collision_check);
    }

    // Address: 0x0219E1E0
    void beforeCalc();

    // Address: 0x0219E228
    void calc();

    // Address: 0x0219E42C
    bool drcTouchStart(const sead::Vector2f&, f32);
    
    // Address: 0x0219E568
    void drcTouchKeep(const sead::Vector2f&, f32);
    
    // Address: 0x0219E630
    void drcTouchEnd();

protected:
    // Address: 0x0219DE74
    void updateList_();

protected:
    LineNodeMgr<Collision>    mActiveList;
    LineNodeMgr<Collision>    mCreateList;
    LineNodeMgr<Collision>    mTouchDrcHoldList;
    LineNodeMgr<Collision>    mTouchDrcCheckList;
};
static_assert(sizeof(CollisionMgr) == 0x40, "CollisionMgr size mismatch");
