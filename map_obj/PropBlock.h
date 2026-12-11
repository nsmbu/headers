#pragma once

#include <map_obj/CarryBlockBase.h>

// vtbl Address: 0x1014CF64
class PropBlock : public CarryBlockBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EB87C
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EB880
    SEAD_RTTI_OVERRIDE(PropBlock, CarryBlockBase)

public:
    // Address: 0x02868440
    PropBlock(const ActorCreateParameter& param);
    // Address: 0x028694D4
    ~PropBlock() override;

protected:
    // Address: 0x02868778
    Result create() override;
    // Address: 0x02868918
    bool draw() override;

    // Address: 0x028688C8
    void executeMain_() override;

    // Address: 0x0286894C
    void calcModel_() override;

    // Address: 0x02868660
    void createModel_();

public:
    // StateID_Carry         Address: 0x102272E8
    // initializeState_Carry Address: 0x02868B3C
    // executeState_Carry    Address: 0x02868B40
    // finalizeState_Carry   Address: 0x02868BAC
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(PropBlock, Carry);
    
protected:
    u32 _1800[(0x1C4C - 0x1800) / sizeof(u32)];
};
static_assert(sizeof(PropBlock) == 0x1C50, "PropBlock size mismatch");
