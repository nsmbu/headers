#pragma once

#include <actor/MapObj.h>

#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <math/seadBoundBox.h>
#include <prim/seadSafeString.h>

struct Options
{
    // Official name not known, but is called area options by the modding community.

    u32 course_default_switch_flags;
    u32 file_default_switch_flags;
    u16 loop;
    u16 time_0;
    u8  _unused0[4];
    u8  start_next_goto;
    u8  _unused1[2];
    u8  start_next_goto_coin_boost;
    u16 time_1;
    u16 time_2;
};
static_assert(sizeof(Options) == 0x18);

// Is actually Distant View data, not Bg (tiles)
struct Bg2Data
{
    u16     id;
    struct
    {
        s16 x;
        s16 y;
        s16 z;
    }       offset;         // Unused
    char    name[16];
    u16     parallax_mode;  // Unused
    u8      _pad[2];
};
static_assert(sizeof(Bg2Data) == 0x1C, "Bg2Data size mismatch");
typedef Bg2Data DistantViewData;

struct NextGoto
{
    // Is the official name. Called entrance by the modding community.

    struct
    {
        u16 x;
        u16 y;
    }   offset;
    struct
    {
        u16 x;
        u16 y;
    }   camera_offset;
    u8  id;
    struct
    {
        u8  file;
        u8  next_goto;
    }   destination;
    u8  type;
    u8  mp_spawn_flag;
    u8  area;
    u8  _unused0;
    u8  mp_inner_gap;
    u16 flag;
    u8  chibi_yoshi_next_goto;
    u8  coin_edit_priority;
    struct
    {
        u8 info;
        u8 point;
    } rail;
    u8  wipe_type;
    u8  _pad[1];

    enum Type
    {
        cType_Normal,
        cType_Checkpoint,
        cType_DoorExit,
        cType_PipeUp,
        cType_PipeDown,
        cType_PipeLeft,
        cType_PipeRight,
        cType_Falling,
        cType_HipAttack,
        cType_Slip,
        cType_Swim,
        
        // TODO: weird ones here
        
        cType_MiniPipeUp = 16,
        cType_MiniPipeDown,
        cType_MiniPipeLeft,
        cType_MiniPipeRight,
        cType_Jump,
        cType_Vine,
        cType_ForwardPipe,
        cType_Boss,
        cType_BossWalk,
        cType_BossJump,
        cType_BossFall,
        cType_DoorEnter,
        
        cType_CreditsP1 = 29,
        cType_CreditsP2,
        cType_CreditsP3,
        cType_CreditsP4,
        cType_Title,
        cType_Ambush,
        
        cType_Num
    };

    enum Flag
    {
        cFlag_FaceLeft  = 1 << 0,   ///< Spawns the player facing left.
        cFlag_RailPipe  = 1 << 1,   ///< An unused and broken DokanType, leftover from NSMBW that wasn't fully stripped.
        
        cFlag_Enterable   = 1 << 7, ///< Allows the player to enter.
    };
};
static_assert(sizeof(NextGoto) == 0x18);

struct ActorInitDat
{
    u16 type;
    struct
    {
        u16 x;
        u16 y;
    }   offset;
    u16 switch_flags;   // Lower byte: switch flag 0, higher byte: switch flag 1.
    u32 param_0;
    u32 param_1;
    u8  area;
    u8  layer;
    u8  movement_id;
    u8  link_id;
    u8  init_state;
    u8  _pad[3];
};
static_assert(sizeof(ActorInitDat) == 0x18);

struct AreaData
{
    // Is the official name. Called "zone" by the modding community.

    // NSMBW
    struct
    {
        u16 x;
        u16 y;
    }   offset;
    struct
    {
        u16 x;
        u16 y;
    }   size;
    u16 color_obj;      // "Theme", unused.
    u16 color_bg;       // "Terrain", unused.
    u8  id;
    u8  scroll;
    u8  zoom_type;
    u8  zoom_id;
    u8  zoom_change;
    u8  mask;
    u8  bg2;            // 1st BG id in NSMBW, DV ID in NSMBU.
    u8  bg3;            // 2nd BG id in NSMBW, unused.
    u8  direction;
    u8  _15;
    u8  bgm;
    u8  bgm_mode;

    // NSMB2
    u8  dv;             // DV ID in NSMB2, unused.

    // NSMBU
    u8  flag;
    u8  _pad[2];
};
static_assert(sizeof(AreaData) == 0x1C);

struct RangeData
{
    struct
    {
        u16 x;
        u16 y;
    }   offset;
    struct
    {
        u16 x;
        u16 y;
    }   size;
    u8  id;
    u8  _pad[3];
};
static_assert(sizeof(RangeData) == 0xC, "RangeData size mismatch");

struct RailInfo
{
    // Not certain if official name.

