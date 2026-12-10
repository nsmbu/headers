#pragma once

#include <collision/DrcTouchCallBack.h>

class PairObjChildDrcTouchCB : public DrcTouchCallBack
{
public:
    bool bcSetTouchNormal(ObjBgBase* bg_collision, const sead::Vector2f& pos) override;
    void bcOnTouch(ObjBgBase* bg_collision, const sead::Vector2f& pos) override;
};
static_assert(sizeof(PairObjChildDrcTouchCB) == sizeof(DrcTouchCallBack));

class PairObjChild
{
public:
    static bool checkRevFoot(Actor*, Actor*);
    static bool checkRevHead(Actor*, Actor*);
    static bool checkRevWall(Actor*, Actor*, u8);
};
