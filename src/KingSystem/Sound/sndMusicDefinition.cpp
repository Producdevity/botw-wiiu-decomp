// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Sound/sndMusicDefinition.h"

#include "botw/globals.h"

namespace ksys::snd {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kHeapMgrInstanceAddr = 0x1046c8b0u;
constexpr u32 kEventBgmStrAddr = 0x105560c0u;
#endif
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kEmptyStrAddr = 0x102db514u;
constexpr u32 kMetaBoolAddr = 0x102db070u;
constexpr u32 kMetaU32Addr = 0x102db071u;
constexpr u32 kMetaF32Addr = 0x102db072u;
constexpr u32 kMetaStrAddr = 0x102db073u;
constexpr u32 kNameStrAddr = 0x102db518u;
constexpr u32 kVolumeStrAddr = 0x102db520u;
constexpr u32 kIsIndoorDuckingStrAddr = 0x102db528u;
constexpr u32 kCategoryDefinesStrAddr = 0x102db538u;
constexpr u32 kIsEnableWeatherFilterStrAddr = 0x102db548u;
constexpr u32 kPriorityValueStrAddr = 0x102db560u;
constexpr u32 kCategoryDefineFmtAddr = 0x102db570u;
constexpr u32 kMusicDefinesStrAddr = 0x102db584u;
constexpr u32 kCategoryStrAddr = 0x102db594u;
constexpr u32 kMusicDefineFmtAddr = 0x102db5a0u;

constexpr u32 kParamBoolVtable = 0x102db1a0u;
constexpr u32 kParamU32Vtable = 0x102db230u;
constexpr u32 kParamF32Vtable = 0x102db2c0u;
constexpr u32 kParamStrVtable = 0x102db350u;
#if BOTW_GUEST_LAYOUT
constexpr u32 kParamObjVtable = 0x102db3e0u;

constexpr u32 kHeapMgrGetCurrentHeap = 0x030aa1acu;
constexpr u32 kSafeStringAssign = 0x030b0cb8u;
#endif
constexpr u32 kFormatFixedStr32Ctor = 0x0353b010u;
constexpr u32 kSearchResListIndex = 0x03adf278u;

#if BOTW_GUEST_LAYOUT
template <u32 Addr> const char* musicDefRodataStr(const char*) {
    return botw::guest_to_host<const char>(Addr);
}
#else
template <u32 Addr> const char* musicDefRodataStr(const char* text) { return text; }
#endif

bool checkGuardedTypeInfo(const void* query, u32 guard_addr, u32 typeinfo_addr, u32 vtable_addr) {
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(guard_addr);
    auto* typeinfo = botw::guest_to_host<be<u32>>(typeinfo_addr);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *typeinfo = vtable_addr;
    }
    return query == typeinfo;
#else
    (void)query;
    (void)guard_addr;
    (void)typeinfo_addr;
    (void)vtable_addr;
    return false;
#endif
}

agl::utl::ResParameterListData* findResParameterList(const agl::utl::ResParameterList& root_list,
                                                     const char* name) {
    botw::GuestLocal<sead::SafeString> ss_name(name);
    const u32 hash = botw::abi::call<u32>(agl::utl::ParameterBase::kCalcHash, ss_name.ptr());
    const s32 idx = botw::abi::call<s32>(kSearchResListIndex, &root_list, hash);
    if (idx == -1)
        return nullptr;
#if BOTW_GUEST_LAYOUT
    const u32 base = root_list.mPtr.raw();
    const u32 lists_off = static_cast<u32>(*botw::guest_to_host<be<u16>>(base + 0x06u)) << 2;
    const u32 elem_addr = base + lists_off + static_cast<u32>(idx) * 12u;
    return elem_addr != 0u ? botw::guest_to_host<agl::utl::ResParameterListData>(elem_addr)
                           : nullptr;
#else
    auto* data = root_list.ptr();
    return reinterpret_cast<agl::utl::ResParameterListData*>(
        reinterpret_cast<u8*>(data) + data->getListsOffset() + static_cast<u32>(idx) * 12u);
#endif
}

template <typename T> T* allocBufferMemory(sead::Heap* heap, u32 count) {
#if BOTW_GUEST_LAYOUT
    sead::Heap* alloc_heap = heap;
    if (alloc_heap == nullptr) {
        void* heap_mgr = botw::global_at<gptr<void>, kHeapMgrInstanceAddr>();
        alloc_heap = botw::abi::call<sead::Heap*>(kHeapMgrGetCurrentHeap, heap_mgr);
    }
    const u32 vtbl = *botw::guest_to_host<be<u32>>(botw::host_to_guest(alloc_heap) + 0x0cu);
    const u32 alloc_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x34u);
    return botw::abi::call<T*>(alloc_fn, alloc_heap, count * static_cast<u32>(sizeof(T)), 4);
