#pragma once

#include <sound/SndEffect.h>
#include <sound/SndObjectBase.h>

#include <heap/seadDisposer.h>
#include <math/seadVector.h>

#include <nw/snd/snd_SoundHandle.h>

// vtbl Address: 0x1017DD7C
class NMSndObject : public NMSndObjectBase
{
public:
    static const u32 cPlayableSoundNum = 4;
    static const u32 cHandleNum = cPlayableSoundNum + cExtraHandleNum;

public:
    // vtbl Address: 0x1017DB14
    class SoundHandlePrm : public sead::IDisposer
    {
    public:
        SoundHandlePrm()
            : mVolume(1.0f)
        {
        }

        // Address: 0x029BE7E4
        ~SoundHandlePrm() override
        {
        }

    protected:
        nw::snd::SoundHandle    mSoundHandle;
        f32                     mVolume;

        friend class NMSndObject;
    };
    static_assert(sizeof(SoundHandlePrm) == 0x18, "SoundHandlePrm size mismatch");

    // vtbl Address: //!
    class UpdateAmbParam
    {
    public:
        // Address: //!
        virtual void operator()(nw::snd::SoundHandle&);
    };

public:
    // Address: Deleted
    NMSndObject(OBJ_TYPE type, nw::snd::SoundArchivePlayer& player, nw::snd::OutputLine line_flag);
    // Address: 0x029BC52C
    NMSndObject(OBJ_TYPE type, nw::snd::OutputLine line_flag);

    // Address: 0x029BC850
    void calc(const sead::Vector2f& pos);
    // Address: 0x029BD2EC
    void setHandleVolume(nw::snd::SoundHandle* handle, f32 volume);
    // Address: 0x029BC874
    nw::snd::SoundHandle* getValidHandle();
    // Address: 0x029BCA48
    nw::snd::SoundHandle* getHandle(const char* label);

    virtual void startSound(const char* label, nw::snd::OutputLine line_flag)
    {
        startSoundBase(label, line_flag);
    }

    virtual void startSound(const char* label, s16 seq_var, nw::snd::OutputLine line_flag)
    {
        startSoundBase(label, seq_var, line_flag);
    }

    virtual void startSound(const char* label, const sead::Vector2f& pos, nw::snd::OutputLine line_flag)
    {
        startSoundBase(label, pos, line_flag);
    }

    virtual void holdSound(const char* label, nw::snd::OutputLine line_flag)
    {
        holdSoundBase(label, line_flag);
    }

    virtual void holdSound(const char* label, s16 seq_var, nw::snd::OutputLine line_flag)
    {
        holdSoundBase(label, seq_var, line_flag);
    }

    virtual void holdSound(const char* label, const sead::Vector2f& pos, nw::snd::OutputLine line_flag)
    {
        holdSoundBase(label, pos, line_flag);
    }

    // Address: Deleted
    virtual void prepareSound(const char* label, nw::snd::OutputLine line_flag);

    // Address: 0x029BC8C8
    nw::snd::SoundHandle* startSoundBase(const char* label, nw::snd::OutputLine line_flag);
    // Address: 0x029BCAC4
    nw::snd::SoundHandle* holdSoundBase(const char* label, nw::snd::OutputLine line_flag);

    // Address: 0x029BCC3C
    nw::snd::SoundHandle* startSoundBase(const char* label, s16 seq_var, nw::snd::OutputLine line_flag);
    // Address: 0x029BCDE8
    nw::snd::SoundHandle* holdSoundBase(const char* label, s16 seq_var, nw::snd::OutputLine line_flag);

    // Address: 0x029BCFA4
    nw::snd::SoundHandle* startSoundBase(const char* label, const sead::Vector2f& pos, nw::snd::OutputLine line_flag);
    // Address: 0x029BD148
    nw::snd::SoundHandle* holdSoundBase(const char* label, const sead::Vector2f& pos, nw::snd::OutputLine line_flag);

    // Address: Deleted
    nw::snd::SoundHandle* prepareSoundBase(const char* label, nw::snd::OutputLine line_flag);

protected:
    // Address: 0x029BC614
    void setPosition_(const sead::Vector2f& pos);
    // Address: 0x029BC628
    void updateActorParam_();
    // Address: Deleted
    void printSoundLabelOnTarget_(const char*, s32, const sead::Vector2f&, s16);

protected:
    Snd2DCalc::Snd2DAmbParam mSnd2DAmbParam;
    SoundHandlePrm           mSoundHandleParam[cHandleNum];
    sead::Vector2f           mPos;
};
static_assert(sizeof(NMSndObject) == 0x11C, "NMSndObject size mismatch");

// vtbl Address: 0x1017DDEC
class NMSndObjectCmn : public NMSndObjectBase
{
public:
    static const u32 cPlayableSoundNum = 12;
    static const u32 cHandleNum = cPlayableSoundNum + cExtraHandleNum;

public:
    class SoundHandlePrm
    {
    public:
        SoundHandlePrm()
            : mID(-1)
            , _c(1.0f)
            , mPriority(64)
        {
        }

    protected:
        nw::snd::SoundHandle    mSoundHandle;
        s32                     mID;
        f32                     mVolume;
        f32                     _c;
        s32                     mPriority;

        friend class NMSndObjectCmn;
    };
    static_assert(sizeof(SoundHandlePrm) == 0x14, "NMSndObjectCmn::SoundHandlePrm size mismatch");

public:
    // Address: Deleted
    NMSndObjectCmn(nw::snd::SoundArchivePlayer& player, nw::snd::OutputLine line_flag);
    // Address: 0x029BD358
    NMSndObjectCmn(nw::snd::OutputLine line_flag);

