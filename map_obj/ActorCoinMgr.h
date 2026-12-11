#pragma once

#include <utility/Direction.h>

#include <heap/seadDisposer.h>
#include <math/seadVector.h>

class Actor;

/*
ActorCoinMgr::SingletonDisposer_::~SingletonDisposer_()
ActorCoinMgr::SingletonDisposer_::~SingletonDisposer_()
ActorCoinMgr::SingletonDisposer_::~SingletonDisposer_()
ActorCoinMgr::createInstance(sead::Heap*)
ActorCoinMgr::deleteInstance()
ActorCoinMgr::ActorCoinMgr()
ActorCoinMgr::ActorCoinMgr()
ActorCoinMgr::clearAreaNiceCoinBuffer()
ActorCoinMgr::clearAreaChangeThroughCoin()
ActorCoinMgr::clearAreaCoinCount()
ActorCoinMgr::entryThroughCoin(sead::Vector2<float> const&, int, unsigned int, BgCollision const*)
ActorCoinMgr::executeThroughCoin()
ActorCoinMgr::entrySpcialCoin(ActorCoinMgr::SpecialCoinInfo const*)
ActorCoinMgr::getConditionCoin(ActorCoinMgr::SpecialCoinInfo const*)
ActorCoinMgr::changeConditionCoin(ActorCoinMgr::SpecialCoinInfo const*)
ActorCoinMgr::createActorCoinDispOutDown(signed char)
ActorCoinMgr::createCommonActorCoinJump(ActorCoinMgr::CoinJumpCreateInfo*, sead::Vector3<float>&, int, Dir, int)
ActorCoinMgr::createTatsunonActorCoinJump(ActorCoinMgr::CoinJumpCreateInfo*, sead::Vector3<float>&, int, Dir, int)
ActorCoinMgr::createActorCoinJumpBattle(ActorCoinMgr::CoinJumpCreateInfo*, sead::Vector3<float>&, int, Dir)
ActorCoinMgr::dirJumpReverse(Dir&)
ActorCoinMgr::createActorCoinTatsunonJump(ActorCoinMgr::CoinJumpCreateInfo*, unsigned char)
ActorCoinMgr::createActorOneCoinJump(ActorCoinMgr::CoinJumpCreateInfo*, int)
ActorCoinMgr::createActorCoinBattleJump(ActorCoinMgr::CoinJumpCreateInfo*, unsigned char)
ActorCoinMgr::createWoodBoxActorCoinJump(ActorCoinMgr::CoinJumpCreateInfo*)
ActorCoinMgr::checkPlayerFromCoinLine_(sead::Vector3<float>&)
ActorCoinMgr::createActorCoinShower(sead::Vector3<float> const&, int, Dir, unsigned char, bool)
ActorCoinMgr::getAreaAllUnitCoinCount()
ActorCoinMgr::getAreaAllObjCoinCount()
ActorCoinMgr::getAreaAllCoinCount()
ActorCoinMgr::getAreaUnitCount(int)
ActorCoinMgr::getAreaBlueAllCoinCount()
ActorCoinMgr::getAreaPassCoinAllCoinCount()
ActorCoinMgr::getAreaBreakBlockAllCoinCount()
ActorCoinMgr::getCoinCountUp(signed char, int)
ActorCoinMgr::getCoin(Actor*, sead::Vector2<float> const&, signed char, unsigned long)
ActorCoinMgr::getGetAreaCoinCheck(sead::Vector2<float>&, unsigned int)
ActorCoinMgr::objBgHopCoinSet(Actor*, Actor*)
ActorCoinMgr::coinWriteChange(Actor*, sead::Vector2<float> const&, signed char, unsigned char, unsigned long)
ActorCoinMgr::hopCoinWriteChange(Actor*, sead::Vector2<float> const&, signed char, unsigned long)
ActorCoinMgr::createEatCoin(sead::Vector3<float> const&, unsigned int)
ActorCoinMgr::powBlockCoinCreate(sead::Vector3<float> const&)
ActorCoinMgr::powBlockCoinWriteChange(sead::Vector3<float> const&)
ActorCoinMgr::checkAreaPowBlockCoin(sead::Vector3<float> const&)
ActorCoinMgr::entryNiceCoinAreaEspial(unsigned int, int, int, int, unsigned char)
ActorCoinMgr::getRengaBlockCount(unsigned int, unsigned char)
ActorCoinMgr::checkFirstGetCoin(int, int)
ActorCoinMgr::entryRegularNiceCoinEspial(int, int)
ActorCoinMgr::startRegularNiceCoinTimerCountDown(int)
ActorCoinMgr::getRegularNiceCoinTimerCountDown(int)
ActorCoinMgr::getRegularNiceCoinTimer(int)
ActorCoinMgr::getRegularNiceCoinCount(int)
ActorCoinMgr::getRegularNiceBlueCoinCount(int)
ActorCoinMgr::getRegularNicePassCoinCount(int)
ActorCoinMgr::searchNiceCoin(int, int)

//!
//!
//!
    // Address: 0x026CD144
    void coinWriteChange(Actor*, const sead::Vector2f& pos, s32 player_no, u8 layer, u64, u32);
    // Address: 0x026CD230
    void hopCoinWriteChange(Actor*, const sead::Vector2f& pos, signed char, u64);
    // Address: 0x026CD428
    void createHopCoinActor(const sead::Vector2f& pos, u32, s32 player_no, bool, s32);
//!
//!
//!

*/

class ActorCoinMgr
{
    // createInstance()                             Address: 0x026CA474
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101DB43C
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x026CDF00
    // SingletonDisposer_::sStaticDisposer          Address: 0x101DB440
    // SingletonDisposer_::vtbl                     Address: 0x100F4EAC
    SEAD_SINGLETON_DISPOSER(ActorCoinMgr)

public:
    struct CoinJumpCreateInfo
    {
        sead::Vector3f pos;
        Dir dir;
        u8 count;
        u8 layer;
        u8 spawn_height;
        u8 _13;
        u8 spacing_decrease;
        u8 _15;
        u8 curve_type;
    };
    static_assert(sizeof(CoinJumpCreateInfo) == 0x18, "ActorCoinMgr::CoinJumpCreateInfo size mismatch");

public:
    // Address: 0x026CA34C
    ActorCoinMgr();

    // Address: 0x026CABB4
    void createCoinJumpDemo(const sead::Vector3f& pos, Dir dir, s32 player_no);

    // Address: 0x026CB06C
    void createActorCoinJump(CoinJumpCreateInfo* info, u32 flag = 3);
    // Address: 0x026CBA7C
    void createPlayerActorCoinJump(CoinJumpCreateInfo* info, bool alter_dir, s32 player_no);

    // Address: 0x026CBD10
    void createPlayerSowingActorCoin(const sead::Vector3f& pos, s32 player_no, s32 coin_count, s32 angle_type, Actor* eat_die_actor);

    // Address: 0x026CCE14
    void getCoinCountUp(s32 player_no, bool add_score);
};
