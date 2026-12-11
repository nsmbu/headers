#pragma once

#include <actor/Actor.h>
#include <collision/BgCollisionCat.h>
#include <collision/BgUnitCode.h>
#include <system/LineNodeMgr.h>
#include <utility/Angle.h>

#include <math/seadMatrix.h>

class   BgCollision;
class   CrossInfo;
class   LineCross;
struct  LineCheckResult;
class   DrcTouchCallBack;

// vtbl Address: 0x10042528
class ObjBgBase : public sead::IDisposer
{
public:
    typedef LineNodeMgr<BgCollision> CrewList;

    typedef void (*Callback)(ObjBgBase*, BgCollision*);
    typedef void (*CallbackWall)(ObjBgBase*, BgCollision*, u8 direction);

    typedef bool (*CheckRev)(Actor*, Actor*);
    typedef bool (*CheckRevWall)(Actor*, Actor*, u8 direction);

    struct NonActorParameter
    {
        NonActorParameter()
            : position(nullptr)
            , position_prev(nullptr)
            , layer(nullptr)
            , collision_mask(nullptr)
            , player_no(nullptr)
        {
        }
    
        sead::Vector3f* position;
        sead::Vector3f* position_prev;
        u8*             layer;
        sead::BitFlag8* collision_mask;
        s8*             player_no;
    };
    static_assert(sizeof(NonActorParameter) == 0x14, "ObjBgBase::NonActorParameter size mismatch");

    enum UnitType
    {
        cType_Normal            = 0,
        cType_Coin              = 1,
        cType_GreenCoin         = 2,
        cType_BlueCoin          = 3,
        cType_CoinOutline       = 4,
        cType_Fence             = 5,
        cType_Vine              = 6,
        cType_QuestionBlock     = 7,
        cType_BrickBlock        = 8,
        cType_QuestionBlockBig  = 9,
        cType_BrickBlockBig     = 10,
        cType_BlockUsedBig      = 11,
        cType_BlockUsed         = 12,
        cType_WoodBlock         = 13,
        cType_StoneBlock        = 14,
        cType_RedBlock          = 15,
        cType_DonutBlock        = 16,
        cType_BoostBlock        = 17,
        cType_UnknownLiquid     = 18,
        cType_Water             = 19,
        cType_Lava              = 20,
        cType_Poison            = 21,
        cType_Quicksand         = 22,
        cType_Carpet            = 23,   // Unused
        cType_Leaves            = 24,   // Used by Palm Tree
        cType_Wood              = 25,   // Used by Floating Barrel
        cType_Cloud             = 26,   // Used by Bouncy Cloud
        cType_SwingingVine      = 27,
        cType_SwingingChain     = 28,
        cType_RopeLadder        = 29,
        cType_Ice               = 30,
        cType_BreakableIce      = 31,   // Used by frozen actors
        cType_BreakableIce2     = 32,   // Used by Portable Ice Block
        cType_GrrrolPassage     = 33,   // Used by Grrrol Passage and Grrrol Spawner
        cType_SpikesUp          = 34,
        cType_StreamCurrent     = 35,   // Used by Pipe Bubbles,    Bg Check Info Unit Kind = 26
        cType_AirshipHand       = 36,   // Used by Airship Hand,    Bg Check Info Unit Kind = 32
        cType_WaterGeyser       = 37,   // Used by Water Geyser,    Bg Check Info Unit Kind = 33
        cType_Unknown10         = 38,   // Used by Pipes,           Bg Check Info Unit Kind = Pipe, Bg Check Info Unit Param 0 = 36
        cType_SpineCoaster      = 39,   // Used by Spine Coaster,   Bg Check Info Unit Kind = 38
        cType_Urchin            = 40,   // Used by Urchin,          Bg Check Info Unit Kind = 39
        cType_InvisibleBlock    = 41
    };

public:
    // Address: 0x021A5184
    ObjBgBase();
    // Address: 0x021A5610
    ~ObjBgBase() override;

public:
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9D2C
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9FA4
    SEAD_RTTI_BASE(ObjBgBase)

public:
    // Address: 0x021A7688
    virtual bool isBgKindBit(Angle, u8);
    // Address: Deleted
    virtual u32 cnvBgKindBitFromAngle(Angle);
    virtual void beforeCalc() = 0;
    virtual void calc() = 0;
    virtual bool lineCross(LineCheckResult* res, const LineCross& bc, const sead::Vector2f& p0, const sead::Vector2f& p1, u8 hit_dir_mask) = 0;
    virtual bool bgCheckDir(CrossInfo*, const sead::Vector2f&, const sead::Vector2f&, Dir direction, BgCollision*) = 0;
    virtual bool checkPointInside(bool* on_edge, const sead::Vector2f& p) const = 0;
    virtual bool getShape(s32*) = 0;

protected:
    // Address: 0x021A680C
    virtual void updateOldInfo_();
    virtual void calcRangeBox_() = 0;
    virtual void updateUnitCode_(const BgUnitCode& bc_data) = 0;
    virtual bool checkDrcTouchInside_(const sead::Vector2f& p, f32 distance) const = 0;

public:
    const sead::BoundBox2f getAffectedArea() const
    {
        return mAffectedArea;
    }

