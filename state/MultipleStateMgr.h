#pragma once

#include <state/MultipleStateMethod.h>
#include <state/StateMgr.h>

template <typename T, template <typename FactoryT> class Factory>
class MultipleStateMgr
{
public:
    MultipleStateMgr(T& owner, const StateID& state_id)
        : mFactory(owner)
        , mMethod(mFactory, state_id)
    {
    }

    virtual ~MultipleStateMgr()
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

    void changeToSubState(const StateID& state_id)
    {
        mMethod.changeToSubStateMethod(state_id);
    }

    bool isSubState() const
    {
        return mMethod.isSubStateMethod();
    }

    void returnState()
    {
        mMethod.returnStateMethod();
    }

    void replaceState(const StateID& state_id)
    {
        mMethod.replaceStateMethod(state_id);
    }

    const StateID* getMainStateID() const
    {
        return mMethod.getMainStateID();
    }

protected:
    Factory<T>       mFactory;
    MultipleStateMethod mMethod;
};
