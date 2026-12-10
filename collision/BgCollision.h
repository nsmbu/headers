#pragma once

#include <actor/UniqueID.h>
#include <collision/BgCrossStatusCheckCallBack.h>
#include <collision/LineCross.h>
#include <collision/BgCollisionCat.h>
#include <collision/BgUnitCode.h>
#include <collision/ObjBgBase.h>
#include <map/WaterType.h>
#include <system/LineNodeMgr.h>
#include <utility/Angle.h>
#include <utility/Bitfield.h>
#include <utility/Direction.h>

#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <math/seadBoundBox.h>
#include <prim/seadMemUtil.h>
#include <prim/seadRuntimeTypeInfo.h>

class   Actor;
struct  AirWaterFaceInfo;
class   ObjBgBase;

class CrossInfo
{
public:
    // Address: 0x0218A4D0
    CrossInfo();

    // Address: 0x0218A5B4
    void clear();

    // Address: 0x0218A608
    ObjBgBase* getObjBgPtr() const;
    // Address: 0x0218A658
    void setObjBgPtr(ObjBgBase*);

protected:
    u8              _0;
    u8              _1;
    u8              _2;
    u8              _3;
    u32             _4;
    Angle           mAngle;
    sead::Vector2f  _c;
    sead::Vector2f  _14;
    UniqueID        mActorUniqueID;
    ObjBgBase*      mOwner;
  //u32             _24[4 / sizeof(u32)];   // Alignment???
    BgUnitCode       mUnitCode;
    f32             _30;
    Angle           _34;
};
static_assert(sizeof(CrossInfo) == 0x38, "CrossInfo size mismatch");

struct BgCollisionData
{
    f32 p1;             // Typically -> Horizontal sensors: Left edge of sensor. Vertical sensors: Bottom edge of sensor. Player vine sensor: Top edge of sensor.
    f32 p2;             // Typically -> Horizontal sensors: Right edge of sensor. Vertical sensors: Top edge of sensor. Player vine sensor: Bottom edge of sensor.
    f32 center_offset;  // Typically -> Horizontal sensors: Vertical offset from actor position to sensor center. Vertical sensors & Player vine sensor: Horizontal offset from actor position to sensor center.

    // Address: 0x02191C74
    bool getX1X2OfsFromCenterH(f32* side1, f32* side2);
    // Address: Deleted
    bool getY1Y2OfsFromCenterV(f32* side1, f32* side2);
    // Address: 0x02191C4C
    bool getCenterH(sead::Vector2f* out);
    // Address: 0x02191CCC
    bool getCenterV(sead::Vector2f* out);
};
static_assert(sizeof(BgCollisionData) == 0xC, "BgCollisionData size mismatch");

