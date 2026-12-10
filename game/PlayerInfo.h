#pragma once

#include <player/PlayerEnum.h>
#include <utility/Bitfield.h>

// TODO: this is a bit awkward

struct PlayerInfo
{
public:
    class MiiSelectID
    {
    public:
        enum Source
        {
            cSource_Database_Default = 0,
            cSource_Database_Official,
            cSource_StoreData_Save,
            cSource_StoreData_Custom,
            cSource_StoreData_Account,
            cSource_Num
        };

    public:
        MiiSelectID()
        {
            setValue(cSource_Num, 0);
        }

        MiiSelectID(u32 value)
        {
            setValue(value);
        }

        void setValue(u32 value)
        {
            mValue = value;
        }

        void setValue(Source source, u32 index)
        {
            mValue = static_cast<u32>(source) << 24 | (index & 0xffffff);
        }

        u32 getValue() const
        {
            return mValue;
        }

        Source getSource() const
        {
            return Source(mValue >> 24);
        }

        s32 getIndex() const
        {
            return mValue & 0xffffff;
        }

    protected:
        u32 mValue;
    };
    static_assert(sizeof(MiiSelectID) == 0x4, "PlayerInfo::MiiSelectID size mismatch");

    enum PlayerColor
    {
        cPlayerColor_Mario = 0,
        cPlayerColor_Luigi,
        cPlayerColor_YellowToad,
        cPlayerColor_BlueToad,
        cPlayerColor_NumCore,
    
        cPlayerColor_Nabbit = cPlayerColor_NumCore,
        cPlayerColor_NumStory,
    
        // Course scene-specific characters
        cPlayerColor_Mii = cPlayerColor_NumStory,
        cPlayerColor_NumGame,
    
        // Course select scene-specific characters
        cPlayerColor_CS_ChibiYoshi1 = cPlayerColor_NumStory,
        cPlayerColor_CS_ChibiYoshi2,
        cPlayerColor_NumCS
    };
    static_assert(cPlayerColor_NumCore == 4);
    static_assert(cPlayerColor_NumStory == 5);
    static_assert(cPlayerColor_NumGame == 6);
    static_assert(cPlayerColor_NumCS == 7);
    static_assert(sizeof(PlayerColor) == 0x4, "PlayerInfo::PlayerColor size mismatch");

public:
    bool            is_entry;
    s32             life_cnt;
    PlayerMode      player_mode;
    PlayerColor     character;
    PlayerColor     character_color;
    s32             _14;
    MiiSelectID     mii_slot;
    bool            mii_cap_visible;
    bool            is_connected;
    bool            has_star;
    u8              _1f;
    Bitfield<64>    fukidashi_flag; // I believe only 48 bits are used
    u32             _28[(0x34 - 0x28) / sizeof(u32)];
    s32             coin_cnt;
    s32             enemy_down_cnt;
    u32             _3c[(0x48 - 0x3C) / sizeof(u32)];
};
static_assert(sizeof(PlayerInfo) == 0x48, "PlayerInfo size mismatch");