    Actor* getOwner() const
    {
        return mOwner;
    }

    template <typename T>
    T* getOwner() const
    {
        return sead::DynamicCast<T>(mOwner);
    }

    Actor* getIgnoreActor() const
    {
        return mIgnoreActor;
    }

    const NonActorParameter& getFollowArg() const
    {
        return mNonActorParam;
    }

    sead::Vector2f& getPosOffset()
    {
        return mPosOffset;
    }

    const sead::Vector2f& getPosOffset() const
    {
        return mPosOffset;
    }

    const sead::Vector2f& getPosOffset2() const
    {
        return mPosOffset2;
    }

    sead::Vector2f& getTypeOffset()
    {
        return mTypeOffset;
    }

    const sead::Vector2f& getTypeOffset() const
    {
        return mTypeOffset;
    }

    f32 getPosX() const
    {
        return mNonActorParam.position->x + mPosOffset.x;
    }

    f32 getPosY() const
    {
        return mNonActorParam.position->y + mPosOffset.y;
    }

    sead::Vector2f getPos() const
    {
        // Not inline in NSMB2
        return *reinterpret_cast<sead::Vector2f*>(mNonActorParam.position) + mPosOffset;
    }

    f32 getPosPrevX() const
    {
        return mNonActorParam.position_prev->x + mPosOffsetPrev.x;
    }

    f32 getPosPrevY() const
    {
        return mNonActorParam.position_prev->y + mPosOffsetPrev.y;
    }

    sead::Vector2f getPosPrev() const
    {
        // Not inline in NSMB2
        return *reinterpret_cast<sead::Vector2f*>(mNonActorParam.position_prev) + mPosOffsetPrev;
    }

    f32 getTypePosX() const
    {
        return getPosX() + mTypeOffset.x;
    }

    f32 getTypePosY() const
    {
        return getPosY() + mTypeOffset.y;
    }

    sead::Vector2f getTypePos() const
    {
        return getPos() + mTypeOffset;
    }

    f32 getTypePosPrevX() const
    {
        return getPosPrevX() + mTypeOffsetPrev.x;
    }

    f32 getTypePosPrevY() const
    {
        return getPosPrevY() + mTypeOffsetPrev.y;
    }

    sead::Vector2f getTypePosPrev() const
    {
        return getPosPrev() + mTypeOffsetPrev;
    }

    bool isInactive() const
    {
        return mIsInactive;
    }

    Angle getAngle() const
    {
        return mAngle;
    }

    void setAngle(Angle angle)
    {
        mAngle = angle;
    }

    const CrewList& getCrewListFoot() const
    {
        return mCrewListFoot;
    }

    const CrewList& getCrewListHead() const
    {
        return mCrewListHead;
    }

    const CrewList& getCrewListWallR() const
    {
        return mCrewListWallR;
    }

    const CrewList& getCrewListWallL() const
    {
        return mCrewListWallL;
    }

    // Address: 0x021A5720
    void entryGroundCrew(BgCollision* bg_collision);
    // Address: 0x021A5764
    void releaseGroundCrew(BgCollision* bg_collision);
    // Address: 0x021A56E4
    bool isEntryGroundCrew(BgCollision* bg_collision) const;

    // Address: 0x021A57E4
    void entryCeilingCrew(BgCollision* bg_collision);
    // Address: 0x021A5828
    void releaseCeilingCrew(BgCollision* bg_collision);
    // Address: 0x021A57A8
    bool isEntryCeilingCrew(BgCollision* bg_collision) const;

