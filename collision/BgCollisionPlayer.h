#pragma once

#include <collision/BgCollision.h>

/*
BgCollisionPlayer::releaseRope(int)
BgCollisionPlayer::checkRope()
BgCollisionPlayer::isExistCatchRopeActor_() const
BgCollisionPlayer::ropeBgCheck_(CrossInfo*)
BgCollisionPlayer::catchRope(float)
BgCollisionPlayer::ropeMove(float)

BgCollisionPlayer::isKaniVineUnitCode(unsigned long)
BgCollisionPlayer::isVineUnitCode(unsigned long)

BgCollisionPlayer::setVineKind_(unsigned int)
BgCollisionPlayer::checkPole(sead::Vector2<float> const&)
BgCollisionPlayer::checkPoleImpl_(sead::Vector2<float> const&, float, unsigned char)
BgCollisionPlayer::checkCrossBgGroundImpl_(sead::Vector2<float> const&, sead::Vector2<float> const&, LineCheckResult*)
BgCollisionPlayer::checkCrossBgGround(sead::Vector3<float> const&, sead::Vector3<float> const&, LineCheckResult*)
BgCollisionPlayer::checkCrossBgCeiling(sead::Vector3<float> const&, float, float*, bool)
BgCollisionPlayer::checkCrossLine(sead::Vector2<float> const&, sead::Vector2<float> const&, unsigned char, sead::Vector2<float>*)
BgCollisionPlayer::checkCrossBgWallRunUp(sead::Vector3<float> const&, float, float*)

BgCrossCallBackWallRunUp::LineCheckCallBack(LineCheckResult const&) const
BgCrossCallBackPlayer::LineCheckCallBack(LineCheckResult const&) const
BgCrossCallBackPlayerExceptClearBlock::LineCheckCallBack(LineCheckResult const&) const
BgCrossCallBackSinkSand::LineCheckCallBack(LineCheckResult const&) const

*/

// vtbl Address: 0x100417C0
class BgCollisionPlayer : public BgCollision
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: Deleted
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: Deleted
    SEAD_RTTI_OVERRIDE(BgCollisionPlayer, BgCollision)

public:
    enum VineType
    {
        cVineType_None  = 0,
        cVineType_Ivy,
        cVineType_Rock,
        cVineType_Wire
    };
    static_assert(sizeof(VineType) == 4);

    enum Flag
    {
        cFlag_IsVine        = 1 << 0,
        cFlag_IsWallSlide   = 1 << 1,
        cFlag_IsSakaReverse = 1 << 2,
        cFlag_IsMame        = 1 << 3
    };

    struct PcCheckArea
    {
        f32 center_x;
        f32 center_y;
        f32 radius_y1;
        f32 radius_y2;
        f32 radius_x;
    };
    static_assert(sizeof(PcCheckArea) == 0x14);

    struct VineResult
    {
        u16 flag;
    };

public:
    // Address: 0x021934C0
    BgCollisionPlayer();
    // Address: 0x021936A8
    virtual ~BgCollisionPlayer();

    // Address: 0x02193714
    void check() override;
    // Address: 0x02193718
    void clear() override;
    // Address: 0x0219371C
    void updateOldInfo() override;

    void setCarryPlayerNo(s8 player_no)
    {
        mCarryPlayerNo = player_no;
    }

    bool isSakaReverse() const
    {
        return mFlag.isOn(cFlag_IsSakaReverse);
    }

    void onMame()
    {
        mFlag.set(cFlag_IsMame);
    }

    void offMame()
    {
        mFlag.reset(cFlag_IsMame);
    }

    bool isMame() const
    {
        return mFlag.isOn(cFlag_IsMame);
    }

    // Address: 0x02193828
    bool checkDokanDown(sead::Vector3f* pos, u32* dst_next_goto_no);
    // Address: 0x02193B38
    bool checkDokanUp(sead::Vector3f* pos, u32* dst_next_goto_no);
    // Address: 0x02193E54
    bool checkDokanLR(sead::Vector3f* pos, u32* dst_next_goto_no, Dir direction, const BgCollisionData& wall);

    bool isMameDokan() const
    {
        return mIsMameDokan;
    }

    // Address: 0x021941D8
    VineResult checkVine(const BgCollisionData& vine_collision);

    // Address: 0x02194F18
    bool checkPole(const sead::Vector2f& offset);

    // Address: 0x0219587C
    Actor* getActorPtrFromPosY(f32 bg_collision_pos_y) const override;
    // Address: 0x021958E8
    Actor* getHitActorPtr(const ObjBgBase* bg_collision, Dir direction) const override;
    // Address: 0x02195830
    s8* getPlrNoPtr(f32) const override;

    VineType getVineType() const
    {
        return mVineType;
    }

    ObjBgBase* getVineBgCollision() const
    {
        return mVineBgCollision;
    }

    void setPcCheckArea(const PcCheckArea& area)
    {
        mPcCheckArea = area;
    }

    // Address: 0x021950D0
    bool checkCrossBgGround(const sead::Vector3f& pos, f32 check_distance, LineCheckResult* res = nullptr);

    // Address: 0x02195160
    bool checkCrossBgWall(const sead::Vector3f& pos, f32 speed_x, f32* hit_pos_x = nullptr, bool use_callback = false);

    // Address: 0x021952D4
    bool checkTenjou(const sead::Vector3f& pos, f32 check_distance, f32* hit_pos_y = nullptr, bool no_invis_block = false);

    // Address: 0x02195658
    bool checkSinkSand(const sead::Vector3f& pos, f32* hit_pos_y = nullptr);

    // Address: 0x0219574C
    bool checkKani(ObjBgBase**, f32* hit_pos_y, const sead::Vector3f& pos, f32 check_distance);

protected:
    List::Node      _14e0;
    s8              mCarryPlayerNo;
    sead::BitFlag16 mFlag;
    bool            mIsMameDokan;
    VineType        mVineType;
    ObjBgBase*      mVineBgCollision;
    PcCheckArea     mPcCheckArea;
    PcCheckArea     mPcCheckAreaPrev;
    u32             _1524[(0x15A0 - 0x1524) / sizeof(u32)];
};
static_assert(sizeof(BgCollisionPlayer) == 0x15A0, "BgCollisionPlayer size mismatch");
