#pragma once

#include <heap/seadDisposer.h>

/*
SndBgmMgr::initBgm()
SndBgmMgr::calc()
SndBgmMgr::adjustBgmTrigger_()
SndBgmMgr::changeBgmWait()
SndBgmMgr::changeBgmSpeed_()
SndBgmMgr::fadeSequenceBgmTrack_()
SndBgmMgr::bgmDelayStart_()
SndBgmMgr::startPreparedBGM(int)
SndBgmMgr::resetBgmParam()
SndBgmMgr::getBgmID(int)
SndBgmMgr::getControlBgmID(int)
SndBgmMgr::resetBgmHurryUpCancelFlag()
SndBgmMgr::getBgmGroup(int)
SndBgmMgr::initNextBgmParam_()
SndBgmMgr::stopAllBgm_(int)
SndBgmMgr::prepareBGM(int, int)
SndBgmMgr::startGameStateBgm(bool)
SndBgmMgr::changeBgmTrack()
SndBgmMgr::setChorusTrackVolume_(int)
SndBgmMgr::changeBgmTrack(unsigned char, int, int)
SndBgmMgr::setNowPlayingBgmPitch(float)
SndBgmMgr::setDebugModeBgmPitch(float)
SndBgmMgr::startGameStateBgmHurry()
SndBgmMgr::isBgmPlaying_()
SndBgmMgr::isPlayableHurryupBgmScene_()
SndBgmMgr::startHurryupBgm_()
SndBgmMgr::pauseOffBgmSetting()
SndBgmMgr::setBaseBgmVolume(float, int)
SndBgmMgr::isBgmBeatTrig()
SndBgmMgr::updateCoinNum(int)
SndBgmMgr::changeChibiYoshiChorusState_(float, int)
SndBgmMgr::setChorusTrackOff(int)
SndBgmMgr::calcVolumeFromLoadPos_(float, float, float)
SndBgmMgr::changeWorldBgm(sead::BitFlag<unsigned short>, float)
SndBgmMgr::setSceneChangeFootnoteVolume_(float)
SndBgmMgr::startWorldmapBgm(ESnd_World, float)
SndBgmMgr::changeWorldBgmByDokan(sead::BitFlag<unsigned short>, float)
SndBgmMgr::setDokanMoveVolumeLongDistance(ESnd_World, ESnd_World, float)

*/

class SndBgmMgr
{
    // createInstance()                             Address: 0x029B7B00
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101E7CA8
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x029BB188
    // SingletonDisposer_::sStaticDisposer          Address: 0x101E7CAC
    // SingletonDisposer_::vtbl                     Address: 0x1017D908
    SEAD_SINGLETON_DISPOSER(SndBgmMgr)

public:
    // Address: 0x029B7A70
    SndBgmMgr();
    ~SndBgmMgr() { }

    // Address: 0x029B83C8
    bool checkBgmIdRange_(s32 id);

    // Address: 0x029B8448
    const char* getGameBgmID(s32 id);
    // Address: 0x029B84D8
    const char* getGameControlBgmID(s32 id);

    // Address: 0x029B83D8
    bool isTimeHurry_();

protected:
    s32         mStreamID;
    const char* mBgmID;
    const char* mControlBgmID;
    u32         mSoundType; // nw::snd::SoundArchive::SoundType
    u32         _20;
    u32         _24;
    u8          _28;
    u8          _29;
    u8          _2A;
    u8          _2B;
    u32         _2C;
    u32         _30;
    u32         _34;
    const char* _38;
    const char* _3c;
    f32         _40;
    f32         _44;
    u8          _48;
    u8          _49;
    u8          _4A;
    u8          _4B;
    u32         _4C;
    u32         _50;
    u32         _54;
    const char* _58;
    u32         _5C;
    s32         _60;
    u32         _64;
    u32         _68;
    u32         _6C;
    f32         _70;

    static const u32 cGameBgmNum = 29;

    struct Bgm
    {
        const char* name;
        u32 _4;
    };
    static_assert(sizeof(Bgm) == 0x8);

    static const Bgm cGameBgm_Normal[cGameBgmNum + 1];
    static const Bgm cGameBgm_Fast[cGameBgmNum + 1];

    static const Bgm cGameControlBgm_Normal[cGameBgmNum + 1];
    static const Bgm cGameControlBgm_Fast[cGameBgmNum + 1];
};
static_assert(sizeof(SndBgmMgr) == 0x74, "SndBgmMgr size mismatch");
