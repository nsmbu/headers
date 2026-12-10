#pragma once

#include <layout_sys/LayoutAllocator.h>
#include <layout_sys/TagProcessorEx.h>

#include <container/seadBuffer.h>
#include <container/seadStrTreeMap.h>
#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>

#include <nw/lyt/lyt_Animator.h>
#include <nw/lyt/lyt_DrawInfo.h>

namespace nw { namespace lyt {

class Bounding;
class GroupArrayAnimator;
class Pane;
class Parts;
class Picture;
class Window;

} }

class LayoutEx;
class PartsLayoutEx;
class TextBox;

/*
AnimLayoutBase::getRootPane()

AnimLayoutBase::draw(agl::lyr::RenderInfo const&, sead::GraphicsContext const*) const

AnimLayoutBase::getName() const

AnimLayoutBase::setPlaySpeed(int, nn::ui2d::Animator::PlayType, float)
AnimLayoutBase::playAnimatorWithGroup(int, sead::SafeStringBase<char> const&, sead::SafeStringBase<char> const&, nn::ui2d::Animator::PlayType, float)

AnimLayoutBase::findGroupByName(sead::SafeStringBase<char> const&)
AnimLayoutBase::adjustPaneSizeToTextSizeAll()
AnimLayoutBase::isNecessaryToAdjustPaneSizeToTextSize() const


AnimLayoutBase::trySetNPaneRegister(nn::ui2d::Pane**, sead::SafeStringBase<char> const*, int const&)

AnimLayoutBase::trySetPPaneRegister(nn::ui2d::Picture**, sead::SafeStringBase<char> const*, int const&)

AnimLayoutBase::trySetTPaneRegister(eui::TextBoxEx**, sead::SafeStringBase<char> const*, int const&)

AnimLayoutBase::trySetBPaneRegister(nn::ui2d::Bounding**, sead::SafeStringBase<char> const*, int const&)

AnimLayoutBase::setWPaneRegister(nn::ui2d::Window**, sead::SafeStringBase<char> const*, int)

AnimLayoutBase::setPartsWPaneRegister(nn::ui2d::Window**, sead::SafeStringBase<char> const&, sead::SafeStringBase<char> const*, int const&)

AnimLayoutBase::getLeftPaneSize_(eui::TextBoxEx const*)
AnimLayoutBase::getRightPaneSize_(eui::TextBoxEx const*)
AnimLayoutBase::setTwoTextPaneCenter(nn::ui2d::Pane*, nn::ui2d::Pane*, nn::ui2d::Pane*, eui::TextBoxEx const*, eui::TextBoxEx const*)
AnimLayoutBase::IsContain(nn::ui2d::Pane*, sead::Vector2<float> const&)
AnimLayoutBase::createScreen_(sead::Heap*)
AnimLayoutBase::getScreenPtr_()

ParentAnimLayoutBase::ParentAnimLayoutBase(AnimLayoutBase::AnimBuffer*, unsigned int)
ParentAnimLayoutBase::ParentAnimLayoutBase(AnimLayoutBase::AnimBuffer*, unsigned int)
ParentAnimLayoutBase::~ParentAnimLayoutBase()
ParentAnimLayoutBase::~ParentAnimLayoutBase()
ParentAnimLayoutBase::~ParentAnimLayoutBase()
ParentAnimLayoutBase::setResourceArc(sead::SafeStringBase<char> const&)
ParentAnimLayoutBase::buildLayout(sead::SafeStringBase<char> const&, TouchButtonGroup*, FlexibleTextBoxGroup*, AnimTextGroup*)
ParentAnimLayoutBase::animeSetup(sead::SafeStringBase<char> const*, int const&)
ParentAnimLayoutBase::createScreen_(sead::Heap*)
ParentAnimLayoutBase::getScreenPtr_()
*/

// Cafe only, was refactored into AnimLayoutBase on Ounce.

// vtbl Address: 0x100E2A1C
class Multi2D : public sead::IDisposer
{
protected:
    struct AnimTagInfo
    {
        nw::lyt::GroupArrayAnimator*    group_array_animator;
        u32                             group_num;
        nw::lyt::Animator**             animators;
    };
    static_assert(sizeof(AnimTagInfo) == 0xC, "Multi2D::AnimTagInfo size mismatch");

