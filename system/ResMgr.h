#pragma once

#include <container/seadStrTreeMap.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include <resource/seadArchiveRes.h>
#include <resource/seadSZSDecompressor.h>

//! I'm not too sure about a few of these, please review

/*
ResMgr::loadResPack(sead::SafeStringBase<char> const&, sead::Heap*, bool)
ResMgr::unloadArc(sead::SafeStringBase<char> const&)
ResMgr::registerRes(sead::SafeStringBase<char> const&, sead::ArchiveRes*, sead::Heap*)
ResMgr::unloadArcClean(sead::SafeStringBase<char> const&)
ResMgr::unloadArcImpl(sead::SafeStringBase<char> const&)
*/

class ResMgr
{
    // createInstance()                             Address: 0x029D23D8
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101E7D94
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x029D405C
    // SingletonDisposer_::sStaticDisposer          Address: 0x101E7D98
    // SingletonDisposer_::vtbl                     Address: 0x1018A59C
    SEAD_SINGLETON_DISPOSER(ResMgr)

protected:
    // vtbl Address: 0x1018A5AC
    class ArcResData : public sead::IDisposer
    {
    public:
        // Address: 0x029D24D0
        ArcResData(const sead::SafeString& key, sead::ArchiveRes* archive);
        // Address: 0x029D40DC
        ~ArcResData() override
        {
            ResMgr::instance()->remove(mKey);
        }

        const sead::SafeString& getKey() const
        {
            return mKey;
        }
        
        sead::ArchiveRes* getArchiveRes() const
        {
            return mArchiveRes;
        }

    protected:
        sead::FixedSafeString<32> mKey;
        sead::ArchiveRes*         mArchiveRes;

        friend class ResMgr;
    };
    static_assert(sizeof(ArcResData) == 0x40, "ResMgr::ArcResData size mismatch");

    // vtbl Address: 0x1018A5BC
    class CourseArcResData : public sead::IDisposer
    {
    public:
        // Address: 0x029D30EC
        CourseArcResData(sead::ArchiveRes* archive);
        // Address: 0x029D414C
        ~CourseArcResData() override
        {
            ResMgr::instance()->mCourseArchiveRes = nullptr;
        }

    protected:
        sead::ArchiveRes* mArchiveRes;

        friend class ResMgr;
    };
    static_assert(sizeof(CourseArcResData) == 0x14, "ResMgr::CourseArcResData size mismatch");

public:
    // Address: 0x029D2330
    ResMgr();

    // Address: 0x029D3150
    bool loadCourseArc(const sead::SafeString& level_name, sead::Heap* heap);

    bool isCourseArchiveResLoaded() const
    {
        return mCourseArchiveRes != nullptr;
    }

    sead::ArchiveRes* getCourseArchiveRes() const
    {
        return mCourseArchiveRes;
    }

    // Address: 0x029D33EC
    void* getCourseRes(const sead::SafeString& filename, u32* length = nullptr) const;

    // Address: 0x029D34A8
    bool loadArc(const sead::SafeString& key, const sead::SafeString& archive_path, sead::Heap* heap, bool decompress);

    // Address: 0x029D29E4
    bool isArchiveLoaded(const sead::SafeString& key);
    // Address: 0x029D3418
    bool isExistFile(const sead::SafeString& key) const;

    // Address: 0x029D3CA0
    sead::ArchiveRes* getArchive(const sead::SafeString& key) const;

    // Address: 0x029D33EC
    void* getRes(const sead::SafeString& key, const sead::SafeString& filename, u32* length = nullptr) const;
    // Address: 0x029D3D38
    void* getRes(sead::ArchiveRes* archive, const sead::SafeString& filename, u32* length = nullptr) const;

    // Address: //!!
    bool unload(const sead::SafeString& key);

    void add(const sead::SafeString& key, sead::ArchiveRes* archive, sead::Heap* heap);
    // Address: 0x029D3FE4
    void remove(const sead::SafeString& key);

protected:
    // Address: 0x029D2A20
    sead::ArchiveRes* loadCourseResPackImpl_(const sead::SafeString& level_name, const sead::SafeString& archive_path, sead::Heap* heap, bool decompress);

    //? These might just be internal linkage functions in the TU:

    // Address: 0x029D2634
    static sead::ArchiveRes* loadArcImpl_(const sead::SafeString& archive_path, sead::Heap* heap, sead::Decompressor* decompressor);
    // Address: 0x029D280C
    static sead::ArchiveRes* loadArcImpl_(const sead::SafeString& archive_path, sead::Heap* heap);

    // Address: 0x029D338C
    static void* getResImpl_(sead::ArchiveRes* archive, const sead::SafeString& filename, u32* length);

protected:
    sead::ArchiveRes*                           mCourseArchiveRes;
    sead::FixedStrTreeMap<32, ArcResData*, 256> mArcResDataTreeMap;
    sead::SZSDecompressor*                      mSZSDecompressor;
};
static_assert(sizeof(ResMgr) == 0x442C, "ResMgr size mismatch");
