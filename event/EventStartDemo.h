#pragma once

#include <event/EventBase.h>

// vtbl Address: 0x100B5794
class EventStartDemo : public EventBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EAD5C
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EAD60
    SEAD_RTTI_OVERRIDE(EventStartDemo, EventBase)

public:
    // Address: 0x024ADC58
    EventStartDemo();
    ~EventStartDemo() override { }

    // Address: 0x024ADCBC
    Result calc() override;
    // Address: 0x024ADCC4
    bool isJoin(const ActorBase*) const override;

protected:
    bool mExit;
};
static_assert(sizeof(EventStartDemo) == 0x1C, "EventStartDemo size mismatch");
