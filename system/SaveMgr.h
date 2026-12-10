#pragma once

#include <heap/seadDisposer.h>
#include <thread/seadDelegateThread.h>
#include <nn/ffl.h>
#include <math/seadVector.h>

//* This stuff is still heavily TODO

/*
SaveMgr::initialize(sead::Heap*)
SaveMgr::formatAllBlock_()
SaveMgr::asyncLoop_(sead::Thread*, long)
SaveMgr::setLastFileNo(unsigned char)
SaveMgr::setRDashOpened(bool)
SaveMgr::setDRCKeyMapType(SystemControllerMgr::DRCKeyMapType)
SaveMgr::getWorldNo(unsigned char) const
SaveMgr::getSuspendWorldNo(unsigned char) const
SaveMgr::calcGoalNum(unsigned char, sead::BitFlag<unsigned char>*) const
SaveMgr::setRDashPlayerType_(GameInfo*)
SaveMgr::sendPlayReportStatisticsData_()
SaveMgr::sendPlayReportCourseTaskExit_()
SaveMgr::applyInfoFromFileData(unsigned char)
SaveMgr::sanitizeFileData_(SaveMgr::FileData*)
SaveMgr::applyInfoFromFileDataOnContinue(unsigned char)
SaveMgr::applyInfoCoinBattle()
SaveMgr::applyInfoBoostMode()
SaveMgr::applyInfoChallengeMode()
SaveMgr::getChallengeMiiStoreDataPtr(int) const
SaveMgr::isChallengeReplayValid(int) const
SaveMgr::getChallengeCategoryCompleteDialog(SaveMgr::Category) const
SaveMgr::openChallenge(int)
SaveMgr::checkChallengeDetail(int)
SaveMgr::updateChallengeHighScore(int, SaveMgr::ChallengeState, unsigned int, PlayerType, PlayerInfo::MiiSelectID const&)
SaveMgr::checkChallengeModeNewDialog()
SaveMgr::checkChallengeCategoryCompleteDialog(SaveMgr::Category, SaveMgr::ChallengeState)
SaveMgr::checkChallengeAllCompleteDialog()
SaveMgr::openPack(int)
SaveMgr::checkPackDetail(int)
SaveMgr::checkShortPlayModeNewDialog()
SaveMgr::setPackBestTime(int, unsigned int)
SaveMgr::resetCoinEditPatternAll()
SaveMgr::setCoinBattleCourseOpened(unsigned char, unsigned char)
SaveMgr::isCoinBattleCourseOpened(unsigned char, unsigned char)
SaveMgr::applyMiiHistory()
SaveMgr::startLoadAsync()
SaveMgr::startChallengeReplayLoadAsync(int)
SaveMgr::startSaveAsync()
SaveMgr::clearFileDataAndStartSaveAsync(unsigned char)
SaveMgr::formatFileBlock_(int)
SaveMgr::copyFileDataAndStartSaveAsync(unsigned char, unsigned char)
SaveMgr::disableSuspendDataAndStartSaveAsync(unsigned char)
SaveMgr::startStoryModeSaveAsync(unsigned char)
SaveMgr::applyInfoToFileData_(SaveMgr::FileData*)
SaveMgr::updateStoryStatistics_()
SaveMgr::startStoryModeSuspendSaveAsync(unsigned char)
SaveMgr::startChallengeModeSaveAsync(int)
SaveMgr::updateChallengeStatistics_()
SaveMgr::startChallengeReplaySaveAsync_(int)
SaveMgr::startShortPlayModeSaveAsync()
SaveMgr::startCoinEditPatternSaveAsync(int)
SaveMgr::updateCoinEditPlayCourseCount()
SaveMgr::startCoinBattleModeSaveAsync()
SaveMgr::startDRCKeyMapTypeSaveAsync()
SaveMgr::startStatisticsDataSaveAsync()
SaveMgr::startDebugFSErrorAsync()
SaveMgr::load_()
SaveMgr::save_()
SaveMgr::loadReplay_()
SaveMgr::saveReplay_()
SaveMgr::debugFSError_()
SaveMgr::swapEndian_()
SaveMgr::sanitizeCommonData_()
SaveMgr::sanitizeChallengeModeData_()
SaveMgr::sanitizeShortPlayModeData_()
SaveMgr::sanitizeCoinBattleModeData_()
SaveMgr::sanitizeStatisticsData_()
SaveMgr::sanitizeMiiHistoryData_()
SaveMgr::updateLastSaveTime_()
SaveMgr::formatChallengeModeBlock_()
SaveMgr::formatShortPlayModeBlock_()
SaveMgr::formatCoinBattleModeBlock_()
SaveMgr::formatStatisticsBlock_()
SaveMgr::formatMiiHistoryBlock_()
SaveMgr::updateAppBootCount()
SaveMgr::updateStoryCourseChangePlayerNum()
SaveMgr::updateWorldChangePlayerNum()
SaveMgr::updateWorldChangeCharaNum()
SaveMgr::updateBoostChangeCharaNum()
SaveMgr::updateChallengePlayCount()
SaveMgr::updateChallengeChangeCharaNum()
SaveMgr::updateCoinBattleChangeCharaNum()
SaveMgr::updateCoinBattleChangeTeamNum()
SaveMgr::updateCoinEditToBattleNum()
SaveMgr::updateTimesSelectLuigiUNum()
SaveMgr::updateTimesHintNum()
SaveMgr::updateTimesOnlineMovie()
SaveMgr::updateTimesStaffRollNX()
SaveMgr::onStoryModeStart()
SaveMgr::onChallengeModeStart()
SaveMgr::onBoostModeStart()
SaveMgr::onCoinBattleModeStart()
SaveMgr::onCourseTaskExit(GameInfo const&, bool)
SaveMgr::onCourseTaskExitStory_(GameInfo const&, bool)
SaveMgr::onCourseTaskExitShortPlay_(GameInfo const&, bool)
SaveMgr::onCourseTaskExitCoinBattle_(GameInfo const&, bool)
SaveMgr::onCourseTaskExitChallenge_(GameInfo const&, bool)
SaveMgr::onCourseTaskExitCoinEdit_(GameInfo const&, bool)
SaveMgr::onCourseSelectItemUsed()
SaveMgr::swapFileEndian_(SaveMgr::FileData*)
SaveMgr::swapChallengeModeEndian_()
SaveMgr::swapShortPlayModeEndian_()
SaveMgr::swapCoinBattleModeEndian_()
SaveMgr::genMessage(sead::hostio::Context*)
SaveMgr::genFileDataMessageImpl_(sead::hostio::Context*, SaveMgr::FileData*)
*/

