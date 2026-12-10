#pragma once

#include <container/seadOffsetList.h>
#include <heap/seadDisposer.h>

class ActorBase;
class EventBase;

class EventMgr
{
    // createInstance()                             Address: 0x024A5B2C
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D136C
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024A6080
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D1370
    // SingletonDisposer_::vtbl                     Address: 0x100B49F8
    SEAD_SINGLETON_DISPOSER(EventMgr)

public:
    // Address: 0x024A5AA8
    EventMgr();

    EventBase* getCurrentEvent() const
    {
        return mCurrentEvent;
    }

    bool isActive() const
    {
        return mCurrentEvent != nullptr;
    }

    bool isActive(EventBase* event) const
    {
        return mCurrentEvent != nullptr && mCurrentEvent == event;
    }

    // Address: 0x024A5BAC
    bool isNormal() const;

    // Address: 0x024A5E48
    bool isJoin(const ActorBase* actor) const;

    // Address: 0x024A5EA4
    bool request(EventBase* event);

    // Address: 0x024A5F24
    void calc();

    void clearEvent()
    {
        mRequestList.clear();
    }

    // Address: 0x024A5FDC
    void onDestruct(EventBase* event);

    // Address: 0x024A5BAC
    bool isActiveGoalMove() const;

protected:
    sead::OffsetList<EventBase> mRequestList;   // This actually functions like a queue
    EventBase*                  mCurrentEvent;
};
static_assert(sizeof(EventMgr) == 0x24, "EventMgr size mismatch");
