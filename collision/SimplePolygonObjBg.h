#pragma once

#include <collision/UnitPolygonObjBg.h>

template <s32 N>
class SimplePolygonObjBg : public UnitPolygonObjBgBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9EA0
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9FCC
    SEAD_RTTI_OVERRIDE(SimplePolygonObjBg, UnitPolygonObjBgBase)

public:
    SimplePolygonObjBg()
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

protected:
    sead::Vector2f  mPointArray[N];
    LineData        mRideLineArray[N];
    LineData        mRideLinePrevArray[N];
};

typedef SimplePolygonObjBg<4> SimpleRectangleObjBg;

static_assert(sizeof(SimpleRectangleObjBg) == 0x290, "SimpleRectangleObjBg size mismatch");
