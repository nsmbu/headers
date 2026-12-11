#pragma once

#include <collision/LineData.h>
#include <collision/ObjBgBase.h>

#include <container/seadBuffer.h>

/*
PolygonObjBgBase::setBuffer(int, sead::Vector2<float>*, LineData*, LineData*)
PolygonObjBgBase::getBgCheckDataLine_(SimpleLine*, const sead::Vector2f&, BgCollisionData const*, Dir) const
PolygonObjBgBase::checkOldPointInside_(bool*, const sead::Vector2f&)
*/

// vtbl Address: 0x10042688
class PolygonObjBgBase : public ObjBgBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9D30
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9FB4
    SEAD_RTTI_OVERRIDE(PolygonObjBgBase, ObjBgBase)

public:
    struct PolygonObjBgParameter
    {
        sead::Vector2f          pos_offset;
        sead::Vector2f          rot_pivot_offset;
        const sead::Vector2f*   points;
        Angle                   angle;
    };
    static_assert(sizeof(PolygonObjBgParameter) == 0x18, "PolygonObjBgParameter size mismatch");

public:
    // Address: 0x021A7844
    PolygonObjBgBase();
    // Address: 0x021A7904
    PolygonObjBgBase(s32 point_num, sead::Vector2f* point_buf, LineData* line_buf, LineData* line_prev_buf);
    // Address: 0x021A7A04
    ~PolygonObjBgBase() override;

    // Address: 0x021A7E34
    void beforeCalc() override;
    // Address: 0x021A871C
    void calc() override;
    // Address: 0x021A8780
    bool lineCross(LineCheckResult* res, const LineCross& bc, const sead::Vector2f& p0, const sead::Vector2f& p1, u8 hit_dir_mask) override;
    // Address: 0x021ABFD8
    bool bgCheckDir(CrossInfo*, const sead::Vector2f&, const sead::Vector2f&, Dir direction, BgCollision*) override;
    // Address: 0x021AC158
    bool checkPointInside(bool* on_edge, const sead::Vector2f& p) const override;
    // Address: Deleted
    bool getShape(s32*) override;
    // Address: 0x021ACB50
    void updateOldInfo_() override;
    // Address: 0x021ACBB4
    void calcRangeBox_() override;
    // Address: 0x021ACE40
    void updateUnitCode_(const BgUnitCode& bc_data) override;
    // Address: 0x021ACE8C
    bool checkDrcTouchInside_(const sead::Vector2f& p, f32 distance) const override;

    // Address: 0x021AC8F8
    virtual void update_();

    // Address: 0x021A7A58
    void initialize(const NonActorParameter& follow_arg, const PolygonObjBgParameter& init_arg);

    // Address: 0x021A7B88
    void initialize(Actor* owner, const PolygonObjBgParameter& arg);
    // Address: 0x021A7BF0
    void initialize(Actor* owner, const PolygonObjBgParameter& arg, s32 point_num, sead::Heap* heap = nullptr);

    sead::Buffer<sead::Vector2f>& getPoints()
    {
        return mPoint;
    }

    const sead::Buffer<sead::Vector2f>& getPoints() const
    {
        return mPoint;
    }

    const sead::Buffer<LineData>& getRideLine() const
    {
        return mRideLine;
    }

    const sead::Buffer<LineData>& getRideLinePrev() const
    {
        return mRideLinePrev;
    }

protected:
    // Address: 0x021A86B8
    void calcCrewPos_() const;
    // Address: 0x021A7E44
    void calcCrewPos_(const LineNodeMgr<BgCollision>&, Dir direction) const;

    // Address: 0x021A8FF4
    bool checkOnePoint_ (CrossInfo*, const sead::Vector2f&, const sead::Vector2f&, Dir direction, BgCollision* bg_collision);
    // Address: 0x021ABA44
    bool checkManyPoint_(CrossInfo*, const sead::Vector2f&, const sead::Vector2f&, Dir direction, BgCollision* bg_collision);

    // Address: 0x021ABE10
    bool checkBackWallNoRevise_(const BgCollision*, CrossInfo const&, Dir direction) const;

    // Address: 0x021A9B70
    bool checkManyPointExtend_(CrossInfo*, const sead::Vector2f&, const sead::Vector2f&, Dir direction, BgCollision* bg_collision);
    // Address: 0x021AB1E4
    bool checkManyPointNormal_(CrossInfo*, const sead::Vector2f&, const sead::Vector2f&, Dir direction, BgCollision* bg_collision);

protected:
    sead::Buffer<sead::Vector2f>    mPoint;
    sead::Buffer<LineData>          mRideLine;
    sead::Buffer<LineData>          mRideLinePrev;
};
static_assert(sizeof(PolygonObjBgBase) == 0x170, "PolygonObjBgBase size mismatch");

/**
 * @tparam Number of @b lines in the polygon shape.
 */
template <s32 N>
class PolygonObjBg : public PolygonObjBgBase
{
    SEAD_RTTI_OVERRIDE(PolygonObjBg, PolygonObjBgBase)

protected:
    static_assert(N >= 3, "Polygons must have at least 3 sides");

public:
    PolygonObjBg()
        : PolygonObjBgBase(N, mPointArray, mRideLineArray, mRideLinePrevArray)
    {
        for (int i = 0; i < N; i++)
        {
            mPointArray[i].x = 0.0f;
            mPointArray[i].y = 0.0f;
        }

        for (int i = 0; i < N; i++)
        {
            mRideLineArray[i].setBgCheckData(mUnitCode);
            mRideLinePrevArray[i].setBgCheckData(mUnitCode);
        }
    }

protected:
    sead::Vector2f  mPointArray[N];
    LineData        mRideLineArray[N];
    LineData        mRideLinePrevArray[N];
};
