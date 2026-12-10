#pragma once

#include <effect/EffectLabel.h>
#include <utility/Angle.h>

#include <gfx/seadColor.h>
#include <ptcl/seadPtclSystem.h>

struct PtclParam;

// TODO: put in LevelEffect
#define EFFECT_Z_POS_DEFAULT        4500.0f
#define EFFECT_Z_POS_BEHIND_LAYER_0 3300.0f

/*
EffectBase::isFadeRequest() const
EffectBase::cancelFade()
EffectBase::setEmissionRatio(int)
EffectBase::setEmissionInterval(int)
EffectBase::setInitRotate(sead::Vector3<int> const&)
*/

class EffectBase
{
    // NSMBW: mEf::effect_c

protected:
    // Address: 0x022AA5DC
    void reset_();

    // Address: 0x022AA618
    nw::eft::EmitterSet* getAliveEmitterSetPtr_();

    /**
     * @note Assumes effect is not alive and has been resetted
     * @par Address: 0x022AA64C
     */
    bool createCore_(EffectLabel id);

public:
    EffectBase()
    {
        reset_();
    }

    /**
     * @details Will abort and return false if:
     * - isAlive() returns true, or
     * - PtclMgr singleton has not been created, or
     * - PtclMgr is unable to create the effect
     * @par Address: 0x022AA780
     */
    bool create(EffectLabel id);

    // Address: 0x022AA738
    bool isAlive() const;

    // Address: 0x022AA7F0
    void followFade();
    // Address: 0x022AA824
    void fade();
    // Address: 0x022AA84C
    void kill();

    // Address: 0x022AA8A8
    s32 getCalcGroupID() const;

    // Address: 0x022AA8D4
    void setColor(const sead::Color4f& color);
    // Address: 0x022AA91C
    void setAlpha(f32 alpha);
    // Address: 0x022AA948
    void setDirectionalVel(f32 vel);
    // Address: 0x022AA974
    void setEmitterScale(const sead::Vector3f& scale);
    // Address: 0x022AA9B4
    void setParticleScale(const sead::Vector2f& scale);
    // Address: 0x022AAA04
    void setEmissionParticleScale(const sead::Vector2f& scale);
    // Address: 0x022AAA3C
    void setRandomSeed(u32 seed);

    // Address: 0x022AAB48
    bool follow(const sead::Vector3f* trans = nullptr, const Angle3* angle = nullptr, const sead::Vector3f* scale = nullptr);
    // Address: 0x022AAD70
    bool follow(const sead::Matrix34f& mtx, bool mtx_has_scale);

    const sead::Matrix34f& getMtx() const
    {
        return mMtx;
    }

    bool getMtxHasScale() const
    {
        return mMtxHasScale;
    }

    const nw::eft::EmitterSet& getAliveEmitterSet() const
    {
        // don't ask
        return *const_cast<EffectBase*>(this)->getAliveEmitterSetPtr_();
    }

    // Address: 0x022AAA68
    void update();

public:
    // Address: 0x022AAE5C
    void setStopCalc(bool stop_calc);
    /**
     * @note Ounce takes const char* emitter_name instead
     * @par Address: 0x022AAE8C
     */
    void setVisible(bool visible, s32 emitter_controller_index);

    const PtclParam* getParam() const { return mParam; }

protected:
    sead::Matrix34f       mMtx;
    bool                mMtxHasScale;
    nw::eft::Handle     mHandle;
    const PtclParam*    mParam;
};
static_assert(sizeof(EffectBase) == 0x40, "EffectBase size mismatch");
