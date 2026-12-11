#pragma once

#include <framework/seadTaskID.h>

#include <player/PlayerEnum.h>
#include <sound/SndObjectEnemy.h>
#include <sound/SndObjectMap.h>

// GameAudio::setup(int)
// GameAudio::shutdown(int)
// GameAudio::startSmallClapSE()
// GameAudio::isSameBgmAreaChange()
// GameAudio::pauseWarning()
// GameAudio::pauseOffWarning()
// GameAudio::pauseOffGameWithReset()
// GameAudio::clearPauseMove()
// GameAudio::setPhotographyMode(bool)
// GameAudio::setBossInWater(bool)
// GameAudio::AudioNonPosSndObjctAmb::~AudioNonPosSndObjctAmb()
// GameAudio::AudioNonPosSndObjctPly::~AudioNonPosSndObjctPly()
// GameAudio::startSoundEmy(const char*, const sead::Vector3f&,/*, StartSoundParams* */) //! TODO: inspect these more closely, the subclass inlines might need the pos conv hoisted out
// GameAudio::AudioObjctCSPly::~AudioObjctCSPly()
// GameAudio::AudioObjctCSPly::startSound(const char*,/*, StartSoundParams* */)
// GameAudio::AudioObjctCSPly::holdSound(const char*,/*, StartSoundParams* */)
// GameAudio::AudioObjctCSPly::startSound(const char*, s16,/*, StartSoundParams* */)
// GameAudio::AudioObjctCSPly::holdSound(const char*, s16,/*, StartSoundParams* */)
// GameAudio::AudioObjctCSPly::startSound(const char*, const sead::Vector2f&,/*, StartSoundParams* */)
// GameAudio::AudioObjctCSPly::holdSound(const char*, const sead::Vector2f&,/*, StartSoundParams* */)
// GameAudio::AudioObjctCSEmy::~AudioObjctCSEmy()
// GameAudio::AudioObjctCSEmy::startSound(const char*,/*, StartSoundParams* */)
// GameAudio::AudioObjctCSEmy::holdSound(const char*,/*, StartSoundParams* */)
// GameAudio::AudioObjctCSEmy::startSound(const char*, s16,/*, StartSoundParams* */)
// GameAudio::AudioObjctCSEmy::holdSound(const char*, s16,/*, StartSoundParams* */)
// GameAudio::AudioObjctCSEmy::startSound(const char*, const sead::Vector2f&,/*, StartSoundParams* */)
// GameAudio::AudioObjctCSEmy::holdSound(const char*, const sead::Vector2f&,/*, StartSoundParams* */)
// GameAudio::AudioObjctCSCmnEmy::~AudioObjctCSCmnEmy()
// GameAudio::AudioObjctCSCmnEmy::startSound(const char*, const sead::Vector2f&,/*, StartSoundParams* */)
// GameAudio::AudioObjctCSCmnEmy::startSound(const char*, const sead::Vector2f&, s16,/*, StartSoundParams* */)
// GameAudio::AudioObjctCSCmnMap::~AudioObjctCSCmnMap()
// GameAudio::AudioObjctCSCmnMap::startSound(const char*, const sead::Vector2f&,/*, StartSoundParams* */)
// GameAudio::AudioObjctCSCmnMap::startSound(const char*, const sead::Vector2f&, s16,/*, StartSoundParams* */)
// GameAudio::startSoundMap(const char*, const sead::Vector3f&,/*, StartSoundParams* */)
// GameAudio::AudioObjctLytPly::~AudioObjctLytPly()
// GameAudio::AudioObjctLytPly::startSound(const char*,/*, StartSoundParams* */)
// GameAudio::AudioObjctLytPly::holdSound(const char*,/*, StartSoundParams* */)
// GameAudio::AudioObjctLytPly::startSound(const char*, s16,/*, StartSoundParams* */)
// GameAudio::AudioObjctLytPly::holdSound(const char*, s16,/*, StartSoundParams* */)
// GameAudio::AudioObjctLytPly::startSound(const char*, const sead::Vector2f&,/*, StartSoundParams* */)
// GameAudio::AudioObjctLytPly::holdSound(const char*, const sead::Vector2f&,/*, StartSoundParams* */)
// GameAudio::startSoundMap(const char*, const sead::Vector3f&, s16,/*, StartSoundParams* */)
// GameAudio::AudioObjctPly::startSound(const char*,/*, StartSoundParams* */)
// GameAudio::AudioObjctPly::~AudioObjctPly()
// GameAudio::AudioObjctPly::holdSound(const char*,/*, StartSoundParams* */)
// GameAudio::AudioObjctPly::startSound(const char*, s16,/*, StartSoundParams* */)
// GameAudio::AudioObjctPly::holdSound(const char*, s16,/*, StartSoundParams* */)
// GameAudio::AudioObjctPly::startSound(const char*, const sead::Vector2f&,/*, StartSoundParams* */)
// GameAudio::AudioObjctPly::holdSound(const char*, const sead::Vector2f&,/*, StartSoundParams* */)
// GameAudio::AudioObjctDemo::~AudioObjctDemo()
// GameAudio::AudioObjctDemo::startSound(const char*,/*, StartSoundParams* */)
// GameAudio::AudioObjctDemo::holdSound(const char*,/*, StartSoundParams* */)
// GameAudio::AudioObjctDemo::startSound(const char*, s16,/*, StartSoundParams* */)
// GameAudio::AudioObjctDemo::holdSound(const char*, s16,/*, StartSoundParams* */)
// GameAudio::AudioObjctDemo::startSound(const char*, const sead::Vector2f&,/*, StartSoundParams* */)
// GameAudio::AudioObjctDemo::holdSound(const char*, const sead::Vector2f&,/*, StartSoundParams* */)

