#pragma once

#include <basis/seadTypes.h>

class stateID
{
public:
    // Address: 0x1022D390
    static const stateID cNull;
    static const s32 cNullNumber = -1;

protected:
    class NumberMemo
    {
    public:
        NumberMemo()
            : mNumber(0)
        {
        }

        s32 get()
        {
            mNumber++;
            return mNumber;
        }

    protected:
        s32 mNumber;
    };
    static_assert(sizeof(NumberMemo) == 4);

public:
    stateID()
    {
        // s_number_memo initialization guard variable  Address: 0x101E9E9C
        // s_number_memo                                Address: 0x101E9F04
        static NumberMemo s_number_memo;
        mNumber = s_number_memo.get();
    }

    explicit stateID(s32 number)
        : mNumber(number)
    {
    }

    virtual ~stateID()
    {
    }

    virtual s32 number() const
    {
        return mNumber;
    }

    bool isNull() const
    {
        return mNumber == cNullNumber;
    }

    bool isEqual(const stateID& rhs) const
    {
        return number() == rhs.number();
    }

    bool operator==(const stateID& rhs) const
    {
        return isEqual(rhs);
    }

    bool operator!=(const stateID& rhs) const
    {
        return !isEqual(rhs);
    }

protected:
    s32 mNumber;
};
static_assert(sizeof(stateID) == 0x8, "stateID size mismatch");
typedef stateID StateID;
