#pragma once

#include <collision/BgCollisionCheckType.h>
#include <collision/WireBitFlag.h>
#include <system/LineNodeMgr.h>
#include <utility/Direction.h>

#include <container/seadRingBuffer.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>

class   Actor;
class   ObjBgBase;
struct  LineCheckResult;
struct  PointCheckResult;
class   BgCrossCallBack;
class   BgUnitCode;

class LineCross
{
public:
    static const u8 cHitDirMaskAll = (
        1 << cDir_Right |
        1 << cDir_Left |
        1 << cDir_Up |
        1 << cDir_Down
    );

    struct Parameter
    {
        u8                      _0;
        bool                    ignore_quicksand;   // Ignore ObjBgBase with unit type == cType_Water & type info == cTypeInfo_Water_Numa
        u8                      layer;
        WireBitFlag8            collision_mask;
        BgCollisionCheckType    type;
        BgCrossCallBack*        callback;
    };
    static_assert(sizeof(Parameter) == 0xC, "LineCross::Parameter size mismatch");

protected:
    // Address: 0x021A09A4
    const LineNodeMgr<ObjBgBase>& getTargetObjBgListPtr_() const;

    // Address: 0x021A09D8
    bool checkEnableHitType_(const BgUnitCode& bc_data) const;

    // Address: 0x021A0A44
    bool checkEnableHit_(const ObjBgBase& bg_collision) const;

public:
    // Address: 0x021A0B8C
    LineCross();
    // Address: 0x021A0C44
    LineCross(const Parameter& param);

    // Address: 0x021A0D04
    void initialize(const Parameter& param);

    // Address: 0x021A0D40
    bool crossUnit(LineCheckResult* res, const sead::Vector2f& p0, const sead::Vector2f& p1, u8 hit_dir_mask = cHitDirMaskAll) const;

    // Address: 0x021A1184
    bool crossObjBg(LineCheckResult* res, const sead::Vector2f& p0, const sead::Vector2f& p1, u8 hit_dir_mask = cHitDirMaskAll) const;
    // Address: 0x021A13F0
    bool crossAllBg(LineCheckResult* res, const sead::Vector2f& p0, const sead::Vector2f& p1, u8 hit_dir_mask = cHitDirMaskAll) const;

    // Address: 0x021A1610
    bool checkPointUnit(PointCheckResult* res, const sead::Vector2f& p) const;

    // Address: 0x021A1828
    bool checkPointObjBg(PointCheckResult* res, const sead::Vector2f& p) const;
    // Address: 0x021A1988
    bool checkPointAllBg(PointCheckResult* res, const sead::Vector2f& p) const;

    void setIgnoreQuicksand(bool ignore)
    {
        mIgnoreQuicksand = ignore;
    }

    void setLayer(u8 layer)
    {
        mLayer = layer;
    }

protected:
    u8                      _0;
    bool                    mIgnoreQuicksand;
    u8                      mLayer;
    WireBitFlag8            mCollisionMask;
    BgCollisionCheckType    mType;
    Actor*                  mActor;
    BgCrossCallBack*        mCallback;
    sead::FixedRingBuffer<Actor*, 10> mIgnoreActor; // Actors to ignore their ObjBgBase
    u32                     _48;
};
static_assert(sizeof(LineCross) == 0x4C, "LineCross size mismatch");
