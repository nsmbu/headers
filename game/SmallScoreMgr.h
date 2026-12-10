#pragma once

#include <heap/seadDisposer.h>
#include <math/seadVector.h>

/*
SmallScoreMgr::create()
SmallScoreMgr::execute()
SmallScoreMgr::draw(agl::lyr::RenderInfo const&)
SmallScoreMgr::getKinomiScore(SmallScore*, UniqueID)
SmallScoreMgr::deleteOtherChampScore(SmallScore*, int)
SmallScoreMgr::CreateSmallScoreCoinBattleBonus(sead::Vector3<float> const&, SmallScoreMgr::SmallScoreType, int, bool, int)
SmallScoreMgr::GoalScoreposMove_(sead::Vector3<float> const&, int const&)
SmallScoreMgr::setPlusTimePos(sead::Vector3<float> const&, SmallScoreMgr::SmallScoreType)
SmallScoreMgr::deleteClownIcon()
SmallScoreMgr::DissappearAllScore()
SmallScoreMgr::DissappearAllGoalScore()
SmallScoreMgr::DissappearNoAreaChangeScore()
*/

class SmallScoreMgr
{
    // createInstance()                             Address: 0x024CC864
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D1860
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024CD354
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D1864
    // SingletonDisposer_::vtbl                     Address: 0x100B9168
    SEAD_SINGLETON_DISPOSER(SmallScoreMgr)

public:
    enum SmallScoreType
    {
        
    };

public:
    // Address: 0x024CC774
    SmallScoreMgr();

    // Address: 0x024CCA84
    void CreateSmallScore(const sead::Vector3f& pos, SmallScoreType type, s32 player_no, bool goal_score = false, s32 = 0);

protected:
    u32 _10[(0x3B5F8 - 0x10) / sizeof(u32)];
};
static_assert(sizeof(SmallScoreMgr) == 0x3B5F8, "SmallScoreMgr size mismatch");