#else
    (void)heap;
    (void)count;
    return nullptr;
#endif
}

void assignSafeString(sead::SafeString* dst, const sead::SafeString& src) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kSafeStringAssign, dst, &src);
#else
    dst->mStringTop = src.mStringTop;
#endif
}

void constructStringParam(agl::utl::Parameter<sead::SafeString>* param) {
    param->constructBase(kParamStrVtable);
    param->mValue.mStringTop = musicDefRodataStr<kNullCharAddr>("");
#if BOTW_GUEST_LAYOUT
    param->mValue.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#endif
}

void constructParamObj(agl::utl::ParameterObj* obj) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(agl::utl::kIParameterObjCtor, obj);
    obj->mVtable = gptr<const void>::from_raw(kParamObjVtable);
#else
    (void)obj;
#endif
}

bool isCategoryEqual(const sead::SafeString& lhs_str, const sead::SafeString& rhs_str, u8 nul) {
    lhs_str.callAssureTermination();
    lhs_str.callAssureTermination();
    const char* lhs_top = lhs_str.cstr();
    rhs_str.callAssureTermination();
    const char* rhs = rhs_str.cstr();
    if (lhs_top == rhs)
        return true;
    const char* lhs = lhs_str.cstr();
    for (s32 i = 0; i <= sead::SafeString::kMaxLength; ++i) {
        const u8 a = static_cast<u8>(lhs[i]);
        const u8 b = static_cast<u8>(rhs[i]);
        if (a != b)
            return false;
        if (a == nul)
            return true;
    }
    return false;
}

} // namespace

bool MusicDefinition::checkDerivedRuntimeTypeInfo(const void* type_info) const {
    if (checkGuardedTypeInfo(type_info, 0x104941ccu, 0x104941d0u, 0x102db10cu))
        return true;
    if (checkGuardedTypeInfo(type_info, 0x10485eecu, 0x104868ecu, 0x102db084u))
        return true;
    return checkGuardedTypeInfo(type_info, 0x10485ee8u, 0x10486a8cu, 0x102db074u);
}

