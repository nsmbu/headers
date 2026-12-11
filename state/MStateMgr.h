#pragma once

#include <state/MStateFct.h>
#include <state/StateMgr.h>

template <typename T>
class MStateMgr : public StateMgr<T, MStateFct>
{
public:
    MStateMgr(T& obj, const StateID& state_id = StateID::cNull)
        : StateMgr<T, MStateFct>(obj, state_id)
    {
    }

    ~MStateMgr() override
    {
    }
};
