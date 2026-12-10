#pragma once

#include <game/GameInfo.h>

#include <framework/seadCalculateTask.h>
#include <framework/seadTaskMgr.h>

class GameSceneBase;

/*
CourseTask::setInstance_(sead::TaskBase*) //! TODO: needs srcsymrip update
CourseTask::onHalt_(char const*)
CourseTask::prepareDestory()
CourseTask::prepare()
CourseTask::prepareImpl_()
CourseTask::changePlayerTottenCourseIn_()
CourseTask::setStarCoinInfo(int, int)
CourseTask::createLayoutInstance()
CourseTask::calcCoinEditAreaNum_()
CourseTask::enter()
CourseTask::drawDebug(agl::lyr::RenderInfo const&) const
CourseTask::draw2D(agl::lyr::RenderInfo const&) const
CourseTask::initMonitorFukidashi()
CourseTask::nextSceneSetup()
CourseTask::isGoToEnding()
CourseTask::cntStarCoinShortPlay()
CourseTask::addTimeCountShortPlay()
sead::TaskBase* sead::TTaskFactory<ChallengeSelectScene>(sead::TaskConstructArg const&)
CourseTask::otehonSetup()
CourseTask::calc()
CourseTask::returnPlayerTottenCourseIn_()
CourseTask::isPause() const
CourseTask::exit()
CourseTask::incCoin(int, int)
CourseTask::incRest(int)
CourseTask::getRest(int) const
CourseTask::incRestShortPlay(int)
CourseTask::decRestShortPlay(int)
CourseTask::getRestShortPlay() const
CourseTask::addScore(int, int)
CourseTask::setTimeUpDisplay()
CourseTask::setCourseClear()
CourseTask::setShadowStartMessage()
CourseTask::endShadowStartMessage()
CourseTask::setShadowFailMessage()
CourseTask::endShadowFailMessage()
CourseTask::setShadowClearMessage()
CourseTask::endShadowClearMessage()
CourseTask::startShortPlayResult()
CourseTask::startShortPlayMVP()
CourseTask::startShortPlayTime(int)
CourseTask::isEndShortPlayTime()
CourseTask::isEndShortPlayMVP()
CourseTask::isAppearAllScore()
CourseTask::saveReplay_()
sead::FormatFixedSafeString<266>::FormatFixedSafeString(char const*, ...)
CourseTask::startSetUpBtn(int)
CourseTask::isEndSetUpBtn()
CourseTask::startTimeToScore()
CourseTask::isEndTimeToScore()
CourseTask::startRecordList(int)
CourseTask::isEndRecordList()
CourseTask::drawRecordList(agl::lyr::RenderInfo const&)
CourseTask::startNXStaffCredit(int)
CourseTask::isEndNXStaffCredit()
CourseTask::drawNXStaffCredit(agl::lyr::RenderInfo const&)
CourseTask::startBalloonGuide(int, BalloonGuide::MsgIdx)
CourseTask::setPosBalloonGuide(sead::Vector3<float> const&)
CourseTask::isEndBalloonGuide() const
CourseTask::onEndReqBalloonGuide()
CourseTask::isDispBalloonGuide() const
CourseTask::setBalloonGuideControllNo(int)
CourseTask::startStaffCreditBalloonGuide(int, BalloonGuide::MsgIdx)
CourseTask::setPosStaffCreditBalloonGuide(sead::Vector3<float> const&)
CourseTask::isEndStaffCreditBalloonGuide() const
CourseTask::onEndReqStaffCreditBalloonGuide()
CourseTask::isDispStaffCreditBalloonGuide() const
CourseTask::setStaffCreditBalloonGuideControllNo(int)
CourseTask::startSpeedUp(bool)
CourseTask::setDispHUD(bool)
CourseTask::saveStaffCreditHighScore()
CourseTask::isDispTimeUp()
CourseTask::isNormalGameCourse() const
*/

// vtbl Address: 0x100B734C
class CourseTask : public sead::CalculateTask
{
    // setInstance_()                               Address: 0x024BCA80
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D15F0
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024BC924
    SEAD_TASK_SINGLETON_DISPOSER(CourseTask)

public:
    static GameInfo& getActiveGameData()
    { 
        return
            (instance() != nullptr)
                ? *instance()->getGameData()
                : PermanentGameInfo::instance()->getGameData();
    }

public:
    // Address: 0x024BCAA0
    CourseTask(const sead::TaskConstructArg& arg);
    // Address: 0x024BC950
    ~CourseTask() override;

    // Address: 0x024C01DC
    void setChallengeClear();
    // Address: 0x024C01F4
    void setChallengeFailure();

    /**
     * @brief Activates the bonus time animation and adds the amount to the clock when it's done.
     * @param player_id Which player's location to display the animation from.
     * @par Address: 0x024C0D20
     */
    void startBonusTime(s32 player_id);

    GameSceneBase* getGamescene()
    {
        return mGamescene;
    }

    // Address: 0x024C0D6C
    bool isBonusTimeDemo();

    GameInfo* getGameData()
    {
        return &mGameInfo;
    }

    const GameInfo* getGameData() const
    {
        return &mGameInfo;
    }

    PlayerInfo* getPlayerInfo(s32 index)
    {
        return &mGameInfo.getPlayerInfo(index);
    }

    const PlayerInfo* getPlayerInfo(s32 index) const
    {
        return &mGameInfo.getPlayerInfo(index);
    }

    GameMode::Mode getGameMode() const
    {
        return mGameInfo.getGameMode().getMode();
    }

    bool isMiniGame() const
    {
        return mGameInfo.getGameMode().isWithMiiMode();
    }

    void incEnemyDown(s32 player_no)
    {
        getPlayerInfo(player_no)->enemy_down_cnt++;
    }

    u32 getExeFrame() const
    {
        return mExeFrame;
    }

protected:
    bool            mCourseRestart;
    GameSceneBase*  mGamescene;
    u32             _d0[(0x124 - 0xD0) / sizeof(u32)];
    GameInfo        mGameInfo;
    u32             _308[(0x44C - 0x308) / sizeof(u32)];
    u32             mExeFrame;
    u32             _450[(0x5A4 - 0x450) / sizeof(u32)];
};
static_assert(sizeof(CourseTask) == 0x5A4, "CourseTask size mismatch");
