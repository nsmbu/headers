#pragma once

#include <state/StateIf.h>
#include <state/StateFctIf.h>
#include <state/StateID.h>

class StateMethod
{
public:
    // Address: 0x029C4A08
    StateMethod(StateFctIf& factory, const StateID& state_id);

    // Address: 0x029C4A80
    void executeStateMethod();

    // Address: 0x029C4AF0
    void changeStateMethod(const StateID& state_id);

    StateIf* getState() const { return mState; }
    const StateID* getNewStateID() const { return mNewStateID; }
    // Address: 0x029C4B88
    const StateID* getStateID() const;
    const StateID* getOldStateID() const { return mOldStateID; }

protected:
    void initializeStateLocalMethod_()
    {
        if (mNewStateID != nullptr)
        {
            mState = mFactory.build(*mNewStateID);
            mNewStateID = nullptr;
        }
    }

    void executeStateLocalMethod_()
    {
        initializeStateLocalMethod_();

        if (mState != nullptr)
            mState->execute();
    }

    void finalizeStateLocalMethod_()
    {
        if (mState != nullptr && mNewStateID != nullptr)
        {
            mOldStateID = mState->getID();
            mFactory.dispose(mState);
        }
    }

    void changeStateLocalMethod_()
    {
        finalizeStateLocalMethod_();
        initializeStateLocalMethod_();
    }

protected:
    StateFctIf&     mFactory;
    const StateID*  mNewStateID;
    StateIf*        mState;
    const StateID*  mOldStateID;
};
static_assert(sizeof(StateMethod) == 0x10, "StateMethod size mismatch");
