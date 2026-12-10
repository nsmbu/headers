#pragma once

#include <actor/UniqueID.h>

#include <container/seadSafeArray.h>
#include <math/seadVector.h>

class Actor;

/*
IceManager::getIceAct_() const
IceManager::beginMeltNormal_() const
IceManager::setMeltShake_() const
IceManager::beginMeltSlowEnd_() const
IceManager::setTime(int)
IceManager::resetTime()
IceManager::stopMeltShake_() const
IceManager::setNonMeltTime()
IceManager::startMelt()
IceManager::checkLowAir_(sead::Vector3<float> const&) const
IceManager::checkLowAir_() const
*/

struct IceEffectScale;

enum IceType
{
    cIceType_Square = 0,    ///< Square
    cIceType_Tate,          ///< Vertical rectangle
    cIceType_Yoko,          ///< Horizontal rectangle
    cIceType_BigSquare,     ///< Square that isn't carryable
    cIceType_BigTate,       ///< Vertical rectangle that isn't carryable
    cIceType_BigYoko,       ///< Horizontal rectangle that isn't carryable
    
    cIceType_Num
};
static_assert(cIceType_Num == 6);

class Enemy;

class IceParam
{
public:
    struct IceStatus
    {
        union
        {
            struct
            {
                u8  melt_time_type;
                u8  ice_act_1;
                u8  ice_act_2;
            };
            u32 _0;
        };

        IceStatus()
            : melt_time_type(0)
            , ice_act_1(0)
            , ice_act_2(4)
        {
        }

        IceStatus(s32 melt_time_type_, s32 ice_act_1_, s32 ice_act_2_)
            : melt_time_type(u8(melt_time_type_))
            , ice_act_1(u8(ice_act_1_))
            , ice_act_2(u8(ice_act_2_))
        {
        }
    };
    static_assert(sizeof(IceStatus) == 0x4, "IceParam::IceStatus size mismatch");

    struct IceInfo
    {
        u32                     ice_param_0;
        sead::Vector3f          position;
        sead::Vector3f          scale;
        const IceEffectScale*   effect_scale; ///< Was actually applied in NSMBW, but no longer does anything in NSMBU.
    
        static u32 makeParam(IceType type, bool unk_1 = false, u32 unk_2 = 0, bool unk_3 = false)
        {
            return (
                ((u32)type & 7) |
                ((u32)unk_1 << 12) |
                ((unk_2 & 0xF) << 24) |
                ((u32)unk_3 << 28)
            );
        }
    };
    //static_assert 
};

class IceManager
{
public:
    static const s32 cIceMaxNum = 12;

public:
    enum Proc
    {
        cProc_Ice = 0,
        cProc_Melt,
        cProc_2,
        cProc_Return
    };

    enum DestroyMode
    {
        cDestroyMode_None = 0,
        cDestroyMode_Break,
        cDestroyMode_2,
        cDestroyMode_Vanish
    };

public:
    struct TimeInfo
    {
        s16 melt;
        s16 melt_shake;
    };
    static_assert(sizeof(TimeInfo) == 4);

public:
    // Address: 0x0237CBBC
    IceManager(const Actor& owner);
    // Address: 0x0237CD54
    ~IceManager();

    // Address: 0x0237CB94
    void setIceStatus(const IceParam::IceStatus& status);

    // Address: 0x0237D068
    void initialize();

    // Address: 0x0237D540
    Proc manageProc();

    // Address: 0x0237D63C
    bool createIce(const IceParam::IceInfo* info, u32 num);

    bool createIce(IceParam::IceInfo& info)
    {
        return createIce(&info, 1);
    }

    template <s32 N>
    bool createIce(IceParam::IceInfo (&info_array)[N])
    {
        return createIce(info_array, N);
    }

    // Address: 0x0237CCC8
    void removeIce();

    void setIce(bool enable)
    {
        mHasIce = enable;
    }

    bool hasIce() const
    {
        return mHasIce;
    }

    // Address: 0x0237D934
    void breakEffect() const;

    bool isYoganDive() const
    {
        return mYoganDive;
    }

    bool isDrcBreakSound() const
    {
        return mDrcBreakSound;
    }

    bool isDestroy() const
    {
        return mDestroyMode != cDestroyMode_None;
    }

    DestroyMode getDestroyMode() const
    {
        return DestroyMode(mDestroyMode);
    }

    void setPlayerNo(s8 player_no)
    {
        mPlayerNo = player_no;
    }

protected:
    u8                                          mIceNum;
    sead::SafeArray<UniqueID, cIceMaxNum>       mIceID;
    IceParam::IceStatus                         mIceStatus;
    TimeInfo*                                   mTimeInfo;
    Enemy*                                      mOwner;
    s16                                         mTimer1;
    s16                                         mTimer2;
    bool                                        mHasIce;  // Maybe?
    bool                                        mPermanent; // Maybe??
    bool                                        mYoganDive;
    bool                                        mDrcBreakSound;
    u8                                          _48;
    u8                                          _49;
    s8                                          mDestroyMode;
    s8                                          mPlayerNo;
    u8                                          _4c;
};
static_assert(sizeof(IceManager) == 0x50, "IceManager size mismatch");
