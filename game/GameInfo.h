#pragma once

#include <game/GameMode.h>
#include <game/PlayerInfo.h>
#include <game/PlayRecord.h>
#include <player/PlayerEnum.h>

#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>

/*
GameInfo::searchPlayerInfoIdxByColor(PlayerInfo::PlayerColor) const
GameInfo::searchPlayerInfoIdxByType(PlayerType) const
GameInfo::searchAndGetPlayerInfoPtrByType(PlayerType)
GameInfo::swapPlayerInfo(int, int)
GameInfo::swapPlayerInfoByType(PlayerType, PlayerType, PlayerType, PlayerType)
GameInfo::swapPlayerInfoByType(PlayerType*)
GameInfo::initCoinBattle()
GameInfo::resetPersonalRankScoreAll()
GameInfo::initStarCoinMovie()
GameInfo::resetPersonalScoreAll()
GameInfo::resetPersonalRandomRankScoreAll()
GameInfo::getPlayerNo(PlayerType) const
GameInfo::getEntryNum() const
GameInfo::checkEntryBeginnerCharacter() const
GameInfo::isUsedColor(PlayerInfo::PlayerColor) const
GameInfo::initPlayerInfo()
GameInfo::clsGameInfo(int)
GameInfo::setCoinNum(int)
GameInfo::initGoToCoinBattle(int)
GameInfo::initCancelGotoCoinBattle()
GameInfo::initTitleGameInfo()
GameInfo::getEnemyCourseClearFlag() const
GameInfo::getEggType() const
GameInfo::isBubbleEgg() const
GameInfo::isBalloonEgg() const
GameInfo::isEggUsed() const
GameInfo::checkLastPlayTowerDemoId(WorldMgr::World, WorldMgr::CourseNumber)
GameMode::setDataForReplay(unsigned char)
GameMode::isWithMiiMode() const
GameMode::isNecessaryToWithMiiModeDatabase() const
GameMode::isNecessaryToDvMii() const
*/
class GameInfo
{
public:
    // Address: 0x024C1B04
    GameInfo();

    PlayerInfo& getPlayerInfo(s32 index)
    {
        return mPlayerInfo[index];
    }

    const PlayerInfo& getPlayerInfo(s32 index) const
    {
        return mPlayerInfo[index];
    }

    s32 getPlayerCoinNum(s32 index) const
    {
        return mPlayerInfo[index].coin_cnt;
    }

    void setPlayerCoinNum(s32 index, s32 num)
    {
        mPlayerInfo[index].coin_cnt = num;
    }

    s32 getCoinNum() const
    {
        return mCoinNum;
    }

    u32 getCurrentScore() const
    {
        return mCurrentScore;
    }

    bool getStarCoinCollection(u32 index) const
    {
        return mCollectedStarCoins[index];
    }

    const GameMode& getGameMode() const
    {
        return mGameMode;
    }

    PlayRecord& getPlayRecord()
    {
        return mPlayRecord;
    }

    const PlayRecord& getPlayRecord() const
    {
        return mPlayRecord;
    }

protected:
    u32                 mCheckPoint[0x14 / sizeof(u32)];    // TODO: CheckPoint
    sead::SafeArray<
        PlayerInfo,
        cPlayerNum
    >                   mPlayerInfo;
    s32                 mCoinNum;
    u32                 mCurrentScore;
    u8                  _13c;
    sead::SafeArray<
        u8,
        3
    >                   mCollectedStarCoins;
    u8                  mExistingStarCoinsFlag;
    u32                 _144[(0x15C - 0x144) / sizeof(u32)];
    GameMode            mGameMode;
    u32                 _160[(0x1A8 - 0x160) / sizeof(u32)];
    PlayRecord          mPlayRecord;
    bool                _1e0;
};
static_assert(sizeof(GameInfo) == 0x1E4, "GameInfo size mismatch");

class PermanentGameInfo
{
    // createInstance()                             Address: 0x024C2660
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D1604
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024C26F4
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D1608
    // SingletonDisposer_::vtbl                     Address: 0x100B7610
    SEAD_SINGLETON_DISPOSER(PermanentGameInfo)

public:
    GameInfo& getGameData()
    {
        return mGameData;
    }

protected:
    GameInfo mGameData;
};
static_assert(sizeof(PermanentGameInfo) == 0x1F4, "PermanentGameInfo size mismatch");
