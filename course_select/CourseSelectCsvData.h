#pragma once

#include <course_select/CourseSelectConnect.h>

#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>

/*
CourseSelectCsvData::ReadPointName_(sead::SafeStringBase<char> const&, int&)
CourseSelectCsvData::isLineEnd_(sead::SafeStringBase<char> const&, int)
CourseSelectCsvData::ReadPointType_(sead::SafeStringBase<char> const&, int&)
CourseSelectCsvData::ReadOpenPointName_(sead::SafeStringBase<char> const&, int&, RouteType)
CourseSelectCsvData::ReadOpenRouteName_(sead::SafeStringBase<char> const&, int&, RouteType)
CourseSelectCsvData::ReadFlagData_(sead::SafeStringBase<char> const&, int&, RouteType)
CourseSelectCsvData::ReadAnimeRouteName_(sead::SafeStringBase<char> const&, int&)
CourseSelectCsvData::ReadAction_(sead::SafeStringBase<char> const&, int&)
CourseSelectCsvData::GetActionLabel(sead::BufferedSafeStringBase<char> const&)
CourseSelectCsvData::GetIndexFromPointName(sead::FixedSafeString<32> const&)
CourseSelectCsvData::setKinokoFlagFromPointName(sead::FixedSafeString<32> const&, int)
CourseSelectCsvData::addKeyPoint(Model const*)
CourseSelectCsvData::setRouteInfo(Model const*, sead::Vector3<float>&, sead::Vector3<float>&)
CourseSelectCsvData::appendChildFromModel_(Model const*, int, CourseSelectCsvData::Route_t*)
CourseSelectCsvData::GetPointName(int) const
CourseSelectCsvData::GetPointType4(int) const
CourseSelectCsvData::GetOpenPointName(RouteType, int, int) const
CourseSelectCsvData::GetOpenPointNum(RouteType, int) const
CourseSelectCsvData::GetOpenRouteName(RouteType, int, int) const
CourseSelectCsvData::GetOpenRouteNum(RouteType, int) const
CourseSelectCsvData::checkPointFlagFix(WorldMgr::World, int, int, CSCsvDataEnum::Flag1)
CourseSelectCsvData::CheckPointFlag(int, CSCsvDataEnum::Flag1)
CourseSelectCsvData::CheckPointFlag2(int, CSCsvDataEnum::Flag2)
CourseSelectCsvData::CheckPointFlag3(int, CSCsvDataEnum::Flag3)
CourseSelectCsvData::CheckPointFlag4(int, CSCsvDataLabel::Flag4)
CourseSelectCsvData::CheckPointFlag5(int, CSCsvDataEnum::Flag5)
CourseSelectCsvData::GetPointParam(int)
CourseSelectCsvData::GetPointParam2(int)
CourseSelectCsvData::GetPointParam3(int)
CourseSelectCsvData::GetPointParam4(int)
CourseSelectCsvData::GetPointParam5(int)
CourseSelectCsvData::GetRouteName(int)
CourseSelectCsvData::GetRouteIdx(sead::FixedSafeString<5> const&, sead::FixedSafeString<5> const&)
CourseSelectCsvData::GetChildPointName(int, int)
CourseSelectCsvData::GetSubRouteName(int)
CourseSelectCsvData::GetSubRouteIdx(sead::FixedSafeString<5> const&, sead::FixedSafeString<5> const&)
CourseSelectCsvData::GetPointNum(int)
CourseSelectCsvData::GetRouteAnimNum(RouteType, int)
CourseSelectCsvData::GetRouteAnimName(RouteType, int, int)
CourseSelectCsvData::adjustChildInfo(CourseSelectCsvData::Route_t*)
*/

class CourseSelectCsvData
{
    // createInstance()                             Address: 
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101C9AE0
    // SingletonDisposer_::~SingletonDisposer_()    Address: 
    // SingletonDisposer_::sStaticDisposer          Address: 
    // SingletonDisposer_::vtbl                     Address: 
    SEAD_SINGLETON_DISPOSER(CourseSelectCsvData)

public:
    // TODO: these might be in CSCsvDataEnum::Flag...

