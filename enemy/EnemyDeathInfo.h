#pragma once

#include <math/seadVector.h>

class Enemy;
class stateID;
typedef stateID StateID;

class EnemyDeathInfo
{
public:
    struct DeathData
    {
        sead::Vector2f  speed;
        f32             max_fall_speed;
        f32             gravity;
        const StateID*  state_id;
        s8              score_type;
        u8              direction;
        s8              player_no;
    };
    static_assert(sizeof(DeathData) == 0x18, "EnemyDeathInfo::DeathData size mismatch");

public:
    /**
     * @brief { { 1.5f, 3.9f }, -4.0f, -0.24375f, nullptr, -1, 0, -1 }
     * @par Address: 0x101CE360
     */
    static DeathData cInitialDeathData;

public:
    EnemyDeathInfo()
        : mArg(cInitialDeathData)
        , mIsDead(false)
    {
    }

    bool isDead() const
    {
        return mIsDead;
    }

    // Address: 0x0232EFA0
    void setDeathInfo(const DeathData& arg);

protected:
    DeathData   mArg;
    bool        mIsDead;

    friend class Enemy;
};
static_assert(sizeof(EnemyDeathInfo) == 0x1C, "EnemyDeathInfo size mismatch");
