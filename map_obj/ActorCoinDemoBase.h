#pragma once

#include <graphics/AnimModel.h>
#include <actor/ActorState.h>

// vtbl Address: 0x100F24EC
class ActorCoinDemoBase : public ActorMultiState
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EB09C
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EB098
    SEAD_RTTI_OVERRIDE(ActorCoinDemoBase, ActorMultiState);

public:
    // Address: 0x026C3F18
    ActorCoinDemoBase(const ActorCreateParameter& param);
    // Address: 0x026C43D4
    ~ActorCoinDemoBase() override { }

protected:
    // Address: 0x026C4034
    bool execute() override;
    // Address: 0x026C4070
    bool draw() override;

public:
    // Address: 0x026C40A0
    void createModel();
    // Address: 0x026C3F8C
    void calcModel();

public:
    /**
     * @brief 1.0f
     * @par Address: 0x100F24DC
     */
    static const f32 cXSpeedMax;    
    /**
     * @brief -8.0f
     * @par Address: 0x100F24E0
     */
    static const f32 cYSpeedMax;  
    /**
     * @brief 3.0f
     * @par Address: 0x100F24E4
     */
    static const f32 cJumpSpeed;  
    /**
     * @brief -0.1875f
     * @par Address: 0x100F24E8
     */
    static const f32 cJumpGravity;

protected:
    AnimModel* mModel;
    u32        _17cc;
    s32        mPlayerNo;
    u32        _17d4;
};
static_assert(sizeof(ActorCoinDemoBase) == 0x17D8, "ActorCoinDemoBase size mismatch");
