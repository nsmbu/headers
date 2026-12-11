#pragma once

#include <heap/seadDisposer.h>

/*
ItemCreateMgr::playerBigTypeCheck(int)
ItemCreateMgr::playerTypeChengeItemNo(BlockInItem, unsigned int, bool)
ItemCreateMgr::multiChangeItemNo(BlockInItem) const
ItemCreateMgr::isPowerUpItem(ItemCreateMgr::CreateType)
ItemCreateMgr::multiPlayerItemNoSet(sead::SafeArray<ItemCreateMgr::CreateType, 4>*, BlockInItem, bool)
ItemCreateMgr::singleItemCreate(ItemCreateMgr::ItemCreateInfo const&, BlockInItem, UniqueID)
ItemCreateMgr::itemCreate_(sead::Vector3<float>&, int, int, unsigned char, UniqueID)
ItemCreateMgr::spreadItemCreate(ItemCreateMgr::ItemCreateInfo const&, UniqueID)
ItemCreateMgr::spreadChibiEggItemCreate(ItemCreateMgr::ItemCreateInfo const&, BlockInItem, int)
ItemCreateMgr::redCoinItemCreate(sead::Vector3<float>&, BlockInItem, unsigned int)
ItemCreateMgr::dropItemCreate(sead::Vector3<float>&, BlockInItem, unsigned int)
ItemCreateMgr::jugemItemCreate(sead::Vector3<float>&)
ItemCreateMgr::musasabiItemCreate(sead::Vector3<float>&, UniqueID)
ItemCreateMgr::breakBalloonItemCreate(sead::Vector3<float>&)
ItemCreateMgr::breakEggItemCreate(sead::Vector3<float>&, BlockInItem, unsigned char)
ItemCreateMgr::breakBubbleItemCreate(sead::Vector3<float>&, BlockInItem, unsigned char)
ItemCreateMgr::shootingStarCreate(sead::Vector3<float>&, unsigned char)
*/

class ItemCreateMgr
{
    // createInstance()                             Address: 0x0251DE24
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D2F80
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x0251EACC
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D2F84
    // SingletonDisposer_::vtbl                     Address: 0x100C0E50
    SEAD_SINGLETON_DISPOSER(ItemCreateMgr)

public:
    // Address: 0x0251DDF8
    ItemCreateMgr();

    // Address: 0x0251DEA4
    s32 getPlayerGameInCount();
};
//static_assert(sizeof(ItemCreateMgr) == 0x10, "ItemCreateMgr size mismatch");