    u8  id;
    s8  _1;
    struct
    {
        u16 start;
        u16 num;
    }   point;
    u16 flag;
    u32 _8;
};
static_assert(sizeof(RailInfo) == 0xC);

// Represents each point on a rail (path)
struct RailData
{
    struct
    {
        u16 x;
        u16 y;
    }   offset;
    f32 speed;
    f32 accel;
    s16 delay;

    // Nabbit-related
    u16 _e;
    u8  _10;
    u8  _11;
    u8  _12;
    u8  _pad[1];
};
static_assert(sizeof(RailData) == 0x14, "RailData size mismatch");

/*
CdFile::changeResDataForRDash_()
CdFile::changeEnemyInfoForRDash_()
CdFile::changeResDataProcForRDash_(ResData*)
CdFile::changeEnemyInfoProcForRDash_(ActorInitDat*)
CdFile::getScrollDataP(unsigned char) const
*/

class CdFile
{
    // Is the official name. Called "area" by the modding community.

public:
    enum Block
    {
        cBlock_Environment      =   1 - 1,
        cBlock_Options          =   2 - 1,
        cBlock_ScrollData       =   3 - 1,
                                //  4
        cBlock_DistantViewData  =   5 - 1,
                                //  6
        cBlock_NextGoto         =   7 - 1,
        cBlock_MapActor         =   8 - 1,
        cBlock_MapActorLoadRes  =   9 - 1,
        cBlock_AreaData         =  10 - 1,
        cBlock_RangeData        =  11 - 1,
                                // 12
                                // 13
        cBlock_RailInfo         =  14 - 1,
        cBlock_RailData         =  15 - 1,
        cBlock_Num
    };

public:
    // Address: 0x026994FC
    CdFile();

    const void* getBlock(Block block) const 
    {
        return mBlock[block];
    }
    
    template <typename T>
    const T* getBlock(Block block) const
    {
        return static_cast<const T*>(getBlock(block));
    }

    // Address: 0x02699BA8
    const DistantViewData* getBg2DataP(u8 id) const;
    // Address: 0x02699BD8
    const NextGoto* getNextGotoP(u8 id) const;
    // Address: 0x02699C08
    const ActorInitDat* searchActorData(MapObjLabel type, const ActorInitDat* start = nullptr) const;
    // Address: 0x02699D00
    const AreaData* getAreaDataPtr(u8 id, sead::BoundBox2f* box = nullptr) const;
    // Address: 0x0269A020
    const RangeData* getRangeDataPtr(sead::BoundBox2f* box, s32 id) const;
    // Address: 0x0269A0A8
    const RailInfo* getRailInfoPtr(s32 id) const;
    // Address: 0x0269A0F4
    const RailData* getStartRailDataPtr(s32 rail_id) const;

    // Address: 0x02699D88
    bool getAreaNo(u8* id, const sead::BoundBox2f& box, f32 pad = 0.0f) const;
    // Address: 0x02699E80
    bool getAreaNo(u8* id, const sead::Vector2f& point, f32 pad = 0.0f) const;

    // Address: 0x02699AD4
    void loadCourseData(s32 file_id);

protected:
    // Address: 0x02699C54
    void makeAreaBox_(sead::BoundBox2f* box, const AreaData& area_data, f32 pad = 0.0f) const;
    // Address: 0x02699F70
    void makeRangeBox_(sead::BoundBox2f* box, const RangeData& range_data, f32 pad_x = 0.0f, f32 pad_y = 0.0f);

    // Address: 0x0269972C
    void loadCourseDataImpl_(u8* file_data);

protected:
    u32                                         mIndex;
    sead::SafeArray<const void*,    cBlock_Num> mBlock;
    sead::SafeArray<u32,            cBlock_Num> mBlockSize;
    sead::SafeArray<u32,            cBlock_Num> mBlockEntryNum;
    sead::SafeArray<ActorInitDat*,  64>         _b8;
    sead::SafeArray<u32,            64>         _1b8;
    sead::SafeArray<u32,            64>         _2b8;
};
static_assert(sizeof(CdFile) == 0x3B8, "CdFile size mismatch");

class CourseData
{
    // createInstance()                             Address: 0x0269A1B0
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101DB048
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x0269A304
    // SingletonDisposer_::sStaticDisposer          Address: 0x101DB04C
    // SingletonDisposer_::vtbl                     Address: 0x100E6048
    SEAD_SINGLETON_DISPOSER(CourseData)

public:
    // Address: 0x0269A144
    CourseData();
    // Address: 0x0269A230
    ~CourseData();

    // Address: 0x0269A2DC
    CdFile* getFileP(s32 index);

    // Address: 0x0269A244
    void loadCourseData();
    // Address: 0x0269A2B4
    void setCourseArcName(s32 world_no, s32 course_no, sead::BufferedSafeString* out);

protected:
    sead::SafeArray<CdFile, 4> mFile;
};
static_assert(sizeof(CourseData) == 0xEF0, "CourseData size mismatch");
