#pragma once

#include <actor/ScoreMgr.h>
#include <game/SubjectWork.h>

#include <heap/seadDisposer.h>

/*
SubjectMgr::initialize()
SubjectMgr::acmClearSubjectNum(SubjectEnum::UICategory) const
SubjectMgr::checkEnableNewSubject(unsigned int) const
SubjectMgr::acmSubjectIndex(unsigned int*, unsigned int) const
SubjectMgr::getUICountDispType() const
SubjectMgr::getUICategory() const
SubjectMgr::getCoinNumMax() const
SubjectMgr::getEnemyDamageLimit() const
SubjectMgr::getEnemyDamageNum() const
SubjectMgr::getBlewBubbleNum() const
SubjectMgr::getKilledEnemyNum() const
SubjectMgr::getRideOnEnemyNum() const
SubjectMgr::getGotStarCoinNum() const
SubjectMgr::setSubjectData(unsigned int)
SubjectMgr::setSubjectData_(HIOSubject::HIOSubjectData::tagSubjectData const&)
SubjectMgr::areaStarted()
SubjectMgr::isPassedSubject() const
SubjectMgr::setupCourseTime() const
SubjectMgr::getTimeLimit_() const
SubjectMgr::acmContinuous1upCount(unsigned int*) const
SubjectMgr::isTargetEnemy(SubjectMgr::EnemyID) const
SubjectMgr::isEnableBlockChallenge(unsigned int) const
SubjectMgr::isGoalRingPassed(unsigned int) const
SubjectMgr::isEnableToCreateLift() const
SubjectMgr::blewBubblesByChibiYoshi()
SubjectMgr::missedShell()
SubjectMgr::judgeCoinGet_()
SubjectMgr::judgeContinuous1up_()
SubjectMgr::checkEnemyErasedAllExceptNokonoko()
SubjectMgr::checkAllEnemyErasedExceptNokonoko_()
SubjectMgr::erasedJugemCloud()
SubjectMgr::missedItemStar()
SubjectMgr::pSwitchTurnedOff()
SubjectMgr::preGetUnitCoin(unsigned int)
SubjectMgr::calcAreaAllCoinNum_(unsigned int)
SubjectMgr::landOnBlockOdai()
SubjectMgr::killedTheBoss()
SubjectMgr::clearedInTime_()
SubjectMgr::landOnWaterIntermittentBoss()
SubjectMgr::rideOnEnemyDestroyedWithoutRiding()
SubjectMgr::missedEnemy(SubjectMgr::EnemyID)
SubjectMgr::playerStatusStarStart()
SubjectMgr::playerStatusStarEnded()
SubjectMgr::endContinuous1up_(SubjectWorkPerPassCheckType::Continuous1upWork::WayOf1up)
SubjectMgr::playerDamaged()
SubjectMgr::judgeKillEnemy_()
SubjectMgr::judgeGetCoinLandAfterKillAllEnemies_()
SubjectMgr::countContinuous1up(ScoreMgr::ScoreType, SubjectWorkPerPassCheckType::Continuous1upWork::WayOf1up)
SubjectMgr::gotStarCoin(unsigned int)
SubjectMgr::gotStarCoinByPlayerBody(unsigned int)
SubjectMgr::preGetCoin(unsigned int)
SubjectMgr::gotCoin(unsigned int)
SubjectMgr::incDamagedEnemyNum_()
SubjectMgr::enemyDead(SubjectMgr::EnemyID)
SubjectMgr::checkAllEnemyDeath_()
SubjectMgr::playerGoaled(unsigned int)
SubjectMgr::judgeCoinGet_(unsigned int)
SubjectMgr::judgeCoinAvoid_(unsigned int)
SubjectMgr::judgeHowFew_(unsigned int)
SubjectMgr::acmInitialEnemyNumSubjectAll_()
SubjectMgr::judgeHowMuch_(unsigned int)
SubjectMgr::acmPlayTime_() const
SubjectMgr::judgeHowMuchTime_(unsigned int)
SubjectMgr::goalRingPassed(unsigned int)
SubjectMgr::checkEnemyStep(SubjectMgr::EnemyID)
SubjectMgr::checkGoalPole1up(SubjectMgr::EnemyID)
SubjectMgr::resetData_()
SubjectMgr::subjectFailedIfCan_(bool)
SubjectMgr::judgeHowFewTime_(unsigned int)
*/

class SubjectMgr
{
    // createInstance()                             Address: 0x024CDA98
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D1874
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024D04A4
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D1878
    // SingletonDisposer_::vtbl                     Address: 0x100B927C
    SEAD_SINGLETON_DISPOSER(SubjectMgr)

public:
    enum Mode
    {
        cMode_None = 0,
        cMode_Active,
        cMode_Clear,
        cMode_Fail,
        cMode_Num
    };
    static_assert(cMode_Num == 4);

    enum PlayerEndType
    {
        cPlayerEndType_Invalid = 6
    };

    enum EnemyID
    {
        
    };

public:
    // Address: 0x024CDA48
    SubjectMgr();

    // Address: 0x024CED80
    void resetContinuous1upTread();
    // Address: 0x024CEEE0
    void resetContinuous1upShell();

    // Address: 0x024CEF28
    void resetContinuous1upOthers();

    // Address: 0x024CEF94
    void enemyDeadByBubble();

    // Address: 0x024CF4A0
    PlayerEndType getPlayerEndType() const;

    // Address: 0x024CF734
    void playerRideOnJugemsCloud();

    // Address: 0x024CF74C
    void countContinuous1up(ScoreMgr::ScoreType score, SubjectWorkPerPassCheckType::Continuous1upWork::WayOf1up one_up);

    // Address: 0x024CFAA0
    void enemyDamagedBySpin();

    // Address: 0x024CFB00
    void enemyDamaged();

    // Address: 0x024CFE14
    void enemyDead(EnemyID enemy_id);

    // Address: 0x024D03C0
    void playerMissedExceptTimeUp(u32 coin_num);

    bool isDisableAreaExit() const
    {
        return mIsDisableAreaExit;
    }

    bool isSubjectCoin() const
    {
        return mIsSubjectCoin;
    }

    bool isSkipClearWait() const
    {
        return mSkipClearWait;
    }

    bool isDisableKaniAction() const
    {
        return mIsDisableKaniAction;
    }

    bool isFumiScoreBySpinOnly() const
    {
        return mFumiScoreBySpinOnly;
    }

    Mode getMode() const
    {
        return static_cast<Mode>(mMode);
    }

protected:
    u32     _10[(0x1E54 - 0x10) / sizeof(u32)];
    bool    mIsDisableAreaExit;
    u8      _1e55[0x1E57 - 0x1E55];
    bool    mIsSubjectCoin;
    u8      _1e58[0x1E5E - 0x1E58];
    bool    mSkipClearWait;
    u8      _1e5f[0x1E68 - 0x1E5F];
    bool    mIsDisableKaniAction;
    u8      _1e69[0x1E7A - 0x1E69];
    bool    mFumiScoreBySpinOnly;
    u8      _1e7b[0x1E7F - 0x1E7B];
    u8      mMode;
    u8      _1e80[0x1E84 - 0x1E80];
};
static_assert(sizeof(SubjectMgr) == 0x1E84, "SubjectMgr size mismatch");
