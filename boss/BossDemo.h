#pragma once

#include <actor/ActorState.h>
#include <sound/SndSceneMgr.h>
#include <state/MStateVirtualID.h>

// vtbl Address: 0x10005FC0
class BossDemo : public ActorState
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9F28
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9F2C
    SEAD_RTTI_OVERRIDE(BossDemo, ActorState)

public:
    // Address: 0x0202E448
    BossDemo(const ActorCreateParameter& param);
    ~BossDemo() override { }

    // Address: 0x0202E4DC
    Result create() override;
    // Address: 0x0202E578
    bool execute() override;
    // Address: 0x0202E5A0
    Result destroy() override;

    // Address: 0x0202EC74
    void setBattleResult();

    // Address: 0x0202ECB4
    bool checkStartRetry(bool);

public:
    // StateID_Ready                    Address: 0x101F0AA0
    // initializeState_Ready            Address: 0x0202E6D4
    // executeState_Ready               Address: 0x0202E754
    // finalizeState_Ready              Address: 0x0202F780
    DECLARE_STATE_VIRTUAL_ID_BASE(BossDemo, Ready)
    // StateID_BattleStartDemo          Address: 0x101F0AC4
    // initializeState_BattleStartDemo  Address: 0x0202E758
    // executeState_BattleStartDemo     Address: 0x0202E7D8
    // finalizeState_BattleStartDemo    Address: 0x0202E948
    DECLARE_STATE_VIRTUAL_ID_BASE(BossDemo, BattleStartDemo)
    // StateID_BattleIn                 Address: 0x101F0AE8
    // initializeState_BattleIn         Address: 0x0202E9B8
    // executeState_BattleIn            Address: 0x0202EAD8
    // finalizeState_BattleIn           Address: 0x0202F784
    DECLARE_STATE_VIRTUAL_ID_BASE(BossDemo, BattleIn)
    // StateID_BattleEndDemo            Address: 0x101F0B0C
    // initializeState_BattleEndDemo    Address: 0x0202EB50
    // executeState_BattleEndDemo       Address: 0x0202EE6C
    // finalizeState_BattleEndDemo      Address: 0x0202F788
    DECLARE_STATE_VIRTUAL_ID_BASE(BossDemo, BattleEndDemo)

    // Address: 0x0202F110
    virtual void startBGM();
    // Address: 0x0202F158
    virtual void stopBGM();

    void setBattleEdDemo()
    {
        mIsBattleEdDemo = true;
    }

    void setClear()
    {
        mIsClear = true;
    }

protected:
    // Address: 0x0202F78C
    virtual bool checkBattleStartDemo_()
    {
        return false;
    }

    // Address: 0x0202F794
    virtual bool checkBattleEndDemo_()
    {
        return mIsBattleEdDemo;
    }

    // Address: 0x0202F79C
    virtual bool demoScroll_()
    {
        return true;
    }

    // Address: 0x0202F7A4
    virtual Actor* bossSearch_()
    {
        return nullptr;
    }

    // Address: 0x0202F7AC
    virtual void initialize_()
    {
    }

    // Address: 0x0202F110
    virtual void startBossClearBGM_() const
    {
        SndSceneMgr::instance()->startBossClearFanfare(SndSceneMgr::cBossClear_Toride);
    }

    // Address: 0x0202E5B8
    void tryBattleStartDemo_();

    // Address: 0x0202EC80
    void startTimeToScore_();

    // Address: 0x0202EC8C
    bool isEndTimeToScore_();

    // Address: 0x0202ED24
    void setWipeCenterPos_();

    // Address: 0x0202EBF0
    bool checkPlayerAlive_();

protected:
    u8              _17c8;
    u8              _17c9;
    bool            mIsBattleEdDemo;
    u8              mIsClear;
    u32             _17cc;
    u32             mBattleEdDemoState;
    UniqueID        mBossID;
    s32             mIdleTimer;         ///< A counter value that can be used freely in executeState_BattleStDemo and/or executeState_BattleEdDemo.
    bool            _17dc;
    bool            mSkipKameckAtSt;    ///< Encountering the boss with this set to true will skip the Kamek laugh cutscene (useful when re-encountering the boss after dying mid-fight).
};
static_assert(sizeof(BossDemo) == 0x17E0, "BossDemo size mismatch");