/*
Address: 0x
BgCollision::WaterInfo::WaterInfo(const BgUnitCode&)

Address: 0x
BgCollision::WaterInfo::WaterInfo(const BgUnitCode&)

Address: 0x
BgCollision::WaterInfo::cnvFromUtCode_(const BgUnitCode&) const


Address: 0x
BgCollision::calcDataOfsRangeBox_()

Address: 0x
BgCollision::calcRangeBox_()

Address: 0x0218AC08
BgCollision::getFootCrossInfoPtr() const

Address: 0x0218AC70
BgCollision::getHeadCrossInfoPtr() const

Address: 0x0218ACE0
BgCollision::getWallCrossInfoPtr(Dir) const

Address: 0x
BgCollision::getOldFootObjBgPtr_() const

Address: 0x
BgCollision::getOldFootCrossInfoPtr() const

Address: 0x
BgCollision::getOldGroundAngle() const

Address: 0x
BgCollision::getOldCeilingAngle_() const

Address: 0x
BgCollision::getOldHeadCrossInfoPtr() const

Address: 0x
BgCollision::getMoveCeilingAngle(Dir) const

Address: 0x0218B2A8
BgCollision::updateBgCollisionData_()

Address: 0x0218BA08
BgCollision::checkUnderFoot()

Address: 0x0218BDC8
BgCollision::settingFootResultFlag_()

Address: 0x0218C18C
BgCollision::reviseFoot_()

Address: 0x0218C224
BgCollision::settingHeadResultFlag_()

Address: 
BgCollision::reviseHead_()

Address: 0x0218C414
BgCollision::setTrueWallData_(Dir)

Address: 0x0218CCF8
BgCollision::settingWallResultFlag_(Dir)

Address: 0x0218CEFC
BgCollision::reviseWallX_(Dir, Dir, f32)

Address: 0x0218D4B8
BgCollision::grovelShape_(const sead::Vector2f&)

Address: 0x
BgCollision::bgCheckDirObjBg_(sead::UnsafeArray<CrossInfo, 6>*, Dir)

Address: 0x
BgCollision::getTrueBgCollisionDataPtr(Dir) const

Address: 0x0218B078
BgCollision::getBgCheckLinePos(sead::Vector2<f32>*, sead::Vector2<f32>*, sead::Vector2<f32>*, BgCollisionData const*, BgCollisionData const*, Dir) const

Address: 0x0218E75C
BgCollision::getCrossInfoPtr(Dir) const

Address: 0x
BgCollision::getOldWallCrossInfoPtr(Dir) const

Address: 0x
BgCollision::getOldCrossInfoPtr(Dir) const

Address: 0x0218E784
BgCollision::checkEnableHitCommon(const ObjBgBase&) const

Address: 0x0218EA78
BgCollision::checkEnableBreak(const ObjBgBase&, Dir) const

Address: 0x0218EE34 //! idk, missing a function call...
BgCollision::checkEnableRevise(const ObjBgBase&, Dir) const

Address: 0x
BgCollision::checkManyPoint_(f32*, f32, f32)

Address:  0x0218BD80 //! i think this is wrong, its just an instance of it getting inlined
BgCollision::checkDamage_(const BgUnitCode&, Dir)

Address: 0x
BgCollision::checkBgCheckAngleDir(const ObjBgBase*, Angle const&, u8)

*/

// vtbl Address: 0x10041364
class BgCollision
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: Deleted
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: Deleted
    SEAD_RTTI_BASE(BgCollision)

public:
    /**
     * @brief Defines the classification of terrain slope angles.
     * @note "Saka" (坂) translates to "slope" in Japanese.
     */
    enum SakaType
    {
        cSakaType_None      = 0,    ///< Slope angle (abs): [0 deg, 7.0175 deg)
        cSakaType_Gentle,           ///< Slope angle (abs): [7.0175 deg, 20.3165 deg)
        cSakaType_Moderate,         ///< Slope angle (abs): [20.3165 deg, 35.7990 deg)
        cSakaType_Steep,            ///< Slope angle (abs): [35.7990 deg, 54.2010 deg)
        cSakaType_VerySteep,        ///< Slope angle (abs): >= 54.2010 deg
        cSakaType_Num
    };
    static_assert(sizeof(SakaType) == 4);
    static_assert(cSakaType_Num == 5);

    /**
     * @brief Defines the classification of terrain slope incline directions.
     * @note "Saka" (坂) translates to "slope" in Japanese.
     */
    enum SakaDir
    {
        cSakaDir_Right = 0,
        cSakaDir_Left
    };

    enum HitDirBit
    {
        cHitDirBit_Right = 0,
        cHitDirBit_Left,
        cHitDirBit_Up,
        cHitDirBit_Down,

        cHitDirBit_BoostBlock_Right,
        cHitDirBit_BoostBlock_Left,
        cHitDirBit_BoostBlock_Up,
        cHitDirBit_BoostBlock_Down
    };

    struct AirWaterFaceInfo
    {
        bool            is_hit;
        sead::Vector2f  hit_pos;
        s32             hit_angle;
    };
    static_assert(sizeof(AirWaterFaceInfo) == 0x10, "BgCollision::AirWaterFaceInfo size mismatch");

