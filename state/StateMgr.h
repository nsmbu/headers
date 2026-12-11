#pragma once

#include <state/StateMethod.h>

template <typename T, template <typename FactoryT> class Factory>
class StateMgr
{
public:
    StateMgr(T& owner, const StateID& state_id)
        : mFactory(owner)
        , mMethod(mFactory, state_id)
    {
    }

    virtual ~StateMgr()
    {
    }

    void executeState()
    {
        mMethod.executeStateMethod();
    }

    void changeState(const StateID& state_id)
    {
        mMethod.changeStateMethod(state_id);
    }

    StateIf* getState() const
    {
        return mMethod.getState();
    }

    const StateID* getNewStateID() const
    {
        return mMethod.getNewStateID();
    }

    const StateID* getStateID() const
    {
        return mMethod.getStateID();
    }

    const StateID* getOldStateID() const
    {
        return mMethod.getOldStateID();
    }

protected:
    Factory<T>  mFactory;
    StateMethod mMethod;
};
