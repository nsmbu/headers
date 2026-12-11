#pragma once

#include <actor/ActorBase.h>
#include <actor/UniqueID.h>
#include <state/MStateMgr.h>
#include <utility/Angle.h>
#include <utility/Direction.h>

#include <math/seadVector.h>

/*
ParentLookMgr::ParentLookMgr()
ParentLookMgr::ParentLookMgr()
ParentLookMgr::initializeState_WaitSearchID()
ParentLookMgr::executeState_WaitSearchID()
ParentLookMgr::finalizeState_WaitSearchID()
ParentLookMgr::initializeState_ParentLookMove()
ParentLookMgr::executeState_ParentLookMove()
ParentLookMgr::finalizeState_ParentLookMove()
ParentLookMgr::getSearchTypeBit(unsigned int)
ParentLookMgr::parameterSet(sead::Vector3<float> const*, unsigned int, unsigned char)
ParentLookMgr::parentSearch()
ParentLookMgr::parameterSetCenterEntry(ParentLookMgr::CenterEntryInfo*)
ParentLookMgr::parameterSetCenter(sead::Vector3<float> const*, unsigned int, unsigned char, sead::Vector3<float> const&, unsigned char, unsigned char, unsigned char, int)
ParentLookMgr::parameterSetVolt(sead::Vector3<float> const*, unsigned int, unsigned char, int, int)
ParentLookMgr::parameterSetRotateAppear(sead::Vector3<float> const*, unsigned int, unsigned char, sead::Vector3<float> const&, int)
ParentLookMgr::parameterSetRotateFloor(sead::Vector3<float> const*, unsigned int, unsigned char, float, Angle)
ParentLookMgr::execute()
ParentLookMgr::searchCenterParent()
ParentLookMgr::initialCenterParent(Actor*)
ParentLookMgr::searchVoltParent()
ParentLookMgr::searchRailParent()
ParentLookMgr::initialRailParent(Actor*)
ParentLookMgr::searchObjPolParent()
ParentLookMgr::initialObjPolParent(Actor*)
ParentLookMgr::searchWaterMoveParent()
ParentLookMgr::initialWaterMoveParent(Actor*)
ParentLookMgr::searchSpinliftParent()
ParentLookMgr::initialSpinLiftMoveParent(Actor*)
ParentLookMgr::searchSpinliftSyncParent()
ParentLookMgr::initialSpinLiftSyncMoveParent(Actor*)
ParentLookMgr::searchAngleBoardParent()
ParentLookMgr::initialRotateAppearParent(ParentTagControl*)
ParentLookMgr::searchRotateFloor()
ParentLookMgr::initialRotateFloorParent(Actor*)
ParentLookMgr::searchKinokoLift()
ParentLookMgr::initialKinokoLiftParent(Actor*)
ParentLookMgr::setCenterAngleInitSet(sead::Vector2<float>&, Angle)
ParentLookMgr::centerUniqueTypeRotMove(Actor*)
ParentLookMgr::moveCenterParent()
ParentLookMgr::moveVoltParent()
ParentLookMgr::moveRailParent()
ParentLookMgr::moveObjPolParent()
ParentLookMgr::moveWaterMoveParent()
ParentLookMgr::moveSpinLiftMoveParent()
ParentLookMgr::moveSpinLiftSyncMoveParent()
ParentLookMgr::moveAngleBoardParent()
ParentLookMgr::calcRotateAppear(ParentTagControl*)
ParentLookMgr::moveRotateAppearParent()
ParentLookMgr::subCoinRotateAppearParent()
ParentLookMgr::moveRotateFloorParent()
ParentLookMgr::moveKinokoLiftParent()
StateMgr<ParentLookMgr, MStateFct, StateMethod>::~StateMgr()
MStateMgr<ParentLookMgr>::~MStateMgr()
StateMgr<ParentLookMgr, MStateFct, StateMethod>::~StateMgr()
MStateFct<ParentLookMgr>::~MStateFct()
MStateFct<ParentLookMgr>::~MStateFct()
MStateFct<ParentLookMgr>::build(StateID const&)
MStateFct<ParentLookMgr>::dispose(StateIf*&)
MStateFct<ParentLookMgr>::wakeup(StateID const&)
MStateFct<ParentLookMgr>::sleep(StateIf*&)
MStateFct<ParentLookMgr>::resetState(StateIf&)
MState<ParentLookMgr>::~MState()
MState<ParentLookMgr>::getID()
MState<ParentLookMgr>::execute()
MStateID<ParentLookMgr>::~MStateID()
*/
// TODO: Make this a seperate header + add missing methods
class SearchCenters
{
public:
    enum ParentType
    {
        cParentType_CenterSwing         = 0, // 68  - Pivotal rotation (Swaying)
        cParentType_CenterRotation      = 1, // 69  - Pivotal rotation (Spinning)
        cParentType_CenterSwingRail     = 2, // 116 - Pivotal rotation (Swaying, Path-controlled)
        cParentType_CenterRotationRail  = 3, // 118 - Pivotal rotation (Spinning, Path-controlled)
    };

public:
    // Address: 0x0287A770
    bool isReturnPos(ActorBase* center_rotation, ParentType);
    // Address: 0x0287A720
    bool isStartMove(ActorBase* center_rotation, ParentType);
    // Address: 0x0287A6E0
    void rotationMove(sead::Vector3f*, Angle*, ActorBase* center_rotation, const sead::Vector2f&, Angle);
    // Address: 0x0287A4D8
    ActorBase* searchParent(ParentType, u32 movement_id); //! movement_id may or may not be u8
    
};
// SearchCenters has no members, and all of its functions have CenterRotation/ActorBase as param1 instead of SearchCenters
// How should i do this class bro
// fyi, there's more methods than just these, i just didn't get to them yet

