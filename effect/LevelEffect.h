#pragma once

#include <effect/LevelEffectBase.h>

class LevelEffect : public LevelEffectBase
{
    // NSMBW: Other part of mEf::levelEffect_c & dEf::dLevelEffect_c

public:
    LevelEffect()
        : LevelEffectBase()
    {
    }

    ~LevelEffect() override
    {
    }

    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: Deleted
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: Deleted
    SEAD_RTTI_OVERRIDE(LevelEffect, LevelEffectBase)

public:
    // Address: 0x022AB52C
    bool createEffect(EffectLabel id, const sead::Vector3f* trans = nullptr, const Angle3* angle = nullptr, const sead::Vector3f* scale = nullptr);
    // Address: 0x022AB6EC
    bool createEffect(EffectLabel id, const sead::Matrix34f* mtx = nullptr, bool mtx_has_scale = false);

    bool createEffect(EffectLabel id, const sead::Matrix34f& mtx, bool mtx_has_scale)
    {
        return createEffect(id, &mtx, mtx_has_scale);
    }

    // Address: 0x022AB448
    bool follow(const sead::Vector3f* trans = nullptr, const Angle3* angle = nullptr, const sead::Vector3f* scale = nullptr);
    // Address: 0x022AB608
    bool follow(const sead::Matrix34f& mtx, bool mtx_has_scale);

    bool follow(const sead::Matrix34f* mtx, bool mtx_has_scale)
    {
        if (mtx == nullptr)
            mtx = &sead::Matrix34f::ident;

        return follow(*mtx, mtx_has_scale);
    }
};
static_assert(sizeof(LevelEffect) == sizeof(LevelEffectBase), "LevelEffect size mismatch");