    enum AttributeFlag
    {
        cAttributeFlag_Stop     = 1 << 0,
        cAttributeFlag_Link1    = 1 << 1,
        cAttributeFlag_Link2    = 1 << 2,
        cAttributeFlag_Link3    = 1 << 3,
        cAttributeFlag_Link4    = 1 << 4,
        cAttributeFlag_Link5    = 1 << 5,
        cAttributeFlag_Scale    = 1 << 6,
        cAttributeFlag_FixX     = 1 << 7,
        cAttributeFlag_FixY     = 1 << 8,
        cAttributeFlag_FixZ     = 1 << 9,
        cAttributeFlag_Focus    = 1 << 10,
        cAttributeFlag_Board1   = 1 << 11,
        cAttributeFlag_Shuffle  = 1 << 12,
        cAttributeFlag_Slot     = 1 << 13,
        cAttributeFlag_1Up      = 1 << 14,
        cAttributeFlag_NonStop  = 1 << 15,
        cAttributeFlag_OneStop  = 1 << 16,
        cAttributeFlag_Merge    = 1 << 17,
    };

    enum EnemyFlag
    {
        cEnemyFlag_W1PakkunA    = 1 << 0,
        cEnemyFlag_W1PakkunB    = 1 << 1,
        cEnemyFlag_W1Item       = 1 << 2,
        cEnemyFlag_W2Enemy0     = 1 << 3,
        cEnemyFlag_W2Enemy1     = 1 << 4,
        cEnemyFlag_W2EnemyA     = 1 << 5,
        cEnemyFlag_W2EnemyB     = 1 << 6,
        cEnemyFlag_W2EnemyC     = 1 << 7,
        cEnemyFlag_W2Maze       = 1 << 8,
        cEnemyFlag_W3EnemyA     = 1 << 9,
        cEnemyFlag_W3EnemyB     = 1 << 10,
        cEnemyFlag_W4EnemyA     = 1 << 11,
        cEnemyFlag_W4EnemyB     = 1 << 12,
        cEnemyFlag_W4EnemyC     = 1 << 13,
        cEnemyFlag_W4EnemyD     = 1 << 14,
        cEnemyFlag_W4Circle     = 1 << 15,
        cEnemyFlag_ChorobonA    = 1 << 16,
        cEnemyFlag_ChorobonB    = 1 << 17,
        cEnemyFlag_ChorobonC    = 1 << 18,
        cEnemyFlag_W5bEnemy1    = 1 << 19,
        cEnemyFlag_W5bEnemy2    = 1 << 20,
        cEnemyFlag_W5bEnemy3    = 1 << 21,
        cEnemyFlag_W5bEnemy4    = 1 << 22,
        cEnemyFlag_W5bEnemy5    = 1 << 23,
        cEnemyFlag_W5bEnemy6    = 1 << 24,
        cEnemyFlag_W5bEnemy7    = 1 << 25,
        cEnemyFlag_W5bDemo      = 1 << 26,
        cEnemyFlag_W5bPreDemo   = 1 << 27,
        cEnemyFlag_W5Teresa     = 1 << 28,
        cEnemyFlag_NoUi         = 1 << 29,
        cEnemyFlag_Restart      = 1 << 30,
    };

