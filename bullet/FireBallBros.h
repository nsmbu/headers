#pragma once

#include <bullet/FireBallBase.h>

// vtbl Address: 0x1003B710
class FireBallBros : public FireBallBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA310
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA314
    SEAD_RTTI_OVERRIDE(FireBallBros, FireBallBase)

public:
    // Address: 0x021719B4
    FireBallBros(const ActorCreateParameter& param);
    ~FireBallBros() override { }

    // Address: 0x02171F7C
    Result destroy() override;
    // Address: 0x021728b0
    void blockHitInit() override;

    // StateID_Move            Address: 0x101F80F4
    // initializeState_Move    Address: 0x02171C04
    // executeState_Move       Address: 0x02171D54
    // finalizeState_Move      Address: 0x021728F0
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(FireBallBros, Move)
    // StateID_Kill            Address: 0x101F8118
    // initializeState_Kill    Address: 0x02171F34
    // executeState_Kill       Address: 0x02171F74
    // finalizeState_Kill      Address: 0x02171F78
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(FireBallBros, Kill)

    // Address: 0x02171F80
    bool initialize() override;
    // Address: 0x02171Fe4
    bool createCheck() override;
    // Address: 0x02172010
    void setCc() override;
    // Address: 0x02172094
    void fireEffect() override;
    // Address: 0x02172160
    void decFireBallCount_() override;
    // Address: 0x02172188
    void beginYoganSplash(f32) override;

    // TODO: inline
    void setSakaSpeed();

    // Address: 0x02171A34
    static void ccCallback(Collision* cc_self, Collision* cc_other);
};
//static_assert(sizeof(FireBallBros) == 0x1B78, "FireBallBros size mismatch");
