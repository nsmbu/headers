#pragma once

#include <map_obj/ChibiYoshiBase.h>

class PlayerObject;

// vtbl Address: 0x101047EC
class BubbleYoshi : public ChibiYoshiBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EB280
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EB284
    SEAD_RTTI_OVERRIDE(BubbleYoshi, ChibiYoshiBase)

public:
    // Address: 0x02717208
    bool setShakeAction(PlayerObject* player); // TODO: virtual (0x33C)

protected:
    u32 _1f48[(0x1FB8 - 0x1F48) / sizeof(u32)];
};
static_assert(sizeof(BubbleYoshi) == 0x1FB8, "BubbleYoshi size mismatch");