    // Address: 0x021A596C
    void entryLeftWallCrew(BgCollision* bg_collision);
    // Address: 0x021A59B0
    void releaseLeftWallCrew(BgCollision* bg_collision);
    // Address: 0x021A5930
    bool isEntryLeftWallCrew(BgCollision* bg_collision) const;

    // Address: 0x021A58A8
    void entryRightWallCrew(BgCollision* bg_collision);
    // Address: 0x021A58EC
    void releaseRightWallCrew(BgCollision* bg_collision);
    // Address: 0x021A586C
    bool isEntryRightWallCrew(BgCollision* bg_collision) const;

    // Address: 0x021A59F4
    void clear();
    // Address: 0x021A5598
    void clearAllCrewList();

    /**
     * @brief Sets all parameters of mUnitCode. See @c BgUnitCode
     * @par Address: 0x021A5A70
     */
    void setUnitType(UnitType type);
    UnitType getUnitType() const { return mUnitType; }

    // Address: 0x021A5A04
    void setUnitCode(const BgUnitCode& bc_data);
    const BgUnitCode& getUnitCode() const { return mUnitCode; }

    // Address: 0x021A5A90
    void setHitType(UtHitType hit_type);
    // Address: 0x021A5AD0
    void setAttr(UtAttr attr);
    // Address: 0x021A5B14
    void setSlipAttr(UtSlipAttr slip_attr);

    // Address: 0x021A5B58
    void setTypeOption(u8);

    // Address: 0x021A5EB4
    void reset();

    // Address: 0x021A5F9C
    sead::Vector2f calcWireNetMoveDist(const sead::Vector2f&);

    // Address: 0x021A71A8
    void unitProc_(BgCollision* bg_collision, Dir);

    // Address: 0x021A6848
    bool checkBreakUnit(BgCollision* bg_collision, const sead::Vector2f&, const sead::Vector2f&, Dir);

    // Address: 0x021A65C0
    bool checkBombBreak(BgCollision* bg_collision, const sead::Vector2f&);

    // Address: 0x021A66C8
    bool checkDrcTouchInside(const sead::Vector2f&, f32);

    // Address: 0x021A5B9C
    void updateLoopOfs(const sead::Vector2f&, f32);

    // Address: 0x021A5C80
    void updateLoopOfs(const sead::BoundBox2f&);

    void updateLoopOfs(const sead::Vector2f& min, const sead::Vector2f& max)
    {
        updateLoopOfs(sead::BoundBox2f(min, max));
    }

    // Address: 0x021a5f20
    bool checkLineRange(const sead::Vector2f&, const sead::Vector2f&) const;

protected:
    // Address: 0x021A6ADC
    void checkQBlock_(BgCollision* bg_collision, Dir);

    // Address: 0x021A6C20
    void checkBreakBlock_(BgCollision* bg_collision, Dir);

    // Address: 0x021A6E50
    void checkCoin_(BgCollision* bg_collision, Dir);

    // Address: 0x021A7020
    void checkPassCoin_(BgCollision* bg_collision, Dir);

    // Address: 0x021A70FC
    void checkChikuwa_(BgCollision* bg_collision, Dir) const;

    // Address: 0x021A7184
    void checkNukiDamage_(BgCollision* bg_collision, Dir) const;

public:
    void setFlag(u32 flag)
    {
        mFlag.setDirect(flag);
    }

    void resetFlag(u32 mask)
    {
        mFlag.reset(mask);
    }

    void clearFlag()
    {
        mFlag.makeAllZero();
    }

    bool isFlag(s32 bit) const
    {
        return mFlag.isOnBit(bit);
    }

    /**
     * @brief Register callbacks for interacting with a sensor of another actor.
     * @param callback_foot Callback for when the @c foot sensor touches the collider, or @c nullptr for no callback.
     * @param callback_head Callback for when the @c head sensor touches the collider, or @c nullptr for no callback.
     * @param callback_wall Callback for when the @c wall sensor touches the collider, or @c nullptr for no callback.
     */
    void setCallback(Callback callback_foot, Callback callback_head, CallbackWall callback_wall)
    {
        mCallbackFoot = callback_foot;
        mCallbackHead = callback_head;
        mCallbackWall = callback_wall;
    }

