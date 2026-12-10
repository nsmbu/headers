#pragma once

#include <actor/ActorState.h>

/*
QuestPrizeItem::genParamGUI(sead::hostio::Context*)
QuestPrizeItem::initializeState_Appear()
QuestPrizeItem::executeState_Appear()
QuestPrizeItem::finalizeState_Appear()
QuestPrizeItem::initializeState_Move()
QuestPrizeItem::executeState_Move()
QuestPrizeItem::finalizeState_Move()
QuestPrizeItem::initializeState_End()
QuestPrizeItem::executeState_End()
QuestPrizeItem::finalizeState_End()
QuestPrizeItem::initializeState_Wait()
QuestPrizeItem::executeState_Wait()
QuestPrizeItem::finalizeState_Wait()
QuestPrizeItem::create()
QuestPrizeItem::createModel_()
QuestPrizeItem::calcModel_()
QuestPrizeItem::execute()
QuestPrizeItem::effect_()
QuestPrizeItem::draw()
QuestPrizeItem::destroy()
*/

// vtbl Address: 0x100C31D0
class QuestPrizeItem : public ActorState
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9E90
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EAD40
    SEAD_RTTI_OVERRIDE(QuestPrizeItem, ActorState)

public:
    // Address: 0x025266C8
    QuestPrizeItem(const ActorCreateParameter& param);
    // Address: 0x02527744
    ~QuestPrizeItem() override { }

    void setTargetPos(f32 x, f32 y)
    {
        mTargetPos.set(x, y);
    }

protected:
    u32             _17c8[(0x17D8 - 0x17C8) / sizeof(u32)];
    sead::Vector2f  mTargetPos;
    u32             _17e0[(0x1890 - 0x17E0) / sizeof(u32)];
};
static_assert(sizeof(QuestPrizeItem) == 0x1890, "QuestPrizeItem size mismatch");
