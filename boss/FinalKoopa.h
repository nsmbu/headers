#pragma once

#include <boss/BossBase.h>

#include <ptcl/seadPtclSystem.h>

// TODO: Finish the rest of the ~300 symbols

// vtbl Address: 0x10016098
class FinalKoopa : public BossBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA058
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA078
    SEAD_RTTI_OVERRIDE(FinalKoopa, BossBase);

public:
    // Address: 0x0207E3F4
    FinalKoopa(const ActorCreateParameter& param);
    ~FinalKoopa() override { }

    // Address: 0x0207FE78
    bool execute() override;
    // Address: 0x02080050
    void postExecute(MainState state) override;
    // Address: 0x02080100
    bool draw() override;
public:
    // Address: 0x0208E268
    static void breathFireEmitterCallback(nw::eft::EmitterPostCalcArg& arg);
};
//static_assert(sizeof(FinalKoopa) == 0x6728, "FinalKoopa size mismatch");
