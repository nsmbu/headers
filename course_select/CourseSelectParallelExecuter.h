#pragma once

#include <container/seadPtrArray.h>
#include <graphics/RenderObj.h>
#include <system/ParallelExecuter.h>
#include <thread/seadAtomic.h>

/*
CourseSelectParallelExecuter::prepare(sead::Heap*)
CourseSelectParallelExecuter::asyncLoop_(sead::Thread*, long)
CourseSelectParallelExecuter::clear()
CourseSelectParallelExecuter::executeAll()
CourseSelectParallelExecuter::startAsyncProcess_(long)
CourseSelectParallelExecuter::asyncExecuteAll_()
*/

class CourseSelectParallelExecuter
{
public:
    // Address: 0x02206634
    CourseSelectParallelExecuter();
    // Address: 0x022066DC
    virtual ~CourseSelectParallelExecuter();

protected:
    RenderObjBase* mRenderObjs[4096];
    u32 mUseCount;
    sead::FixedPtrArray<ParallelExecuter, 3> mParallelExecuters;
    sead::AtomicU32 mAtomicRenderObjCurrentIdx;
};
static_assert(sizeof(CourseSelectParallelExecuter) == 0x4024, "CourseSelectParallelExecuter size mismatch");