    void setCheckRev(CheckRev check_rev_foot, CheckRev check_rev_head, CheckRevWall check_rev_wall)
    {
        mCheckRevFoot = check_rev_foot;
        mCheckRevHead = check_rev_head;
        mCheckRevWall = check_rev_wall;
    }

    void setDrcTouchCallback(DrcTouchCallBack* drc_touch_callback)
    {
        mDrcTouchCallback = drc_touch_callback;
    }

public:
    // TODO: officialization for these:

    // Use this as default for mCheckRevFoot
    static bool CheckRevUpperSpeed(Actor* actor_self, Actor* actor_other)
    {
        return actor_self->getSpeedVec().y > 0.0f;
    }

    // Use this as default for mCheckRevHead
    static bool CheckRevUnderSpeed(Actor* actor_self, Actor* actor_other)
    {
        return actor_self->getSpeedVec().y < 0.0f;
    }

    // Use this as default for mCheckRevWall
    static bool CheckRevSideSpeed(Actor* actor_self, Actor* actor_other, u8 direction)
    {
        if (direction == cDir_Right)
        {
            if (actor_self->getSpeedVec().x > 0.0f)
                return true;
        }
        else
        {
            if (actor_self->getSpeedVec().x < 0.0f)
                return true;
        }
        return false;
    }

protected:
    // Address: 0x021A64B8
    void hitCallBackProc_(BgCollision* bg_collision, Dir direction);
    // Address: 0x021A61D8
    void checkPressSide_(BgCollision* bg_collision, Dir direction);
    // Address: 0x021A62E0
    void checkPressDown_(BgCollision* bg_collision);
    // Address: 0x021A63CC
    void checkPressUp_(BgCollision* bg_collision);

protected:
    typedef LineNodeMgr<ObjBgBase> List;

    List::Node                      mActiveListNode;
    List::Node                      mSolidListNode;
    List::Node                      mNonSolidListNode;
    List::Node                      _34;
    List::Node                      mCoinListNode;
    List::Node                      mPoleListNode;
    List::Node                      mTouchDrcCheckNoDamageListNode;
    List::Node                      mTouchDrcHoldListNode;
    sead::BoundBox2f                mAffectedArea;  // Current Area & Prev Area
    sead::Vector2f                  mPosOffset2;    // Additional position offset set when area loop is on, not even used by all collision types...
    sead::BitFlag32                 mFlag;
    sead::BitFlag32                 mCheckRevFlag;  // ^^^
    Actor*                          mOwner;
    Actor*                          mIgnoreActor;  // Force LineCross owned by this actor to ignore this ObjBgBase
    NonActorParameter               mNonActorParam;
    sead::Vector2f                  mPosOffset;
    sead::Vector2f                  mPosOffsetPrev;
    sead::Vector2f                  mRotPivotOffset;
    sead::Vector2f                  mRotPivotOffsetPrev;
    sead::Vector2f                  mTypeOffset;
    sead::Vector2f                  mTypeOffsetPrev;
    bool                            mIsInactive;    // If true, forces LineCross to ignore this ObjBgBase
    BgCollisionCat                  mCategory;
    sead::Matrix22f                 mRotMtx;
    Angle                           mAngle;
    Angle                           mAnglePrev;
    CrewList                        mCrewListFoot;    // List of BgCollision with foot sensor hitting this ObjBgBase
    CrewList                        mCrewListHead;    // List of BgCollision with head sensor hitting this ObjBgBase
    CrewList                        mCrewListWallR;   // List of BgCollision with right wall sensor hitting this ObjBgBase
    CrewList                        mCrewListWallL;   // List of BgCollision with left wall sensor hitting this ObjBgBase
    UnitType                        mUnitType;
    BgUnitCode                      mUnitCode;
    Callback                        mCallbackFoot;
    Callback                        mCallbackHead;
    CallbackWall                    mCallbackWall;
    CheckRev                        mCheckRevFoot;
    CheckRev                        mCheckRevHead;
    CheckRevWall                    mCheckRevWall;
    DrcTouchCallBack*               mDrcTouchCallback;
    u32                             _154;
};
static_assert(sizeof(ObjBgBase) == 0x158, "ObjBgBase size mismatch");
