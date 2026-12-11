#pragma once

#include <container/seadStrTreeMap.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>

class ModelRes;

class ModelResMgr
{
    // createInstance()                             Address: 0x024F5EF4
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D2D50
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024F7348
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D2D54
    // SingletonDisposer_::vtbl                     Address: 0x100BD354
    SEAD_SINGLETON_DISPOSER(ModelResMgr)

protected:
    // vtbl Address: 0x100BD364
    class ModelResData : public sead::IDisposer
    {
    public:
        // Address: 0x024F5F88
        ModelResData(const sead::SafeString& key, ModelRes* mdl_res);

        ~ModelResData() override
        {
            if (ModelResMgr::instance() != nullptr)
                ModelResMgr::instance()->unloadModelRes(mKey);
        }

    protected:
        sead::FixedSafeString<32>   mKey;
        ModelRes*              mModelRes;

        friend class ModelResMgr;
    };
    static_assert(sizeof(ModelResData) == 0x40, "ModelResMgr::ModelResData size mismatch");

public:
    // Address: 0x024F5E4C
    ModelResMgr();
    // Address: 0x024F5F74
    ~ModelResMgr();

    // Address: 0x024F7544
    void prepare(sead::Heap* heap);

    // Address: 0x024F60EC
    ModelRes* getModelRes(const sead::SafeString& key) const;

    // Address: 0x024F6140
    bool createFromArchive(const sead::SafeString& key, const sead::SafeString& archive_name, sead::Heap* heap = nullptr);

    // Address: 0x024F638C
    s32 createFromHierarchicalArchive(const sead::SafeString& archive_name, ModelRes** out_mdl_res, s32 mdl_res_max_num, const sead::SafeString& base_key, sead::Heap* heap = nullptr);

    // Address: Deleted
    void insertModelRes(const sead::SafeString& key, ModelRes* mdl_res, sead::Heap* heap = nullptr);
    // Address: 0x024F72D0
    void unloadModelRes(const sead::SafeString& key);

protected:
    sead::FixedStrTreeMap<32, ModelResData*, 256> mDataMap;
    u32                                           _4424;
};
static_assert(sizeof(ModelResMgr) == 0x4428, "ModelResMgr size mismatch");
