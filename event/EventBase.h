#pragma once

#include <container/seadListImpl.h>
#include <heap/seadDisposer.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

class ActorBase;
class EventMgr;

// vtbl Address: 0x100B4480
class EventBase : public sead::IDisposer
{
public:
    enum Result
    {
        cResult_Keep    = 0,
        cResult_Exit
    };

public:
    // Address: 0x024A4AC8
    EventBase(const sead::SafeString& = sead::SafeString::cEmptyString);
    // Address: 0x024A4B28
    virtual ~EventBase();

    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9E8C
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA7C8
    SEAD_RTTI_BASE(EventBase)

public:
    virtual void enter()
    {
    }

    virtual Result calc()
    {
        return cResult_Keep;
    }

    virtual void exit()
    {
    }

    virtual void cancel()
    {
    }

    virtual void terminate()
    {
    }

    virtual bool isJoin(const ActorBase* actor) const
    {
        return false;
    }

    bool isRequested() const
    {
        return mListNode.isLinked();
    }

protected:
    sead::ListNode  mListNode;

    friend class EventMgr;
};
static_assert(sizeof(EventBase) == 0x18, "EventBase size mismatch");