struct PersonalFileData;

struct FFLStoreData;

// vtbl Address: 0x1018ADF0
class SaveMgr
{
    // createInstance()                             Address: 0x029D6D00
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101E7DA4
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x029DAAC4
    // SingletonDisposer_::sStaticDisposer          Address: 0x101E7DA8
    // SingletonDisposer_::vtbl                     Address: 0x1018ADE0
    SEAD_SINGLETON_DISPOSER(SaveMgr)

public:
    struct FileData
    {
        struct Header
        {
            u32 magic;
            u8  version_major;
            u8  version_minor;
            u8  version_patch;
            u8  last_file;
            u8  rdash_state;    // 1 -> The game has notified you about the NSLU DLC.
            u8  button_setup;   // AB/XY & AX/BY setup
            u8  padding[2];
            u32 crc32;
        };
        static_assert(sizeof(Header) == 0x10, "SaveMgr::FileData::Header size mismatch");

        struct CSLocation
        {
            u8 world_no;        // 0-indexed
            u8 sub_world_no;    // Per-world worldmap sections. Used for W5 Haunted section, W8 and W9.
            u8 point_idx;       // 0-indexed, does not follow the visible order of paths in-game at all.
        };
        static_assert(sizeof(CSLocation) == 0x3, "SaveMgr::FileData::CSLocation size mismatch");