void MusicDefinition::doCreate_(u8* data, u32 file_size, sead::Heap* heap) {
    (void)file_size;
    botw::GuestLocal<agl::utl::ResParameterArchive> archive;
    botw::abi::call<void>(agl::utl::kResParameterArchiveCtor, archive.ptr(), data);

    const auto* arc_data = static_cast<const u8*>(static_cast<void*>(archive->mData));
    const s32 root_off = *reinterpret_cast<const be<s32>*>(arc_data + 0x14);
    auto* root_list_data = reinterpret_cast<agl::utl::ResParameterListData*>(
        const_cast<u8*>(arc_data) + root_off + 0x30);
    botw::GuestLocal<agl::utl::ResParameterList> root_list(root_list_data);

    const char* const music_defines_key = musicDefRodataStr<kMusicDefinesStrAddr>("MusicDefines");
    if (auto* music_defines = findResParameterList(*root_list, music_defines_key)) {
        const u32 num_music = static_cast<u32>(music_defines->getNumObjects());
        if (num_music == 0u)
            return;

        if (auto* buf = allocBufferMemory<MusicDefine>(heap, num_music)) {
            for (u32 i = 0u; i < num_music; ++i) {
                MusicDefine* elem = buf + i;
                constructStringParam(&elem->name);
                constructStringParam(&elem->category);
                elem->volume.constructBase(kParamF32Vtable);
                elem->is_enable_weather_filter.constructBase(kParamBoolVtable);
                elem->is_indoor_ducking.constructBase(kParamBoolVtable);
                constructParamObj(&elem->param_obj);
            }
            mMusicDefines.mSize = static_cast<s32>(num_music);
            mMusicDefines.mBuffer = buf;
        }

        MusicDefine* cur = mMusicDefines.mBuffer;
#if BOTW_GUEST_LAYOUT
        MusicDefine* const end = gptr<MusicDefine>::from_raw(
            mMusicDefines.mBuffer.raw() +
            static_cast<u32>(static_cast<s32>(mMusicDefines.mSize)) * sizeof(MusicDefine));
#else
        MusicDefine* const end = cur + mMusicDefines.size();
#endif
        const char* const empty_str = musicDefRodataStr<kEmptyStrAddr>("");
        const char* const meta_str = musicDefRodataStr<kMetaStrAddr>("");
        const char* const meta_f32 = musicDefRodataStr<kMetaF32Addr>("");
        const char* const meta_bool = musicDefRodataStr<kMetaBoolAddr>("");
        for (s32 idx = 0; cur != end; ++cur, ++idx) {
            agl::utl::ParameterObj* const obj = &cur->param_obj;
            {
                botw::GuestLocal<sead::SafeString> ss_name(musicDefRodataStr<kNameStrAddr>("Name"));
                botw::GuestLocal<sead::SafeString> ss_label(empty_str);
                botw::GuestLocal<sead::SafeString> ss_meta(meta_str);
                botw::GuestLocal<sead::SafeString> ss_val(empty_str);
                cur->name.initializeListNodeImpl(ss_name.ptr(), ss_label.ptr(), ss_meta.ptr(), obj);
                assignSafeString(&cur->name.mValue, *ss_val);
            }
            {
                botw::GuestLocal<sead::SafeString> ss_name(
                    musicDefRodataStr<kCategoryStrAddr>("Category"));
                botw::GuestLocal<sead::SafeString> ss_label(empty_str);
                botw::GuestLocal<sead::SafeString> ss_meta(meta_str);
                botw::GuestLocal<sead::SafeString> ss_val(empty_str);
                cur->category.initializeListNodeImpl(ss_name.ptr(), ss_label.ptr(), ss_meta.ptr(),
                                                     obj);
                assignSafeString(&cur->category.mValue, *ss_val);
            }
            {
                botw::GuestLocal<sead::SafeString> ss_name(
                    musicDefRodataStr<kVolumeStrAddr>("Volume"));
                botw::GuestLocal<sead::SafeString> ss_label(empty_str);
                botw::GuestLocal<sead::SafeString> ss_meta(meta_f32);
                cur->volume.initializeListNodeImpl(ss_name.ptr(), ss_label.ptr(), ss_meta.ptr(),
                                                   obj);
                cur->volume.mValue = 1.0f;
            }
            {
                botw::GuestLocal<sead::SafeString> ss_name(
                    musicDefRodataStr<kIsEnableWeatherFilterStrAddr>("IsEnableWeatherFilter"));
                botw::GuestLocal<sead::SafeString> ss_label(empty_str);
                botw::GuestLocal<sead::SafeString> ss_meta(meta_bool);
                cur->is_enable_weather_filter.initializeListNodeImpl(ss_name.ptr(), ss_label.ptr(),
                                                                     ss_meta.ptr(), obj);
                cur->is_enable_weather_filter.mValue = false;
            }
            {
                botw::GuestLocal<sead::SafeString> ss_name(
                    musicDefRodataStr<kIsIndoorDuckingStrAddr>("IsIndoorDucking"));
                botw::GuestLocal<sead::SafeString> ss_label(empty_str);
                botw::GuestLocal<sead::SafeString> ss_meta(meta_bool);
                cur->is_indoor_ducking.initializeListNodeImpl(ss_name.ptr(), ss_label.ptr(),
                                                              ss_meta.ptr(), obj);
                cur->is_indoor_ducking.mValue = false;
            }
            botw::GuestLocal<sead::FixedSafeString<32>> obj_name(sead::SafeString::NoInitTag{});
            auto* formatted = botw::abi::call<sead::FixedSafeString<32>*>(
                kFormatFixedStr32Ctor, obj_name.ptr(),
                musicDefRodataStr<kMusicDefineFmtAddr>("MusicDefine_%d"), idx);
            mMusicList.addObj(obj, *formatted);
        }

        botw::GuestLocal<sead::SafeString> ss_list(music_defines_key);
        mParamIO.addList(&mMusicList, *ss_list);
    }

    const char* const category_defines_key =
        musicDefRodataStr<kCategoryDefinesStrAddr>("CategoryDefines");
    if (auto* category_defines = findResParameterList(*root_list, category_defines_key)) {
        const u32 num_categories = static_cast<u32>(category_defines->getNumObjects());
        if (num_categories == 0u)
            return;

        if (auto* buf = allocBufferMemory<CategoryDefine>(heap, num_categories)) {
            for (u32 i = 0u; i < num_categories; ++i) {
                CategoryDefine* elem = buf + i;
                constructStringParam(&elem->name);
                elem->priority_value.constructBase(kParamU32Vtable);
                constructParamObj(&elem->param_obj);
            }
            mCategoryDefines.mSize = static_cast<s32>(num_categories);
            mCategoryDefines.mBuffer = buf;
        }

        CategoryDefine* cur = mCategoryDefines.mBuffer;
#if BOTW_GUEST_LAYOUT
        CategoryDefine* const end = gptr<CategoryDefine>::from_raw(
            mCategoryDefines.mBuffer.raw() +
            static_cast<u32>(static_cast<s32>(mCategoryDefines.mSize)) * sizeof(CategoryDefine));
#else
        CategoryDefine* const end = cur + mCategoryDefines.size();
#endif
        const char* const empty_str = musicDefRodataStr<kEmptyStrAddr>("");
        const char* const meta_str = musicDefRodataStr<kMetaStrAddr>("");
        const char* const meta_u32 = musicDefRodataStr<kMetaU32Addr>("");
        for (s32 idx = 0; cur != end; ++cur, ++idx) {
            agl::utl::ParameterObj* const obj = &cur->param_obj;
            {
                botw::GuestLocal<sead::SafeString> ss_name(musicDefRodataStr<kNameStrAddr>("Name"));
                botw::GuestLocal<sead::SafeString> ss_label(empty_str);
                botw::GuestLocal<sead::SafeString> ss_meta(meta_str);
                botw::GuestLocal<sead::SafeString> ss_val(empty_str);
                cur->name.initializeListNodeImpl(ss_name.ptr(), ss_label.ptr(), ss_meta.ptr(), obj);
                assignSafeString(&cur->name.mValue, *ss_val);
            }
            {
                botw::GuestLocal<sead::SafeString> ss_name(
                    musicDefRodataStr<kPriorityValueStrAddr>("PriorityValue"));
                botw::GuestLocal<sead::SafeString> ss_label(empty_str);
                botw::GuestLocal<sead::SafeString> ss_meta(meta_u32);
                cur->priority_value.initializeListNodeImpl(ss_name.ptr(), ss_label.ptr(),
                                                           ss_meta.ptr(), obj);
                cur->priority_value.mValue = 0u;
            }
            botw::GuestLocal<sead::FixedSafeString<32>> obj_name(sead::SafeString::NoInitTag{});
            auto* formatted = botw::abi::call<sead::FixedSafeString<32>*>(
                kFormatFixedStr32Ctor, obj_name.ptr(),
                musicDefRodataStr<kCategoryDefineFmtAddr>("CategoryDefine_%d"), idx);
            mCategoryList.addObj(obj, *formatted);
        }

        botw::GuestLocal<sead::SafeString> ss_list(category_defines_key);
        mParamIO.addList(&mCategoryList, *ss_list);
    }

    if (data != nullptr) {
        botw::GuestLocal<agl::utl::ResParameterArchive> apply_archive;
        auto* arc_ret = botw::abi::call<agl::utl::ResParameterArchive*>(
            agl::utl::kResParameterArchiveCtor, apply_archive.ptr(), data);
        struct ArchiveArg {
            agl::utl::ResParameterArchive arc;
            be<u32> pad;
        };
        botw::GuestLocal<ArchiveArg> archive_copy;
        archive_copy->arc.mData = arc_ret->mData;
        archive_copy->pad = 0u;
        mParamIO.applyResParameterArchiveVirtual(archive_copy->arc);
    }

    MusicDefine* cur = mMusicDefines.mBuffer;
#if BOTW_GUEST_LAYOUT
    MusicDefine* const end = gptr<MusicDefine>::from_raw(
        mMusicDefines.mBuffer.raw() +
        static_cast<u32>(static_cast<s32>(mMusicDefines.mSize)) * sizeof(MusicDefine));
    const u8 nul = *botw::guest_to_host<u8>(kNullCharAddr);
    const sead::SafeString& event_bgm =
        *botw::guest_to_host<const sead::SafeString>(kEventBgmStrAddr);
#else
    MusicDefine* const end = cur + mMusicDefines.size();
    const u8 nul = 0u;
    const sead::SafeString event_bgm("EventBgm");
#endif
    for (; cur != end; ++cur) {
        if (isCategoryEqual(cur->category.mValue, event_bgm, nul)) {
            cur->is_event_bgm = true;
            mEventBgmCount = static_cast<s32>(mEventBgmCount) + 1;
        } else {
            cur->is_event_bgm = false;
        }
    }
}

BOTW_EXPORT(0x03539e28, &MusicDefinition::doCreate_);
BOTW_EXPORT(0x0353b378, &MusicDefinition::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
