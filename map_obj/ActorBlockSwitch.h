#pragma once

#include <actor/Profile.h>
#include <map_obj/ActorBlockBase.h>

// vtbl Address: 0x100EF330
class ActorBlockSwitch : public ActorBlockBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EB050
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EB054
    SEAD_RTTI_OVERRIDE(ActorBlockSwitch, ActorBlockBase);

public:
    enum SwitchType : u32
    {
        cSwitchType_Hatena  = 0,
        cSwitchType_Pswitch = 1
    };

public:
    // Address: 0x026BA304
    ActorBlockSwitch(const ActorCreateParameter& param);
    // Address: 0x026BAF80
    virtual ~ActorBlockSwitch() { }

protected:
    // Address: 0x026BA370
    Result create() override;

public:
    // Address: 0x026BA8D4
    void blockUpMoveDiffer() override;
    // Address: 0x026BA8DC
    void blockDownMoveDiffer() override;

    // Address: 0x026BA828
    void moveFinish(bool down);
    // Address: 0x026BA4FC
    void createSwitch(bool down);

    // Address: 0x026BA8E4
    void objbgHitCheck();

    // StateID_BlockWait            Address: 0x1021EF74
    // initializeState_BlockWait    Address: 0x026BAF78
    // executeState_BlockWait       Address: 0x026BAA5C
    // finalizeState_BlockWait      Address: 0x026BAF7C
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(ActorBlockSwitch, BlockWait);

public:
    SwitchType getSwitchType() const
    {
        return mSwitchType;
    }

    void setSwitchType(SwitchType type)
    {
        mSwitchType = type;
    }

public:
    // Address: 0x100EF29C
    static const ActorData cCreateInfo;

protected:
    SwitchType  mSwitchType;
    u8          _1cc4;
};
static_assert(sizeof(ActorBlockSwitch) == 0x1CD8, "ActorBlockSwitch size mismatch");
