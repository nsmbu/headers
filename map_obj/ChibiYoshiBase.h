#pragma once

#include <actor/ActorCollision.h>

// vtbl Address: 0x101084FC
class ChibiYoshiBase : public ActorCollision
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9ED4
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9ED8
    SEAD_RTTI_OVERRIDE(ChibiYoshiBase, ActorCollision)

public:
    // Address: 0x027317BC
    void setCannonJump(const sead::Vector3f& pos, const sead::Vector2f& speed, s32 jump_time);

    s8 getCarryPlayerNo() const
    {
        return mCarryPlayerNo;
    }

protected:
    u32 _17a0[(0x18B0 - 0x17A0) / sizeof(u32)];
    s8 mCarryPlayerNo;
    u32 _18b4[(0x1A78 - 0x18B4) / sizeof(u32)];
    u32 _1a78;
    u32 _1a7c[(0x1F48 - 0x1A7C) / sizeof(u32)];
};
static_assert(sizeof(ChibiYoshiBase) == 0x1F48);
