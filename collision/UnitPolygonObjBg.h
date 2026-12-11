#pragma once

#include <collision/PolygonObjBg.h>

//! Only used for convex shapes

// vtbl Address: //!
class UnitPolygonObjBgBase : public PolygonObjBgBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9D34
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9FB8
    SEAD_RTTI_OVERRIDE(UnitPolygonObjBgBase, PolygonObjBgBase)

public:
    UnitPolygonObjBgBase()
        : PolygonObjBgBase()
    {
    }

    UnitPolygonObjBgBase(s32 point_num, sead::Vector2f* point_buf, LineData* line_buf, LineData* line_prev_buf)
        : PolygonObjBgBase(point_num, point_buf, line_buf, line_prev_buf)
    {
    }

    // Address: 0x021B096C
    bool checkPointInside(bool* on_edge, const sead::Vector2f& p) const override;

    // Address: 0x021B1EF0
    void calcRangeBox_() override;

    // Address: 0x021B2000
    void update_() override;
};
static_assert(sizeof(UnitPolygonObjBgBase) == sizeof(PolygonObjBgBase), "UnitPolygonObjBgBase size mismatch");

template <s32 N>
class UnitPolygonObjBg : public UnitPolygonObjBgBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA38C
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA3C0
    SEAD_RTTI_OVERRIDE(UnitPolygonObjBg, UnitPolygonObjBgBase)

public:
    UnitPolygonObjBg()
        : UnitPolygonObjBgBase(N, mPointArray, mRideLineArray, mRideLinePrevArray)
    {
        for (int i = 0; i < N; i++)
        {
            mPointArray[i].x = 0.0f;
            mPointArray[i].y = 0.0f;
        }

        for (int i = 0; i < N; i++)
        {
            mRideLineArray[i].setBgCheckData(mUnitCode);
            mRideLinePrevArray[i].setBgCheckData(mUnitCode);
        }
    }

    UnitPolygonObjBg(s32 point_num, sead::Vector2f* point_buf, LineData* line_buf, LineData* line_prev_buf)
        : UnitPolygonObjBgBase(point_num, point_buf, line_buf, line_prev_buf)
    {
    }

protected:
    sead::Vector2f  mPointArray[N];
    LineData        mRideLineArray[N];
    LineData        mRideLinePrevArray[N];
};

typedef UnitPolygonObjBg<3> UnitTriangleObjBg;
typedef UnitPolygonObjBg<4> UnitQuadObjBg;

static_assert(sizeof(UnitQuadObjBg) == 0x290, "UnitQuadObjBg size mismatch");
static_assert(sizeof(UnitTriangleObjBg) == 0x248, "UnitTriangleObjBg size mismatch");
