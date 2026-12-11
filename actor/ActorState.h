#pragma once

#include <actor/ActorCollision.h>
#include <state/MStateMgr.h>
#include <state/MMultipleStateMgr.h>

// vtbl Address: 0x10000EC8
class ActorState : public ActorCollision
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9CDC
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9CE0
    SEAD_RTTI_OVERRIDE(ActorState, ActorCollision)

public:
    // Address: 0x0200A9C0
    ActorState(const ActorCreateParameter& param);
    ~ActorState() override { }

    void executeState()
    {
        mStateMgr.executeState();
    }

    void changeState(const StateID& state_id)
    {
        mStateMgr.changeState(state_id);
    }

    bool isState(const StateID& state_id) const
    {
        return *mStateMgr.getStateID() == state_id;
    }

    bool isOldState(const StateID& state_id) const
    {
        return *mStateMgr.getOldStateID() == state_id;
    }

    const StateID* getState() const
    {
        return mStateMgr.getStateID();
    }

protected:
    MStateMgr<ActorState>   mStateMgr;
  //u32                     _17c4[4 / sizeof(u32)]; // Alignment???
};
static_assert(sizeof(ActorState) == 0x17C8, "ActorState size mismatch");

// vtbl Address: 0x10001048
class ActorMultiState : public ActorCollision
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9CE4
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9CE8
    SEAD_RTTI_OVERRIDE(ActorMultiState, ActorCollision)

public:
    // Address: 0x0200AA8C
    ActorMultiState(const ActorCreateParameter& param);
    ~ActorMultiState() override { }

    void executeState()
    {
        mStateMgr.executeState();
    }

    virtual void changeState(const StateID& state_id)
    {
        mStateMgr.changeState(state_id);
    }

    bool isState(const StateID& state_id) const
    {
        return *mStateMgr.getStateID() == state_id;
    }

    bool isOldState(const StateID& state_id) const
    {
        return *mStateMgr.getOldStateID() == state_id;
    }

    bool isMainState(const StateID& state_id) const
    {
        return *mStateMgr.getMainStateID() == state_id;
    }

protected:
    MMultipleStateMgr<ActorMultiState> mStateMgr;
};
static_assert(sizeof(ActorMultiState) == 0x17C8, "ActorMultiState size mismatch");
