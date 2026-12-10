#pragma once

#include <sound/AudAudioEngine.h>
#include <sound/SndItemID.h>

#include <heap/seadDisposer.h>
#include <math/seadVector.h>

#include <nw/snd/snd_SoundArchive.h>
#include <nw/snd/snd_SoundHandle.h>

class AudAudioPlayer;

/*
SndAudioMgr::setStreamBlocks(unsigned int)
SndAudioMgr::changeOutputDevice()
SndAudioMgr::muteBgmDurFanfare()
SndAudioMgr::isStreamPlaying()
SndAudioMgr::isBgmPlaying()
SndAudioMgr::invisibleBgmTrg()
SndAudioMgr::startStreamWithControlRequested()
SndAudioMgr::addBgmPlayingFrame(bool)
SndAudioMgr::correctControlBgmLoop()
SndAudioMgr::calcTremolo()
SndAudioMgr::correctStreamDelay()
SndAudioMgr::startSystemSeTV(char const*, StartSoundParams*)
SndAudioMgr::holdSystemSe(char const*, StartSoundParams*, unsigned int)
SndAudioMgr::holdSystemSe(char const*, short, StartSoundParams*, unsigned int)
SndAudioMgr::getSndType(char const*)
SndAudioMgr::sendRumble(nn::atk::SoundHandle*, StartSoundParams*)
SndAudioMgr::setVibrationConvertEnable(int, bool)
SndAudioMgr::encodeVibration()
SndAudioMgr::getBgmTempo()
SndAudioMgr::getCntrlBgmTempo()
SndAudioMgr::getBgmBeatTrg()
SndAudioMgr::getBgmAccentSign()
SndAudioMgr::getStaffCreditBgmTriggerValue_(short)
SndAudioMgr::getBgmTriggerValue_(short)
SndAudioMgr::getChorusAccentSign()
SndAudioMgr::isStarBgmPlaying()
SndAudioMgr::setIsReplay(bool)
SndAudioMgr::changeSndNameToId(char const*)
SndAudioMgr::ForEachSound(int, void (*)(nn::atk::SoundHandle&, void*), void*, bool)
SndAudioMgr::ForEachAllSound(void (*)(nn::atk::SoundHandle&, void*), void*, bool)
SndAudioMgr::get3DCtrlFlag(unsigned int)
SndAudioMgr::get3DCtrlFlag(char const*)
SndAudioMgr::startBgm(char const*)
SndAudioMgr::isPhotographyMode_()
SndAudioMgr::startStarBgm(char const*)
SndAudioMgr::startStream(char const*)
SndAudioMgr::startStreamWithControl(char const*, char const*)
SndAudioMgr::prepareStreamWithControl(char const*, char const*, int)
SndAudioMgr::startFanfare(char const*)
SndAudioMgr::startFanfare(char const*, float, float, int, int, bool, int)
SndAudioMgr::startFanfareWithBgmDown(char const*)
SndAudioMgr::setKinoBlockDist(short)
SndAudioMgr::reset(int)
SndAudioMgr::stopAllSound(int)
SndAudioMgr::recoverReset()
SndAudioMgr::exit()
SndAudioMgr::setSoundPosition(nn::atk::SoundHandle*, sead::Vector2<float> const&)
SndAudioMgr::setSoundPosition(nn::atk::SoundHandle*, sead::Vector2<float> const&, float, float)
SndAudioMgr::switchDrcSpeaker(unsigned int)
SndAudioMgr::sendDrcSpeaker(nn::atk::SoundHandle*)
SndAudioMgr::prepareSoundOffsetMs(nn::atk::SoundHandle*, unsigned int, int)
SndAudioMgr::prepareSoundOffsetMs(nn::atk::SoundHandle*, char const*, int)
SndAudioMgr::stopBgm(int)
SndAudioMgr::stopStreamWithControl(int, bool)
SndAudioMgr::setStarBgmVolume(float, int)
SndAudioMgr::prepareStream(unsigned int, int)
SndAudioMgr::prepareStream(char const*, int)
SndAudioMgr::prepareControlBgm(unsigned int, int)
SndAudioMgr::prepareControlBgm(char const*, int)
SndAudioMgr::prepareStreamWithControl(unsigned int, unsigned int, int)
SndAudioMgr::printSoundByType_(unsigned int, bool)
SndAudioMgr::printSoundByType_(char const*, bool)
SndAudioMgr::startPreparedStream()
SndAudioMgr::isStreamPrepared()
SndAudioMgr::startPreparedControlBgm()
SndAudioMgr::startPreparedStreamWithControl()
SndAudioMgr::changeSampleToMillisec(int, int)
SndAudioMgr::startSound(nn::atk::SoundHandle*, unsigned int, StartSoundParams*, unsigned int)
SndAudioMgr::holdSound(nn::atk::SoundHandle*, unsigned int, StartSoundParams*, unsigned int)
SndAudioMgr::setBgmVolume(float, int)
SndAudioMgr::setStreamVolume(float, int)
SndAudioMgr::setFanfareVolume(float, int)
SndAudioMgr::setStreamPitch(float)
SndAudioMgr::stopStarBgm(int)
SndAudioMgr::stopStream(int)
SndAudioMgr::pauseStopStream(int)
SndAudioMgr::stopControlBgm()
SndAudioMgr::stopAllBgm(int)
SndAudioMgr::stopFanfare(int)
SndAudioMgr::stopFanfareWithBgmOn(int, int)
SndAudioMgr::pauseBgm(bool, int)
SndAudioMgr::pauseStarBgm(bool, int)
SndAudioMgr::pauseSystemSe(bool, int)
SndAudioMgr::pauseStream(bool, int)
SndAudioMgr::pauseStreamWithControl(bool, int)
SndAudioMgr::isPauseStream()
SndAudioMgr::setBgmFadeInFrame(int)
SndAudioMgr::setSystemSeFadeInFrame(int)
SndAudioMgr::setStreamFadeInFrame(int)
SndAudioMgr::getBgmPlayingTime()
SndAudioMgr::getMilliSec() const
SndAudioMgr::isStreamPreparing()
SndAudioMgr::isStreamLoadingDelay()
SndAudioMgr::setStreamDelayPrepareFlg(int)
SndAudioMgr::setFxSend(nn::atk::SoundHandle*, nn::atk::AuxBus, float)
SndAudioMgr::setFxSend(char const*, nn::atk::AuxBus, float)
SndAudioMgr::setSend(char const*, SND_BUS, float)
SndAudioMgr::setSoundEffect(ESnd_Scene, ESnd_GameFx)
SndAudioMgr::getSubMix()
SndAudioMgr::startTremolo(nn::atk::SoundHandle*, int, int)
SndAudioMgr::resetTremolo()
SndAudioMgr::saveState()
SndAudioMgr::initializeFx(sead::Heap*, SndAudioMgr::AudioFxMgrArg*)
SndAudioMgr::isOpened() const
SndAudioMgr::getSndType(unsigned int)
SndAudioMgr::changeSndNameToName(unsigned int)
SndAudioMgr::changeIdToName(unsigned int)
SndAudioMgr::changeOutputDevice(ESnd_SPK)
SndAudioMgr::startDrcStarBgm()
SndAudioMgr::setFeverModeTvVolume()
SndAudioMgr::stopDrcStarBgm(int)
*/

