#pragma once

#include <math/seadVector.h>

class Actor;
class Collision;
class ObjBgBase;

class DrcTouchCallBack
{
public:
    // Address: 0x0219E7E8
    virtual bool killTouchCollision(Collision* cc, const sead::Vector2f& pos);
    virtual bool startTouchCollision(Collision* cc, const sead::Vector2f& pos) { return false; }
    // Address: 0x0219E8A4
    virtual void startTouchCollisionSe(Collision* cc, const sead::Vector2f& pos);
    virtual void keepTouchCollision(Collision* cc, const sead::Vector2f& pos) { }
    virtual void endTouchCollision(Collision* cc) { }

    // Address: 0x0219E8B8
    virtual bool killTouchObjBg(ObjBgBase* bg_collision, const sead::Vector2f& pos);
    virtual bool startTouchObjBg(ObjBgBase* bg_collision, const sead::Vector2f& pos) { return false; }
    // Address: 0x0219E974
    virtual void startTouchObjBgSe(ObjBgBase* bg_collision, const sead::Vector2f& pos);
    virtual void keepTouchObjBg(ObjBgBase* bg_collision, const sead::Vector2f& pos) { }
    virtual void endTouchObjBg(ObjBgBase* bg_collision) { }
};
static_assert(sizeof(DrcTouchCallBack) == 0x4, "DrcTouchCallBack size mismatch");
