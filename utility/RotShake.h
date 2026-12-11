#pragma once

#include <utility/Angle.h>

class RotShake
{
public:
    struct Parameter
    {
        Angle initial_speed = 0;
        Angle initial_rotation = 0;
        s32   frame_count = 32;
        Angle dampening = 0x00020000;
        Angle speed = 0x08000000;
        Angle minimum_angle = 0x00080000;
        Angle maximum_angle = 0x00800000;
        Angle amplitude = 0x00400000;
    };
    static_assert(sizeof(Parameter) == 0x20, "RotShake::Parameter size mismatch");

public:
    RotShake()
        : mParam()
        , _20(false)
    {
    }

    // Address: 0x029E2CE8
    void initialize(const Parameter& Parameter);
    // Address: 0x029E2D34
    Angle execute();

    Parameter& getParam()
    {
        return mParam;
    }

    const Parameter& getParam() const
    {
        return mParam;
    }

protected:
    Parameter   mParam;
    bool        _20;
};
static_assert(sizeof(RotShake) == 0x24, "RotShake size mismatch");
