#pragma once

#include <basis/seadTypes.h>

/*
ScrollAirship::calc()
*/

class ScrollAirship
{
public:
    enum AmplitudeType
    {
        
    };

public:
    // Address: 0x029A8090
    ScrollAirship(AmplitudeType amplitude_type);

protected:
    u32 _0;
    f32 _4;
    f32 _8;
    u32 _c;
    f32 _10;
    f32 _14;
};
static_assert(sizeof(ScrollAirship) == 0x18, "ScrollAirship size mismatch");
