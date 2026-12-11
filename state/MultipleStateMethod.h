#pragma once

#include <state/StateIDHolder.h>
#include <state/StateMethod.h>

class MultipleStateMethod : public StateMethod
{
public:
    MultipleStateMethod(StateFctIf& factory, const StateID& state_id)
        : StateMethod(factory, state_id)
    {
    }

    // Address: 0x029C4BC4
    void changeToSubStateMethod(const StateID& state_id);

    bool isSubStateMethod() const
    {
        return mMain.isSet();
    }

    void returnStateMethod()
    {
        mOldStateID = mState->getID();
        mFactory.dispose(mState);
        const StateID& main_state_id = *(mMain.get());
        mMain.reset();
        mState = mFactory.build(main_state_id);
    }

    void replaceStateMethod(const StateID& state_id)
    {
        mFactory.dispose(mState);
        mState = mFactory.build(state_id);
    }

    const StateID* getMainStateID() const
    {
        const StateID* state_id = mMain.get();
        if (state_id == nullptr)
            state_id = getStateID();
        return state_id;
    }

protected:
    StateIDHolder mMain;
};
static_assert(sizeof(MultipleStateMethod) == 0x14, "MultipleStateMethod size mismatch");
