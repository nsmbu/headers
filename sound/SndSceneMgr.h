#pragma once

#include <sound/SndEnum.h>

#include <heap/seadDisposer.h>

// SndSceneMgr::initScene()
// SndSceneMgr::startScene()
// SndSceneMgr::setEffect()
// SndSceneMgr::setSeVolume(float, int)
// SndSceneMgr::stopSound_()
// SndSceneMgr::changeScene(ESnd_Scene)
// SndSceneMgr::switchResultState(int, int)
// SndSceneMgr::prepareGameBGM(int, bool)
// SndSceneMgr::loadSceneSnd()

// SndSceneMgr::loadSndGroup(unsigned int)
// SndSceneMgr::loadCourseSe()
// SndSceneMgr::loadUniSndGroup(char const*)
// SndSceneMgr::setFxMode(ESnd_GameFx)
// SndSceneMgr::isPreparePauseSnd()
// SndSceneMgr::switchMinigameState(ESnd_MiniState)
// SndSceneMgr::isLoadedSceneSnd()
// SndSceneMgr::setSeVolume_(float)
// SndSceneMgr::getSeVolume()
// SndSceneMgr::updateSeVolume()
// SndSceneMgr::pauseGame()
// SndSceneMgr::pauseOffGame()
// SndSceneMgr::openWindow(ESnd_Window)
// SndSceneMgr::pauseOffGameSound()
// SndSceneMgr::pauseOffGameCourseBgm()
// SndSceneMgr::pauseOffGameWithReset()

// SndSceneMgr::closeWindow()
// SndSceneMgr::muteHalf()
// SndSceneMgr::muteZero()
// SndSceneMgr::muteShipDemo()
// SndSceneMgr::muteCloudDemo()
// SndSceneMgr::muteOff()
// SndSceneMgr::openPadChangeWindow()
// SndSceneMgr::closePadChangeWindow()
// SndSceneMgr::isPauseSnd()
// SndSceneMgr::openWorldSelect()
// SndSceneMgr::closeWorldSelect()

// SndSceneMgr::checkHBMPauseOffDelay()

// SndSceneMgr::exitReset()
// SndSceneMgr::onSelectBgm()
// SndSceneMgr::offSelectBgm()
// SndSceneMgr::isInGameScene_(SndSceneMgr::ESnd_GameState)
// SndSceneMgr::isPlayableInterruptBgm_(SndSceneMgr::ESnd_GameState)
// SndSceneMgr::onGameStateBit(SndSceneMgr::ESnd_GameState)
// SndSceneMgr::setGameStateBit_(SndSceneMgr::ESnd_GameState, bool)
// SndSceneMgr::startGameStateBitBgm()
// SndSceneMgr::offGameStateBit(SndSceneMgr::ESnd_GameState)
// SndSceneMgr::startGoal(bool)
// SndSceneMgr::startMiss()

// SndSceneMgr::startStarCoinComplete(bool)
// SndSceneMgr::startBossClear(bool)

// SndSceneMgr::switchTekiCourseState(ESnd_TekiCsState)
// SndSceneMgr::onPowerImpact()
// SndSceneMgr::setDangerDistance(short)
// SndSceneMgr::pauseMove()
// SndSceneMgr::pauseOffMove()
// SndSceneMgr::loadGameBGM(int)
// SndSceneMgr::startStaffCreditHiscore()
// SndSceneMgr::disableStart(char const*)
// SndSceneMgr::pushSndGrp(char const*)
// SndSceneMgr::removeSndGrp(unsigned short)
// SndSceneMgr::enterSysErr()
// SndSceneMgr::exitSysErr()
// SndSceneMgr::exitSysErrWithReset()
// SndSceneMgr::enterSysWarn()
// SndSceneMgr::exitSysWarn()
// SndSceneMgr::exitSysWarnWithReset()
// SndSceneMgr::pauseByLoadingDelay()
// SndSceneMgr::pauseOffByLoadingDelay()
// SndSceneMgr::adjBgmStartPos()
// SndSceneMgr::startAdjBgm()
// SndSceneMgr::setBgmTrackByWorld_(ESnd_World)
// SndSceneMgr::setCourseSelectZoom(int)

class SndSceneMgr
{
public:
    enum ESnd_BossClear
    {
        cBossClear_Toride = 0,      ///< STRM_BGM_TORIDEBOSS_CREAR
        cBossClear_Shiro,           ///< STRM_BGM_SHIRO_BOSS_CLEAR
        cBossClear_Hikousen,        ///< STRM_BGM_HIKOUSENBOSS_CREAR
        cBossClear_LastBoss,        ///< STRM_BGM_LAST_BOSS_CLEAR
        cBossClear_LastBoss2,       ///< STRM_BGM_LAST_BOSS2_CLEAR
        cBossClear_LastBoss_Harp,   ///< STRM_BGM_LAST_BOSS_HARP
        cBossClear_LastBoss2_Harp,  ///< STRM_BGM_LAST_BOSS2_HARP
        cBossClear_Num
    };
    static_assert(cBossClear_Num == 7);

public:
    // Address: 0x029BFD7C
    SndSceneMgr();

    // Address: 0x029C08C4
    void switchMenuState(ESnd_MenuState);

    bool isPauseSelect() const
    {
        return mIsPauseSelect;
    }

    // Address: 0x029C1CC8
    void pauseSelect();
    // Address: 0x029C1E08
    void pauseOffSelect();

    // note: HBM = Home Button Menu

    // Address: 0x029C206C
    void enterHBM();
    // Address: 0x029C20BC
    void exitHBM();

    // Address: 0x029C21F8
    void exitHBMWithReset();

    // Address: 0x029C2830
    void moveMissFin();

    // Address: 0x029C2A80
    void startBossClear(ESnd_BossClear snd);

    // Address: 0x029BFE44
    void loadBaseSndGroup();

    // Address: 0x029BFE1C
    bool loadSceneSnd(ESnd_Scene scene);

    // createInstance()                             Address: 0x029C3418
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101E7D04
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x029C3498
    // SingletonDisposer_::sStaticDisposer          Address: 0x101E7d08
    // SingletonDisposer_::vtbl                     Address: 0x10184F14
    SEAD_SINGLETON_DISPOSER(SndSceneMgr)

protected:
    u32     _10[(0x40 - 0x10) / sizeof(u32)];
    u8      _40;
    bool    mIsPauseSelect;
    u32     _44[(0x58 - 0x44) / sizeof(u32)];
};
static_assert(sizeof(SndSceneMgr) == 0x58, "SndSceneMgr size mismatch");
