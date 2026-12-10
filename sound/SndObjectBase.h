#pragma once

#include <audio/seadAudioPlayer.h>
#include <math/seadVector.h>

#include <nw/snd/snd_SoundActor.h>

/*
NMSndObjectBase::setFxSendAll(nn::atk::AuxBus, float)
NMSndObjectBase::changeSoundPosition(char const*, sead::Vector2<float> const&)
NMSndObjectBase::stopSound(char const*, int)
NMSndObjectBase::pauseSound(char const*, bool, int)

NMSndObjectBase::stopsnd_ID
NMSndObjectBase::stopsnd_FadeFrame
*/

class Snd2DCalc;

// vtbl Address: 0x1017DA3C
class NMSndObjectBase : public nw::snd::SoundActor
{
public:
    static const u32 cExtraHandleNum = 2;

public:
    enum OBJ_TYPE
    {
        OBJ_TYPE_MAX = 3
    };

    // vtbl Address: //!
    class FES_EffectSend
    {
    public:
        // Address: //!
        virtual void operator()(nw::snd::SoundHandle&);
    };

    // vtbl Address: 0x1017DA74
    class CountPlayingSndPrio
    {
    public:
        // Address: 0x029BBD70
        virtual void operator()(nw::snd::SoundHandle&);
    };

public:
    // Address: Deleted
    NMSndObjectBase(OBJ_TYPE type, nw::snd::SoundArchivePlayer& player);
    // Address: 0x029BBC44
    NMSndObjectBase(OBJ_TYPE type, sead::AudioPlayer* player);
    // Address: 0x029BBBD8
    ~NMSndObjectBase() override;

    // Address: 0x029BBE20
    virtual u8 getSamePrioSndCount(const char* label, s32 actor_player_id);

    // Address: 0x029BC050
    void sendRemote(nw::snd::SoundHandle* handle, const char* label, nw::snd::OutputLine line_flag);
    // Address: 0x029BBEEC
    bool entryCurtailSound(const char* label, const sead::Vector2f& pos, nw::snd::OutputLine line_flag);

    void setOutputLine(nw::snd::OutputLine line_flag)
    {
        mOutputLine = line_flag;
    }

protected:
    u32                 mHandleNum;
    nw::snd::OutputLine mOutputLine;
    Snd2DCalc*          mSnd2DCalc;
    OBJ_TYPE            mType;
};
static_assert(sizeof(NMSndObjectBase) == 0x74, "NMSndObjectBase size mismatch");
