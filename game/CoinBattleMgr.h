#pragma once

#include <heap/seadDisposer.h>

/*
CoinBattleMgr::setBonusScore(sead::Vector3<float> const&, CoinBattleMgr::BonusType, int)
*/

class CoinBattleMgr
{
    // createInstance()                             Address: 0x024BBE40
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D15D8
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024BBF94
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D15DC
    // SingletonDisposer_::vtbl                     Address: 0x100B6FE8
    SEAD_SINGLETON_DISPOSER(CoinBattleMgr)

public:
    enum BonusType
    {
        cBonusType_3 = 3,
        cBonusType_4 = 4,
    };

public:
    // Address: 0x024BBE14
    CoinBattleMgr();

    // Address: 0x024BBF18
    void setGoalPoleBonus(s32 num, s32 player_no);

    // Address: 0x024BBF50
    s32 getGoalPoleBonus(f32 height_from_goal_pos) const;
};
//static_assert(sizeof(CoinBattleMgr) == 0x10, "CoinBattleMgr size mismatch");