public:
    class Output : public Bitfield<32>
    {
    public:
        enum Bit
        {
            cBit_OnGround       =  0,
            cBit_OnSlope        =  1,
            cBit_OnRide         =  2,   // If CrossInfo._3 is set and is standing
            cBit_OnTrampoline   =  3,
            cBit_OnHalf         =  4,   // If standing on surface with BgUnitCode::cHitType_Half
            cBit_Unk5           =  5,
            cBit_Unk6           =  6,
            cBit_OnHorzPipe     =  7,
            cBit_OnQuicksand    =  8,   // If standing on quicksand
            cBit_Unk9           =  9,
            cBit_HeadCollision  = 10,
            cBit_Unk13          = 13,   // If CrossInfo._3 is set and is hitting head
            cBit_Unk14          = 14,
            cBit_Unk15          = 15,
            cBit_InQuicksand    = 16,   // If fully submerged in quicksand (more specifically, head is hitting quicksand)
            cBit_Unk17          = 17,
            cBit_WallRCollision = 18,
            cBit_WallLCollision = 19,
            cBit_CarryRelatedR  = 20,
            cBit_CarryRelatedL  = 21,
            cBit_Unk22          = 22,   // Right Wall related
            cBit_Unk23          = 23,   // Left Wall related
            cBit_Unk24          = 24,
            cBit_Unk26          = 26,
            cBit_Unk27          = 27,
            cBit_Unk28          = 28,   // Right Wall related
            cBit_Unk29          = 29,   // Left Wall related
            cBit_Unk30          = 30,
            cBit_Unk31          = 31
        };

    public:
        bool checkFoot()        const { return isOnBit(cBit_OnGround); }
        bool checkHead()        const { return isOnBit(cBit_HeadCollision); }
        bool checkRightWall()   const { return isOnBit(cBit_WallRCollision); }
        bool checkLeftWall()    const { return isOnBit(cBit_WallLCollision); }

        bool checkWall(u8 direction) const
        {
            switch (direction)
            {
            case cDir_Right:   return checkRightWall();
            case cDir_Left:    return checkLeftWall();
            default:                return false;
            }
        }

        bool checkRide() const
        {
            return isOnBit(cBit_OnRide);
        }

        bool isOnQuicksand() const
        {
            return isOnBit(cBit_OnQuicksand);
        }

        bool isInQuicksand() const
        {
            return isOnBit(cBit_InQuicksand);
        }

        bool isQuicksand() const
        {
            return isOnQuicksand() || isInQuicksand();
        }

        bool checkHeadEx() const
        {
            return checkHead() && !isInQuicksand();
        }

        bool checkRightWallEx() const
        {
            return (checkRightWall() || isOnBit(cBit_Unk22)) && !isOnBit(cBit_Unk28);
        }

        bool checkLeftWallEx() const
        {
            return (checkLeftWall() || isOnBit(cBit_Unk23)) && !isOnBit(cBit_Unk29);
        }

        bool checkWallEx(Dir direction) const
        {
            return (isOnBit(cBit_WallRCollision + direction) || isOnBit(cBit_Unk22 + direction)) && !isOnBit(cBit_Unk28 + direction);
        }

        bool isOnTrampoline() const
        {
            return isOnBit(cBit_OnTrampoline);
        }

        void setFoot()
        {
            setBit(cBit_OnGround);
        }
    };
    static_assert(sizeof(Output) == 4);

    class BgCollisionFlag : public Bitfield<64>
    {
    public:
        enum Bit
        {
            cBit_0  =  0,
            cBit_1,

            cBit_3  =  3,
            cBit_4,
            cBit_5,
            cBit_6,

            cBit_8  =  8,
            cBit_9,
            cBit_10,

            cBit_13 = 13,
            cBit_14,
            cBit_15,
            cBit_16,
            cBit_17,
            cBit_18,

            cBit_21 = 21,
            cBit_22,
            cBit_23,
            cBit_24,

            cBit_26 = 26,
            cBit_27,
            cBit_28,

            cBit_Inactive = 30,

            cBit_36 = 36,
            
            cBit_38 = 38,
            
            cBit_43 = 43,

            cBit_46 = 46,
            cBit_BreakBlocks,   ///< Destroys brick and question blocks

            cBit_50 = 50,
            cBit_51,
            cBit_52,

            cBit_54 = 54,
            cBit_55,
            cBit_56
        };
    };
    static_assert(sizeof(BgCollisionFlag) == 8);

