#pragma once

#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>

/*
SwitchFlagMgr::courseInInit()
SwitchFlagMgr::clrPswitch()
SwitchFlagMgr::setPswitchTimer(SwitchFlagMgr::PswitchType, int)
SwitchFlagMgr::setPswitchBgm(SwitchFlagMgr::PswitchType, int)
SwitchFlagMgr::areaInInit(unsigned char, int)
SwitchFlagMgr::clearTime()
SwitchFlagMgr::checkPswitch(SwitchFlagMgr::PswitchType)
SwitchFlagMgr::execute()
SwitchFlagMgr::flagExecute()
SwitchFlagMgr::pswitchExecute()
SwitchFlagMgr::bgmCheck()
SwitchFlagMgr::checkEventMove()
SwitchFlagMgr::checkPlayerAllDie()
SwitchFlagMgr::offPswitch(SwitchFlagMgr::PswitchType)
SwitchFlagMgr::getPswitchTimer(SwitchFlagMgr::PswitchType)
SwitchFlagMgr::getPswitchBgm(SwitchFlagMgr::PswitchType)
SwitchFlagMgr::switchBitToFlagNo(unsigned long)
SwitchFlagMgr::setSwitchTime(int, int)
SwitchFlagMgr::checkPswitchMove()
SwitchFlagMgr::onPswitch(SwitchFlagMgr::PswitchType, int)
SwitchFlagMgr::waterSwichYposEntry(int, WaterSwitchFlag const&)
SwitchFlagMgr::getWaterSwichYpos(int)
SwitchFlagMgr::getWaterSwichYposOffset(int)
SwitchFlagMgr::getWaterSwichMode(int)
SwitchFlagMgr::getWaterSwichFlagBit(int)
SwitchFlagMgr::getWaterSwichStart(int)
*/

/**
 * @details Combination of NSMBW's @c dSwitchFlagMng_c & @c dPSwManager_c
 */
class SwitchFlagMgr
{
    // createInstance()                             Address: 0x0269BB7C
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101DB06C
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x0269D88C
    // SingletonDisposer_::sStaticDisposer          Address: 0x101DB070
    // SingletonDisposer_::vtbl                     Address: 0x100E62E4
    SEAD_SINGLETON_DISPOSER(SwitchFlagMgr)

public:
    static const s32 cFlag_Num = 64;

    enum PswitchType
    {
        cPswitchType_Num = 3
    };

    enum FlagType
    {
        cFlagType_Normal = 0,
        cFlagType_GreenCoin,
        cFlagType_Switch,
        cFlagType_SwitchMultiUse
    };

protected:
    struct FlagStruct1
    {
        u32 duration;   // In seconds
        u32 _4;
        u8  flag;
    };
    static_assert(sizeof(FlagStruct1) == 0xC);

    struct FlagStruct2
    {
        u64 _0;
        f32 _8;
        f32 _c;
        u8  _10;
        u8  _11;
    };
    static_assert(sizeof(FlagStruct2) == 0x18);

public:
    // duration: 0 = permanent, N = 10 * N sec
    /**
     * @param duration 0 = permanent, N = 10*N seconds.
     * @param activate Just a bool.
     * @param timed_reverse Just a bool.
     * @param type See @c SwitchFlagMgr::FlagType
     * @par Address: 0x0269CD68
     */
    void switchProc(u8 flag_bit, u8 duration, u8 activate, u8 timed_reverse = false, bool = false, s32 = 0, s32 type = cFlagType_Normal);

    // Address: 0x0269D654
    u64 calcFlagToBit(u8 event_id_1, u8 event_id_2);

    u64 getSwitchFlag() const
    {
        return mSwitchFlag;
    }

    bool isActivated(u8 flag_bit) const
    {
        return mSwitchFlag & (1ULL << flag_bit);
    }

    u32 checkPSwitch(PswitchType type);

    bool isPSwitch()
    {
        return checkPSwitch(PswitchType(0)) != 0;
    }

protected:
    u64                                     mSwitchFlag;
    sead::SafeArray<FlagStruct1, cFlag_Num> _18;
    sead::SafeArray<FlagStruct2, cFlag_Num> _318;
    u32                                     _918[(0x91C - 0x918) / sizeof(u32)];
    u32                                     mPSwitchFlag;
    sead::SafeArray<u32, cPswitchType_Num>  _920;
    sead::SafeArray<s32, cPswitchType_Num>  mPSwitchTimer;
    u32                                     _938[(0x940 - 0x938) / sizeof(u32)];
};
static_assert(sizeof(SwitchFlagMgr) == 0x940, "SwitchFlagMgr size mismatch");
