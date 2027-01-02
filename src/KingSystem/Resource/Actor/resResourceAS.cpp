// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceAS.h"

#include <cstring>

#include "KingSystem/Resource/Actor/resResourceParserHelpers.h"

namespace ksys::res {

namespace {

#if BOTW_GUEST_LAYOUT
static constexpr u32 kStaticGuard = 0x104867d8u;
static constexpr u32 kStaticSlot = 0x104928e0u;
static constexpr u32 kStaticInitValue = 0x103173e8u;
static constexpr u32 kCreateDualHeap = 0x03624108u;
static constexpr u32 kGetHeapAlignSize = 0x03625228u;
static constexpr u32 kGetSystemHeap = 0x037d36acu;
static constexpr u32 kMakeASResource = 0x0392d1b4u;
static constexpr u32 kParseASResource = 0x0392bf64u;
static constexpr u32 kStrElementsAddr = 0x10559598u;
static constexpr u32 kStrCommonParamsAddr = 0x105595a0u;
static constexpr u32 kFixedStr16Vtbl1 = 0x103173f8u;
static constexpr u32 kFixedStr16Vtbl2 = 0x10317428u;
static constexpr u32 kDefaultRateAddr = 0x10317680u;
static constexpr u32 kBufferedStrVtable = 0x10263950u;
static constexpr u32 kMinDualHeapSize = 168u;
#endif

struct ASResParseArgs {
    gptr<agl::utl::ResParameterListData> list;
    gptr<void> heap;
    gptr<AS> as;
    be<s32> index;
};
BOTW_CHECK_SIZE(ASResParseArgs, 0x10);

struct ASResListIter {
    be<s32> index;
    gptr<agl::utl::ResParameterListData> ptr;
};
BOTW_CHECK_SIZE(ASResListIter, 0x08);

#if BOTW_GUEST_LAYOUT
inline void initASParamBase(agl::utl::ParameterBase* param, u32 name_addr, u32 label_addr,
                            u32 meta_addr, agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::fromGuestAddr(name_addr));
    botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::fromGuestAddr(label_addr));
    botw::GuestLocal<sead::SafeString> ss_meta(sead::SafeString::fromGuestAddr(meta_addr));
    param->initializeListNode(*ss_name, *ss_label, *ss_meta, obj);
}

inline void* tryCreateDualHeapAS(void* parent_heap) {
    bool is_dual = false;
    if (parent_heap) {
        const u32 heap_addr = botw::host_to_guest(parent_heap);
        const u32 vtbl = *botw::guest_to_host<be<u32>>(heap_addr + 0x0cu);
        const u32 is_dual_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x14u);
        is_dual = botw::abi::call<bool>(is_dual_fn, parent_heap);
    }

    const u32 heap_addr = botw::host_to_guest(parent_heap);
    if (is_dual && parent_heap) {
        u32 max_size = botw::abi::call<u32>(kGetHeapAlignSize, parent_heap, 4);
        if (max_size < kMinDualHeapSize)
            max_size = kMinDualHeapSize;
        else
            max_size = botw::abi::call<u32>(kGetHeapAlignSize, parent_heap, 4);
        void* heap_name = botw::guest_to_host<void>(heap_addr + 0x10u);
        const u32 parent_sub = static_cast<u32>(*botw::guest_to_host<be<u32>>(heap_addr + 0xb8u));
        return botw::abi::call<void*>(kCreateDualHeap, max_size, heap_name, parent_heap, parent_sub,
                                      1u, 0u);
    }

    const auto get_max_size = [&] {
        const u32 vtbl = *botw::guest_to_host<be<u32>>(heap_addr + 0x0cu);
        const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 0x84u);
        return botw::abi::call<u32>(fn, parent_heap, 4);
    };
    u32 max_size = get_max_size();
    if (max_size < kMinDualHeapSize)
        max_size = kMinDualHeapSize;
    else
        max_size = get_max_size();
    void* heap_name = botw::guest_to_host<void>(heap_addr + 0x10u);
    void* sys_heap = botw::abi::call<void*>(kGetSystemHeap);
    return botw::abi::call<void*>(kCreateDualHeap, max_size, heap_name, parent_heap, sys_heap, 1u,
                                  0u);
}

inline agl::utl::ResParameterListData* getFirstList(agl::utl::ResParameterListData* list) {
    if (list->getNumLists() == 0u)
        return nullptr;
    return reinterpret_cast<agl::utl::ResParameterListData*>(reinterpret_cast<u8*>(list) +
                                                             list->getListsOffset());
}

