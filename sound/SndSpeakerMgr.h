#pragma once

#include <heap/seadDisposer.h>

#include <nw/snd/snd_SoundHandle.h>

// Cafe only.

// TODO
class SndSpeakerMgr
{
    // createInstance()                             Address: 0x029C36E4
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101E7D0C
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x029C3A30
    // SingletonDisposer_::sStaticDisposer          Address: 0x101E7D10
    // SingletonDisposer_::vtbl                     Address: 0x10184FCC
    SEAD_SINGLETON_DISPOSER(SndSpeakerMgr)

public:
    // Address: 0x029C3694
    SndSpeakerMgr();

    // Address: 0x029C37BC
    void setRemoteSend(nw::snd::SoundHandle* handle, nw::snd::OutputLine outputLine, u32 flags);
};
//static_assert(sizeof(SndSpeakerMgr) == 0x10, "SndSpeakerMgr size mismatch");