// TODO
class ParentTagMgr {
public:
    class RotateAppear;
};

class ParentLookMgr
{
public:
    enum SearchType
    {
        cSearchType_None           = 0,
        cSearchType_CenterRotation = 1,  // Pivotal Rotation (68, 69, 116, 118)
        cSearchType_Bolt           = 2,  // Bolt (238)
        cSearchType_Rail           = 3,  // Path (100)
        cSearchType_ObjPol         = 4,  // Two Way (70)
        cSearchType_WaterMove      = 5,  // Water Bubble (Broken)       
        cSearchType_Spinlift       = 6,  // Bolt Mushroom Lift (241)
        cSearchType_SpinliftSync   = 7,  // Bolt Mushroom Lift - No Bolt (242)
        cSearchType_AngleBoard     = 8,  // Shifting Rectangle Platform (132)
        cSearchType_RotateAppear   = 9,  // Spinning (214, 484)
        cSearchType_RotateFloor    = 10, // Rolling Hill (265)
        cSearchType_KinokoLift     = 11, // Moving Mushroom (210)
    };

    enum SearchTypeBit
    {
        cSearchTypeBit_None           = 0,
        cSearchTypeBit_CenterRotation = 1 << 0,  // Pivotal Rotation (68, 69, 116, 118)
        cSearchTypeBit_Bolt           = 1 << 1,  // Bolt (238)
        cSearchTypeBit_Rail           = 1 << 2,  // Path (100)
        cSearchTypeBit_ObjPol         = 1 << 3,  // Two Way (70)
        cSearchTypeBit_WaterMove      = 1 << 4,  // Water Bubble (Broken)       
        cSearchTypeBit_Spinlift       = 1 << 5,  // Bolt Mushroom Lift (241)
        cSearchTypeBit_SpinliftSync   = 1 << 6,  // Bolt Mushroom Lift - No Bolt (242)
        cSearchTypeBit_AngleBoard     = 1 << 7,  // Shifting Rectangle Platform (132)
        cSearchTypeBit_RotateAppear   = 1 << 8,  // Spinning (214, 484)
        cSearchTypeBit_RotateFloor    = 1 << 9,  // Rolling Hill (265)
        cSearchTypeBit_KinokoLift     = 1 << 10, // Moving Mushroom (210)
    };

    struct CenterEntryInfo
    {
        sead::Vector3f  position;
        u32             search_type_bit;
        u8              movement_id;
        sead::Vector3f  pivot_center;
        bool            tilted;
        bool            _21;
        bool            upside_down;
        u32             movement_param;
        bool            gyroscopic;
    };
    static_assert(sizeof(CenterEntryInfo) == 0x2C, "ParentLookMgr::CenterEntryInfo size mismatch");

    enum AngleBoardInfo : u32
    {
        cAngleBoardInfo_FollowTop     = 0,
        cAngleBoardInfo_FollowBottom  = 1,
        cAngleBoardInfo_FollowNone    = 2,
    };

public:
    // Address: 0x02849C40
    ParentLookMgr();

    // Address: 0x0284B8C4
    void execute();

    // Address: 0x0284B91C
    void centerUniqueTypeRotMove(ActorBase* center_rotation);
    // Address: 0x0284ADA8
    void getRotationAppearData(ParentTagMgr::RotateAppear* controller);
    // Address: 0x0284A37C
    u32 getSearchTypeBit(SearchType type);
    