        enum WorldCompletionFlag : u16
        {
            cWorldCompletionFlag_Opening = 1 << 0,
            cWorldCompletionFlag_1       = 1 << 1,
            cWorldCompletionFlag_2       = 1 << 2,
            cWorldCompletionFlag_3       = 1 << 3,
            cWorldCompletionFlag_4       = 1 << 4,
            cWorldCompletionFlag_5       = 1 << 5,
            cWorldCompletionFlag_6       = 1 << 6,
            cWorldCompletionFlag_7       = 1 << 7,
            cWorldCompletionFlag_8       = 1 << 8,
            
            cWorldCompletionFlag_All = (cWorldCompletionFlag_Opening | cWorldCompletionFlag_1 | cWorldCompletionFlag_2 | cWorldCompletionFlag_3 | cWorldCompletionFlag_4 | cWorldCompletionFlag_5 | cWorldCompletionFlag_6 | cWorldCompletionFlag_7 | cWorldCompletionFlag_8)
        };
        static_assert(sizeof(WorldCompletionFlag) == 0x2, "SaveMgr::FileData::WorldCompletionFlag size mismatch");

        enum GameCompletionFlag : u8
        {
            cGameCompletionFlag_Unknown1     = 1 << 0,
            cGameCompletionFlag_AllLevels    = 1 << 1,
            cGameCompletionFlag_Unknown2     = 1 << 2,
            cGameCompletionFlag_AllStarCoins = 1 << 3,
            cGameCompletionFlag_AllExits     = 1 << 4
        };
        static_assert(sizeof(GameCompletionFlag) == 0x1, "SaveMgr::FileData::GameCompletionFlag size mismatch");

        enum ChibiYoshiAvailableFlag : u8
        {
            cChibiYoshiAvailableFlag_World1 = 1 << 0,
            cChibiYoshiAvailableFlag_World3 = 1 << 1,
            cChibiYoshiAvailableFlag_World4 = 1 << 2,
            cChibiYoshiAvailableFlag_World6 = 1 << 3,
            cChibiYoshiAvailableFlag_All    = (cChibiYoshiAvailableFlag_World1 | cChibiYoshiAvailableFlag_World3 | cChibiYoshiAvailableFlag_World4 | cChibiYoshiAvailableFlag_World6)
        };
        static_assert(sizeof(ChibiYoshiAvailableFlag) == 0x1, "SaveMgr::FileData::ChibiYoshiAvailableFlag size mismatch");

        enum ActiveChibiYoshi : u8
        {
            cActiveChibiYoshi_World1,
            cActiveChibiYoshi_World3,
            cActiveChibiYoshi_World4,
            cActiveChibiYoshi_World6,
            cActiveChibiYoshi_None
        };
        static_assert(sizeof(ActiveChibiYoshi) == 0x1, "SaveMgr::FileData::ActiveChibiYoshi size mismatch");

        enum LevelCompletionFlag : u8 // TODO: More research, not all values are here, some are incomplete
        {
            cLevelCompletionFlag_Unlocked                    = 1 << 0,
            cLevelCompletionFlag_PlayedOnce                  = 1 << 1,
            cLevelCompletionFlag_BeatenOtehonReplay          = 1 << 2,
            cLevelCompletionFlag_SecretBeatenOtehonReplay    = 1 << 3,
            cLevelCompletionFlag_BeatenReserved              = 1 << 4, ///< Cleared but never set.
            cLevelCompletionFlag_SecretBeatenReserved        = 1 << 5, ///< Cleared but never set.
            cLevelCompletionFlag_Beaten                      = 1 << 6,
            cLevelCompletionFlag_SecretBeaten                = 1 << 7,
        };
        static_assert(sizeof(LevelCompletionFlag) == 0x1, "SaveMgr::FileData::LevelCompletionFlag size mismatch");

        struct LevelStat
        {
            LevelCompletionFlag completion_flag[123];
            u8 death_counter[62];

            // Address: 0x024BB028
            LevelCompletionFlag* getCompletionFlag(u8 worldNo, u8 courseNo);
        };
        static_assert(sizeof(LevelStat) == 0xB9, "SaveMgr::FileData::LevelStat size mismatch");

