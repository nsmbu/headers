#pragma once

#include <heap/seadDisposer.h>
#include <math/seadVector.h>

/*
QuakeMgr::getRandom(int) const
QuakeMgr::shockMotorPattern(signed char, QuakeMgr::TypeShockPattern, int, bool)
QuakeMgr::startQuake(signed char, QuakeMgr::TypeQuake, int, bool)
QuakeMgr::startQuakeAll(QuakeMgr::TypeQuake, int, bool)
QuakeMgr::stopQuake()
*/

class QuakeMgr
{
    // createInstance()                             Address: 0x024C47B4
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D1660
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024C4F14
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D1664
    // SingletonDisposer_::vtbl                     Address: 0x100B7CF0
    SEAD_SINGLETON_DISPOSER(QuakeMgr)

public:
    enum TypeShock
    {
        cTypeShock_4 = 4,
        cTypeShock_5,
        cTypeShock_PlayerImpact = 8,
        cTypeShock_PlayerRepeat,
        cTypeShock_Pow = 12,
        cTypeShock_Max = 26
    };

    enum ShockFlag
    {
        cShockFlag_ShockCamera  = 1 << 0,
        cShockFlag_ShockMotor   = 1 << 1
    };

    enum Flag
    {
        cTypeFlag_Small    = 1 << 0,
        cTypeFlag_Normal   = 1 << 1,
        cTypeFlag_Big      = 1 << 2
    };

    enum TypeShockPattern
    {
        
    };

    enum TypeQuake
    {
        
    };

public:
    // Address: 0x024C46CC
    QuakeMgr();

    // Address: 0x024C4B78
    void shockCamera(s8 player_no, TypeShock type, s32);
    // Address: 0x024C4AEC
    void shockMotor(s8 player_no, TypeShock type, s32 = 0, bool motor_related = false);

    // Address: 0x024C4BD8
    void startShock(s8 player_no, TypeShock type, s32 shock_flag, s32 combo_flag, bool motor_related);
    // Address: 0x024C4D3C
    void startShockAll(TypeShock type, s32 shock_flag, s32 combo_flag, bool);

    // Address: 0x024C4870
    void execute();

    u32 getFlag() const
    {
        return mFlag;
    }

    const sead::Vector2f& getOffset() const
    {
        return mOffset;
    }

protected:
    u32             _10[(0x38 - 0x10) / sizeof(u32)];
    u32             mFlag;
    u32             _3c[(0x4C - 0x3C) / sizeof(u32)];
    sead::Vector2f  mOffset;
    u32             _54;
};
static_assert(sizeof(QuakeMgr) == 0x58, "QuakeMgr size mismatch");
