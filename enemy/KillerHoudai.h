#pragma once

#include <actor/ActorState.h>
#include <actor/Profile.h>
#include <collision/RectangleObjBg.h>

/*
KillerHoudai::initializeState_Wait()
KillerHoudai::executeState_Wait()
KillerHoudai::finalizeState_Wait()
KillerHoudai::initializeState_Slide()
KillerHoudai::executeState_Slide()
KillerHoudai::finalizeState_Slide()
KillerHoudai::initializeState_CullWait()
KillerHoudai::executeState_CullWait()
KillerHoudai::finalizeState_CullWait()
KillerHoudai::initializeForSlide_()
KillerHoudai::initializeForMagnum_()
KillerHoudai::initializeForNormal_()
KillerHoudai::shotKillerSimple_()
KillerHoudai::callBackF(ObjBgBase*, BgCollision*)
KillerHoudai::callBackW(ObjBgBase*, BgCollision*, Dir)
KillerHoudai::createModel_()
KillerHoudai::calcModelMagnumStand_()
KillerHoudai::calcModelSlideStand_()
KillerHoudai::calcModelNormalStand_()
KillerHoudai::getKillerType_()
KillerHoudai::checkAndClearDeadKillerID_()
KillerHoudai::drawMagnumStand_()
KillerHoudai::drawSlideStand_()
KillerHoudai::drawNormalStand_()
KillerHoudai::callBack_common(Actor*, Actor*)
KillerHoudai::createNormalModel_()
KillerHoudai::createSlideModel_()
KillerHoudai::calcYPosAndScaleForSlideDraw_()
KillerHoudai::isInDisplay_()
KillerHoudai::getEmptyKillerID_()
KillerHoudai::checkAndCreateKillerForSlide_()
KillerHoudai::checkAndPlayAnim_()
*/

class AnimModelBase;
typedef AnimModelBase AnimModel;

// vtbl Address: 0x1008C448
class KillerHoudai : public ActorState
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EAAE8
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EAAEC
    SEAD_RTTI_OVERRIDE(KillerHoudai, ActorState)

public:
    // Address: 0x1008C03C
    static const ActorData cActorCreateInfo;
    // Address: 0x1008C060
    static const ActorData cActorCreateInfoMagnum;

public:
    // Address: 0x023BCC74
    KillerHoudai(const ActorCreateParameter& param);
    // Address: 0x023C0E60
    ~KillerHoudai() override { }

protected:
    // Address: 0x023BE448
    Result create() override;
    // Address: 0x023BEEAC
    bool execute() override;
    // Address: 0x023BF214
    bool draw() override;
    // Address: 0x023BF2C4
    Result destroy() override;

    // Address: 0x023BFBF8
    virtual void createMagnumModel_();

    // Address: 0x023BF418
    bool checkAndCreateKillerForNormal_() const;

protected:
    AnimModel*                          mAnimModelA;
    AnimModel*                          mAnimModelB;
    sead::SafeArray<AnimModel*, 16>     mAnimModelC;
    RectangleObjBg                      mRectObjBg;
    u32                                 _1aa0[0x50 / sizeof(u32)];
    sead::Vector3f                      _1af0;
    sead::Vector3f                      _1afc;
    sead::Vector3f                      _1b08;
    u32                                 _1b14[0xC0 / sizeof(u32)];
    sead::Vector3f                      _1bd4;
    sead::Vector3f                      _1be0;
    u32                                 _1bec[0xC0 / sizeof(u32)];
    u32                                 _1cac;
    u32                                 _1cb0;
    u32                                 _1cb4;
    u32                                 _1cb8;
    u32                                 _1cbc;
    u32                                 _1cc0;
    u32                                 _1cc4[0xC0 / sizeof(u32)];
    sead::Vector3f                      _1d84;
    sead::Vector3f                      _1d90;
    sead::Vector3f                      _1d9c;
    sead::Vector3f                      _1da8;
    f32                                 _1db4;
    f32                                 _1db8;
    f32                                 _1dbc;
    f32                                 _1dc0;
    f32                                 _1dc4;
    u32                                 _1dc8;
    u32                                 _1dcc;
    u32                                 _1dd0;
    u32                                 _1dd4;
    u32                                 _1dd8;
    u32                                 mShotCountdown;
    u32                                 _1de0;
    u32                                 _1de4;
    u32                                 _1de8;
    u32                                 _1dec;
    u8                                  _1df0;
    u8                                  _1df1;
    u8                                  _1df2;
    u8                                  _1df3;
    u32                                 _1df4;
};
static_assert(sizeof(KillerHoudai) == 0x1DF8, "KillerHoudai size mismatch");
