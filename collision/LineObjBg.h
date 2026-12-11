#pragma once

#include <collision/LineData.h>
#include <collision/ObjBgBase.h>

#include <container/seadBuffer.h>

/*
LineObjBgBase::setBuffer(int, sead::Vector2<float>*, LineData*, LineData*)
LineObjBgBase::checkHalfHitCross_(sead::Vector2<float> const&, sead::Vector2<float> const&, BgCollision const&, Dir) const
LineObjBgBase::getCheckLineNo_(sead::Vector2<float> const&, Dir) const
LineObjBgBase::getCheckOldLineNo_(sead::Vector2<float> const&, Dir) const
LineObjBgBase::getExtendLine_(int, Dir, BgCollision const&) const
*/

// vtbl Address: 0x10042238
class LineObjBgBase : public ObjBgBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9D48
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9FA8
    SEAD_RTTI_OVERRIDE(LineObjBgBase, ObjBgBase)

public:
    struct LineObjBgParameter
    {
        sead::Vector2f          pos_offset;
        sead::Vector2f          rot_pivot_offset;
        const sead::Vector2f*   points;
        Angle                   angle;
    };
    static_assert(sizeof(LineObjBgParameter) == 0x18, "LineObjBgParameter size mismatch");

public:
    // Address: 0x021A1D38
    LineObjBgBase();
    // Address: 0x021A1E04
    LineObjBgBase(s32 point_num, sead::Vector2f* point_buf, LineData* line_buf, LineData* line_prev_buf);
    // Address: 0x021A1F18
    ~LineObjBgBase() override;

    // Address: 0x021A25B4
    void beforeCalc() override;
    // Address: 0x021A2E0C
    void calc() override;
    // Address: 0x021A2E64
    bool lineCross(LineCheckResult* res, const LineCross& bc, const sead::Vector2f& p0, const sead::Vector2f& p1, u8 hit_dir_mask) override;
    // Address: 0x021A4994
    bool bgCheckDir(CrossInfo*, const sead::Vector2f&, const sead::Vector2f&, Dir direction, BgCollision*) override;
    bool checkPointInside(bool* on_edge, const sead::Vector2f& p) const override { return false; }
    // Address: Deleted
    bool getShape(s32*) override;

protected:
    // Address: 0x021A4C4C
    void updateOldInfo_() override;
    // Address: 0x021A4CB0
    void calcRangeBox_() override;
    // Address: 0x021A4FDC
    void updateUnitCode_(const BgUnitCode& bc_data) override;
    bool checkDrcTouchInside_(const sead::Vector2f& p, f32 distance) const override { return false; }

public:
    // Address: 0x021A21DC
    void initialize(const NonActorParameter& follow_arg, const LineObjBgParameter& init_arg);
    // Address: 0x021A2310
    void initialize(Actor* owner, const LineObjBgParameter& arg);
    // Address: 0x021A2378
    void initialize(Actor* owner, const LineObjBgParameter& arg, s32 point_num, sead::Heap* heap = nullptr);

    sead::Buffer<sead::Vector2f>& getPoints()
    {
        return mPoint;
    }

    const sead::Buffer<sead::Vector2f>& getPoints() const
    {
        return mPoint;
    }

    const sead::Buffer<LineData>& getLineData() const
    {
        return mLineData;
    }

    const sead::Buffer<LineData>& getLineDataPrev() const
    {
        return mLineDataPrev;
    }
    
    void set_170(f32 value)
    {
        _170 = value;
    }

protected:
    // Address: 0x021A1F6C
    void update_();
    // Address: 0x021A2DA8
    void calcCrewPos_() const;
    // Address: 0x021A25C4
    void calcCrewPos_(const LineNodeMgr<BgCollision>&, Dir dir) const;

protected:
    sead::Buffer<sead::Vector2f> mPoint;
    sead::Buffer<LineData>       mLineData;
    sead::Buffer<LineData>       mLineDataPrev;
    f32                          _170;
};
static_assert(sizeof(LineObjBgBase) == 0x178, "LineObjBgBase size mismatch");

/**
 * @tparam N Number of @b lines in the polyline shape.
 */
template <s32 N>
class LineObjBg : public LineObjBgBase
{
    SEAD_RTTI_OVERRIDE_INLINE(LineObjBg, LineObjBgBase)

public:
    LineObjBg()
        : LineObjBgBase(N, mPointArray, mRideLineArray, mRideLinePrevArray)
    {
        for (int i = 0; i < N+1; i++)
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
    sead::Vector2f  mPointArray[N+1];
    LineData        mRideLineArray[N];
    LineData        mRideLinePrevArray[N];
};
static_assert(sizeof(LineObjBg<1>) == 0x1C8, "LineObjBg<1> size mismatch");
