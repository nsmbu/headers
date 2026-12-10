#pragma once

#include <sound/SndEnum.h>

#include <framework/seadTaskID.h>

struct AreaData;

class AudioInternal
{
public:
    static AudioInternal* instance()
    {
        return sInstance;
    }

public:
    // Address: 0x020287C0
    AudioInternal(/* sead::hostio::Node* */);

    // Address: 0x02028780
    void loadSceneSnd();
    // Address: 0x02028898
    void setNextScene(const sead::TaskClassID& scene, ESnd_Scene snd_scene);
    // Address: 0x02028CA8
    void onSceneCreated(const sead::TaskClassID& scene);
    // Address: 0x02028F2C
    void courseIn();
    // Address: 0x02028E34
    void setAreaBGM(const AreaData* area, bool);
    // Address: 0x02029044
    void startScene(s32 delay);
    // Address: 0x0202906C
    void execute();

protected:
    // Address: 0x02028550
    bool changeScene_(ESnd_Scene snd_scene);
    // Address: 0x02028594
    void startSceneCore_();

protected:
    // Address: 0x101C63E0
    static AudioInternal* sInstance;

protected:
    s32 mMainBgmNo;
    bool mBgmMode;
    bool mIsBooted;
    bool mPauseReq;
    bool mIsPause;
    bool mPauseReqSysWarn;
    bool mIsSysWarn;
    bool mIsDisablePause;
    bool _b;
    u16 mPlayerChangeReq;
    u16 mPlayerChange;
    u16 mPrevPlayerChange;
    s32 mExecuteChangeSceneTimer;
    sead::TaskClassID mCurScene;
    ESnd_Scene mCurSndScene;
};
static_assert(sizeof(AudioInternal) == 0x24, "AudioInternal size mismatch");
