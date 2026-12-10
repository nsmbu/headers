#pragma once

#include <state/MStateFct.h>
#include <state/MultipleStateMgr.h>

template <typename T>
class MMultipleStateMgr : public MultipleStateMgr<T, MStateFct>
{
public:
    MMultipleStateMgr(T& obj, const StateID& state_id = StateID::cNull)
        : MultipleStateMgr<T, MStateFct>(obj, state_id)
    {
    }

    ~MMultipleStateMgr() override
    {
    }
};