public:
    typedef sead::UnsafeArray<BgCollisionData, cDir_Num > CollisionDataArray;
    typedef sead::UnsafeArray<bool,   cDir_Num > CollisionDataBoolArray;
    typedef sead::UnsafeArray<BgCollisionData, cDir_NumX> WallCollisionDataArray;
    typedef sead::UnsafeArray<bool,   cDir_NumX> WallCollisionDataBoolArray;

    typedef sead::UnsafeArray<BgCollisionFlag, cDir_Num> CollisionDataFlagArray;

    typedef sead::UnsafeArray<BgCollisionCat, cDir_Num> CollisionDataBgCollisionCatArray;

    typedef sead::UnsafeArray<CrossInfo, cBgCollisionCat_Num> BgCheckResultArray;
    typedef sead::UnsafeArray<BgCheckResultArray, cDir_Num> CollisionDataBgCheckResultArray;

    typedef sead::UnsafeArray<BgUnitCode, cDir_Num> CollisionDataHitBgUnitCodeArray;

public:
    // Address: 0x0218A6EC
    BgCollision();
    // Address: 0x0218ADFC
    virtual ~BgCollision();

    // Address: 0x0218D954
    virtual void check();
    // Address: 0x0218E060
    virtual void clear();
    // Address: 0x0218E180
    virtual void updateOldInfo();
    virtual Actor* getActorPtrFromPosY(f32 bg_collision_pos_y) const = 0;
    virtual Actor* getHitActorPtr(const ObjBgBase* bg_collision, Dir direction) const = 0;
    virtual s8* getPlrNoPtr(f32) const = 0;

protected:
    // Address: 0x0219070C
    virtual void createObjBgListForBgCheckList_();
    // Address: 0x02190C14
    virtual void checkFoot_();
    // Address: 0x02191054
    virtual void checkHead_();
    // Address: 0x02191494
    virtual void checkWall_(Dir direction);

