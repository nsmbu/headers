#pragma once

#include <collision/BgCollision.h>

// vtbl Address: 0x1004165C
class BgCollisionNormal : public BgCollision
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: Deleted
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: Deleted
    SEAD_RTTI_OVERRIDE(BgCollisionNormal, BgCollision)

public:
    // Address: 0x021933C0
    BgCollisionNormal();

    // Address: 0x0219343C
    Actor* getActorPtrFromPosY(f32 bg_collision_pos_y) const override
    {
        return mOwner;
    }

    // Address: 0x02193444
    Actor* getHitActorPtr(const ObjBgBase* bg_collision, Dir direction) const override
    {
        return mOwner;
    }

    // Address: 0x0219344C
    s8* getPlrNoPtr(f32) const override
    {
        return mNonActorParam.player_no;
    }
};
static_assert(sizeof(BgCollisionNormal) == sizeof(BgCollision), "BgCollisionNormal size mismatch");