    struct AnimBuffer
    {
        nw::lyt::Animator*  animator;
        sead::SafeString    anim_res_name;
        u32                 _c;
        bool                oneshot_playback_done;
    };
    static_assert(sizeof(AnimBuffer) == 0x14, "Multi2D::AnimBuffer size mismatch");

protected:
    // Address: 0x02672D5C
    Multi2D(AnimBuffer* anim_buf, u32 anim_buf_size);
    // Address: 0x02672E98
    ~Multi2D() override;

    // Address: 0x0267153C
    void setAnimTagImpl_(s32 anim_index, const sead::SafeString& anim_res_name, nw::lyt::Animator::PlayType type, nw::lyt::Animator* animator, f32 speed);

    // Address: 0x02671CCC
    nw::lyt::Pane* findPaneByName_(const sead::SafeString& name);
    // Address: 0x02671DA4
    nw::lyt::Picture* findPictureByName_(const sead::SafeString& name);
    // Address: 0x02671EF8
    TextBox* findTextBoxEx_(const sead::SafeString& name);
    // Address: 0x02672078
    nw::lyt::Bounding* findBoundingByName_(const sead::SafeString& name);
    // Address: 0x026721CC
    nw::lyt::Window* findWindowByName_(const sead::SafeString& name);
    // Address: 0x0267273C
    nw::lyt::Parts* findPartsByName_(const sead::SafeString& name);
    // Address: 0x02672410
    PartsLayoutEx* findPartsLayoutByName_(const sead::SafeString& name);

    // Address: 0x02672324
    LayoutEx* getPartsLayoutByName(const sead::SafeString& parts_pane_name);

    // Address: 0x026711C8
    void prepare(sead::Heap* heap /*, AppScreen* */);

    // Address: 0x0267122C
    void buildAnimTag(const sead::SafeString& anim_res_name);

    // Address: 0x02671680
    nw::lyt::Animator* setAnimTag(s32 anim_index, const sead::SafeString& anim_res_name, nw::lyt::Animator::PlayType type);
    // Address: 0x02671730
    nw::lyt::Animator* setReverseAnimTag(s32 anim_index, const sead::SafeString& anim_res_name, nw::lyt::Animator::PlayType type);

    // Address: 0x026717E0
    nw::lyt::Animator* setAnimTagWithGroupIdx(s32 anim_index, const sead::SafeString& anim_res_name, s32 group, nw::lyt::Animator::PlayType type);
    // Address: 0x026718A8
    nw::lyt::Animator* setReverseAnimTagWithGroupIdx(s32 anim_index, const sead::SafeString& anim_res_name, s32 group, nw::lyt::Animator::PlayType type);

    // Address: 0x02671970
    s32 findAnimTagGroupIdx(const sead::SafeString& anim_res_name, const sead::SafeString& group_name) const;

    // Address: 0x02671AD4
    const sead::SafeString& getAnimTag(s32 anim_index) const;

    // Address: 0x02671AF4
    nw::lyt::Animator* getAnimator(s32 anim_index) const;

    // Address: 0x02671B14
    void setAnimeFrame(s32 anim_index, f32 frame);
    // Address: 0x02671B38
    f32 getAnimeFrame(s32 anim_index) const;

    // Address: 0x02671B5C
    void setAnimeStop(s32 anim_index);

    // Address: 0x02671BEC
    f32 getMaxFrame(s32 anim_index);

    // Address: 0x02671C48
    nw::lyt::Pane* getRootPane();
    // Address: Deleted
    nw::lyt::Pane* getRootPane() const;

    // Address: 0x02671C54
    void animeSetup(const sead::SafeString* anim_res_names, const s32& anim_res_num);

    // Address: 0x02671D3C
    void setNPaneRegister(nw::lyt::Pane** panes, const sead::SafeString* names, const s32& num);
    // Address: 0x02671E90
    void setPPaneRegister(nw::lyt::Picture** panes, const sead::SafeString* names, const s32& num);
    // Address: 0x02672010
    void setTPaneRegister(TextBox** panes, const sead::SafeString* names, const s32& num);
    // Address: 0x02672164
    void setBPaneRegister(nw::lyt::Bounding** panes, const sead::SafeString* names, const s32& num);
    // Address: 0x026722B8
    void setWPaneRegister(nw::lyt::Window** panes, const sead::SafeString* names, const s32 num);

