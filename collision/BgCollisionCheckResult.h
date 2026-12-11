#pragma once

#include <collision/BgUnitCode.h>
#include <utility/Angle.h>

#include <math/seadVector.h>

class ObjBgBase;

struct PointCheckResult
{
    BgUnitCode      bg_unit_code;
    ObjBgBase*      bg_collision;
  //u32             _c[4 / sizeof(u32)];    // Alignment???
};
static_assert(sizeof(PointCheckResult) == 0x10, "PointCheckResult size mismatch");

struct LineCheckResult
{
    u8              hit_direction_flag;
    sead::Vector2f  hit_pos;
    Angle           hit_angle;
    Angle           _10;
  //u32             _14[4 / sizeof(u32)];   // Alignment???
    BgUnitCode      bg_unit_code;
    ObjBgBase*      bg_collision;
  //u32             _24[4 / sizeof(u32)];   // More alignment???

    LineCheckResult()
    {
    }

    LineCheckResult(f32 x, f32 y)
        : hit_pos(x, y)
    {
    }
};
static_assert(sizeof(LineCheckResult) == 0x28, "LineCheckResult size mismatch");
