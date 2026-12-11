#pragma once

#include <scroll/ZoomHioAdjuster.h>
#include <scroll/ZoomTable.h>

#include <math/seadBoundBox.h>

/*
ZoomAdjuster::checkCourseInZoomState_() const
ZoomAdjuster::isNormalZoomCtrlPat_() const
ZoomAdjuster::calc(sead::BoundBox2<float> const&, int, bool, bool, bool)
ZoomAdjuster::zoomKunInfluence(float*, float*) const
ZoomAdjuster::getCourseInZoomRatio() const
ZoomAdjuster::forceCancelCourseInZoom()
ZoomAdjuster::calcZoomSpeedFromCourseIn(bool) const
ZoomAdjuster::isSetAreaCenterPosX() const
ZoomAdjuster::reviseLimitBox(sead::BoundBox2<float>*, float) const
*/

class ScrollAreaInfo;
class ScrollKoopaTag;
class IHioNode;

class ZoomAdjuster : public ZoomHioAdjuster
{
public:
    struct ZoomCtrlPat
    {
        
    };

public:
    // Address: 0x029AEB3C
    ZoomAdjuster(const sead::BoundBox2f& area_box, const ScrollAreaInfo& scroll_info, u8 area_type, const ScrollKoopaTag&, IHioNode* scroll_mgr);
    // Address: 0x029AF2C0
    ~ZoomAdjuster();

    // Address: 0x029AEB28
    f32 adjustZoomForMapper(f32 zoom) const;

    f32 getZoomTargetMin(bool param_1 = false) const
    {
        return adjustZoomForMapper(getNowZoomTable_()->getZoomTargetForMapperS(param_1));
    }

    f32 getZoomTargetMid(bool param_1 = false) const
    {
        return adjustZoomForMapper(getNowZoomTable_()->getZoomTargetForMapperM(param_1));
    }

    f32 getZoomTargetMax(bool param_1 = false) const
    {
        return adjustZoomForMapper(getNowZoomTable_()->getZoomTargetForMapperL(param_1));
    }

    f32 getZoomSpreadLineStoM(bool param_1 = false) const
    {
        return getNowZoomTable_()->getZoomSpreadLineStoM(param_1);
    }

    f32 getZoomSpreadLineMtoL(bool param_1 = false) const
    {
        return getNowZoomTable_()->getZoomSpreadLineMtoL(param_1);
    }

    f32 getZoomShrinkLineLtoM(bool param_1 = false) const
    {
        return getNowZoomTable_()->getZoomShrinkLineLtoM(param_1);
    }

    f32 getZoomShrinkLineMtoS(bool param_1 = false) const
    {
        return getNowZoomTable_()->getZoomShrinkLineMtoS(param_1);
    }
};
//static_assert(sizeof(ZoomAdjuster) == 0x38, "ZoomAdjuster size mismatch");
