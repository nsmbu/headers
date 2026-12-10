#pragma once

#include <collision/SimplePolygonObjBg.h>

// vtbl Address: 0x100FB798
class RectangleObjBg : public SimpleRectangleObjBg
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9D38
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9FBC
    SEAD_RTTI_OVERRIDE(RectangleObjBg, SimpleRectangleObjBg)

public:
    struct RectangleObjBgParameter
    {
        sead::Vector2f          pos_offset;
        sead::Vector2f          rot_pivot_offset;
        sead::Vector2f          left_top_offset;
        sead::Vector2f          right_under_offset;
        Angle                   angle;
    };
    static_assert(sizeof(RectangleObjBgParameter) == 0x24, "RectangleObjBgParameter size mismatch");

public:
    /**
     * @param p0 Top-left.
     * @param p1 Top-right.
     * @par Address: 0x021AD25C
     */
    void setPointOfs(const sead::Vector2f& p0, const sead::Vector2f& p1);

    // Address: 0x021AD2E0
    void initialize(const PolygonObjBgBase::NonActorParameter& follow_arg, const RectangleObjBgParameter& init_arg);
    // Address: 0x021AD3BC
    void initialize(Actor* owner, const RectangleObjBgParameter& arg);
};
static_assert(sizeof(RectangleObjBg) == sizeof(SimpleRectangleObjBg), "RectangleObjBg size mismatch");
