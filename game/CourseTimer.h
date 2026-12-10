#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadBitFlag.h>

/*
CourseTimer::execute()
CourseTimer::updateHurryState_()
CourseTimer::getMaxTimerU32() const
CourseTimer::subTimer(unsigned short)
CourseTimer::getSpendTimeU32() const
CourseTimer::getSpendTimeAsSecondF32() const
CourseTimer::getSpendTimeAsCountF32() const
*/

class CourseTimer
{
    // createInstance()                             Address: 0x024C12C4
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D15F4
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024C15C8
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D15F8
    // SingletonDisposer_::vtbl                     Address: 0x100B74B8
    SEAD_SINGLETON_DISPOSER(CourseTimer)

public:
    // Address: 0x024C1248
    CourseTimer();

    void onStopTimer(s32 player_no)
    {
        mStopTimerInfo.setBit(player_no);
    }

    void offStopTimer(s32 player_no)
    {
        mStopTimerInfo.resetBit(player_no);
    }

    void onFreezeFrame()
    {
        mFreezeTime++;
    }
    
    // Address: 0x024C14C0
    void addTimer(u16 seconds);
    
    // Address: 0x024C134C
    void courseIn(u16 seconds);

    u32 getTime() const
    {
        return mTime;
    }

    /**
     * @brief Returns the timer in seconds.
     * @par Address: 0x024C1384
     */
    u32 getTimerU32() const;

    /**
     * @brief The value which the bonus time animation is loaded with and will add to the clock when it's done.
     */
    void setBonusTime(u16 time)
    {
        mBonusTime = time;
    }

    // Address: 0x024C1344
    static u32 toUnits(u32 seconds);

    static u32 fromUnits(u32 units)
    {
        return units >> 0xC;
    }

protected:
    u32             mFreezeTime;
    u32             mTime;          // seconds << 12
    u32             mBeginTime;
    bool            mIsHurryUp;
    sead::BitFlag8  mStopTimerInfo;
    u16             mBonusTime;     ///< The value which the bonus time animation is loaded with and will add to the clock when it's done.
};
static_assert(sizeof(CourseTimer) == 0x20, "CourseTimer size mismatch");