public:
    /**
     * @brief Initialize the checker with the owner and sensors.
     * @param owner The actor which the sensors belong to and will follow.
     * @param foot The sensor to go below and check for floor collision, or @c nullptr if skipping this sensor.
     * @param head The sensor to go above and check for ceiling collision, or @c nullptr if skipping this sensor.
     * @param wall The sensor to go on either side and check for wall collision, or @c nullptr if skipping this sensor.
     * @par Address: 0x0218AF6C
     */
    void initialize(Actor* owner, const BgCollisionData* foot, const BgCollisionData* head, const BgCollisionData* wall);

    Actor* getOwner() const
    {
        return mOwner;
    }

    template <typename T>
    T* getOwner() const
    {
        return sead::DynamicCast<T>(mOwner);
    }

    // Address: 0x0218AEFC
    void setBgCheckData(const BgCollisionData* sensor, Dir direction);
    // Address: 0x0218CE74
    const BgCollisionData* getBgCheckData(Dir direction) const;

    void setBgCheckDataFoot(const BgCollisionData* foot)
    {
        setBgCheckData(foot, cDir_Down);
    }

    void setBgCheckDataHead(const BgCollisionData* head)
    {
        setBgCheckData(head, cDir_Up);
    }

    void setBgCheckDataWall(const BgCollisionData* wall_r)
    {
        setBgCheckData(wall_r, cDir_Right);
        if (wall_r != nullptr)
        {
            BgCollisionData wall_l = *wall_r;
            wall_l.center_offset *= -1.0f;
            setBgCheckData(&wall_l, cDir_Left);
        }
        else
        {
            setBgCheckData(nullptr, cDir_Left);
        }
    }

    bool isCollisionData1Set(Dir direction) const
    {
        return mIsCollisionData1Set[direction];
    }

    bool isCollisionData1Null(Dir direction) const
    {
        return mIsCollisionData1Null[direction];
    }

    bool isCollisionData2Set(Dir direction) const
    {
        return mIsCollisionData2Set[direction];
    }

    const CollisionDataArray& getCollisionDataArray1() const
    {
        return mCollisionData1;
    }

    const CollisionDataArray& getCollisionDataArray2() const
    {
        return mCollisionData2;
    }

    BgCollisionData* getCollisionData1(Dir direction)
    {
        return &(mCollisionData1[direction]);
    }

    const BgCollisionData* getCollisionData1(Dir direction) const
    {
        return &(mCollisionData1[direction]);
    }

    BgCollisionData* getCollisionData2(Dir direction)
    {
        return &(mCollisionData2[direction]);
    }

    const BgCollisionData* getCollisionData2(Dir direction) const
    {
        return &(mCollisionData2[direction]);
    }

    const BgCollisionData* getCollisionDataEffective(Dir direction) const
    {
        if (isCollisionData1Set(direction))
        {
            if (!isCollisionData1Null(direction))
                return getCollisionData1(direction);
        }
        else if (isCollisionData2Set(direction))
        {
            return getCollisionData2(direction);
        }
        return nullptr;
    }

    BgCollisionFlag& getCollisionDataFlag(Dir direction)
    {
        return mCollisionDataFlag[direction];
    }

    const BgCollisionFlag& getCollisionDataFlag(Dir direction) const
    {
        return mCollisionDataFlag[direction];
    }

    Actor* getIgnoreActor() const
    {
        return mIgnoreActor;
    }

    void setIgnoreActor(Actor* actor)
    {
        mIgnoreActor = actor;
    }

    const ObjBgBase::NonActorParameter& getNonActorParam() const { return mNonActorParam; }

    Output& getOutput() { return mOutput; }
    const Output& getOutput() const { return mOutput; }

    bool checkFoot() const
    {
        return getOutput().checkFoot();
    }

    bool checkHead() const
    {
        return getOutput().checkHeadEx();
    }

    bool checkWall(Dir direction) const
    {
        return getOutput().checkWallEx(direction);
    }

    bool checkRide() const
    {
        return getOutput().checkRide();
    }

    bool isQuicksand() const
    {
        return getOutput().isQuicksand();
    }

    bool isOnTrampoline() const
    {
        return getOutput().isOnTrampoline();
    }

    const sead::Vector2f& getBgSpeed() const
    {
        return mBgSpeed;
    }

    bool isHit(u8 hit_dir_flag) const
    {
        return mHitDirectionFlag & hit_dir_flag;
    }

    // Address: 0x0218AC38
    ObjBgBase* getFootObjBgPtr() const;
    // Address: 0x0218ACA8
    ObjBgBase* getHeadObjBgPtr() const;
    // Address: 0x0218AD6C
    ObjBgBase* getWallObjBgPtr(Dir direction) const;

    const BgUnitCode& getBgCheckUnit(Dir direction) const
    {
        return mBgCheckUnit[direction];
    }

    const BgUnitCode& getBgCheckUnitPrev(Dir direction) const
    {
        return mBgCheckUnitPrev[direction];
    }

    /**
     * @brief Angle of the slope surface tangent (only values between -90 deg and 90 deg make sense)
     * @par Address: 0x0218B214
     */
    Angle getGroundAngle() const;
    // Address: 0x0218B254
    Angle getCeilingAngle() const;

    // Address: 0x0218BCA8
    SakaType getSakaAngleType(Angle saka_base_angle) const;

    /**
     * @brief Whether the ground is a slope.
     * @note "Saka" (坂) translates to "slope" in Japanese.
     */
    bool isSaka()
    {
        return getSakaAngleType(getGroundAngle());
    }

    /**
     * @brief Returns the downhill direction along the slope surface, left if the slope descends leftwards, right if the slope descends rightwards.
     * @note "Saka" (坂) translates to "slope" in Japanese.
     * @par Address: 0x0218E234
     */
    SakaDir getSakaDir() const;

    /**
     * @brief Slope tangent angle signed in the move direction: + => moving uphill, - => moving downhill
     * @par Address: 0x0218E260
     */
    Angle getMoveGroundAngle(Dir dir) const;
    // Address: 0x0218E28C
    Angle getCeilingAngle(Dir dir) const;
    // Address: 0x0218E2B8
    Angle getWallAngle(Dir dir) const;

    // Address: 0x0218E48C
    bool checkBombBreak(const sead::Vector2f& top_left, const sead::Vector2f& bottom_right);

    LineCross& getBgCheck()
    {
        return mBgCheck;
    }

    const LineCross& getBgCheck() const
    {
        return mBgCheck;
    }

    // Address: 0x0218B90C
    void initializeLineCross();

    // Address: 0x0218EF0C
    bool checkWaterBigWaveCommon(f32*, const sead::Vector3f&);

    // Address: 0x0218E1FC
    void pressRequest(const BgUnitCode&, Dir);

    // Address: 0x0218E81C
    bool checkEnableHitStatus(const ObjBgBase&, Dir) const;

    // Address: 0x0218E2FC
    bool checkWireNet(const sead::Vector2f&, u8) const;

    // Address: 0x0218EC0C
    bool checkBreakThrough(const ObjBgBase&, Dir) const;

    // TODO: check these return types:

    // Address: 0x0218F0C0
    static WaterType checkWater(f32* surface_pos_y, const sead::Vector3f& pos, u8 layer);
    // Address: 0x0218F72C
    static WaterType checkWater(f32* surface_pos_y, AirWaterFaceInfo* hit_result, const sead::Vector3f& pos, u8 layer);
    // Address: 0x0219047C
    static WaterType checkPointWater(const sead::Vector3f& pos, u8 layer);

    // Address: 0x021905c8
    static u32 checkWaterDepth(f32 x, f32 y, u8 layer);

