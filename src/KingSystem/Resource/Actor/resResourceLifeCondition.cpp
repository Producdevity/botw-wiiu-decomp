// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceLifeCondition.h"

#include "KingSystem/Resource/Actor/resResourceParserHelpers.h"

namespace ksys::res {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kFormatFixedStr64Ctor = 0x035e8bacu;
static constexpr u32 kFormatFixedStrFormat = 0x030b0e10u;
static constexpr u32 kSafeStringAssign = 0x030b0cb8u;
static constexpr u32 kApplyResParamObj = 0x03ad51fcu;
static constexpr u32 kParamSafeStrVtable = 0x102f1b14u;

struct ResParamObjWrap {
    gptr<const void> data;
};

inline void applyArchiveVirtual(LifeCondition* self, u8* data) {
    const u32 fn = *botw::guest_to_host<be<u32>>(self->mVtable.raw() + 0x54u);
    botw::GuestLocal<agl::utl::ResParameterArchive> arc;
    auto* arc_ret = botw::abi::call<agl::utl::ResParameterArchive*>(
        agl::utl::kResParameterArchiveCtor, arc.ptr(), data);
    struct ArchiveArg {
        agl::utl::ResParameterArchive arc;
        be<u32> pad;
    };
    botw::GuestLocal<ArchiveArg> arc_arg;
    arc_arg->arc.mData = arc_ret->mData;
    arc_arg->pad = 0;
    botw::abi::call<void>(fn, self, &arc_arg->arc);
}
#endif
} // namespace

void LifeCondition::parseArray(const agl::utl::ResParameterObj* data, agl::utl::IParameterObj* obj,
                               sead::Buffer<agl::utl::Parameter<sead::SafeString>>* buffer,
                               const sead::SafeString& key, const sead::SafeString& desc,
                               void* heap) {
#if BOTW_GUEST_LAYOUT
    addObj(obj, key);

    botw::GuestLocal<ResParamObjWrap> obj_wrap;
    botw::GuestLocal<be<u32>> flag;
    obj_wrap->data = data->mPtr.get();
    *flag = 0u;
    botw::abi::call<void>(kApplyResParamObj, obj, 0u, obj_wrap.ptr(), flag.ptr(), 0u, 0.0f);

    const u32 hdr = static_cast<u32>(
        *reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(data->mPtr.get()) + 4));
    const s32 count = static_cast<s32>((hdr >> 16) & 0xffffu);
    if (count <= 0)
        return;

    void* alloc_heap = detail::resolveHeap(heap);
    auto* arr = static_cast<agl::utl::Parameter<sead::SafeString>*>(detail::heapAlloc(
        alloc_heap,
        static_cast<u32>(count) * static_cast<u32>(sizeof(agl::utl::Parameter<sead::SafeString>))));
    if (arr) {
        for (s32 i = 0; i < count; ++i) {
            arr[i].constructBase(kParamSafeStrVtable);
            detail::initSafeString(&arr[i].mValue, botw::guest_to_host<const char>(0x10263a00u),
                                   sead::SafeString::kWiiUVtable);
        }
        buffer->mBuffer = arr;
        buffer->mSize = count;
    }

    botw::GuestLocal<sead::FixedSafeString<64>> item_name;
    botw::GuestLocal<sead::SafeString> empty_val;
    botw::GuestLocal<sead::SafeString> empty_meta;
    for (s32 i = 0; i < count; ++i) {
        botw::abi::call<void>(kFormatFixedStr64Ctor, item_name.ptr(),
                              detail::rodataStr<0x102f1ba4u>(""));
        botw::abi::call<void>(kFormatFixedStrFormat, item_name.ptr(),
                              detail::rodataStr<0x102f1ba8u>("Item%03d"), i + 1);
        detail::initSafeString(empty_val.ptr(), detail::rodataStr<0x102f1ba4u>(""),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(empty_meta.ptr(), detail::rodataStr<0x102f1a20u>(""),
                               sead::SafeString::kWiiUVtable);
        auto& elem = (*buffer)[static_cast<u32>(i)];
        elem.initializeListNode(*item_name, desc, *empty_meta, obj);
        botw::abi::call<void>(kSafeStringAssign, &elem.mValue, empty_val.ptr());
    }

    obj_wrap->data = data->mPtr.get();
    *flag = 0u;
    botw::abi::call<void>(kApplyResParamObj, obj, 0u, obj_wrap.ptr(), flag.ptr(), 0u, 0.0f);
#else
    (void)data;
    (void)obj;
    (void)buffer;
    (void)key;
    (void)desc;
    (void)heap;
#endif
}

