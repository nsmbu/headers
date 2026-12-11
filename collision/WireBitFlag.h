#pragma once

#include <prim/seadBitFlag.h>

template <typename T>
class WireBitFlag : public sead::BitFlag<T>
{
};
typedef WireBitFlag<u8> WireBitFlag8;
static_assert(sizeof(WireBitFlag8) == sizeof(sead::BitFlag8), "WireBitFlag8 size mismatch");