inline s32 initElementNamePrefix(sead::FixedSafeString<16>* name) {
    name->mStringTop = name->mBuffer;
    name->mVtable = gptr<const void>::from_raw(kBufferedStrVtable);
    name->mBufferSize = 16;
    botw::abi::call<void>(detail::kSafeStrAssureTermination, name);
    name->mVtable = gptr<const void>::from_raw(kFixedStr16Vtbl1);

    botw::GuestLocal<sead::SafeString> src(sead::SafeString::fromGuestAddr(0x10317684u));
    detail::bufferedStrCopy(name, src.ptr());
    name->mVtable = gptr<const void>::from_raw(kFixedStr16Vtbl2);
    return detail::safeStrLen(name);
}
#endif

} // namespace

bool AS::parse_(u8* data, u32 size, void* parent_heap) {
    (void)size;
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(kStaticGuard);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *botw::guest_to_host<be<u32>>(kStaticSlot) = kStaticInitValue;
    }

    void* const heap = tryCreateDualHeapAS(parent_heap);
    mHeap = heap;
    if (!heap)
        return false;

    auto* heap_flags = botw::guest_to_host<be<u16>>(botw::host_to_guest(heap) + 0x90u);
    *heap_flags = static_cast<u16>(static_cast<u16>(*heap_flags) & ~4u);

    botw::GuestLocal<agl::utl::ResParameterArchive> archive;
    botw::abi::call<void>(agl::utl::kResParameterArchiveCtor, archive.ptr(), data);
    const u32 arc_data = archive->mData.raw();
    const u32 root_off = *botw::guest_to_host<be<u32>>(arc_data + 0x14u);
    botw::GuestLocal<agl::utl::ResParameterList> root(
        botw::guest_to_host<agl::utl::ResParameterListData>(arc_data + root_off + 0x30u));

    auto* str_elements = botw::guest_to_host<sead::SafeString>(kStrElementsAddr);
    agl::utl::ResParameterListData* const elements = detail::searchResList(*root, *str_elements);
    if (!elements) {
        detail::heapAdjust(mHeap);
        return true;
    }

    const s32 num_elements = static_cast<s32>(elements->getNumLists());
    if (num_elements == 0) {
        detail::heapAdjust(mHeap);
        return true;
    }

    if (num_elements <= 0) {
        detail::heapAdjust(mHeap);
        return false;
    }
    void* resolved_heap = detail::resolveHeap(heap);
    auto* buf = static_cast<gptr<ASResource>*>(
        detail::heapAlloc(resolved_heap, static_cast<u32>(num_elements) * 4u, 4));
    if (!buf) {
        detail::heapAdjust(mHeap);
        return false;
    }
    mElementResources.mSize = num_elements;
    mElementResources.mBuffer = buf;
    for (s32 i = 0; i < num_elements; ++i)
        mElementResources.mBuffer[i] = nullptr;

    botw::GuestLocal<ASResParseArgs> args;
    args->list = nullptr;
    args->heap = heap;
    args->as = this;
    args->index = 0;

    // The list header is read again after the allocation; this end index serves both passes.
    const s32 res_end_idx = static_cast<s32>(elements->getNumLists());
    ASResListIter res_it{0, getFirstList(elements)};

    botw::GuestLocal<sead::FixedSafeString<16>> elem_name(sead::SafeString::NoInitTag{});
    const s32 prefix_len = initElementNamePrefix(elem_name.ptr());

    gptr<ASResource>* it = mElementResources.mBuffer;
    gptr<ASResource>* const end = mElementResources.mBuffer + mElementResources.mSize;
    for (; it != end && res_it.index != res_end_idx;
         ++it, ++res_it.index, res_it.ptr = res_it.ptr.get() + 1) {
        args->list = res_it.ptr;
        ASResource* const elem = botw::abi::call<ASResource*>(kMakeASResource, args.ptr());
        *it = elem;
        if (!elem) {
            detail::heapAdjust(mHeap);
            return false;
        }
        detail::bufferedStrTrim(elem_name.ptr(), prefix_len);
        detail::bufferedStrAppendIndex(elem_name.ptr(), detail::rodataStr<0x10317695u>("%d"),
                                       args->index);
        detail::addListVirtual(&mElementsList, &(*it)->mList, *elem_name);
        args->index = static_cast<s32>(args->index) + 1;
    }

    detail::addListVirtual(reinterpret_cast<agl::utl::IParameterList*>(this), &mElementsList,
                           *str_elements);

    initASParamBase(&mRandomRateMin, 0x103176b0u, 0x103176d0u, 0x103176ecu, &mCommonParams);
    const f32 default_rate =
        static_cast<f32>(*botw::guest_to_host<const be<f32>>(kDefaultRateAddr));
    mRandomRateMin.mValue = default_rate;

    initASParamBase(&mRandomRateMax, 0x103176c0u, 0x10317700u, 0x103176ecu, &mCommonParams);
    mRandomRateMax.mValue = default_rate;

    initASParamBase(&mForbidPartialDemoAS, 0x1031769cu, 0x1031771cu, 0x10317694u, &mCommonParams);
    mForbidPartialDemoAS.mValue = false;

    initASParamBase(&mUseIK, 0x1031768cu, 0x10317730u, 0x10317694u, &mCommonParams);
    mUseIK.mValue = true;

    auto* str_common = botw::guest_to_host<sead::SafeString>(kStrCommonParamsAddr);
    detail::addObjVirtual(reinterpret_cast<agl::utl::IParameterList*>(this), &mCommonParams,
                          *str_common);

    mSpecialTypeMask = 0;

    res_it.index = 0;
    res_it.ptr = getFirstList(elements);

    args->index = 0;
    it = mElementResources.mBuffer;
    gptr<ASResource>* const end2 = mElementResources.mBuffer + mElementResources.mSize;
    for (; it != end2 && res_it.index != res_end_idx;
         ++it, ++res_it.index, res_it.ptr = res_it.ptr.get() + 1) {
        args->list = res_it.ptr;
        if (!botw::abi::call<bool>(kParseASResource, it->get(), args.ptr())) {
            detail::heapAdjust(mHeap);
            return false;
        }

        ASResource* const parsed = *it;
        const u32 m7_fn = *botw::guest_to_host<be<u32>>(parsed->mVtable.raw() + 0x3cu);
        const u32 m7_val = botw::abi::call<u32>(m7_fn, parsed);
        mFlagsA = static_cast<u8>(mFlagsA | static_cast<u8>(m7_val));

        switch (static_cast<u16>((*it)->mTypeIndex)) {
        case 62:
            mSpecialTypeMask |= static_cast<u8>(1u << 0);
            break;
        case 63:
            mSpecialTypeMask |= static_cast<u8>(1u << 1);
            break;
        case 64:
            mSpecialTypeMask |= static_cast<u8>(1u << 2);
            break;
        case 83:
            mSpecialTypeMask |= static_cast<u8>(1u << 3);
            break;
        case 6:
            mSpecialTypeMask |= static_cast<u8>(1u << 4);
            break;
        case 39:
            mSpecialTypeMask |= static_cast<u8>(1u << 5);
            break;
        default:
            break;
        }
        args->index = static_cast<s32>(args->index) + 1;
    }

    struct ArchiveArgSlot {
        gptr<const void> data;
        be<u32> pad{0};
    };
    botw::GuestLocal<ArchiveArgSlot> apply_arg(ArchiveArgSlot{archive->mData, 0u});
    const u32 apply_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x54u);
    botw::abi::call<void>(apply_fn, this, apply_arg.ptr());

    ASResource* const first = botw::abi::call<ASResource*>(kGetFirstResource, this);
    if (first) {
        const u32 m4_fn = *botw::guest_to_host<be<u32>>(first->mVtable.raw() + 0x24u);
        u32 first_min = botw::abi::call<u32>(m4_fn, first);
        if (first_min >= 0xffu)
            first_min = 0xffu;

        const u32 m5_fn = *botw::guest_to_host<be<u32>>(first->mVtable.raw() + 0x2cu);
        u32 first_max = botw::abi::call<u32>(m5_fn, first);
        if (first_max >= 0xffu)
            first_max = 0xffu;

        mFirstMin = static_cast<u8>(first_min);
        mFirstMax = static_cast<u8>(first_max);
    } else {
        mFirstMin = 0;
        mFirstMax = 0;
    }

    detail::heapAdjust(mHeap);
    return true;
#else
    (void)data;
    (void)parent_heap;
    return false;
#endif
}

BOTW_EXPORT(0x03775f04, &AS::parse_);

} // namespace ksys::res
