#pragma once

#include <utility/Angle.h>

#include <math/seadVector.h>

/*
RailTrace::getRailInfoPtr(unsigned char)
RailTrace::getRailLength(RailInfo*)
RailTrace::getRailLength(RailInfo*, unsigned char)
RailTrace::getPointLength(RailInfo*, unsigned char)
RailTrace::getNearPoint(RailInfo*, sead::Vector3<float>*)
RailTrace::getOffsetPoint(unsigned short) const
*/

struct RailData;

class RailTrace
{
public:
    enum MoveDir
    {
        
    };

public:
    // Address: 0x02977B14
    bool initialize(sead::Vector3f*, sead::Vector3f*, f32*, s32, u32, MoveDir);
    // Address: 0x02977844
    void calcRailAngle();
    // Address: 0x02977CC4
    bool execute();
    // Address: 0x02977C84
    bool checkArrive() const;
    // Address: 0x029777E0
    void calcTargetPos();
    // Address: 0x029779E0
    void calcSpeed();
    // Address: 0x0297773C
    bool calcNextPoint();

protected:
    RailData* mData; ///< Nodes
    sead::Vector3f* mPos;
    sead::Vector3f* mSpeed;
    f32* mSpeedF;
    sead::Vector2f mTargetPos;
    Angle mNextMovementDir;
    u16 mNodeCnt;
    u16 mCurNode;
    u16 mNextNode;
    s16 mRemainingDelay;
    u16 mRailInfoFlags; ///< Flags for the entire rail
    u16 mRailDataFlags; ///< Flags for the individual node
    bool mInvalid;
    u8 mDir;
    s16 mDelay;
};
//static_assert(sizeof(RailTrace) == 0x2C, "RailTrace size mismatch");