    // Address: 0x026724D8
    void setPartsRootPaneRegister(nw::lyt::Pane** panes, const sead::SafeString* parts_pane_names, const s32& num);
    // Address: 0x02672544
    void setPartsTPaneRegister(TextBox** panes, const sead::SafeString& parts_pane_name, const sead::SafeString* names, const s32& num);
    // Address: 0x026725B8
    void setPartsBPaneRegister(nw::lyt::Bounding** panes, const sead::SafeString& parts_pane_name, const sead::SafeString* names, const s32& num);
    // Address: 0x0267262C
    void setPartsPPaneRegister(nw::lyt::Picture** panes, const sead::SafeString& parts_pane_name, const sead::SafeString* names, const s32& num);
    // Address: 0x026726A0
    void setPartsNPaneRegister(nw::lyt::Pane** panes, const sead::SafeString& parts_pane_name, const sead::SafeString* names, const s32& num);

    // Address: 0x02672828
    void setPaPaneRegister(nw::lyt::Parts** panes, const sead::SafeString* names, const s32& num);

    // Address: 0x02672890
    void updateAllImpl_(const sead::Matrix34f& view_mtx, const sead::Matrix34f* model_mtx = nullptr);
    /**
     * @param view_layer_id See @c LayerMgr::Layer
     * @par Address: 0x02672A4C
     */
    void updateAllImpl_(s32 view_layer_id, const sead::Matrix34f* model_mtx = nullptr);

    // Address: 0x02672A78
    void setPlayerColor(const sead::SafeString& color_anim_res_name, s32 player_no, s32 view_layer_id, bool force_5th_color);

    // Address: 0x02672C90
    void chgUseProCon(TextBox* text_box, bool is_urcc);

    // Address: 0x02672CE8
    void setupImpl_();

    // Address: 0x02672D14
    void draw(const sead::Matrix44f& proj_mtx);

protected:
    LayoutEx*              mObj;
    LayoutAllocator         mAllocator;
    nw::lyt::DrawInfo       mDrawInfo;
    sead::FixedStrTreeMap<
        64,
        AnimTagInfo,
        32
    >                       mAnimResMap;
    sead::Buffer<AnimBuffer> mAnimBuffer;
    TagProcessorEx            mTagProcessor;
};
static_assert(sizeof(Multi2D) == 0xE88, "Multi2D size mismatch");

class AnimText;
class ArcResAccMulti;
class FlexibleTextBox;
class TouchButtonGroup;

// vtbl Address: 0x100E2A2C
class AnimLayoutBase : public Multi2D
{
public:
    // Address: 0x02672F04
    AnimLayoutBase(AnimBuffer* anim_buf, s32 anim_buf_size);
    // Address: 0x02672F80
    ~AnimLayoutBase() override;

    //! idk:

    // Address: 0x02673008
    void readResource(const sead::SafeString& res_name);

    /**
     * @note Cafe only, I think.
     * @par Address: 0x02673050
     */
    void buildLayout(const sead::SafeString& lyt_filename, TouchButtonGroup* cursor_btn_mgr = nullptr, sead::OffsetList<FlexibleTextBox>* flexible_text_box_list = nullptr, sead::OffsetList<AnimText>* anim_text_list = nullptr);

protected:
    ArcResAccMulti* mResAcc;
};
static_assert(sizeof(AnimLayoutBase) == 0xE8C, "AnimLayoutBase size mismatch");

// vtbl Address: 0x100E29D0
class PartsAnimLayoutBase : public Multi2D
{
public:
    // Address: 0x02673124
    PartsAnimLayoutBase(AnimBuffer* anim_buf, u32 anim_buf_size);
    // Address: 0x02673244
    ~PartsAnimLayoutBase() override;

    // Address: 0x026731A0
    void setLayoutByPartsName(Multi2D* parent, const sead::SafeString& parts_name);

protected:
    // Address: 0x02673198
    void setLayout(LayoutEx* obj);
};
static_assert(sizeof(PartsAnimLayoutBase) == 0xE88, "PartsAnimLayoutBase size mismatch");

template <s32 N>
class AnimLayout : public AnimLayoutBase
{
public:
    AnimLayout()
        : AnimLayoutBase(mAnimation, N)
    {
    }

protected:
    AnimBuffer   mAnimation[N];
};

template <s32 N>
class PartsAnimLayout : public PartsAnimLayoutBase
{
public:
    PartsAnimLayout()
        : PartsAnimLayoutBase(mAnimation, N)
    {
    }

protected:
    AnimBuffer   mAnimation[N];
};
