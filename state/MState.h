#pragma once

#include <state/MStateID.h>
#include <state/StateIf.h>

template <typename T>
class MState : public StateIf
{
public:
    MState(T& owner)
        : mOwner(owner)
        , mID(nullptr)
    {
    }

    T& getOwner() const { return mOwner; }

    const StateID* getID() const override { return mID; }
    void setID(const MStateID<T>* state_id) { mID = state_id; }

    void initialize()
    {
        mID->initializeState(mOwner);
    }

    void execute() override
    {
        mID->executeState(mOwner);
    }

    void finalize()
    {
        mID->finalizeState(mOwner);
    }

protected:
    T&                  mOwner;
    const MStateID<T>*  mID;
};
static_assert(sizeof(MState<int>) == 0xC, "MState size mismatch");
