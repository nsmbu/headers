#pragma once

#include <bullet/IceBallBase.h>

#include <hostio/seadHostIODummy.h>

class IceBallPakkun : public IceBallBase
{
    // No RTTI override

public:
    // Address: 0x02182078
    IceBallPakkun(const ActorCreateParameter& param);
    ~IceBallPakkun() override { }

    // StateID_Move             Address: 0x101F8758
    // initializeState_Move     Address: 0x02182F24
    // executeState_Move        Address: 0x02182F34
    // finalizeState_Move       Address: 0x021838A4
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(IceBallPakkun, Move)

    // Address: 0x0218283C
    bool initialize_() override;

    // Address: 0x02182C04
    bool checkBg_() override;

    // Address: 0x02183130
    bool iceEffect_() override;

    // StateID_MoveFar          Address: 0x101F8734
    // initializeState_MoveFar  Address: 0x02182CD4
    // executeState_MoveFar     Address: 0x02182CE8
    // finalizeState_MoveFar    Address: 0x021838A0
    DECLARE_STATE_VIRTUAL_ID_BASE(IceBallPakkun, MoveFar)

    // Address: Deleted
    void genParamGUI(sead::hostio::Context* ctx);

    // Address: 0x02182690
    bool calcSpeed_();

    // Address: 0x021820F4
    static void ccCallback(Collision* cc_self, Collision* cc_other);

    void setExcludeActor(const UniqueID& id)
    {
        mExcludeActor = id;
    }

    const UniqueID& getExcludeActor() const
    {
        return mExcludeActor;
    }

protected:
    // Address: 0x1003F434
    static const BgCollisionData cIceBallFoot;
    // Address: 0x1003F440
    static const BgCollisionData cIceBallHead;
    // Address: 0x1003F44C
    static const BgCollisionData cIceBallWall;

    // Address: 0x101F86A0
    static const f32 cSpeedTblUpper[8];
    // Address: 0x101F86C0
    static const f32 cSpeedTblUnder[8];
    // Address: 0x101F86E0
    static const f32 cSpeedTblRight[8];
    // Address: 0x101F8700
    static const f32 cSpeedTblLeft[8];

protected:
    u8              _1a40;
    UniqueID        mExcludeActor;
    u32             _1a48[(0x1A50 - 0x1A48) / sizeof(u32)];
};
static_assert(sizeof(IceBallPakkun) == 0x1A50, "IceBallPakkun size mismatch");
