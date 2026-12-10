#pragma once

#include <scroll/ScrollAirship.h>

class IHioNode;

/*
ScrollCustom::initialize(float, float, float)
ScrollCustom::resetCustomValue_()
ScrollCustom::calc(float*, sead::Vector2<float>*, float, float, float)
ScrollCustom::validateScrollTag(ScrollAirship::AmplitudeType, Angle const&, bool, float)
ScrollCustom::restoreToOriginal(int, float, float, float)
*/

class ScrollCustom
{
public:
    // Address: 0x029A873C
    ScrollCustom(IHioNode* scroll_mgr);

public:
    u32 _0[0x3c / sizeof(u32)];
    ScrollAirship mScrollAirship;
};
static_assert(sizeof(ScrollCustom) == 0x54, "ScrollCustom size mismatch");
