#pragma once

#include <container/seadTList.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>

namespace sead {

class ReadStream;

}

class ParamBase;

class IParamMgr : public sead::TList<ParamBase*>
{
public:
    IParamMgr()
    {
    }

    virtual void import(const u8* file, u32 size) = 0;
};

class ParamBase : public sead::IDisposer
{
public:
    ParamBase(IParamMgr* list, const char* name);
    ~ParamBase() override;

    virtual void read(sead::ReadStream& stream);

    const char* getName() const { return mName; }

protected:
    const char*                 mName;
    sead::TListNode<ParamBase*> mListNode;
};
static_assert(sizeof(ParamBase) == 0x24);

template <typename T>
class Param : public ParamBase
{
public:
    Param(const T& default_value, IParamMgr* list, const char* name)
        : ParamBase(list, name)
    {
        mValue = default_value;
    }

    ~Param() override
    {
    }

    void read(sead::ReadStream& stream) override;

    void setValue(const T& value) { mValue = value; }
    const T& getValue() const { return mValue; }

    T& operator*() { return mValue; }
    const T& operator*() const { return mValue; }

    T* operator->() { return &mValue; }
    const T* operator->() const { return &mValue; }

protected:
    T mValue;
};

template <typename T>
class Vector2Param : public Param<sead::Vector2<T>>
{
    void read(sead::ReadStream& stream) override;
};

template <>
void Param<u32>::read(sead::ReadStream& stream);

template <>
void Param<f32>::read(sead::ReadStream& stream);

template <>
void Vector2Param<f32>::read(sead::ReadStream& stream);

typedef Param<u32> ParamU32;
typedef Param<f32> ParamF32;
typedef Vector2Param<f32> ParamVec2f;

static_assert(sizeof(ParamU32)  == 0x28, "ParamU32 size mismatch");
static_assert(sizeof(ParamF32)  == 0x28, "ParamF32 size mismatch");
static_assert(sizeof(ParamVec2f) == 0x2C, "ParamVec2f size mismatch");
