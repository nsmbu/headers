#pragma once

#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>

/*
no idea which is which (also they're LTO'd)
GeneralPerposeFlagMgr::findFlagData_(unsigned short, unsigned short, unsigned short)
GeneralPerposeFlagMgr::findFlagDataConst_(unsigned short, unsigned short, unsigned short) const
*/

class GeneralPerposeFlagMgr
{
    // createInstance()                             Address: 0x024C2938
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D160C
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024C2CA8
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D1610
    // SingletonDisposer_::vtbl                     Address: 0x100B7620
    SEAD_SINGLETON_DISPOSER(GeneralPerposeFlagMgr)

protected:
    struct Flag
    {
        union
        {
            struct
            {
                u16 cd_file_no;
                u16 x;
                u16 y;
                u16 data;
            };
            u64 value;
        };
    };
    static_assert(sizeof(Flag) == 0x8, "GeneralPerposeFlagMgr::Flag size mismatch");

    typedef sead::SafeArray<Flag, 256> FlagArray;
    typedef FlagArray::iterator iterator;

public:
    // Address: 0x024C29D4
    void courseIn();

    // Address: 0x024C2B10
    u16 getFlagData(u16 cd_file_no, f32 x, f32 y) const;

    // Address: 0x024C2B78
    bool setFlagData(u16 cd_file_no, f32 x, f32 y, u16 data);

    // Address: Deleted
    bool clearFlagData(u16 cd_file_no, f32 x, f32 y);

protected:
    // Address: 0x024C2A10
    static u8 calcHash_(u64 flag);

    // Address: 0x024C2A30
    iterator findFlagData_(u16 cd_file_no, u16 x, u16 y);

protected:
    FlagArray mFlag;
};
static_assert(sizeof(GeneralPerposeFlagMgr) == 0x810, "GeneralPerposeFlagMgr size mismatch");

typedef GeneralPerposeFlagMgr GeneralPurposeFlagMgr;
