#pragma once

#include <heap/seadHeap.h>

class AudAudioSystem;
class AudAudioPlayer;
class AudAudioResourceLoader;
class Aud3DSoundMgr;
class AudNoPosSoundPlayer;
class AudFxSocket;

namespace sead {

class AudioProfilerCafe;
class AudioRmtSpeakerMgrCafe;

}

class AudAudioComponents
{
public:
    // Address: 0x029B1D8C
    AudAudioComponents(sead::Heap* heap);
    // Address: 0x029B1F44
    ~AudAudioComponents();

    // Address: 0x029B20A8
    AudAudioSystem* getAudioSystem() const;
    // Address: 0x029B20B0
    AudAudioPlayer* getAudioPlayer() const;
    // Address: 0x029B20B8
    AudAudioResourceLoader* getResourceLoader() const;
    // Address: 0x029B20C0
    Aud3DSoundMgr* get3DSoundMgr() const;
    // Address: Deleted
    AudNoPosSoundPlayer* getNoPosSoundPlayer() const;
    // Address: 0x029B20C8
    AudFxSocket* getFxSocket() const;
    // Address: 0x029B20D0
    sead::AudioProfilerCafe* getAudioProfiler() const;

protected:
    AudAudioSystem* mAudioSystem;
    AudAudioPlayer* mAudioPlayer;
    AudAudioResourceLoader* mAudioResourceLoader;
    Aud3DSoundMgr* m3DSoundMgr;
    AudNoPosSoundPlayer* mNoPosSoundPlayer;
    AudFxSocket* mFxSocket;                             // Cafe only.
    u32 _18;                                            // Cafe only.
    sead::AudioProfilerCafe* mAudioProfiler;            // Cafe only.
    sead::AudioRmtSpeakerMgrCafe* mAudioRmtSpeakerMgr;  // Cafe only.
};
static_assert(sizeof(AudAudioComponents) == 0x24, "AudAudioComponents size mismatch");
