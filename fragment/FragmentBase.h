#pragma once

#include <heap/seadHeap.h>
#include <container/seadListImpl.h>

class FragmentBase
{
public:
    FragmentBase(sead::Heap* heap)
        : mHeap(heap)
        , mDeleteRequestFlag(false)
    { }

    // Address: Deleted
    virtual void create();

    virtual void execute() { }
    virtual void draw() { }
    virtual void destroy() { }

protected:
    sead::ListNode mNode;
    sead::Heap* mHeap;
    bool mDeleteRequestFlag;

    friend class FragmentMgr;
};
static_assert(sizeof(FragmentBase) == 0x14, "FragmentBase size mismatch");
