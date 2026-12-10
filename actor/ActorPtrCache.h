#pragma once

#include <basis/seadAssert.h>
#include <basis/seadTypes.h>

#include <container/seadBuffer.h>

class ActorBase;
class ActorFindFunc;
class UniqueID;

class ActorPtrCache
{
public:
    typedef ActorBase* const* iterator;
    typedef u32 ActorForEachParam;
    typedef void (*ActorForEachCallback)(ActorBase*, ActorForEachParam);

public:
    // Address: 0x0200A14C
    ActorPtrCache(sead::Heap* heap, s32 i_max_actor_num);
    // Address: 0x0200A278
    ~ActorPtrCache();

    // Address: 0x0200A300
    iterator find(ActorFindFunc& io_find_func, iterator it_begin) const;
    iterator find(ActorFindFunc& io_find_func) const
    {
        return find(io_find_func, getActorBegin());
    }

    iterator getActorBegin() const
    {
        SEAD_ASSERT(mActorPtrArray.isBufferReady());
        return mActorPtrArray.unsafeGet(0);
    }

    iterator getActorEnd() const
    {
        return mLiveActorEnd;
    }

    // Address: 0x0200A3A8
    void pushActor(ActorBase* io_actor);
    // Address: 0x0200A550
    void popActor(const ActorBase* i_actor);
    // Address: 0x0200A5C8
    ActorBase* getActorPtr(UniqueID id) const;
    // Address: Deleted
    ActorBase* getActorPtrIncludingAboutToBeErased(UniqueID id) const;

    // Address: 0x0200A608
    u32 count(ActorFindFunc& io_find_func) const;

    // Address: 0x0200A6AC
    void forEach(ActorForEachCallback callback, ActorForEachParam param) const;

    // Address: Deleted
    void forEachPtr(ActorForEachCallback callback, ActorForEachParam param) const;

    u32 getEmptyHeadIndex() const
    {
        return mEmptyHeadIndex;
    }

    u32 getNextCreateIndex() const
    {
        return mNextCreateIndex;
    }

protected:
    sead::Buffer<ActorBase*>    mActorPtrArray;
    u32                         mEmptyHeadIndex;
    iterator                    mLiveActorEnd;
    u32                         mNextCreateIndex;
    bool                        mCreateIndexOverflow;
};
static_assert(sizeof(ActorPtrCache) == 0x18, "ActorPtrCache size mismatch");
