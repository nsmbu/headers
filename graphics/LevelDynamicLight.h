#pragma once

#include "utility/Angle.h"
#include <graphics/PointLightSettingType.h>

#include <gfx/seadColor.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>

/*
LevelDynamicLight::follow(sead::Vector3<float> const*, Angle const*, float const*, float const*, sead::Color4f const*, Angle const*, float const*)
LevelDynamicLight::setLayerID(DynamicLightLayerID)
LevelDynamicLight::kill()

LevelDynamicLightImpl::LightState::initializeState_Idle()
LevelDynamicLightImpl::LightState::executeState_Idle()
LevelDynamicLightImpl::LightState::finalizeState_Idle()
LevelDynamicLightImpl::LightState::initializeState_FadeIn()
LevelDynamicLightImpl::LightState::executeState_FadeIn()
LevelDynamicLightImpl::LightState::finalizeState_FadeIn()
LevelDynamicLightImpl::LightState::initializeState_Stable()
LevelDynamicLightImpl::LightState::executeState_Stable()
LevelDynamicLightImpl::LightState::finalizeState_Stable()
LevelDynamicLightImpl::LightState::initializeState_FadeOut()
LevelDynamicLightImpl::LightState::executeState_FadeOut()
LevelDynamicLightImpl::LightState::finalizeState_FadeOut()
LevelDynamicLightImpl::LevelDynamicLightImpl()
LevelDynamicLightImpl::LevelDynamicLightImpl()
LevelDynamicLightImpl::~LevelDynamicLightImpl()
LevelDynamicLightImpl::~LevelDynamicLightImpl()
LevelDynamicLightImpl::create(PointLightSettingType)
LevelDynamicLightImpl::LightState::reset(PointLightSettingType)
LevelDynamicLightImpl::follow(sead::Vector3<float> const*, Angle const*, float const*, float const*, sead::Color4f const*, Angle const*, float const*)
LevelDynamicLightImpl::kill()
LevelDynamicLightImpl::LightState::kill()
LevelDynamicLightImpl::update()
LevelDynamicLightImpl::LightState::update(bool, bool, sead::Vector3<float> const&)
LevelDynamicLightImpl::draw()
LevelDynamicLightImpl::LightState::LightState()
LevelDynamicLightImpl::LightState::LightState()
LevelDynamicLightImpl::LightState::updateLayerFadeRate_(bool, sead::Vector3<float> const&)
*/

class LevelDynamicLightImpl
{
public:
    class LightState
    {
        
    };
};

// vtbl Address: 0x100BB350
class LevelDynamicLight : public sead::IDisposer
{
public:
    // Address: 0x024E24BC
    LevelDynamicLight();
    // Address: 0x024E2580
    ~LevelDynamicLight() override;

    // Address: 0x024E26BC
    bool create(
        PointLightSettingType type,
        const sead::Vector3f* position = nullptr,
        const Angle* = nullptr,
        const f32* radius = nullptr,
        const f32* = nullptr,
        const sead::Color4f* color = nullptr,
        const Angle* = nullptr,
        const f32* = nullptr
    );

    // Address: 0x024E2784
    void setLayerIDAuto();

protected:
    bool                    _10;
    LevelDynamicLightImpl*  mLightImpl;
    sead::Vector3f          mPosition;
    u32                     _24;
    f32                     mRadius;
    f32                     _2C;
    sead::Color4f           mColor;
    u32                     _40;
    f32                     _44;
};
static_assert(sizeof(LevelDynamicLight) == 0x48, "LevelDynamicLight size mismatch");