// vtbl Address: 0x1017C814
class SndAudioMgr : public AudAudioEngine
{
    // createInstance()                             Address: 0x029B3A68
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101E7C84
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x029B7790
    // SingletonDisposer_::sStaticDisposer          Address: 0x101E7C88
    // SingletonDisposer_::vtbl                     Address: 0x1017C804
    SEAD_SINGLETON_DISPOSER(SndAudioMgr)

public:
    struct Arg
    {
        //Arg(); (likely inline)
    };
    //static_assert(sizeof(Arg) == 0x30, "SndAudioMgr::Arg size mismatch");

    enum AssistType
    {
        
    };

public:
    // Address: 0x029B393C
    SndAudioMgr();
    // Address: 0x029B3AF8
    ~SndAudioMgr();

    // Address: 0x029B41AC
    virtual void initialize(Arg* arg);
    // Address: 0x029B4FFC
    virtual void calc();
    // Address: Deleted
    virtual void startSound(nw::snd::SoundHandle* handle, SndItemID id);
    // Address: 0x029B6B10
    virtual bool startSound(nw::snd::SoundHandle* handle, const char* label);
    // Address: Deleted
    virtual bool holdSound(nw::snd::SoundHandle*, SndItemID id);
    // Address: 0x029B6C2C
    virtual bool holdSound(nw::snd::SoundHandle*, const char* label);
    // Address: 0x029B6C80
    virtual bool prepareSound(nw::snd::SoundHandle* handle, SndItemID id);
    // Address: 0x029B6CD4
    virtual bool prepareSound(nw::snd::SoundHandle* handle, const char* label);
    // Address: Deleted
    virtual bool openDvdArchive(const char*, sead::Heap* heap);
    // Address: Deleted
    virtual bool loadState(s32 heap_state);
    // Address: Deleted
    virtual void closeArchive();
    // Address: Deleted
    virtual bool loadGroup(s32/*, void* sound_heap, u32 */);
    // Address: 0x029B7548
    virtual void loadGroup(u32/*, void* sound_heap, u32 */);
    // Address: Deleted
    virtual void loadGroup(const char* /*, void* sound_heap, u32 */);

    // Address: 0x029B3BA8
    nw::snd::SoundArchive* getSoundArchive();

    // Address: 0x029B3D8C
    bool isSndPlaying(const char* label);

    // Address: 0x029B54C0
    bool startSystemSe(const char* label, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN);

    // Address: 0x029B5324
    bool startSystemSeDrc(const char* label, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_DRC | nw::snd::OUTPUT_LINE_MAIN);

    // Address: 0x029B5434
    bool startSound(nw::snd::SoundHandle* handle, const char* label, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN);

    // Address: 0x029B5934
    void startAssistSound(const sead::Vector2f& world_pos, AssistType type);

    // Address: 0x029B1BD0
    AudAudioPlayer* getPlayer() const;

    // Address: 0x029B55C4
    bool holdSound(nw::snd::SoundHandle* handle, const char* label, nw::snd::OutputLine line_flag/*, u32 */);

    /**
     * @note Cafe only.
     * @par Address: 0x029B554C
     */
    void setSoundOutputLine(nw::snd::SoundHandle* handle);
protected:
    u32 _28[(0x3D0 - 0x28) / sizeof(u32)];
};
static_assert(sizeof(SndAudioMgr) == 0x3D4, "SndAudioMgr size mismatch");
