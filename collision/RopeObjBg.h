#pragma once

#include <collision/ObjBgBase.h>
#include <player/PlayerEnum.h>

#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>

class BgCollisionPlayer;

// vtbl Address: 0x10042828
class RopeObjBgBase : public ObjBgBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA380
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA384
    SEAD_RTTI_OVERRIDE(RopeObjBgBase, ObjBgBase)

public:
    struct RopeObjBgParameter
    {
        sead::Vector2f          pos_offset;
        sead::Vector2f          rot_pivot_offset;
        sead::Vector2f          start_point;
        f32                     line_length;
        f32                     range;
        Angle*                  line_angles;
        Angle                   angle;
    };
    static_assert(sizeof(RopeObjBgParameter) == 0x28, "RopeObjBgParameter size mismatch");

public:
    // Address: 0x021AD424
    RopeObjBgBase();
    // Address: Deleted
    RopeObjBgBase(s32, Angle*, sead::Vector2f*, sead::Vector2f*);
    // Address: 0x021AD5C8
    ~RopeObjBgBase() override;

    // Address: 0x021ADD60
    void beforeCalc() override;
    // Address: 0x021AE0AC
    void calc() override;
    // Address: 0x021AF524
    bool lineCross(LineCheckResult* res, const LineCross& bc, const sead::Vector2f& p0, const sead::Vector2f& p1, u8 hit_dir_mask) override { return false; }
    // Address: 0x021AE13C
    bool bgCheckDir(CrossInfo*, const sead::Vector2f&, const sead::Vector2f&, Dir direction, BgCollision*) override;
    // Address: 0x021AEB48
    bool checkPointInside(bool* on_edge, const sead::Vector2f& p) const override;
    // Address: Deleted
    bool getShape(s32*) override;
    // Address: 0x021AEE08
    void updateOldInfo_() override;
    // Address: 0x021AEE6C
    void calcRangeBox_() override;
    // Address: 0x021AF52C
    void updateUnitCode_(const BgUnitCode& bc_data) override { }
    // Address: 0x021AF204
    bool checkDrcTouchInside_(const sead::Vector2f& p, f32 distance) const override;

    // Address: 0x021AD964
    void initialize(const NonActorParameter& follow_arg, const RopeObjBgParameter& init_arg);

    // Address: 0x021ADACC
    void initialize(Actor* owner, const RopeObjBgParameter& arg);
    // Address: 0x021ADB34
    void initialize(Actor* owner, const RopeObjBgParameter& arg, s32 line_num, sead::Heap* heap = nullptr);

    // Address: 0x021ADCD8
    void entryRopeCrew(BgCollisionPlayer* bg_collision);
    // Address: 0x021ADD1C
    void releaseRopeCrew(BgCollisionPlayer* bg_collision);
    // Address: 0x021ADC9C
    bool isEntryRopeCrew(BgCollisionPlayer* bg_collision) const;

    const sead::Buffer<sead::Vector2f>& getPoints() const
    {
        return mPoint;
    }

    f32 getRange() const
    {
        return mRange;
    }

protected:
    // Address: 0x021AD63C
    void update_();
    // Address: 0x021ADD70
    void calcCrewPos_();

protected:
    LineNodeMgr<BgCollisionPlayer>              mPlayerCrewList;
    sead::UnsafeArray<s32,      cPlayerNum>     mReleaseTimer;
    sead::UnsafeArray<Angle,    cPlayerNum>     mRotShakeAngle;
    sead::Buffer<Angle>                         mLineAngle;
    sead::Buffer<sead::Vector2f>                mPoint;
    sead::Buffer<sead::Vector2f>                mPointPrev;
    sead::Vector2f                              mBaseStartPoint;
    f32                                         _1a4;
    f32                                         mLineLength;
    f32                                         mRange;
    f32                                         mLineLengthTotal;
    u8                                          _1b4[0x1B8 - 0x1B4];
};
static_assert(sizeof(RopeObjBgBase) == 0x1B8, "RopeObjBgBase size mismatch");

typedef RopeObjBgBase RopeObjBg;
