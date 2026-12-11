#pragma once

#include <basis/seadTypes.h>

/*
DirUtil::getRotationL(int)
DirUtil::getRotationR(int)
DirUtil::getAngleY(int)
*/

enum Dir
{
    cDir_Right = 0,
    cDir_Left,
    cDir_Up,
    cDir_Down,
    cDir_Num,

    cDir_NumX = 2
};
static_assert(sizeof(Dir) == 0x4, "Dir size mismatch");

inline Dir InvDirX(Dir dir)
{
    return static_cast<Dir>(dir ^ 1);
}

inline Dir InvDirection(Dir dir)
{
    switch (dir)
    {
    case cDir_Right: dir = cDir_Left;  break;
    case cDir_Left:  dir = cDir_Right; break;
    case cDir_Up:    dir = cDir_Down;  break;
    case cDir_Down:  dir = cDir_Up;    break;
    }
    return dir;
}
