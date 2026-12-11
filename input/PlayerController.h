#pragma once

#include <utility/Angle.h>

#include <controller/seadControllerBase.h>

/*
PlayerController::update(unsigned int, unsigned int, short)
*/

class PlayerController : public sead::ControllerBase
{
public:
    // Address: 0x0250EC54
    PlayerController();

    // Address: 0x0250ECAC
    Angle getSensorAngle(const Angle& dead_zone = Angle(5.0f), f32 scale = 1.0f) const;

protected:
    u16 mTilt;
    u8 _132;
};
static_assert(sizeof(PlayerController) == 0x134, "PlayerController size mismatch");
