#pragma once

#include <heap/seadDisposer.h>

/*
NextGoTo::searchNextNum(unsigned int*, unsigned char, float, float)
NextGoTo::setOwnNextData_(unsigned char, unsigned char)
NextGoTo::getNextDataFileNo_(unsigned char, unsigned char)
NextGoTo::getDokanType()
NextGoTo::areaIn()
NextGoTo::execute()
NextGoTo::changeScene_()
NextGoTo::getNextGotoWipeType_()
NextGoTo::simpleChangeScene(unsigned char)
NextGoTo::simpleChangeScene(unsigned char, unsigned char)
NextGoTo::simpleChangeScene(unsigned char, unsigned char, sead::Vector2<float>)
*/

class NextGoTo
{
    // createInstance()                             Address: 0x0269B0D8
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101DB064
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x0269BA30
    // SingletonDisposer_::sStaticDisposer          Address: 0x101DB068
    // SingletonDisposer_::vtbl                     Address: 0x100E6194
    SEAD_SINGLETON_DISPOSER(NextGoTo)

public:
    enum Kind
    {
        cKind_Normal = 0,
        cKind_CheckPoint,
        cKind_Door,
        cKind_DokanD,
        cKind_DokanU,
        cKind_DokanR,
        cKind_DokanL,
        cKind_Fall,
        cKind_HipAttack,
        cKind_Slip,
        cKind_10,
        cKind_Normal_11,
        cKind_Normal_12,
        cKind_Normal_13,
        cKind_Door_14,
        cKind_DoorBoss,
        cKind_DokanD_Mame,
        cKind_DokanU_Mame,
        cKind_DokanR_Mame,
        cKind_DokanL_Mame,
        cKind_JumpL,
        cKind_Vine,
        cKind_JumpR,
        cKind_ShiroBoss,
        cKind_FinalBoss,
        cKind_Ambush,
        cKind_Normal_26,
        cKind_27,
        cKind_BoxingKoopaJr,
        cKind_Credits_P1,
        cKind_Credits_P2,
        cKind_Credits_P3,
        cKind_Credits_P4,
        cKind_Title,
        cKind_Ambush_ChibiYoshi,

        cKind_Num
    };
    static_assert(sizeof(Kind) == 0x4, "NextGoTo::Kind size mismatch");
    static_assert(cKind_Num == 35);

public:
    // Address: 0x0269B074
    NextGoTo();
    // Address: 0x0269B158
    ~NextGoTo();

    // Address: 0x0269B87C
    void setChangeSceneNextDat(u8 file_no, u8 next_goto_no);
    // Address: 0x0269B8C4
    bool isDifferNextDataSet(u8 file_no, u8 next_goto_no);

    void requestChangeScene()
    {
        mRequestChangeScene = true;
    }

protected:
    u32     _10[(0x30 - 0x10) / sizeof(u32)];
    bool    mNextGotoSet;
    bool    mRequestChangeScene;
    u32     mFaderType; // Maybe?
};
static_assert(sizeof(NextGoTo) == 0x38, "NextGoTo size mismatch");
