#pragma once

#include <game/PlayerInfo.h>
#include <player/PlayerEnum.h>
#include <sound/SndObjectCommon.h>

/*
SndObjctPly::checkVoicetypeRange_(SndObjctPly::ESnd_C_Voice)

SndObjctPly::holdVoice(SndObjctPly::ESnd_C_Voice, StartSoundParams*)

SndObjctPly::stopSound(char const*, int)
SndObjctPly::stopActorSound()
SndObjctPly::pauseSound(char const*, bool)

*/

class SndObjctPly : public NMSndObject
{
public:
    enum ESnd_C_Voice
    {
        PLAYER_JOIN,
        PJ_JUMP,
        PJ_SPIN_JUMP,
        PLAYER_DECIDE,
        CS_FALL_INTO_MAP,
        CS_COURSE_IN,
        CS_COURSE_IN_MULTI,
        CS_COURSE_IN_HARD,
        CS_COURSE_MISS,
        CS_JUMP,
        CS_DECIDE_JOIN,
        CS_ENCOUNT,
        CS_SHOVED,
        CS_CHASE_SHIP,
        CS_NOTICE_JR,
        GAME_OVER,
        CONTINUE,
        CONTINUE_COURSE,
        MOTIAGE,
        NAGERU,
        MOTIAGE_PLAYER,
        JUMP_2ND,
        JUMP_3RD,
        YOSHI_JUMP,
        JR_A_BATTLE_APP,
        WALL_KICK,
        PRPL_JUMP,
        PNGN_SLIDE,
        ROPE_CATCH,
        ROPE_RELEASE,
        ROPE_FALL,
        GOAL_POLE_CATCH,
        CLIFF_DIVE,
        CLIFF_UP,
        CLIFF_DOWN,
        CANNON_SHOT_S,
        CANNON_SHOT,
        BALLOON_HELP__TV,
        BALLOON_HELP__RC,
        HUKKATSU,
        DAMAGE_LAST__1,
        DAMAGE_LAST__2,
        TIMEUP,
        TIMEUP_MULTI,
        SCROLL_OUT,
        DAMAGE_FIRE,
        DAMAGE_FREEZE,
        DAMAGE_POISON,
        DAMAGE_ELEC,
        DAMAGE_EATEN,
        INTO_SANDPILLAR,
        QUAKE,
        STOMPED,
        HIP_ATTACKED,
        TYUKAN,
        GET_STAR,
        ITEM_COMPLETE,
        CLEAR_NORMAL,
        CLEAR_ANOTHER,
        CLEAR_MULTI,
        CLEAR_HELPED,
        CLEAR_BOSS,
        CLEAR_LAST_BOSS,
        SAVE_PRINCESS,
        CS_COMPLETE_DEMO,
        GET_PRIZE,
        FLOOR_FALL,
        NOTICE,
        MISS_PRINCESS,
        MG_IH_ACTIVE_TV,
        MG_IH_ACTIVE_RC,

        // NSMBU-unique voice lines start from here
        CS_CMN_COURSE_CLEAR,
        CS_CMN_SHIP_ATTACK,
        CS_SHIP_SURPRISE,
        CS_CAPTURED,
        CS_SHIP_CLEAR,
        CS_CANNON_SHOT,
        CS_CMN_ITEM_MOTIAGE,
        KISSED_PEACH,
        SURPRISED_PEACH,

        cPlayerVoiceID_Num
    };
    static_assert(cPlayerVoiceID_Num == 80);

    enum ESnd_PC
    {
        
    };

public:
    SndObjctPly(OBJ_TYPE type, nw::snd::OutputLine line_flag)
        : NMSndObject(type, line_flag)
        , mVoice(cVoice_Num)
        , mPlayerMode(cPlayerMode_Num)
        , _124(0)
    {
    }

    ~SndObjctPly() override { }

    void setVoice(PlayerCharacterVoice voice)
    {
        mVoice = voice;
    }

    void setPlayerMode(PlayerMode mode)
    {
        mPlayerMode = mode;
    }

    // Address: 0x029BF2D4
    void startSound(const char* label, nw::snd::OutputLine line_flag) override;
    // Address: 0x029BF2D8
    void holdSound(const char* label, nw::snd::OutputLine line_flag) override;
    
    // Address: 0x029BF2DC
    void startSound(const char* label, s16 seq_var, nw::snd::OutputLine line_flag) override;
    // Address: 0x029BF2E0
    void holdSound(const char* label, s16 seq_var, nw::snd::OutputLine line_flag) override;
    
    // Address: 0x029BF2E4
    void startSound(const char* label, const sead::Vector2f& pos, nw::snd::OutputLine line_flag) override;
    // Address: Deleted
    void holdSound(const char* label, const sead::Vector2f& pos, nw::snd::OutputLine line_flag) override;

    // Address: 0x029BF550
    void startFootSound(const char* label, f32, nw::snd::OutputLine line_flag);

    // Address: 0x029BF7FC
    void startVoice(ESnd_C_Voice voice_id, nw::snd::OutputLine line_flag);

    // Address: 0x029BFA9C
    void stopPlyJumpSound();

    // Address: 0x029BFB18
    static PlayerCharacterVoice getMiiVoiceType(const PlayerInfo::MiiSelectID& select_id);

protected:
    PlayerCharacterVoice    mVoice;
    PlayerMode              mPlayerMode;
    u8                      _124;
};
static_assert(sizeof(SndObjctPly) == 0x128, "SndObjctPly size mismatch");
