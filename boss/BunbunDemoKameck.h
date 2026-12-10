#pragma once

#include <enemy/Enemy.h>

// vtbl Address: 0x1000D274
class BunbunDemoKameck : public Enemy
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9F3C
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9F38
    SEAD_RTTI_OVERRIDE(BunbunDemoKameck, Enemy);

public:
    // Address: 0x0206489C
    BunbunDemoKameck(const ActorCreateParameter& param);
    ~BunbunDemoKameck() override { }

    // Address: 0x02064B90
    Result create() override;
    // Address: 0x02064C64
    bool execute() override;
    // Address: 0x02064CB0
    bool draw() override;

public:
    // StateID_DemoWait             Address: 0x101F1BAC
    // initializeState_DemoWait     Address: 0x02065A70
    // executeState_DemoWait        Address: 0x02065A74
    // finalizeState_DemoWait       Address: 0x02065A78
    DECLARE_STATE_ID(BunbunDemoKameck, DemoWait);
    // StateID_DemoStart            Address: 0x0101F1BCC
    // initializeState_DemoStart    Address: 0x02064D60
    // executeState_DemoStart       Address: 0x02064E30
    // finalizeState_DemoStart      Address: 0x02064CF8
    DECLARE_STATE_ID(BunbunDemoKameck, DemoStart);
    // StateID_DemoMagic            Address: 0x101F1BEC
    // initializeState_DemoMagic    Address: 0x02064FCC
    // executeState_DemoMagic       Address: 0x02065124
    // finalizeState_DemoMagic      Address: 0x02065A7C
    DECLARE_STATE_ID(BunbunDemoKameck, DemoMagic);
    // StateID_DemoEnd              Address: 0x101F1C0C
    // initializeState_DemoEnd      Address: 0x02065A80
    // executeState_DemoEnd         Address: 0x02065A84
    // finalizeState_DemoEnd        Address: 0x02065A88
    DECLARE_STATE_ID(BunbunDemoKameck, DemoEnd);

protected:
    // Address: 0x02064960
    void createModel_();    

    // Address: 0x02064A58
    void calcModel_();

    // Address: 0x02064CE0
    Angle getDirAngle_();
};
//static_assert(sizeof(BunbunDemoKameck) == 0x1928, "BunbunDemoKameck size mismatch");
