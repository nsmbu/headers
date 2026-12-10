#pragma once

#include <collision/ObjBgBase.h>
#include <utility/Angle.h>

/*

CircleObjBg::update_()
CircleObjBg::calcCrewPos_() const
CircleObjBg::lineCross(LineCheckResult*, LineCross const&, sead::Vector2<float> const&, sead::Vector2<float> const&, unsigned char)
CircleObjBg::checkPartsRangeAngle_(sead::Vector2<float> const&) const
CircleObjBg::bgCheckDir(CrossInfo*, sead::Vector2<float> const&, sead::Vector2<float> const&, Dir, BgCollision*)
CircleObjBg::bgCheckDirHalfHit_(CrossInfo*, sead::Vector2<float> const&, sead::Vector2<float> const&, Dir, BgCollision*)
CircleObjBg::bgCheckDirFullHit_(CrossInfo*, sead::Vector2<float> const&, sead::Vector2<float> const&, Dir, BgCollision*)
CircleObjBg::checkPointInside(bool*, sead::Vector2<float> const&) const
CircleObjBg::calcCrewPos_(LineNodeMgr<BgCollision> const&, Dir) const

*/

// vtbl Address: 0x10041B28
class CircleObjBg : public ObjBgBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9F88
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA398
    SEAD_RTTI_OVERRIDE(CircleObjBg, ObjBgBase)

public:
    struct CircleObjBgParameter
    {
        sead::Vector2f          pos_offset;
        sead::Vector2f          rot_pivot_offset;
        sead::Vector2f          center_offset;
        f32                     radius;
        Angle                   angle;
    };
    static_assert(sizeof(CircleObjBgParameter) == 0x20, "CircleObjBgParameter size mismatch");

public:
    // Address: 0x02197C88
    CircleObjBg();
    ~CircleObjBg() override { }

    // Address: 0x0219A6D0
    bool isBgKindBit(Angle, u8) override;
    // Address: 0x0219A710
    u32 cnvBgKindBitFromAngle(Angle) override;
    // Address: 0x021980B0
    void beforeCalc() override;
    // Address: 0x02198614
    void calc() override;
    // Address: 0x02198930
    bool lineCross(LineCheckResult* res, const LineCross& bc, const sead::Vector2f& p0, const sead::Vector2f& p1, u8 hit_dir_mask) override;
    // Address: 0x02199F2C
    bool bgCheckDir(CrossInfo*, const sead::Vector2f&, const sead::Vector2f&, Dir direction, BgCollision*) override;
    // Address: 0x0219A030
    bool checkPointInside(bool* on_edge, const sead::Vector2f& p) const override;
    // Address: Deleted
    bool getShape(s32*) override;
    // Address: 0x0219A1BC
    void updateOldInfo_() override;
    // Address: 0x0219A210
    void calcRangeBox_() override;
    void updateUnitCode_(const BgUnitCode& bc_data) override { }
    // Address: 0x0219A4B8
    bool checkDrcTouchInside_(const sead::Vector2f& p, f32 distance) const override;

protected:
    // Address: 0x02197F0C
    void initialize(const NonActorParameter& follow_arg, const CircleObjBgParameter& init_arg);

public:
    // Address: 0x02197FF0
    void initialize(Actor* owner, const CircleObjBgParameter& arg);
    // Address: 0x02198058
    void initialize(Actor* owner, const CircleObjBgParameter& arg, Angle angle_start, Angle angle_end);

    f32 getCenterPosX() const
    {
        return getPosX() + mCenterOffset.x;
    }

    f32 getCenterPosY() const
    {
        return getPosY() + mCenterOffset.y;
    }

    sead::Vector2f getCenterPos() const
    {
        return getPos() + mCenterOffset;
    }

    f32 getRadius() const
    {
        return mRadius;
    }

    Angle getArcStart() const
    {
        return mArcStart;
    }

    Angle getArcEnd() const
    {
        return mArcEnd;
    }

protected:
    sead::Vector2f  mBaseCenterOffset;
    sead::Vector2f  mCenterOffset;
    sead::Vector2f  mCenterOffsetPrev;
    f32             mRadius;
    f32             mRadiusPrev;
    Angle           mBaseArcStart;
    Angle           mBaseArcEnd;
    Angle           mArcStart;
    Angle           mArcEnd;
    Angle           mArcStartPrev;
    Angle           mArcEndPrev;
};
static_assert(sizeof(CircleObjBg) == 0x190, "CircleObjBg size mismatch");