    // Address: 0x029BD5FC
    bool checkPlayArea(const sead::Vector2f& pos);
    // Address: Deleted
    void setHandleVolume(s32 handle_index, f32 volume);
    // Address: Deleted
    void setHandleVolume(nw::snd::SoundHandle* handle, f32 volume);
    // Address: 0x029BD400
    s32 getValidHandleAryNum(const char* label, s32 handle_id);
    // Address: 0x029BDC60
    SoundHandlePrm* getHandle(const char* label, s32 handle_id);
    // Address: 0x029BDCF8
    SoundHandlePrm* getValidHandle(s32 handle_id);
    // Address: 0x029BDD54
    SoundHandlePrm* getHoldSoundValidHandle(const char* label, s32 handle_id);
    // Address: 0x029BD85C
    void setSoundPosition(s32 handle_index, const sead::Vector2f& pos);

    virtual void startSound(const char* label, const sead::Vector2f& pos, nw::snd::OutputLine line_flag)
    {
        startSoundBase(label, pos, line_flag);
    }

    virtual void startSound(const char* label, const sead::Vector2f& pos, s16 seq_var, nw::snd::OutputLine line_flag)
    {
        startSoundBase(label, pos, seq_var, line_flag);
    }

    void holdSound(const char* label, const sead::Vector2f& pos, nw::snd::OutputLine line_flag)
    {
        holdSoundBase(label, pos, line_flag);
    }

    void holdSound(const char* label, s32 handle_id, const sead::Vector2f& pos, nw::snd::OutputLine line_flag)
    {
        holdSoundBase(label, handle_id, pos, line_flag);
    }

    void holdSound(const char* label, s32 handle_id, const sead::Vector2f& pos, s16 seq_var, nw::snd::OutputLine line_flag)
    {
        holdSoundBase(label, handle_id, pos, seq_var, line_flag);
    }

    // Address: 0x029BD65C
    nw::snd::SoundHandle* startSoundBase(const char* label, const sead::Vector2f& pos, nw::snd::OutputLine line_flag);
    // Address: 0x029BDA2C
    nw::snd::SoundHandle* startSoundBase(const char* label, const sead::Vector2f& pos, s16 seq_var, nw::snd::OutputLine line_flag);

    // Address: Deleted
    nw::snd::SoundHandle* holdSoundBase(const char* label, const sead::Vector2f& pos, nw::snd::OutputLine line_flag);
    // Address: 0x029BDE98
    nw::snd::SoundHandle* holdSoundBase(const char* label, s32 handle_id, const sead::Vector2f& pos, nw::snd::OutputLine line_flag);
    // Address: 0x029BE094
    nw::snd::SoundHandle* holdSoundBase(const char* label, s32 handle_id, const sead::Vector2f& pos, s16 seq_var, nw::snd::OutputLine line_flag);

protected:
    // Address: Deleted
    void printSoundLabelOnTarget_(const char*, s32, const sead::Vector2f&, s16);

protected:
    SoundHandlePrm  mSoundHandlePrm[cHandleNum];
};
static_assert(sizeof(NMSndObjectCmn) == 0x18C, "NMSndObjectCmn size mismatch");

// vtbl Address: 0x1017DE34
class NMNonPosSndObject : public NMSndObjectBase
{
public:
    class SoundHandlePrm
    {
    public:
        SoundHandlePrm()
        {
        }

    protected:
        nw::snd::SoundHandle    mSoundHandle;

        friend class NMNonPosSndObject;
    };
    static_assert(sizeof(SoundHandlePrm) == 0x4, "NMNonPosSndObject::SoundHandlePrm size mismatch");

public:
    // Address: Deleted
    NMNonPosSndObject(nw::snd::SoundArchivePlayer& player, nw::snd::OutputLine line_flag, s32 playable_sound_num);
    // Address: 0x029BE2F0
    NMNonPosSndObject(nw::snd::OutputLine line_flag, s32 playable_sound_num);
    // Address: 0x029BE3A4
    ~NMNonPosSndObject() override;

    // Address: 0x029BE3F8
    SoundHandlePrm* getValidHandle();
    // Address: 0x029BE4E8
    SoundHandlePrm* getHandle(const char* label);
    // Address: Deleted
    SoundHandlePrm* getHandle(nw::snd::SoundArchive::ItemId id);

    virtual void startSound(const char* label, nw::snd::OutputLine line_flag)
    {
        startSoundBase(label, line_flag);
    }

    virtual void startSound(const char* label, s16 seq_var, nw::snd::OutputLine line_flag)
    {
        startSoundBase(label, seq_var, line_flag);
    }

    virtual void holdSound(const char* label, nw::snd::OutputLine line_flag)
    {
        holdSoundBase(label, line_flag);
    }

    virtual void holdSound(const char* label, s16 seq_var, nw::snd::OutputLine line_flag)
    {
        holdSoundBase(label, seq_var, line_flag);
    }

    // Address: 0x029BE428
    nw::snd::SoundHandle* startSoundBase(const char* label, nw::snd::OutputLine line_flag);
    // Address: Deleted
    nw::snd::SoundHandle* startSoundBase(const char* label, s16 seq_var, nw::snd::OutputLine line_flag);

    // Address: 0x029BE578
    nw::snd::SoundHandle* holdSoundBase(const char* label, nw::snd::OutputLine line_flag);
    // Address: 0x029BE648
    nw::snd::SoundHandle* holdSoundBase(const char* label, s16 seq_var, nw::snd::OutputLine line_flag);

protected:
    // Address: Deleted
    void printSoundLabelOnTarget_(const char*, s32, s16);

protected:
    SoundHandlePrm* mSoundHandlePrm;
};
static_assert(sizeof(NMNonPosSndObject) == 0x78, "NMNonPosSndObject size mismatch");
