#pragma once

#include <effect/EffectBase.h>

class OneTimeEffect : public EffectBase
{
    // NSMBW: mEf::effect_c + dEf::followEffect_c

public:
    // Address: 0x022AB980
    bool createEffect(EffectLabel id, const sead::Vector3f* trans = nullptr, const Angle3* angle = nullptr, const sead::Vector3f* scale = nullptr);
    // Address: 0x022AB9F0
    bool createEffect(EffectLabel id, const sead::Matrix34f* mtx = nullptr, bool mtx_has_scale = false);

    bool createEffect(EffectLabel id, const sead::Matrix34f& mtx, bool mtx_has_scale)
    {
        return createEffect(id, &mtx, mtx_has_scale);
    }

    bool follow(const sead::Matrix34f* mtx, bool mtx_has_scale)
    {
        if (mtx == nullptr)
            mtx = &sead::Matrix34f::ident;

        return EffectBase::follow(*mtx, mtx_has_scale);
    }
};
static_assert(sizeof(OneTimeEffect) == sizeof(EffectBase), "OneTimeEffect size mismatch");
