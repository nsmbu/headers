#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

class Snd2DCalc
{
public:
    struct Snd2DAmbParam
    {
        f32 volume = 1.0f;
        s32 priority = 0;
        f32 pitch = 1.0f;
        f32 pan = 0;
    };
    static_assert(sizeof(Snd2DAmbParam) == 0x10, "Snd2DCalc::Snd2DAmbParam size mismatch");

public:
    // Address: 0x029BB304
    Snd2DCalc();
    // Address: 0x029BB330
    ~Snd2DCalc();

    // Address: 0x029BB8C0
    void calcAmbParam(Snd2DAmbParam* out, const sead::Vector2f& pos, u32 flags, sead::Vector2f* screenSize);
    // Address: 0x029BB384
    void calcLongVolumeAndPriority(f32*, s32*, const sead::Vector2f&);
    // Address: 0x029BB484
    void calcCourseSelectVolumeAndPriority(f32*, s32*, const sead::Vector2f&);
    // Address: 0x029BB668
    void calcVolumeAndPriority(f32*, s32*, const sead::Vector2f&);
    // Address: 0x029BB804
    void calcPan(f32*, const f32&);
    // Address: 0x029BB344
    f32 SolveLinerFunction(f32 x_in, f32 x1, f32 x2, f32 y1, f32 y2);
};
static_assert(sizeof(Snd2DCalc) == 0x1, "Snd2DCalc size mismatch");