        enum LevelStarCoinFlag : u8 // TODO: More research, not all values are here
        {
            cLevelStarCoinFlag_None = 0x0,
            cLevelStarCoinFlag_All  = 0x77
        };
        static_assert(sizeof(LevelStarCoinFlag) == 0x1, "SaveMgr::FileData::LevelStarCoinFlag size mismatch");

        enum InventoryItem : u8 //? The missing 0x4 entry is not a mistake, it doesn't seem to be anything.
        {
            cInventoryItem_Mushroom   = 0x0,
            cInventoryItem_FireFlower = 0x1,
            cInventoryItem_SuperStar  = 0x2,
            cInventoryItem_IceFlower  = 0x3,
            cInventoryItem_Propeller  = 0x5,
            cInventoryItem_Mini       = 0x6,
            cInventoryItem_Penguin    = 0x7,
            cInventoryItem_Acorn      = 0x8,
            cInventoryItem_PAcorn     = 0x9,
            cInventoryItem_None       = 0xE
        };
        static_assert(sizeof(InventoryItem) == 0x1, "SaveMgr::FileData::InventoryItem size mismatch");

        struct AmbushEnemy
        {
            CSLocation location;
            u8 _3;
            u8 _4;
        };
        static_assert(sizeof(AmbushEnemy) == 0x5, "SaveMgr::FileData::AmbushEnemy size mismatch");

        struct AmbushData
        {
            AmbushEnemy world_1[2];
            AmbushEnemy world_2[3];
            AmbushEnemy world_3[2];
            AmbushEnemy world_4[5];
            AmbushEnemy world_5[3];
            AmbushEnemy world_7[3];
            u8 _5a[18];
            u8 _6c;
        };
        static_assert(sizeof(AmbushData) == 0x6D, "SaveMgr::FileData::AmbushData size mismatch");

        struct Records
        {
            u32 coins_collected;
            u32 star_coins_collected;
            u32 goals_reached;
            u32 times_applauded;
            u32 boost_block_distance;
            u32 mini_boost_block_distance;
            u32 nabbits_caught;
            u32 goombas_stomped;
            u32 items_collected;
            u32 goals_reached_with_yoshi;
            u32 goals_reached_with_chibi_yoshi;
            u32 lives_earned_at_goal;
            u32 fireworks_at_goal;
            u32 life_moons_collected;
        };
        static_assert(sizeof(Records) == 0x38, "SaveMgr::FileData::Statistics size mismatch");

        struct SaveSlot
        {
            bool is_valid;
            u8 last_session_player_count;
            u8 num_coins;
            u8 cs_active_w6_switch;                // 0: Red Active, 1: Blue Active
            CSLocation cs_player_location;
            CSLocation cs_unknown_location;        // TODO: Unknown purpose
            u8 _a;
            u8 _b;
            u8 player_lives[4];                    // Order: Mario, Luigi, Blue Toad, Yellow Toad
            u8 player_character[4];                // TODO: Verify order
            u8 player_powerup[4];                  // Order: Mario, Luigi, Blue Toad, Yellow Toad. See PlayerBase::PlayerMode enum.
            u8 player_game_over[4];                // Order: Mario, Luigi, Blue Toad, Yellow Toad
            WorldCompletionFlag world_completion_flag;
            GameCompletionFlag game_completion_flag;
            u8 _1f;
            sead::Vector3f _20;
            u8 _2c;
            u8 _2d;
            u8 _2e;
            u8 _2f;
            u32 score;
            u8 _34[0x44 - 0x34];
            u16 credits_highscore;
            CSLocation cs_airship_location;
            u8 nabbit_world_id[2];
            u8 _4b;
            u8 _4c;
            u8 _4d;
            u8 _4e;                                 // chibiYoshiItem (?)
            u8 _4f;
            u8 _50;
            u8 _51;
            u8 _52;
            u8 _53;
            u8 _54;
            ChibiYoshiAvailableFlag cs_chibi_yoshi_flag;
            ActiveChibiYoshi active_chibi_yoshi;
            u8 _57;
            u8 _58;
            u8 _59;
            u8 balloon_chibi_yoshi_reappear_counter;
            u8 bubble_chibi_yoshi_reappear_counter;
            u8 ambush_item_reappear_counter[4];    // TODO: Map out order
            u8 ambush_items[4];                    // TODO: Figure out values, maybe PlayerMode but untested
            bool is_nabbit_in_world[7];
            LevelStat level_stat;
            LevelStarCoinFlag level_star_coins[41];
            InventoryItem inventory[10];
            AmbushData ambush;
            Records records;
            u8 caught_nabbit_flags;               // TODO: Figure out flags
            u8 padding[3];
            u32 crc32;
        };
        static_assert(sizeof(SaveSlot) == 0x204, "SaveMgr::FileData::SaveSlot size mismatch");

