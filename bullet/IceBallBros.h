#pragma once

#include <bullet/IceBallBase.h>

// vtbl Address: 0x1003EFC8
class IceBallBros : public IceBallBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA348
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA34C
    SEAD_RTTI_OVERRIDE(IceBallBros, IceBallBase)

public:
    // Address: 0x02180EEC
    IceBallBros(const ActorCreateParameter& param);
    ~IceBallBros() override { }

    // Address: 0x02181DF0
    void blockHitInit() override;

    // StateID_Move            Address: 0x101F8658
    // initializeState_Move    Address: 0x02181338
    // executeState_Move       Address: 0x02181414
    // finalizeState_Move      Address: 0x02181ED4
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(IceBallBros, Move)
    // StateID_Kill            Address: 0x101F867C
    // initializeState_Kill    Address: 0x02181578
    // executeState_Kill       Address: 0x021815B8
    // finalizeState_Kill      Address: 0x021815Bc
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(IceBallBros, Kill)

    // Address: 0x021815C0
    bool initialize_() override;

    // Address: 0x021816A4
    void initializeMoveSpeed_() override;

    // Address: 0x02181ED8
    bool iceEffect_() override;

    // Address: 0x02180F70
    static void ccCallback(Collision* cc_self, Collision* cc_other);
};
//static_assert(sizeof(IceBallBros) == 0x1B60, "IceBallBros size mismatch");
