#pragma once

#include <collision/ObjBgBase.h>

/*
EllipseObjBg::calcCrewPos_() const
*/

// vtbl Address: 0x10041F08
class EllipseObjBg : public ObjBgBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA39C
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA3A0
    SEAD_RTTI_OVERRIDE(EllipseObjBg, ObjBgBase)

public:
    struct EllipseObjBgParameter
    {
        sead::Vector2f          pos_offset;
        sead::Vector2f          rot_pivot_offset;
        sead::Vector2f          center_offset;
        sead::Vector2f          radius;
        Angle                   angle;
    };
    static_assert(sizeof(EllipseObjBgParameter) == 0x24, "EllipseObjBg::EllipseObjBgParameter size mismatch");

public:
    // Address: 0x0219EA1C
    EllipseObjBg();
    virtual ~EllipseObjBg() { }

    // Address: 0x021A02E0
    bool isBgKindBit(Angle, u8) override;
    // Address: 0x021A0320
    u32 cnvBgKindBitFromAngle(Angle) override;
    // Address: 0x0219EDE8
    void beforeCalc() override;
    // Address: 0x0219EDF8
    void calc() override;
    // Address: 0x0219F260
    bool lineCross(LineCheckResult* res, const LineCross& bc, const sead::Vector2f& p0, const sead::Vector2f& p1, u8 hit_dir_mask) override;
    // Address: 0x021A035C
    bool bgCheckDir(CrossInfo*, const sead::Vector2f&, const sead::Vector2f&, Dir direction, BgCollision*) override;
    // Address: 0x0219FCF4
    bool checkPointInside(bool* on_edge, const sead::Vector2f& p) const override;
    // Address: Deleted
    bool getShape(s32*) override;
    // Address: 0x0219FDFC
    void updateOldInfo_() override;
    // Address: 0x0219FE48
    void calcRangeBox_() override;
    void updateUnitCode_(const BgUnitCode& bc_data) override { }
    // Address: 0x021A0100
    bool checkDrcTouchInside_(const sead::Vector2f& p, f32 distance) const override;

    // Address: 0x0219EC88
    void initialize(const NonActorParameter& follow_arg, const EllipseObjBgParameter& init_arg);

    // Address: 0x0219ED80
    void initialize(Actor* owner, const EllipseObjBgParameter& arg);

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

    const sead::Vector2f& getRadius() const
    {
        return mRadius;
    }

protected:
    // Address: 0x0219EB40
    void update_();
    // Address: 0x0219EE48
    void changePosCircleFromEllipse_(sead::Vector2f*, const sead::Vector2f&) const;
    // Address: 0x0219F058
    void changePosEllipseFromCircle_(sead::Vector2f*, const sead::Vector2f&) const;

protected:
    sead::Vector2f  mBaseCenterOffset;
    sead::Vector2f  mCenterOffset;
    sead::Vector2f  mCenterOffsetPrev;
    sead::Vector2f  mRadius;
    sead::Vector2f  mRadiusPrev;
    u32             _180[0x10 / sizeof(u32)];
};
static_assert(sizeof(EllipseObjBg) == 0x190, "EllipseObjBg size mismatch");
