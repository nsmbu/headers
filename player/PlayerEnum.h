#pragma once

#include <basis/seadTypes.h>

constexpr s32 cPlayerNum = 4;

enum PlayerMode
{
    cPlayerMode_Invalid = -1,
    cPlayerMode_Small = 0,
    cPlayerMode_Normal,
    cPlayerMode_Fire,
    cPlayerMode_Mini,
    cPlayerMode_Propeller,
    cPlayerMode_Penguin,
    cPlayerMode_Ice,
    cPlayerMode_Squirrel,
    cPlayerMode_PSquirrel,
    cPlayerMode_Num
};
static_assert(cPlayerMode_Num == 9);
static_assert(sizeof(PlayerMode) == 4);

enum PlayerCharacterVoice
{
    cVoice_Mario = 0,
    cVoice_Luigi,
    cVoice_YellowToad,
    cVoice_BlueToad,
    cVoice_Nabbit,
    cVoice_MiiMale1,
    cVoice_MiiMale2,
    cVoice_MiiMale3,
    cVoice_MiiMale4,
    cVoice_MiiFemale1,
    cVoice_MiiFemale2,
    cVoice_MiiFemale3,
    cVoice_MiiFemale4,
    cVoice_Yoshi,
    cVoice_Blank,   // ...?
    cVoice_Num
};
static_assert(cVoice_Num == 15);
static_assert(sizeof(PlayerCharacterVoice) == 4);

enum PlayerTallType
{
    cTallType_Mini = 0,
    cTallType_Small,
    cTallType_Normal,
    cTallType_Num
};
static_assert(cTallType_Num == 3);
