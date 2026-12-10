#pragma once

#include <collision/Collision.h>

class Enemy;

class FumiCcInfo
{
public:
    FumiCcInfo(Collision* cc_self, Collision* cc_other)
        : mCcSelf(cc_self)
        , mCcOther(cc_other)
    {
    }

    // Address: 0x023311B4
    f32 getFumiRevision() const;

protected:
    Collision*    mCcSelf;
    Collision*    mCcOther;
};

class UniqueFumiCheckInf
{
public:
    virtual bool operate(bool*, Enemy*, const FumiCcInfo&) const = 0;
};
static_assert(sizeof(UniqueFumiCheckInf) == 0x4, "UniqueFumiCheckInf size mismatch");

class NonUniqueFumiCheck : public UniqueFumiCheckInf
{
public:
    // Address: 0x02331208
    bool operate(bool*, Enemy*, const FumiCcInfo&) const override;
};
static_assert(sizeof(NonUniqueFumiCheck) == sizeof(UniqueFumiCheckInf));

class MugenComboFumiCheck : public UniqueFumiCheckInf
{
public:
    // Address: 0x02331218
    bool operate(bool*, Enemy*, const FumiCcInfo&) const override;
};
static_assert(sizeof(MugenComboFumiCheck) == sizeof(UniqueFumiCheckInf));

class EnemyFumiCheck
{
public:
    EnemyFumiCheck(Enemy* enemy, UniqueFumiCheckInf* fumi_check_inf)
        : mEnemy(enemy)
        , mFumiCheckInf(fumi_check_inf)
        , mFumiRevType(0)
    {
    }

    // Address: 0x0232F6F4
    u8 operate(FumiCcInfo const&) const;

    void setFumiRevType(u8 type)
    {
        mFumiRevType = type;
    }

public:
    // Address: 0x102010BC
    static const NonUniqueFumiCheck cNonUniqueFumiCheck;
    // Address: 0x102010C0
    static const MugenComboFumiCheck cMugenComboFumiCheck;

protected:
    Enemy*              mEnemy;
    UniqueFumiCheckInf* mFumiCheckInf;
    u8                  mFumiRevType;
};
static_assert(sizeof(EnemyFumiCheck) == 0xC, "EnemyFumiCheck size mismatch");

class EnemyFumiProc
{
public:
    /**
    * @brief Defines the classification of player-enemy stomp and collision interactions.
    * @note "Fumi" (踏み) translates to "stomp" in Japanese.
    */
    enum FumiResult
    {
        cFumiResult_Hit = 0,  ///< **Lateral Impact:** Moving into the enemy (also includes penguin slides & slope slides).
        cFumiResult_Fumi,     ///< **Standard Stomp:** Jumping onto the enemy (e.g. normal jumps, ground pounds).
        cFumiResult_MameFumi, ///< **Mini Stomp:** Jumping onto the enemy as Mini ("Mame") Mario. Also includes Mini Mario's spin-jump.
        cFumiResult_SpinFumi  ///< **Spin Stomp:** Spin-jumping onto the enemy. Also includes Propeller Mario drills.
    };

public:
    EnemyFumiProc(Enemy* enemy, UniqueFumiCheckInf* fumi_check_inf)
        : mFumiCheck(enemy, fumi_check_inf)
    {
    }

    void setFumiRevType(u8 type)
    {
        mFumiCheck.setFumiRevType(type);
    }

    // Address: 0x0232F818
    FumiResult operate(const FumiCcInfo& info) const;

    // Address: 0x0232F6F4
    FumiResult vsPlayerCheck(const FumiCcInfo& info) const;
    // Address: 0x0232F7C4
    FumiResult vsYoshiCheck(const FumiCcInfo& info) const;

    FumiResult operate(Collision* cc_self, Collision* cc_other)
    {
        FumiCcInfo info(cc_self, cc_other);
        return operate(info);
    }

protected:
    EnemyFumiCheck mFumiCheck;
};
static_assert(sizeof(EnemyFumiProc) == 0xC, "EnemyFumiProc size mismatch");
