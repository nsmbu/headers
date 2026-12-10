#pragma once

#include <effect/EffectLabel.h>
#include <utility/Angle3.h>

#include <math/seadMatrix.h>

class LevelEffect;
class OneTimeEffect;

class EffectUtil
{
    // NSMBW: mEf + dEf

public:
    // Address: 0x022AB080
    static bool createEffect(EffectLabel id, const sead::Vector3f* trans = nullptr, const Angle3* angle = nullptr, const sead::Vector3f* scale = nullptr);
    // Address: 0x022AB0F4
    static bool createEffect(EffectLabel id, const sead::Matrix34f* mtx, bool mtx_has_scale);

    // Address: 0x022AB158
    static bool createPlayerEffect(s32 player_no, EffectLabel id, const sead::Vector3f* trans = nullptr, const Angle3* angle = nullptr, const sead::Vector3f* scale = nullptr);
    // Address: Deleted
    static bool createPlayerEffect(s32 player_no, EffectLabel id, const sead::Matrix34f* mtx, bool mtx_has_scale);

    // Address: 0x022AB1BC
    static bool createPlayerEffect(s32 player_no, LevelEffect* effect, EffectLabel id, const sead::Vector3f* trans = nullptr, const Angle3* angle = nullptr, const sead::Vector3f* scale = nullptr);
    // Address: 0x022AB224
    static bool createPlayerEffect(s32 player_no, LevelEffect* effect, EffectLabel id, const sead::Matrix34f* mtx, bool mtx_has_scale);

    // Address: 0x022AB288
    static bool createPlayerEffect(s32 player_no, OneTimeEffect* effect, EffectLabel id, const sead::Vector3f* trans = nullptr, const Angle3* angle = nullptr, const sead::Vector3f* scale = nullptr);
    // Address: Deleted
    static bool createPlayerEffect(s32 player_no, OneTimeEffect* effect, EffectLabel id, const sead::Matrix34f* mtx, bool mtx_has_scale);

    // Address: 0x022AB2F0
    static bool isExteriorLayer0(const sead::Vector3f& effect_pos);
};