    enum TrapFlag
    {
        cTrapFlag_W3TrapA       = 1 << 0,
        cTrapFlag_W3TrapB       = 1 << 1,
        cTrapFlag_W4TrapA       = 1 << 2,
        cTrapFlag_W4TrapB       = 1 << 3,
        cTrapFlag_W6TrapA       = 1 << 4,
        cTrapFlag_W6TrapB       = 1 << 5,
        cTrapFlag_KanketsusenA  = 1 << 6,
        cTrapFlag_KanketsusenB  = 1 << 7,
        cTrapFlag_KanketsusenD  = 1 << 8,
        cTrapFlag_KanketsusenE  = 1 << 9,
        cTrapFlag_Dokan         = 1 << 10,
        cTrapFlag_Dokan2        = 1 << 11,
        cTrapFlag_RainbowA      = 1 << 12,
        cTrapFlag_RainbowB      = 1 << 13,
        cTrapFlag_RainbowC      = 1 << 14,
        cTrapFlag_RainbowD      = 1 << 15,
        cTrapFlag_Clear         = 1 << 16,
        cTrapFlag_SwitchA       = 1 << 17,
        cTrapFlag_SwitchB       = 1 << 18,
        cTrapFlag_ShipKoopaJr01 = 1 << 19,
        cTrapFlag_ShipKoopaJr02 = 1 << 20,
        cTrapFlag_ShipKoopaJr03 = 1 << 21,
        cTrapFlag_ShipKoopaJr04 = 1 << 22,
        cTrapFlag_W8Koopa01     = 1 << 23,
        cTrapFlag_W8Koopa02     = 1 << 24,
        cTrapFlag_W8Koopa03     = 1 << 25,
        cTrapFlag_Egg           = 1 << 26,
        cTrapFlag_W7Demo        = 1 << 27,
        cTrapFlag_W7PreDemo     = 1 << 28,
        cTrapFlag_W7DemoEnd     = 1 << 29,
        cTrapFlag_W7Return      = 1 << 30,
        cTrapFlag_DokanW8       = 1U << 31,
    };

    enum PlacementFlag
    {
        cPlacementFlag_Boarding     = 1 << 0,
        cPlacementFlag_Station      = 1 << 1,
        cPlacementFlag_Coaster      = 1 << 2,
        cPlacementFlag_ShadowDemo   = 1 << 3,
        cPlacementFlag_ShadowRoute  = 1 << 4,
        cPlacementFlag_KoopaJr01    = 1 << 5,
        cPlacementFlag_W1Item       = 1 << 6,
        cPlacementFlag_Balloon1     = 1 << 7,
        cPlacementFlag_Balloon2     = 1 << 8,
        cPlacementFlag_Bubble1      = 1 << 9,
        cPlacementFlag_Bubble2      = 1 << 10,
        cPlacementFlag_Water        = 1 << 11,
    };

    struct Point_t
    {
        sead::FixedSafeString<5> name;
        sead::SafeArray<sead::FixedSafeString<5>, 4> next_point;
        sead::SafeArray<sead::FixedSafeString<5>, 4> next_point_secret;
        sead::SafeArray<sead::FixedSafeString<10>, 16> _b4;
        sead::SafeArray<sead::FixedSafeString<10>, 16> _234;
        sead::SafeArray<sead::FixedSafeString<10>, 2> _3b4;
        sead::SafeArray<sead::FixedSafeString<10>, 2> _3e4;
        u32 _414;
        u32 _418;
        u32 _41c;
        u32 _420;
        u32 _424;
        u32 _428;
        AttributeFlag attribute_flag;
        EnemyFlag enemy_flag;
        TrapFlag trap_flag;
        u32 _438;
        PlacementFlag placement_flag;
        u32 _440;
        u32 _444;
    };
    static_assert(sizeof(Point_t) == 0x448, "CourseSelectCsvData::Point_t size mismatch");

public:
    // Address: 0x021CCD30
    CourseSelectCsvData();

    // Address: 0x021CCE4C
    virtual ~CourseSelectCsvData();

    // Address: 0x021D1004
    void initialize(s32, s32);

    // Address: 0x021CC7D8
    void RouteInfoInit_();

    // Address: 0x021D0930
    void ReadCsvData_();

    // Address: 0x021D23AC
    const sead::SafeString& GetPointName(s32 point_no) const;

    const Point_t& GetPoint(s32 point_no) const
    {
        return mPoint[point_no];
    }

protected:
    u32 _10;
    u32 _14;
    u32 mParsedPointCnt;
    u32 mPointCnt;
    sead::SafeArray<Point_t, CourseSelectConnect::cPointMax> mPoint;
    u8 _44828[CourseSelectConnect::cPointMax][0x20];
    u8 _46828[CourseSelectConnect::cPointMax / 2][0x33C];
};
static_assert(sizeof(CourseSelectCsvData) == 0x6062C, "CourseSelectCsvData size mismatch");
