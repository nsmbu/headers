#pragma once

#include <actor/UniqueID.h>
#include <math/seadVector.h>

// vtbl Address: 0x100D3C2C
class GameSceneBase
{
public:
    virtual void create()
    {
    }

    virtual void initialize()
    {
    }

    virtual void execute()
    {
    }

    virtual void checkNoEntryPlayer()
    {
    }

    virtual s32 updateZankiAnime(s32 param_1, s32, s32)
    {
        return param_1;
    }

    // Address: 0x025D8EDC
    virtual void coinTextPainWrite(s32 coin_num);

    virtual void cancelVanish()
    {
    }

    // Address: Deleted
    virtual void getIconPos(s32, sead::Vector3f&);

    virtual void coinEffect()
    {
    }

    virtual void coinGetLayoutAnime()
    {
    }

    virtual s32 start1upEffect(s32 param_1)
    {
        return param_1;
    }

    // Address: Deleted
    virtual void allocAlphaArea();

    // Address: 0x025DA288
    void registerActor(UniqueID id);

protected:
    u32 _0[0x14A0 / sizeof(u32)];
};
static_assert(sizeof(GameSceneBase) == 0x14A0, "GameSceneBase size mismatch");
