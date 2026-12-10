#pragma once

#include <event/EventBase.h>

// vtbl Address: 0x100B47C4
class EventGoal : public EventBase
{
public:
    // Address: 0x024A5624
    EventGoal();
    ~EventGoal() override { }

    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA828
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA8B0
    SEAD_RTTI_OVERRIDE(EventGoal, EventBase)

public:
    // Address: 0x024A5680
    void enter() override;
    // Address: 0x024A5694
    Result calc() override;

    void setDone()
    {
        mIsDone = true;
    }

protected:
    bool mIsDone;
};
static_assert(sizeof(EventGoal) == 0x1C, "EventGoal size mismatch");
