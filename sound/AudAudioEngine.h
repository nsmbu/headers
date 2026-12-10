#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

class AudAudioPlayer;
class AudAudioSystem;
class Aud3DSoundMgr;
class AudAudioResourceLoader;
class AudNoPosSoundPlayer;
class AudAudioComponents;
class AudFxSocket;

namespace sead {

class AudioRmtSpeakerMgrCafe;
class AudioSettingParameter;

}

class AudAudioEngine
{
    // createInstance()                             Address: Deleted
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: Deleted
    // SingletonDisposer_::~SingletonDisposer_()    Address: Deleted
    // SingletonDisposer_::sStaticDisposer          Address: Deleted
    // SingletonDisposer_::vtbl                     Address: Deleted
    SEAD_SINGLETON_DISPOSER(AudAudioEngine)

public:
    // Address: 0x029B1AAC
    AudAudioEngine();
    // Address: 0x029B1B50
    ~AudAudioEngine();

    // Address: 0x029B1BD0
    AudAudioPlayer* getAudioPlayer() const;
    // Address: Deleted
    Aud3DSoundMgr* get3DSoundMgr() const;
    // Address: 0x029B1BD8
    AudAudioResourceLoader* getResourceLoader() const;
    // Address: Deleted
    AudNoPosSoundPlayer* getNoPosSoundPlayer() const;
    // Address: 0x029B1BE0
    AudAudioSystem* getAudioSystem() const;
    // Address: 0x029B1AA4
    AudFxSocket* getFxSocket();
    // Address: 0x029B1BE8
    sead::AudioRmtSpeakerMgrCafe* getRmtSpeakerMgr() const; //? Unconfirmed

protected:
    // Address: 0x029B1S00
    void setupAudioSetting_();

protected:
    AudAudioComponents* mComponents;
    sead::AudioSettingParameter* mSettingParameter;
};
static_assert(sizeof(AudAudioEngine) == 0x18, "AudAudioEngine size mismatch");
