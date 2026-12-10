#pragma once

#include <collision/BgUnitCode.h>
#include <collision/SimpleLine.h>

class LineData
{
public:
    // Address: 0x021A1ACC
    LineData();

    LineData(const sead::Vector2f& p0, const sead::Vector2f& p1)
        : _0(8)
        , mLine(p0, p1)
        , _14(0)
    { }

    SimpleLine& getLine()
    {
        return mLine;
    }

    const SimpleLine& getLine() const
    {
        return mLine;
    }

    void setBgCheckData(const BgUnitCode& bc_data)
    {
        mUnitCode = bc_data;
    }

    // Address: 0x021A1B38
    void update();

protected:
    u8      _0;
    u8      _1;
    u8      _2;
    u8      _3;
    SimpleLine mLine;
    u32     _14;
    BgUnitCode     mUnitCode;
};
static_assert(sizeof(LineData) == 0x20, "LineData size mismatch");
