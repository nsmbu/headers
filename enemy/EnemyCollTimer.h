#pragma once

#include <player/PlayerEnum.h>

#include <container/seadSafeArray.h>

class EnemyCollTimer
{
public:
    EnemyCollTimer()
    {
        mTime.fill(0);
    }

    // Address: 0x0232B188
    void execute();

    void reset(s32 player_no, u16 initial_time)
    {
        mTime[player_no] = initial_time;
    }

    u16 getTime(s32 player_no) const
    {
        return mTime[player_no];
    }

    bool isOver(s32 player_no) const
    {
        return getTime(player_no) == 0;
    }

protected:
    sead::SafeArray<u16, cPlayerNum>    mTime;
};
static_assert(sizeof(EnemyCollTimer) == 0x8, "EnemyCollTimer size mismatch");