        struct SaveSlots
        {
            SaveSlot nsmbu[3];
            SaveSlot nslu[3];
        };
        static_assert(sizeof(SaveSlots) == 0xC18, "SaveMgr::FileData::SaveSlots size mismatch");

        struct ChallengeReplay
        {
            bool is_valid;
            u8 completion_player;               // TODO: Check which player each value is
            u16 _2;
            FFLStoreData completion_mii;
            u32 high_score;
            u32 crc32;
        };
        static_assert(sizeof(ChallengeReplay) == 0x6C, "SaveMgr::FileData::ChallengeReplay size mismatch");

        struct ChallengeData
        {
            bool is_valid;
            u8 num_category_medals[5];          // TODO: Figure out categories
            u8 _6;
            u8 _7;
            ChallengeReplay replays[80];
            u8 _21c8[0x3608 - 0x21c8];
            u32 crc32;
        };
        static_assert(sizeof(ChallengeData) == 0x360C, "SaveMgr::FileData::ChallengeData size mismatch");

        struct BoostRushData
        {
            u8 _0;
            u8 _1;
            u8 _2;
            u8 _3;
            u32 high_scores[32];                 // Stored in hundredths of a second
            u8 _84[0xA4 - 0x84];
            u32 crc32;
        };
        static_assert(sizeof(BoostRushData) == 0xA8, "SaveMgr::FileData::BoostRushData size mismatch");

        struct CoinEditCoin
        {
            u8 file;
            u8 area;
            bool exists;
            u8 _3; // TODO: padding that can be removed?
            struct
            {
                u16 x;
                u16 y;
            } pos;
        };
        static_assert(sizeof(CoinEditCoin) == 0x8, "SaveMgr::FileData::CoinEditCoin size mismatch");

        struct CoinEditStarCoin
        {
            u8 file;
            u8 area;
            u8 _2;                              // Possibly "bool exists;" like in CoinEditCoin?
            u8 _3;
            sead::Vector2f pos;
        };
        static_assert(sizeof(CoinEditStarCoin) == 0xC, "SaveMgr::FileData::CoinEditStarCoin size mismatch");

        struct CoinEditLevel
        {
            CoinEditCoin coins[300];
            CoinEditStarCoin star_coins[3];
        };
        static_assert(sizeof(CoinEditLevel) == 0x984, "SaveMgr::FileData::CoinEditLevel size mismatch");

        struct CoinEditData
        {
            CoinEditLevel levels[10];
            u8 unlocked_levels[12];
            u32 crc32;
        };
        static_assert(sizeof(CoinEditData) == 0x5F38, "SaveMgr::FileData::CoinEditData size mismatch");

