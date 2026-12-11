#pragma once

#include <effect/EffectLabel.h>
#include <fragment/FragmentBase.h>

#include <math/seadVector.h>

// vtbl Address: 0x100B6350
class WaterSplash : public FragmentBase
{
public:
    // Address: 0x024B2850
    WaterSplash(sead::Heap* heap, const sead::Vector3f&, s32, EffectLabel);

    // Address: 0x024B2A38
    void create() override;
    // Address: 0x024B2B70
    void execute() override;
    // Address: 0x024B2BFC
    void draw() override;
    // Address: 0x024B2C00
    void destroy() override;

protected:
    // Address: 0x024B29C8
    void createEffect_();

    // Address: 0x024B2A78
    void updatePos_();
};
//static_assert(sizeof(WaterSplash) == 0x68, "WaterSplash size mismatch");
