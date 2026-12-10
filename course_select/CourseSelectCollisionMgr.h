#pragma once

#include <actor/UniqueID.h>

#include <heap/seadDisposer.h>
#include <container/seadObjArray.h>
#include <math/seadVector.h>

/*
CourseSelectCollisionMgr::getHitUniqueID(const CSCollisionObj& collision_obj) const
CourseSelectCollisionMgr::checkHit(CSCollisionObj const&) const
CourseSelectCollisionMgr::calc()

CSCollisionObj::reset()
*/

class CourseSelectActor;

class CSCollisionObj
{
public:
    struct Xyz // POD variant
    {
        f32 x;
        f32 y;
        f32 z;
    };
    static_assert(sizeof(Xyz) == 0xC, "CSCollisionObj::Xyz size mismatch");

    struct info_t
    {
        f32 size;
        Xyz center_offset;
    };

public:
    // Address: 0x021C558C
    CSCollisionObj();
    // Address: 0x021C5620
    virtual ~CSCollisionObj();

    // Address: 0x021C5634
    void initialize(const CourseSelectActor* owner, const info_t& collision_data);

    UniqueID& getOwnerID()
    {
        return mOwnerID;
    }

    const UniqueID& getOwnerID() const
    {
        return mOwnerID;
    }

    f32 getSize() const
    {
        return mCollisionData.size;
    }

    void setSize(f32 size)
    {
        mCollisionData.size = size;
    }

    Xyz& getCenterOffset()
    {
        return mCollisionData.center_offset;
    }

    const Xyz& getCenterOffset() const
    {
        return mCollisionData.center_offset;
    }

    void setCenterOffset(const Xyz& center_offset)
    {
        mCollisionData.center_offset = center_offset;
    }

    void setCenterOffset(f32 center_offset_x, f32 center_offset_y)
    {
        mCollisionData.center_offset.x = center_offset_x;
        mCollisionData.center_offset.y = center_offset_y;
    }

    void setCenterOffset(const sead::Vector2f& center_offset)
    {
        setCenterOffset(center_offset.x, center_offset.y);
    }

protected:
    UniqueID mOwnerID;
    u32 _4;
    info_t mCollisionData;
};
static_assert(sizeof(CSCollisionObj) == 0x1C, "CSCollisionObj size mismatch");

class CourseSelectCollisionMgr
{
    // createInstance()                             Address: 0x021C576C
    // deleteInstance()                             Address: //!!!!!!!!
    // sInstance                                    Address: 0x101C9758
    // SingletonDisposer_::~SingletonDisposer_()    Address: //!!!!!!!!
    // SingletonDisposer_::sStaticDisposer          Address: 0x101C975C
    // SingletonDisposer_::vtbl                     Address: 0x10043E8C
    SEAD_SINGLETON_DISPOSER(CourseSelectCollisionMgr)

public:
    // Address: 0x021C5660
    CourseSelectCollisionMgr();
    // Address: Deleted
    ~CourseSelectCollisionMgr();

    // Address: 0x021C5800
    void entry(const CSCollisionObj& collision_obj);

    // TODO: name these arrays properly

    const sead::ObjArray<CSCollisionObj>& getArray1() const
    {
        return mArray1;
    }

    const sead::ObjArray<CSCollisionObj>& getArray2() const
    {
        return mArray2;
    }

protected:
    sead::FixedObjArray<CSCollisionObj, 32> mArray1;
    sead::FixedObjArray<CSCollisionObj, 32> mArray2;
};
static_assert(sizeof(CourseSelectCollisionMgr) == 0x838, "CourseSelectCollisionMgr size mismatch");