struct AreaData;

class GameAudio
{
public:
    class AudioObjctCmnEmy : public SndObjctCmnEmy
    {
    public:
        AudioObjctCmnEmy(nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN)
            : SndObjctCmnEmy(line_flag)
        {
        }

        ~AudioObjctCmnEmy() override { }

        void startSound(const char* label, const sead::Vector2f& pos, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN) override
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctCmnEmy::startSound(label, screen_pos, line_flag);
        }

        void startSound(const char* label, const sead::Vector3f& pos, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN)
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctCmnEmy::startSound(label, screen_pos, line_flag);
        }

        void startSound(const char* label, const sead::Vector2f& pos, s16 seq_var, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN) override
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctCmnEmy::startSound(label, screen_pos, seq_var, line_flag);
        }

        void startSound(const char* label, const sead::Vector3f& pos, s16 seq_var, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN)
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctCmnEmy::startSound(label, screen_pos, seq_var, line_flag);
        }

        void holdSound(const char* label, s32 handle_id, const sead::Vector2f& pos, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN)
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctCmnEmy::holdSound(label, handle_id, screen_pos, line_flag);
        }

        void holdSound(const char* label, s32 handle_id, const sead::Vector3f& pos, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN)
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctCmnEmy::holdSound(label, handle_id, screen_pos, line_flag);
        }

        void holdSound(const char* label, s32 handle_id, const sead::Vector2f& pos, s16 seq_var, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN)
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctCmnEmy::holdSound(label, handle_id, screen_pos, seq_var, line_flag);
        }

        void holdSound(const char* label, s32 handle_id, const sead::Vector3f& pos, s16 seq_var, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN)
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctCmnEmy::holdSound(label, handle_id, screen_pos, seq_var, line_flag);
        }
    };
    static_assert(sizeof(AudioObjctCmnEmy) == sizeof(SndObjctCmnEmy), "GameAudio::AudioObjctCmnEmy size mismatch");

    class AudioObjctCmnMap : public SndObjctCmnMap
    {
    public:
        AudioObjctCmnMap(nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN)
            : SndObjctCmnMap(line_flag)
        {
        }

        ~AudioObjctCmnMap() override { }

        void startSound(const char* label, const sead::Vector2f& pos, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN) override
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctCmnMap::startSound(label, screen_pos, line_flag);
        }

        void startSound(const char* label, const sead::Vector3f& pos, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN)
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctCmnMap::startSound(label, screen_pos, line_flag);
        }

        void startSound(const char* label, const sead::Vector2f& pos, s16 seq_var, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN) override
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctCmnMap::startSound(label, screen_pos, seq_var, line_flag);
        }

        void startSound(const char* label, const sead::Vector3f& pos, s16 seq_var, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN)
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctCmnMap::startSound(label, screen_pos, seq_var, line_flag);
        }

        void holdSound(const char* label, s32 handle_id, const sead::Vector2f& pos, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN)
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctCmnMap::holdSound(label, handle_id, screen_pos, line_flag);
        }

        void holdSound(const char* label, s32 handle_id, const sead::Vector3f& pos, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN)
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctCmnMap::holdSound(label, handle_id, screen_pos, line_flag);
        }

        void holdSound(const char* label, s32 handle_id, const sead::Vector2f& pos, s16 seq_var, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN)
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctCmnMap::holdSound(label, handle_id, screen_pos, seq_var, line_flag);
        }

        void holdSound(const char* label, s32 handle_id, const sead::Vector3f& pos, s16 seq_var, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN)
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctCmnMap::holdSound(label, handle_id, screen_pos, seq_var, line_flag);
        }
    };
    static_assert(sizeof(AudioObjctCmnMap) == sizeof(SndObjctCmnMap), "GameAudio::AudioObjctCmnMap size mismatch");

    class AudioNonPosSndObjctAmb
    {
        // TODO
    };

    class AudioNonPosSndObjctPly
    {
        // TODO
    };

    class AudioObjctEmy : public SndObjctEmy
    {
    public:
        AudioObjctEmy(OBJ_TYPE type = OBJ_TYPE(0), nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN)
            : SndObjctEmy(type, line_flag)
        {
        }

        ~AudioObjctEmy() override { }

        void startSound(const char* label, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN) override
        {
            SndObjctEmy::startSound(label, line_flag);
        }

        void holdSound(const char* label, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN) override
        {
            SndObjctEmy::holdSound(label, line_flag);
        }

        void startSound(const char* label, s16 seq_var, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN) override
        {
            SndObjctEmy::startSound(label, seq_var, line_flag);
        }

        void holdSound(const char* label, s16 seq_var, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN) override
        {
            SndObjctEmy::holdSound(label, seq_var, line_flag);
        }

        void startSound(const char* label, const sead::Vector2f& pos, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN) override
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctEmy::startSound(label, screen_pos, line_flag);
        }

        void startSound(const char* label, const sead::Vector3f& pos, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN)
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctEmy::startSound(label, screen_pos, line_flag);
        }

        void holdSound(const char* label, const sead::Vector2f& pos, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN) override
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctEmy::holdSound(label, screen_pos, line_flag);
        }

        void holdSound(const char* label, const sead::Vector3f& pos, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN)
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctEmy::holdSound(label, screen_pos, line_flag);
        }

        void calc(const sead::Vector2f& pos)
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctEmy::calc(screen_pos);
        }

        void calc(const sead::Vector3f& pos)
        {
            sead::Vector2f screen_pos;
            cvtSndObjctPos(&screen_pos, pos);
            SndObjctEmy::calc(screen_pos);
        }
    };

    class AudioObjctCSPly
    {
        // TODO
    };

    class AudioObjctCSEmy
    {
        // TODO
    };

    class AudioObjctCSCmnEmy
    {
        // TODO
    };

    class AudioObjctCSCmnMap
    {
        // TODO
    };

    class AudioObjctLytPly
    {
        // TODO
    };

    class AudioObjctPly
    {
        // TODO
    };

    class AudioObjctDemo
    {
        // TODO
    };

