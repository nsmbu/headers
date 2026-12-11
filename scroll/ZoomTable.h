#pragma once

#include <scroll/ZoomType.h>

#include <basis/seadTypes.h>

/*
ZoomTable::getZoomTargetForMapperCore_(float const*, float const*) const
ZoomTable::getZoomLineCore_(float const*, float const*) const
*/

class ZoomTable
{
public:
    // Address: 0x029B0E68
    ZoomTable(ZoomType type, u8 zoom);

    // Address: 0x029B0EBC
    f32 getZoomTargetForMapperS(bool) const;
    // Address: 0x029B0FF8
    f32 getZoomTargetForMapperM(bool) const;
    // Address: 0x029B113C
    f32 getZoomTargetForMapperL(bool) const;

    // Address: 0x029B1288
    f32 getZoomSpreadLineStoM(bool) const;
    // Address: 0x029B13D8
    f32 getZoomSpreadLineMtoL(bool) const;
    // Address: 0x029B1528
    f32 getZoomShrinkLineLtoM(bool) const;
    // Address: 0x029B1678
    f32 getZoomShrinkLineMtoS(bool) const;

protected:
    ZoomType    mZoomType;
    u8          mZoomID;
};
static_assert(sizeof(ZoomTable) == 0x8, "ZoomTable size mismatch");