    // TODO: Make classes for all these controllers
    // Address: 0x0284A638
    void initialCenterParent(ActorBase* controller);
    // Address: 0x0284B028
    void initialKinokoLiftParent(ActorBase* controller);
    // Address: 0x0284ABCC
    void initialObjPolParent(ActorBase* controller);
    // Address: 0x0284AAEC
    void initialRailParent(ActorBase* controller);
    // Address: 0x0284AE08
    void initialRotateAppearParent(ActorBase* controller);
    // Address: 0x0284AEE8
    void initialRotateFloorParent(ActorBase* controller);
    // Address: 0x0284AC60
    void initialSpinLiftMoveParent(ActorBase* controller);
    // Address: 0x0284AD04
    void initialSpinLiftSyncMoveParent(ActorBase* controller);

    // Address: 0x0284CBB0
    void moveAngleBoardParent();
    // Address: 0x0284BAB0
    void moveCenterParent();
    // Address: 0x0284CF68
    void moveKinokoLiftParent();
    // Address: 0x0284C840
    void moveObjPolParent();
    // Address: 0x0284C660
    void moveRailParent();
    // Address: 0x0284CCF8
    void moveRotateAppearParent();
    // Address: 0x0284CDEC
    void moveRotateFloorParent();
    // Address: 0x0284C9E0
    void moveSpinLiftMoveParent();
    // Address: 0x0284CAC8
    void moveSpinLiftSyncMoveParent();
    // Address: 0x0284C4D4
    void moveVoltParent();
    /**
     * @note Does absolutely nothing
     * @par Address: 0x0284C980
     */
    void moveWaterMoveParent();

    /**
     * @brief Links to movement controllers with the matching movement id and type mask.
     * @warning Use parameterSetCenter or parameterSetCenterEntry when using pivotal-rotation or else it will bug out.
     * @par Address: 0x0284B6F4
     */
    void parameterSet(const sead::Vector3f& position, SearchTypeBit type_bit, u8 movement_id);
    /**
     * @brief Links to movement controllers with the matching movement id and type mask.
     * @note Cannot be used to make it gyroscopic.
     * @par Address: 0x0284B824
     */
    void parameterSetCenter(const sead::Vector3f& position, SearchTypeBit type_bit, u8 movement_id, const sead::Vector3f& pivot_center = sead::Vector3f(0.0f, 0.0f, 0.0f), bool tilted = false, bool unk_8 = false, bool upside_down = false, bool movement_param = true);
    // Address: 0x0284B7C8
    void parameterSetCenterEntry(CenterEntryInfo entry_info);
    // Address: 0x0284B88C
    void parameterSetRotateAppear(const sead::Vector3f*, SearchTypeBit type_bit, u8 movement_id, const sead::Vector3f&, u32); //! Determine which Vec3f is pointer and which is regular
    // Address: 0x0284B8B4
    void parameterSetRotateFloor(f64 hill_distance, const sead::Vector3f& position, SearchTypeBit type_bit, u8 movement_id, Angle angle);
    /**
     * @brief Sets the paramaters and links with bolt controllers, listed below are the speeds for each index. using out of bounds indeces can potentially cause problems, stick to 0-7 range.
     * * `0` = `1.0f`
     * * `1` = `1.5f`
     * * `2` = `2.0f`
     * * `3` = `3.0f`
     * * `4` = `8.0f`
     * * `5` = `0.0f`
     * * `6` = `0.0f`
     * * `7` = `0.0f`
     * * Some out-of-bounds values listed below:
     * * `11` = `0.00000000000000000000000000000000000025809164441640425f`
     * * `13` = `0.00000000000000000000000000000000000019529903423527604f`
     * * `17` = `0.00000000000000000000000000000000000025809164441640425f`
     * * `49` = `0.00000005960464477539063f`
     * * `50` = `176.0f`
     * @par Address: 0x0284B870
     */
    void parameterSetVolt(const sead::Vector3f& position, SearchTypeBit type_bit, u8 movement_id, Dir direction, u32 speed_index);

    // Address: 0x0284B318
    void parentSearch();

    // Address: 0x0284A144
    ActorBase* searchAngleBoardParent();
    // Address: 0x02849D8C
    ActorBase* searchCenterParent();
    // Address: 0x0284A2BC
    ActorBase* searchKinokoLift();
    // Address: 0x02849F10
    ActorBase* searchObjPolParent();
    // Address: 0x02849E54
    ActorBase* searchRailParent();
    // Address: 0x0284A200
    ActorBase* searchRotateFloor();
    // Address: 0x02849FCC
    ActorBase* searchSpinliftParent();
    // Address: 0x0284A088
    ActorBase* searchSpinliftSyncParent();
    // Address: 0x02849D98
    ActorBase* searchVoltParent();
 
    // Address: 0x0284A39C
    void setCenterAngleInitSet(sead::Vector2f&, Angle);