public:
    // Address: 0x020293D8
    static void createSoundHeap(sead::Heap* heap);
    // Address: 0x020294C4
    static void init(sead::TaskMgr*, sead::TaskBase*);
    // Address: 0x0202963C
    static void loadBfWaveRes();
    // Address: 0x020297E0
    static void execute();
    // Address: 0x020298DC
    static void createNonPosSndObjPly();
    // Address: 0x02029954
    static void deleteNonPosSndObjPly();
    // Address: 0x020299C4
    static void startBreakdownSE(s32, const sead::Vector3f&);
    // Address: 0x02029ACC
    static void startClapSE();
    // Address: 0x02029B9C
    static void setNextScene(const sead::TaskClassID& scene, u32);
    // Address: 0x0202AD94
    static void onSceneCreated(const sead::TaskClassID& scene);
    // Address: 0x0202ADB0
    static void loadSceneSnd();
    // Address: 0x0202ADC4
    static void courseIn();
    // Address: 0x0202ADD8
    static void setAreaBGM(const AreaData* area);
    // Address: 0x0202ADF4
    static void checkStartScene(s32 delay);
    // Address: 0x0202AE8C
    static void forceStartScene(s32 delay);
    // Address: 0x0202AEA4
    static void prepareGameBGM(s32 sound_id, bool);
    // Address: 0x0202AEBC
    static bool isAbleToBringChibiYoshi(s32 sound_id);
    // Address: 0x0202AEDC
    static void waitLoadedSceneSnd();
    // Address: 0x0202AF14
    static bool isStartGameOverBgm();
    // Address: 0x0202AFEC
    static void pauseGame();
    // Address: 0x0202B008
    static void pauseOffGameSeAndCourseBgm();
    // Address: 0x0202B024
    static void pauseOffGameWithReset();
    // Address: 0x0202B048
    static void pauseMove(s32);
    // Address: 0x0202B070
    static void pauseOffMove(s32);
    // Address: 0x0202B098
    static void clearPauseMove();
    // Address: 0x0202B0BC
    static void incCoin(s32 count);
    // Address: 0x0202B0CC
    static void updateBgmTrg(u16*, u8*, u8*, u8*, u16);
    // Address: 0x0202B144
    static nw::snd::OutputLine getRemotePlayer(s32);
    // Address: 0x0202B184
    static PlayerMode cvtPlayerMode(PlayerMode mode);
    // Address: 0x0202B198
    static void cvtSndObjctPos_CS(sead::Vector2f* out, const sead::Vector2f& in);
    // Address: 0x0202B1F0
    static void cvtSndObjctPos_CS(sead::Vector2f* out, const sead::Vector3f& in);
    // Address: 0x02029368
    static void cvtSndObjctPos(sead::Vector2f* out, const sead::Vector2f& in);
    // Address: 0x020293AC
    static void cvtSndObjctPos_Lyt(sead::Vector2f* out, const sead::Vector2f& in);

    static AudioObjctCmnEmy* getAudioObjEmy()
    {
        return gpSndObjEmy;
    }

    static AudioObjctCmnMap* getAudioObjMap()
    {
        return gpSndObjMap;
    }

    static void cvtSndObjctPos(sead::Vector2f* out, const sead::Vector3f& in)
    {
        return cvtSndObjctPos(out, sead::Vector2f(in));
    }

protected:
    // Address: 0x101C63CC
    static AudioObjctCmnEmy* gpSndObjEmy;
    // Address: 0x101C63D0
    static AudioObjctCmnMap* gpSndObjMap;
    // Address: 0x101C63D4
    static AudioNonPosSndObjctAmb* gpNonPosSndObjAmb;
    // Address: 0x101C63E8
    static AudioNonPosSndObjctPly* gpNonPosSndObjPly[4];
};