        struct Statistics
        {
            u32 total_play_time;
            u32 story_play_time;
            u32 levels_played;
            u32 levels_played_1p;
            u32 levels_played_2p;
            u32 levels_played_3p;
            u32 levels_played_4p;
            u32 levels_played_special;
            u32 nabbits_chased;
            u32 super_guides; // TODO: Is this seen or used?
            u32 boost_rush_played;
            u32 boost_rush_played_1p;
            u32 boost_rush_played_2p;
            u32 boost_rush_played_3p;
            u32 boost_rush_played_4p;
            u32 boost_rush_played_special;
            u32 boost_rush_played_mii;
            u32 coin_battles_played;
            u32 coin_battles_played_1p;
            u32 coin_battles_played_2p;
            u32 coin_battles_played_3p;
            u32 coin_battles_played_4p;
            u32 coin_battles_played_special;
            u32 coin_battles_played_mii;
            u32 coin_edit_battles_played;
            u32 challenges_played;
            u32 challenges_retried; // includes both played and retries
            u32 challenge_replays_watched;
            u32 boost_mode_challenges_played;
            u32 nslu_levels_played;
            u32 _78;
            u32 _7c;
            u32 inventory_powerups_used;
            u8 story_reached_world;
            u8 story_star_coins_collected;
            bool _86;
            bool _87;
            u8 nslu_star_coins_collected;
            u8 nslu_reached_world;
            u8 challenge_gold_medals;
            u8 challenge_silver_medals;
            u8 challenge_bronze_medals;
            u8 boost_mode_challenges_completed;
            u8 padding[2];
            u32 crc32;
        };
        static_assert(sizeof(Statistics) == 0x94, "SaveMgr::FileData::Statistics size mismatch");

        struct [[gnu::packed, gnu::aligned(1)]] MiiData
        {
            u8 entry_num;
            FFLCreateID mii_ids[62];
            u8 padding[3];
            u32 crc32;
        };
        static_assert(sizeof(MiiData) == 0x274, "SaveMgr::FileData::MiiData size mismatch");

        u8 getLastSlot() const
        {
            return header.last_file;
        }

        Header header;
        SaveSlots main_slots;
        SaveSlots quick_save_slots;
        ChallengeData challenge;
        BoostRushData boost_rush;
        CoinEditData coin_edit;
        Statistics statistics;
        MiiData mii;
    };
    static_assert(sizeof(FileData) == 0xB134, "FileData size mismatch");

public:
    enum Status
    {
        cStatus_Ready = 0,
        cStatus_Reading,
        cStatus_Writing
    };
    static_assert(sizeof(Status) == 4);

    enum ReadError
    {
        cReadError_OK                       = 0,
        cReadError_FileDeviceUnavailable    = 1,
        cReadError_FileUnavailable          = -1,
        cReadError_FileInvalid              = -2
    };
    static_assert(sizeof(ReadError) == 4);

    enum WriteError
    {
        cWriteError_OK                      = 0,
        cWriteError_FileDeviceUnavailable   = -1,
        cWriteError_FileWriteFailed         = -2
    };
    static_assert(sizeof(WriteError) == 4);

public:
    // Address: 0x029D6C6C
    SaveMgr();
    // Address: 0x029D7138
    virtual ~SaveMgr() { }

    bool isSaving() const
    {
        return mStatus == cStatus_Writing || _30 != -1;
    }

    bool isSavingDone() const
    {
        return mStatus != cStatus_Writing;
    }

    const FFLStoreData& getStoreData(s32 index) const;

    void startSaveGame(u8 file);
    void startQuickSaveGame(u8 file);

    void startSaveGame()
    {
        startSaveGame(mFileData->header.last_file);
    }

    void startQuickSaveGame()
    {
        startQuickSaveGame(mFileData->header.last_file);
    }

    const FileData* getFileData() const
    {
        return mFileData;
    }

protected:
    sead::DelegateThread*   mDelegateThread;
    Status                  mStatus;
    ReadError               mReadError;
    WriteError              mWriteError;
    s32                     _20;                    //? enum
    const FileData*         mFileData;              // rp_FileData
    PersonalFileData*       mPersonalFileData;      // rp_personal_FileData
    bool                    mButtonLayoutChanged;
    u8                      _2d;
    u8                      _2e;
    u8                      _2f;
    s32                     _30;
    s64                     mInitTime;              // sead::DateTime
    s64                     mStoryPlayInitTime;     // sead::DateTime
};
static_assert(sizeof(SaveMgr) == 0x50, "SaveMgr size mismatch");
