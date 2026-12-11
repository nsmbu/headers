#pragma once

#include <event/EventBase.h>

// vtbl Address: 0x100B44F0
class EventCourseOut : public EventBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EAD00
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EAD04
    SEAD_RTTI_OVERRIDE(EventCourseOut, EventBase)

public:
    // Address: 0x024A4BFC
    EventCourseOut();
    ~EventCourseOut() override { }

    // Address: 0x024A4CE8
    Result calc() override;
    // Address: 0x024A4C58
    bool isJoin(const ActorBase*) const override;
};
static_assert(sizeof(EventCourseOut) == sizeof(EventBase), "EventCourseOut size mismatch");