    // StateID_WaitSearchID           Address: 0x10226A40
    // initializeState_WaitSearchID   Address: 0x0284D3E8
    // executeState_WaitSearchID      Address: 0x0284D0C8
    // finalizeState_WaitSearchID     Address: 0x0284D3EC
    DECLARE_STATE_ID(SearchType, WaitSearchID)
    // StateID_ParentLookMove         Address: 0x10226A60
    // initializeState_ParentLookMove Address: 0x0284D10C
    // executeState_ParentLookMove    Address: 0x0284D118
    // finalizeState_ParentLookMove   Address: 0x0284D3F0
    DECLARE_STATE_ID(SearchType, ParentLookMove)

    const sead::Vector3f& getPosition() const
    {
        return mPosition;
    }

    UniqueID getParentActorID() const
    {
        return mParentActorID;
    }

    Angle getAngle() const
    {
        return mAngle;
    }

    u8 getMovementID() const
    {
        return mMovementId;
    }

    f32 getTwoWayDistanceMultiplier() const
    {
        return mTwoWayDistanceMultiplier;
    }

    Angle getFloorGyrationAngle() const
    {
        return mFloorGyrationAngle;
    }

    f32 getBoltSpeed() const
    {
        return mBoltSpeed;
    }

    Dir getBoltDirection() const
    {
        return mBoltDirection;
    }

    AngleBoardInfo getAngleBoardInfo() const
    {
        return mAngleBoardInfo;
    }

    bool getPivotalUpsideDown() const
    {
        return mPivotalUpsideDown;
    }

    bool getPivotalTilted() const
    {
        return mPivotalTilted;
    }

    bool getPivotalUnknown() const
    {
        return mPivotalUnknown;
    }

    bool getPivotalGyroscopic() const
    {
        return mPivotalGyroscopic;
    }

    void setAngle(Angle angle) 
    {
        mAngle = angle;
    }

    void setTwoWayDistanceMultiplier(f32 multiplier) 
    {
        mTwoWayDistanceMultiplier = multiplier;
    }

    void setFloorGyrationAngle(Angle angle) 
    {
        mFloorGyrationAngle = angle;
    }

    void setBoltSpeed(f32 speed) 
    {
        mBoltSpeed = speed;
    }

    void setBoltDirection(Dir direction) 
    {
        mBoltDirection = direction;
    }

    void setAngleBoardInfo(AngleBoardInfo info) 
    {
        mAngleBoardInfo = info;
    }

    void setPivotalUpsideDown(bool pivotal_upside_down)
    {
        mPivotalUpsideDown = pivotal_upside_down;
    }

    void setPivotalTilted(bool pivotal_tilted)
    {
        mPivotalTilted = pivotal_tilted;
    }

    void setPivotalUnknown(bool pivotal_unknown)
    {
        mPivotalUnknown = pivotal_unknown;
    }

    void setPivotalGyroscopic(bool pivotal_gyroscopic)
    {
        mPivotalGyroscopic = pivotal_gyroscopic;
    }

protected:
    sead::Vector3f   mPosition;
    sead::Vector3f   mOriginPosition;
    sead::Vector3f   mOffsetFromController;
    sead::Vector3f   mRotationCenter;
    u32              isMoving;
    u32              isMovingPrev;
    UniqueID         mParentActorID;
    u32              _3c;
    u32              isTwoWay;
    u32              isInvalid;
    u32              mTypeBit; // See SearchTypeBit
    u8               mMovementId;
    Angle            mAngle;
    u8               mPivotHasReturned;
    f32              mTwoWayDistanceMultiplier;
    u8               _5c[0x74-0x5C];
    Angle            mFloorGyrationAngle;
    u32              _78;
    u32              _7c;
    u32              _80;
    bool             mPivotalUpsideDown;
    bool             mPivotalTilted;
    bool             mPivotalUnknown;
    bool             mPivotalGyroscopic;
    u8               mPivotalBeganMovement;
    u8               mPathIsDrop;
    u32              _8c;
    Dir          mBoltDirection;
    f32              mBoltSpeed;
    AngleBoardInfo   mAngleBoardInfo;
    u32              mRotationTagIndex;
    u32              _a0;
    u32              _a4;
    u32              _a8;
    u32              _ac;
    u32              _b0;
    u32              _b4;
    u32              _b8;
    u32              mRotationGroupActive;
    SearchCenters::ParentType mPivotalParentType;
    sead::Vector3f   mHillPosition;
    f32              mHillDisplacementOffset;
    MStateMgr<ParentLookMgr> mFStateMgr;
};
static_assert(sizeof(ParentLookMgr) == 0xF8, "ParentLookMgr size mismatch");