bool LifeCondition::parse_(u8* data, u32, void* heap) {
#if BOTW_GUEST_LAYOUT
    if (!data)
        return true;

    applyArchiveVirtual(this, data);

    botw::GuestLocal<agl::utl::ResParameterArchive> arc;
    botw::abi::call<agl::utl::ResParameterArchive*>(agl::utl::kResParameterArchiveCtor, arc.ptr(),
                                                    data);
    const u8* arc_base = static_cast<const u8*>(arc->mData.get());
    const u32 list_off = static_cast<u32>(*reinterpret_cast<const be<u32>*>(arc_base + 0x14));
    botw::GuestLocal<agl::utl::ResParameterList> root;
    root->mPtr = reinterpret_cast<agl::utl::ResParameterListData*>(
        const_cast<u8*>(arc_base + list_off + 0x30));

    botw::GuestLocal<agl::utl::ResParameterObj> obj_arg;
    botw::GuestLocal<sead::SafeString> key_ss;
    botw::GuestLocal<sead::SafeString> desc_ss;
    botw::GuestLocal<sead::SafeString> meta_ss;
    botw::GuestLocal<sead::SafeString> val_ss;
    botw::GuestLocal<ResParamObjWrap> obj_wrap;
    botw::GuestLocal<be<u32>> flag;

    if (auto* res_obj =
            detail::searchResObj(*root, detail::rodataStr<0x102f1bd4u>("InvalidWeathers"))) {
        obj_arg->mPtr = res_obj;
        detail::initSafeString(key_ss.ptr(), detail::rodataStr<0x102f1bd4u>("InvalidWeathers"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(desc_ss.ptr(), detail::rodataStr<0x102f1bbcu>("天候"),
                               sead::SafeString::kWiiUVtable);
        parseArray(obj_arg.ptr(), &mInvalidWeathersObj, &mInvalidWeathersBuffer, *key_ss, *desc_ss,
                   heap);
    }

    if (auto* res_obj =
            detail::searchResObj(*root, detail::rodataStr<0x102f1c38u>("InvalidTimes"))) {
        obj_arg->mPtr = res_obj;
        detail::initSafeString(key_ss.ptr(), detail::rodataStr<0x102f1c38u>("InvalidTimes"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(desc_ss.ptr(), detail::rodataStr<0x102f1bc4u>("時間"),
                               sead::SafeString::kWiiUVtable);
        parseArray(obj_arg.ptr(), &mInvalidTimesObj, &mInvalidTimesBuffer, *key_ss, *desc_ss, heap);
    }

    if (auto* res_obj =
            detail::searchResObj(*root, detail::rodataStr<0x102f1be4u>("DisplayDistance"))) {
        detail::initSafeString(key_ss.ptr(), detail::rodataStr<0x102f1bccu>("Item"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(desc_ss.ptr(), detail::rodataStr<0x102f1c48u>("表示距離"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(meta_ss.ptr(), detail::rodataStr<0x102f1a21u>(""),
                               sead::SafeString::kWiiUVtable);
        mDisplayDistance.initializeListNode(*key_ss, *desc_ss, *meta_ss, &mDisplayDistanceObj);
        mDisplayDistance.mValue = 0.0f;
        detail::initSafeString(key_ss.ptr(), detail::rodataStr<0x102f1be4u>("DisplayDistance"),
                               sead::SafeString::kWiiUVtable);
        addObj(&mDisplayDistanceObj, *key_ss);
        obj_wrap->data = res_obj;
        *flag = 0u;
        botw::abi::call<void>(kApplyResParamObj, &mDisplayDistanceObj, 0u, obj_wrap.ptr(),
                              flag.ptr(), 0u, 0.0f);
    }

    if (auto* res_obj = detail::searchResObj(
            *root, detail::rodataStr<0x102f1c58u>("AutoDisplayDistanceAlgorithm"))) {
        detail::initSafeString(val_ss.ptr(), detail::rodataStr<0x102f1c10u>("Bouding.Y"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(key_ss.ptr(), detail::rodataStr<0x102f1bccu>("Item"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(desc_ss.ptr(),
                               detail::rodataStr<0x102f1c78u>("自動距離算出アルゴリズム"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(meta_ss.ptr(), detail::rodataStr<0x102f1a20u>(""),
                               sead::SafeString::kWiiUVtable);
        mBoundingY.initializeListNode(*key_ss, *desc_ss, *meta_ss, &mBoundingYObj);
        botw::abi::call<void>(kSafeStringAssign, &mBoundingY.mValue, val_ss.ptr());
        detail::initSafeString(key_ss.ptr(),
                               detail::rodataStr<0x102f1c58u>("AutoDisplayDistanceAlgorithm"),
                               sead::SafeString::kWiiUVtable);
        addObj(&mBoundingYObj, *key_ss);
        obj_wrap->data = res_obj;
        *flag = 0u;
        botw::abi::call<void>(kApplyResParamObj, &mBoundingYObj, 0u, obj_wrap.ptr(), flag.ptr(), 0u,
                              0.0f);
    }

    if (auto* res_obj =
            detail::searchResObj(*root, detail::rodataStr<0x102f1bf4u>("YLimitAlgorithm"))) {
        detail::initSafeString(val_ss.ptr(), detail::rodataStr<0x102f1bb4u>("NoLimit"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(key_ss.ptr(), detail::rodataStr<0x102f1bccu>("Item"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(desc_ss.ptr(), detail::rodataStr<0x102f1c1cu>("Y制限アルゴリズム"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(meta_ss.ptr(), detail::rodataStr<0x102f1a20u>(""),
                               sead::SafeString::kWiiUVtable);
        mYLimitAlgorithm.initializeListNode(*key_ss, *desc_ss, *meta_ss, &mYLimitAlgorithmObj);
        botw::abi::call<void>(kSafeStringAssign, &mYLimitAlgorithm.mValue, val_ss.ptr());
        detail::initSafeString(key_ss.ptr(), detail::rodataStr<0x102f1bf4u>("YLimitAlgorithm"),
                               sead::SafeString::kWiiUVtable);
        addObj(&mYLimitAlgorithmObj, *key_ss);
        obj_wrap->data = res_obj;
        *flag = 0u;
        botw::abi::call<void>(kApplyResParamObj, &mYLimitAlgorithmObj, 0u, obj_wrap.ptr(),
                              flag.ptr(), 0u, 0.0f);
    }

    if (auto* res_obj =
            detail::searchResObj(*root, detail::rodataStr<0x102f1ca0u>("DeleteWeathers"))) {
        obj_arg->mPtr = res_obj;
        detail::initSafeString(key_ss.ptr(), detail::rodataStr<0x102f1ca0u>("DeleteWeathers"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(desc_ss.ptr(), detail::rodataStr<0x102f1bbcu>("天候"),
                               sead::SafeString::kWiiUVtable);
        parseArray(obj_arg.ptr(), &mDeleteWeathersObj, &mDeleteWeathersBuffer, *key_ss, *desc_ss,
                   heap);
    }

    if (auto* res_obj =
            detail::searchResObj(*root, detail::rodataStr<0x102f1c04u>("DeleteTimes"))) {
        obj_arg->mPtr = res_obj;
        detail::initSafeString(key_ss.ptr(), detail::rodataStr<0x102f1c04u>("DeleteTimes"),
                               sead::SafeString::kWiiUVtable);
        detail::initSafeString(desc_ss.ptr(), detail::rodataStr<0x102f1bc4u>("時間"),
                               sead::SafeString::kWiiUVtable);
        parseArray(obj_arg.ptr(), &mDeleteTimesObj, &mDeleteTimesBuffer, *key_ss, *desc_ss, heap);
    }

    return true;
#else
    (void)data;
    (void)heap;
    return true;
#endif
}

BOTW_EXPORT(0x035e8010, &LifeCondition::parseArray);
BOTW_EXPORT(0x035e8220, &LifeCondition::parse_);

} // namespace ksys::res