protected:
    typedef LineNodeMgr<BgCollision> List;

    LineCross                               mBgCheck;
    BgCrossStatusCheckCallBack              mBgHitCheckCallback;
    sead::FixedPtrArray<ObjBgBase, 512>     _54;
    List::Node                              mListNodeFoot;
    List::Node                              mListNodeHead;
    List::Node                              mListNodeWallR;
    List::Node                              mListNodeWallL;
    Actor*                                  mOwner;
    Actor*                                  mIgnoreActor;           ///< Force mBgCheck to ignore ObjBgBase owned by this actor
    ObjBgBase::NonActorParameter            mNonActorParam;
    Output                                  mOutput;
    Output                                  mOutputPrev;
    sead::BoundBox2f                        _8b4;
    sead::BoundBox2f                        _8c4;
    sead::BoundBox2f                        _8d4;
    sead::BoundBox2f                        _8e4;
    sead::BoundBox2f                        _8f4;
    sead::Vector2f                          mBgSpeed;
    f32                                     _90c;
    u32                                     _910;
    u8                                      mHitDirectionFlag;      ///< lower 4 bits: normal, upper 4 bits: boost block
    bool                                    mIsInitialized;
    bool                                    _916;
    bool                                    _917;
    bool                                    _918;
    CollisionDataBoolArray                  mIsCollisionData1Set;
    CollisionDataBoolArray                  mIsCollisionData1Null;
    CollisionDataBoolArray                  mIsCollisionData2Set;
    CollisionDataArray                      mCollisionData1;
    CollisionDataArray                      mCollisionData2;
    CollisionDataArray                      mCollisionData3;
    WallCollisionDataArray                  mCollisionData4;
    WallCollisionDataBoolArray              mIsCollisionData4Set;
    WallCollisionDataBoolArray              mIsCollisionData4SetPrev;
    CollisionDataFlagArray                  mCollisionDataFlag;
    CollisionDataBgCollisionCatArray        mBgCheckResultIdx;
    CollisionDataBgCollisionCatArray        mBgCheckResultIdxPrev;
  //u32                                     _a14[4 / sizeof(u32)];  // Alignment???
    CollisionDataBgCheckResultArray         mBgCheckResult;
    CollisionDataBgCheckResultArray         mBgCheckResultPrev;
    CollisionDataHitBgUnitCodeArray         mBgCheckUnit;
    CollisionDataHitBgUnitCodeArray         mBgCheckUnitPrev;
    u32                                     _14d8;
};
static_assert(sizeof(BgCollision) == 0x14E0, "BgCollision size mismatch");
