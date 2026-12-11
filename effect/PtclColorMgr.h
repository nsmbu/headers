#pragma once

#include <container/seadSafeArray.h>
#include <gfx/seadColor.h>
#include <heap/seadDisposer.h>

namespace nw { namespace eft {

class EmitterController;

} }

// vtbl Address: 0x10058888
class PtclColorMgr : public sead::IDisposer
{
    static const s32 cColorMax = 6;

public:
    // Address: 0x022ABFC0
    PtclColorMgr();
    ~PtclColorMgr() override { }

    // Address: 0x022AC078
    bool calcEffectColor(bool update_emitter = true);
    // Address: 0x022AC160
    void setEffectColor(nw::eft::EmitterController* emitter_controller, u16 user_data_bit);

protected:
    sead::UnsafeArray<sead::Color4f, cColorMax> mLightColor;
};
static_assert(sizeof(PtclColorMgr) == 0x70, "PtclColorMgr size mismatch");
