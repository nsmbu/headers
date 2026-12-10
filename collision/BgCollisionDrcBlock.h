#pragma once

#include <collision/BgCollision.h>

// vtbl Address: 0x1004147C
class BgCollisionDrcBlock : public BgCollision
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: Deleted
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: Deleted
    SEAD_RTTI_OVERRIDE(BgCollisionDrcBlock, BgCollision)

public:
    // Address: 0x02191CF4
    BgCollisionDrcBlock();
    ~BgCollisionDrcBlock() override { }

    // Address: 0x02191D48
    void check() override;

    Actor* getActorPtrFromPosY(f32 bg_collision_pos_y) const override
    {
        return mOwner;
    }

    Actor* getHitActorPtr(const ObjBgBase* bg_collision, Dir direction) const override
    {
        return mOwner;
    }

    s8* getPlrNoPtr(f32) const override
    {
        return mNonActorParam.player_no;
    }

    // Address: 0x02192044
    void createObjBgListForBgCheckList_() override;

protected:
    // Address: 0x021920FC
    void checkFoot_() override;
    // Address: 0x0219215C
    void checkHead_() override;
    // Address: 0x021921BC
    void checkWall_(Dir direction) override;
};
static_assert(sizeof(BgCollisionDrcBlock) == sizeof(BgCollision), "BgCollisionDrcBlock size mismatch");
