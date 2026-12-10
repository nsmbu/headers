#pragma once

#include <basis/seadTypes.h>

#include <nw/font/font_TagProcessorBase.h>
#include <nw/lyt/lyt_TextBox.h>

// vtbl Address: 0x100E4580
class TagProcessorEx : public nw::lyt::TextBox::TagProcessor
{
public:
    TagProcessorEx()
        : mFontSize(1.0f)
    {
    }

    // Address: 0x0267C0C4
    Operation Process(u16 code, ContextType* context) override;
    // Address: 0x0267C3FC
    Operation CalcRect(nw::ut::Rect* rect, u16 code, ContextType* context) override;

protected:
    f32 mFontSize;
};
static_assert(sizeof(TagProcessorEx) == 0x8, "TagProcessorEx size mismatch");
