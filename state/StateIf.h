#pragma once

#include <basis/seadTypes.h>

class stateID;

class StateIf
{
public:
    StateIf()
    {
    }

    virtual ~StateIf()
    {
    }

    virtual const stateID* getID() const = 0;
    virtual void execute() = 0;
};
static_assert(sizeof(StateIf) == 0x4, "StateIf size mismatch");
