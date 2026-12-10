#pragma once

#include <actor/ScoreMgr.h>

class Actor;

class ComboScore
{
public:
    enum Type
    {
        cType_Null = 0,
        cType_1,
        cType_2,
        cType_Num
    };
    static_assert(sizeof(Type) == 4);
    static_assert(cType_Num == 3);

public:
    // Address: 0x02302F88
    ComboScore();

    Type getType() const
    {
        return mType;
    }

    bool isComboType2() const
    {
        return mType == cType_2;
    }

    // Address: 0x02302FC4
    ScoreMgr::ScoreType getComboScore(s32 combo_cnt) const;

    // Address: 0x02303024
    void setScore(Actor* actor, s32 score_type, s32 player_no) const;
    // Address: Deleted
    void setFumiScore(const sead::Vector3f& pos, s32 score_type, s32 player_no) const;

    // Address: 0x02303070
    ScoreMgr::ScoreType getDamageScore() const;

    // Address: 0x02303088
    ScoreMgr::ScoreType getQuakeScore(s32 quake_cnt) const;

    // Address: 0x0230309C
    s32 calcPlayerFumiCnt(Actor* player) const;
    // Address: 0x02303154
    static s32 calcPlayerStarCnt(Actor* player);
    // Address: 0x02303234
    static s32 calcPlayerComboCnt(Actor* player);

protected:
    Type mType;
};
static_assert(sizeof(ComboScore) == 0x4, "ComboScore size mismatch");
