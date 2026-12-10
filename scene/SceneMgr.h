#pragma once

#include <framework/seadTaskID.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <prim/seadDelegateEventSlot.h>

class Fader;

/*
SceneMgr::onTaskCreated_(sead::TaskBase*)
SceneMgr::minimumInitialize(sead::TaskBase*, sead::TaskMgr*)
SceneMgr::initialize(sead::TaskBase*)
SceneMgr::createBootScene()
SceneMgr::createFirstArea(sead::TaskBase*)
SceneMgr::requestChangeSceneCore_(sead::TaskBase*, sead::TaskClassID const&, WipeType)
SceneMgr::requestCourseInForceStart(sead::TaskBase*, unsigned char, unsigned char, int)
SceneMgr::requestFadeout(WipeType)
SceneMgr::isDisableChangeScene() const
SceneMgr::requestMosaicFadeout()
SceneMgr::setFadePlaySpeed(float)
SceneMgr::startLockFadeInAnim()
SceneMgr::releaseLockFadeInAnim()
SceneMgr::getStoryCourseLoadFaderPtr() const
SceneMgr::getWipeFaderPtr() const
*/

class SceneMgr
{
    // createInstance()                             Address: 0x02993E68
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101E7B28
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x029945C0
    // SingletonDisposer_::sStaticDisposer          Address: 0x101E7B2C
    // SingletonDisposer_::vtbl                     Address: 0x10178FE4
    SEAD_SINGLETON_DISPOSER(SceneMgr)

public:
    class WipeType
    {
    protected:
        enum Mask
        {
            cMask_InFaderType  = 0x0000FFFF,
            cMask_OutFaderType = 0xFFFF0000
        };

        enum Shift
        {
            cShift_InFaderType = 0,
            cShift_OutFaderType = 16
        };

    public:
        WipeType(u16 out_fader_type, u16 in_fader_type)
            : mData(0)
        {
            setOutFaderType(out_fader_type);
            setInFaderType(in_fader_type);
        }

        u16 getOutFaderType() const
        {
            return (mData & cMask_OutFaderType) >> cShift_OutFaderType;
        }

        void setOutFaderType(u16 type)
        {
            mData &= ~cMask_OutFaderType;
            mData |= (u32(type) << cShift_OutFaderType) & cMask_OutFaderType;
        }

        u16 getInFaderType() const
        {
            return (mData & cMask_InFaderType) >> cShift_InFaderType;
        }

        void setInFaderType(u16 type)
        {
            mData &= ~cMask_InFaderType;
            mData |= (u32(type) << cShift_InFaderType) & cMask_InFaderType;
        }

    protected:
        u32 mData;
    };
    static_assert(sizeof(WipeType) == 0x4, "SceneMgr::WipeType size mismatch");

public:
    // Address: 0x02993D68
    SceneMgr();

    // Address: 0x02994164
    bool requestChangeScene(sead::TaskBase* src_task, const sead::TaskClassID& next_scene, WipeType fader_info = WipeType(0, 0), u32 snd_param_unused = 0);

    // Address: 0x029941D0
    bool requestCourseIn(sead::TaskBase* src_task, u8 world_no, u8 course_no);
    // Address: 0x029942F0
    bool requestCourseInBackDoor(sead::TaskBase* src_task, u8 world_no, u8 course_no);

    // Address: 0x029945B8
    bool isDisablePlaying() const;

    const sead::TaskClassID& getNextScene() const
    {
        return mNextScene;
    }

    sead::TaskMgr* getTaskMgr()
    {
        return mTaskMgr;
    }

    u32& getFaderInfo()
    {
        return mFaderInfo;
    }

    const u32& getFaderInfo() const
    {
        return mFaderInfo;
    }

    sead::Vector3f& getFadeCenter()
    {
        return mFadeCenter;
    }

    const sead::Vector3f& getFadeCenter() const
    {
        return mFadeCenter;
    }

protected:
    sead::DelegateEvent<sead::TaskBase*>::Slot  mCreateCallback;
    sead::TaskClassID                           mOldScene;
    sead::TaskClassID                           mNowScene;
    sead::TaskClassID                           mNextScene;
    sead::TaskMgr*                              mTaskMgr;
    Fader*                                      mFader;
    u32                                         mFaderInfo;
    u8                                          _70;
    sead::Vector3f                              mFadeCenter;
    u32                                         _80;
};
static_assert(sizeof(SceneMgr) == 0x84, "SceneMgr size mismatch");
