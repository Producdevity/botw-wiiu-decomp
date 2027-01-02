// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceAttClient.h"

#include "KingSystem/Resource/Actor/resResourceParserHelpers.h"

namespace ksys::res {

namespace {

#if BOTW_GUEST_LAYOUT
static constexpr u32 kGetEnumMutex = 0x030ac724u;
static constexpr u32 kMutexLock = 0x030bb668u;
static constexpr u32 kMutexUnlock = 0x030bb69cu;
static constexpr u32 kEnumParseText = 0x030ac648u;
static constexpr u32 kAtExitRegister = 0x0420ce6cu;
static constexpr u32 kNullCharAddr = 0x10263a00u;
static constexpr u32 kBufferedStrVtable = 0x10263950u;
static constexpr u32 kAttTypesArrayAddr = 0x10558200u;
static constexpr u32 kCheckPrefixAddr = 0x1047afb4u;
static constexpr u32 kCheckFmtAddr = 0x102ef34cu;
static constexpr u32 kFixedStr32Vtable = 0x102eefc4u;
static constexpr u32 kAttCheckMake = 0x035dbdd8u;

// Out-of-line helpers in other TUs called via botw::abi::call so mutation isolation matches.
static constexpr u32 kReadIterListPtr = 0x035e0640u;
static constexpr u32 kReadIterElemPtr = 0x035e0648u;
static constexpr u32 kFormatFixedStr32Ctor = 0x035e0650u;
static constexpr u32 kDestroyFormatFixedStr32 = 0x035e0114u;
static constexpr u32 kAdvanceResListIter = 0x035e0614u;
static constexpr u32 kAdvanceCheckIter = 0x035e0630u;
static constexpr u32 kParamGetValuePtr = 0x035e0814u;
static constexpr u32 kConstructSafeStrFromFixed = 0x035e07c0u;
static constexpr u32 kGetPriorityTypeText = 0x035e0368u;
static constexpr u32 kConstructSafeStr = 0x035e0230u;
static constexpr u32 kSafeStrEquals = 0x035e0280u;
static constexpr u32 kDestroySafeStr = 0x035e0100u;
static constexpr u32 kBufferedSafeStrAssignCopy = 0x035e081cu;

struct AttResListIter {
    be<s32> index;
    gptr<agl::utl::ResParameterListData> ptr;
};
BOTW_CHECK_SIZE(AttResListIter, 0x08);

inline bool safeStrEqualAtt(const sead::SafeString* lhs, const sead::SafeString* rhs) {
    lhs->callAssureTermination();
    lhs->callAssureTermination();
    rhs->callAssureTermination();
    const char* a = lhs->cstr();
    const char* b = rhs->cstr();
    if (a == b)
        return true;
    const u8 nul = *botw::guest_to_host<u8>(kNullCharAddr);
    for (s32 i = 0; i <= sead::SafeString::kMaxLength; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

inline void initFixedStr32FromCStr(sead::FixedSafeString<32>* dst, const char* src_cstr, u32 vtbl) {
    detail::initFixedString32(dst, vtbl);
    botw::GuestLocal<sead::SafeString> src(src_cstr);
    detail::bufferedStrCopy(dst, src.ptr());
}

template <s32 N, s32 Count>
inline void initEnumTableAtt(u32 guard_ptr_addr, u32 table_ptr_addr, u32 table_storage_addr,
                             u32 guard_str_addr, u32 str_storage_addr, u32 rodata_text_addr,
                             u32 vtbl1, u32 vtbl2, u32 atexit_node) {
    auto* table_ptr = botw::guest_to_host<gptr<gptr<const char>>>(table_ptr_addr);
    if (static_cast<gptr<const char>*>(*table_ptr))
        return;
    void* mutex = botw::abi::call<void*>(kGetEnumMutex);
    botw::abi::call<void>(kMutexLock, mutex);
    if (!static_cast<gptr<const char>*>(*table_ptr)) {
        auto* guard_str = botw::guest_to_host<be<u32>>(guard_str_addr);
        auto* fixed_str = botw::guest_to_host<sead::FixedSafeString<N>>(str_storage_addr);
        if (static_cast<u32>(*guard_str) == 0u) {
            *guard_str = 1u;
            fixed_str->mStringTop = fixed_str->mBuffer;
            fixed_str->mVtable = gptr<const void>::from_raw(kBufferedStrVtable);
            fixed_str->mBufferSize = N;
            botw::abi::call<void>(detail::kSafeStrAssureTermination, fixed_str);
            fixed_str->mVtable = gptr<const void>::from_raw(vtbl1);
            botw::GuestLocal<sead::SafeString> src(
                sead::SafeString::fromGuestAddr(rodata_text_addr));
            detail::bufferedStrCopy(fixed_str, src.ptr());
            fixed_str->mVtable = gptr<const void>::from_raw(vtbl2);
            botw::abi::call<void>(kAtExitRegister, botw::guest_to_host<void>(atexit_node));
        }
        if (detail::safeStrLen(fixed_str) == N - 1) {
            fixed_str->callAssureTermination();
            botw::abi::call<void>(kEnumParseText, botw::guest_to_host<void>(table_storage_addr),
                                  fixed_str->cstr(), static_cast<u32>(Count));
        }
        *table_ptr = gptr<gptr<const char>>::from_raw(table_storage_addr);
    }
    botw::abi::call<void>(kMutexUnlock, mutex);
}

inline void ensureActionTableGuard() {
    auto* guard = botw::guest_to_host<be<u32>>(0x10485ea0u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *botw::guest_to_host<gptr<void>>(0x104959a8u) = nullptr;
    }
}

inline const char* getActionTypeTextAtt(s32 idx) {
    ensureActionTableGuard();
    initEnumTableAtt<318, AttClient::kNumActionTypes>(0x10485ea0u, 0x104959a8u, 0x104959acu,
                                                      0x10485ea4u, 0x1049585cu, 0x102ef208u,
                                                      0x102ef03cu, 0x102ef06cu, 0x1047af9cu);
    auto table = *botw::guest_to_host<gptr<gptr<const char>>>(0x104959a8u);
    return table[idx];
}

inline const char* getPriorityTypeTextInit(s32 idx) {
    auto* guard = botw::guest_to_host<be<u32>>(0x10485ea8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *botw::guest_to_host<gptr<void>>(0x104927b8u) = nullptr;
    }
    initEnumTableAtt<54, AttClient::kNumPriorityTypes>(0x10485ea8u, 0x104927b8u, 0x10492798u,
                                                       0x10485eacu, 0x10492754u, 0x102ef19cu,
                                                       0x102ef0a4u, 0x102ef0d4u, 0x1047afa8u);
    auto table = *botw::guest_to_host<gptr<gptr<const char>>>(0x104927b8u);
    return table[idx];
}

inline const char* readParamCStrFromObj(const agl::utl::ResParameterObj& obj, u32 name_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(name_addr));
    const u32 hash = detail::calcParamNameHash(*key);
    const s32 idx = botw::abi::call<s32>(detail::kSearchResParamIndex, &obj, hash);
    u32 param_addr = 0u;
    if (idx != -1) {
        const u32 base = obj.mPtr.raw();
        const u32 params_off = static_cast<u32>(*botw::guest_to_host<be<u16>>(base + 0x06u)) << 2;
        param_addr = base + params_off + static_cast<u32>(idx) * 8u;
    }
    const u32 off =
        (static_cast<u32>(*botw::guest_to_host<be<u32>>(param_addr + 4u)) << 2) & 0x03fffffcu;
    const u32 str_addr = param_addr + off;
    return str_addr ? botw::guest_to_host<const char>(str_addr) : nullptr;
}

inline void initAttFixedStrParam(agl::utl::Parameter<sead::FixedSafeString<32>>* param,
                                 const sead::FixedSafeString<32>* value, u32 name_addr,
                                 agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::fromGuestAddr(name_addr));
    botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::fromGuestAddr(0x102ef348u));
    botw::GuestLocal<sead::SafeString> ss_meta(sead::SafeString::fromGuestAddr(0x102eef78u));
    param->initializeListNode(*ss_name, *ss_label, *ss_meta, obj);
    detail::bufferedStrCopy(&param->mValue, value);
}
#endif

} // namespace

bool AttClient::parse_(u8* data, u32 size, void* heap) {
    (void)size;
    if (!data)
        return false;

#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<agl::utl::ResParameterArchive> archive;
    botw::abi::call<void>(agl::utl::kResParameterArchiveCtor, archive.ptr(), data);
    const u32 arc_data = archive->mData.raw();
    const u32 root_off = *botw::guest_to_host<be<u32>>(arc_data + 0x14u);
    const u32 root_addr = arc_data + root_off + 0x30u;
    const u32 objs_off = static_cast<u32>(*botw::guest_to_host<be<u16>>(root_addr + 0x0au)) << 2;
    botw::GuestLocal<agl::utl::ResParameterObj> params_obj(
        botw::guest_to_host<agl::utl::ResParameterObjData>(root_addr + objs_off));

    // parseAttType
    const char* const att_type_cstr = readParamCStrFromObj(*params_obj, 0x102eef70u);
    botw::GuestLocal<sead::SafeString> att_type_str(att_type_cstr);
    mAttType = kNumAttTypes;
    auto* att_types_arr = botw::guest_to_host<sead::Buffer<gptr<const char>>>(kAttTypesArrayAddr);
    for (s32 i = 0; i < kNumAttTypes; ++i) {
        const u32 arr_size = static_cast<u32>(att_types_arr->mSize);
        const char* elem = (static_cast<u32>(i) < arr_size) ? att_types_arr->mBuffer[i]
                                                            : att_types_arr->mBuffer[0];
        botw::GuestLocal<sead::SafeString> elem_str(elem);
        if (safeStrEqualAtt(att_type_str.ptr(), elem_str.ptr())) {
            mAttType = i;
            break;
        }
    }
    if (static_cast<s32>(mAttType) == kNumAttTypes)
        mAttType = 0;

    // parseActionType
    const char* const action_type_cstr = readParamCStrFromObj(*params_obj, 0x102ef1ecu);
    botw::GuestLocal<sead::SafeString> action_type_str(action_type_cstr);
    mActionCode = kActionCodeDummy;
    for (s32 i = 0; i < kNumActionTypes - 1; ++i) {
        const char* elem = getActionTypeTextAtt(i);
        botw::GuestLocal<sead::SafeString> elem_str(elem);
        if (safeStrEqualAtt(action_type_str.ptr(), elem_str.ptr())) {
            mActionCode = kActionCodeNone + static_cast<u32>(i);
            break;
        }
    }
    if (static_cast<u32>(mActionCode) == kActionCodeDummy)
        mActionCode = kActionCodeNone;

    botw::GuestLocal<sead::SafeString> obj_name(sead::SafeString::fromGuestAddr(0x102ef174u));
    detail::addObjVirtual(reinterpret_cast<agl::utl::IParameterList*>(this), &mAttClientParamsObj,
                          *obj_name);

    botw::GuestLocal<sead::FixedSafeString<32>> default_att_type(sead::SafeString::NoInitTag{});
    initFixedStr32FromCStr(default_att_type.ptr(), att_types_arr->mBuffer[0], kFixedStr32Vtable);
    initAttFixedStrParam(&mAttTypeParam, default_att_type.ptr(), 0x102eef70u, &mAttClientParamsObj);

    botw::GuestLocal<sead::FixedSafeString<32>> default_action_type(sead::SafeString::NoInitTag{});
    initFixedStr32FromCStr(default_action_type.ptr(), getActionTypeTextAtt(0), kFixedStr32Vtable);
    initAttFixedStrParam(&mActionTypeParam, default_action_type.ptr(), 0x102ef1ecu,
                         &mAttClientParamsObj);

    botw::GuestLocal<sead::FixedSafeString<32>> default_priority(sead::SafeString::NoInitTag{});
    initFixedStr32FromCStr(default_priority.ptr(), getPriorityTypeTextInit(kPriorityTypeObj),
                           kFixedStr32Vtable);
    initAttFixedStrParam(&mPriorityTypeParam, default_priority.ptr(), 0x102ef1f8u,
                         &mAttClientParamsObj);

    const u32 root_hdr = *botw::guest_to_host<be<u32>>(root_addr + 0x04u);
    const s32 num_checks = static_cast<s32>((root_hdr >> 16) & 0xffffu);
    if (num_checks != 0) {
        if (num_checks > 0) {
            void* resolved_heap = detail::resolveHeap(heap);
            auto* buf = static_cast<gptr<AttCheck>*>(
                detail::heapAlloc(resolved_heap, static_cast<u32>(num_checks) * 4u, 4));
            if (buf) {
                mChecks.mSize = num_checks;
                mChecks.mBuffer = buf;
            }
        }
        for (s32 i = 0; i < num_checks; ++i) {
            const u32 sz = static_cast<u32>(mChecks.mSize);
            gptr<AttCheck>* const base = mChecks.mBuffer;
            gptr<AttCheck>* slot = (static_cast<u32>(i) < sz) ? (base + i) : base;
            *slot = nullptr;
        }

        botw::GuestLocal<AttCheck::CreateArg> arg;
        arg->res_list = nullptr;
        arg->heap = botw::guest_to_host<sead::Heap>(botw::host_to_guest(heap));
        arg->client = this;

        struct CheckIter {
            gptr<gptr<AttCheck>> ptr;
            be<u32> pad{0};
        };
        botw::GuestLocal<CheckIter> it;
        it->ptr = mChecks.mBuffer;
        it->pad = 0u;
        gptr<AttCheck>* const end = mChecks.mBuffer + mChecks.mSize;

        const u32 hdr_now = *botw::guest_to_host<be<u32>>(root_addr + 0x04u);
        const s32 res_end_idx = static_cast<s32>((hdr_now >> 16) & 0xffffu);
        botw::GuestLocal<AttResListIter> res_it;
        if (res_end_idx > 0) {
            res_it->index = 0;
            res_it->ptr = botw::guest_to_host<agl::utl::ResParameterListData>(
                root_addr + ((hdr_now << 2) & 0x0003fffcu));
        } else {
            res_it->index = 0;
            res_it->ptr = nullptr;
        }

        s32 idx = 0;
        const char* check_prefix =
            botw::guest_to_host<const char>(*botw::guest_to_host<be<u32>>(kCheckPrefixAddr));
        const char* check_fmt = botw::guest_to_host<const char>(kCheckFmtAddr);
        while (static_cast<s32>(res_it->index) != res_end_idx &&
               static_cast<gptr<AttCheck>*>(it->ptr) != end) {
            arg->res_list = botw::abi::call<void*>(kReadIterListPtr, res_it.ptr());
            auto* slot = botw::abi::call<gptr<AttCheck>*>(kReadIterElemPtr, it.ptr());
            *slot = botw::abi::call<AttCheck*>(kAttCheckMake, arg.ptr());
            auto* slot_check = botw::abi::call<gptr<AttCheck>*>(kReadIterElemPtr, it.ptr());
            AttCheck* const check = *slot_check;
            if (!check)
                return false;

            botw::GuestLocal<sead::FixedSafeString<32>> check_name(sead::SafeString::NoInitTag{});
            auto* name_ptr = botw::abi::call<sead::FixedSafeString<32>*>(
                kFormatFixedStr32Ctor, check_name.ptr(), check_fmt, check_prefix, idx);
            detail::addListVirtual(reinterpret_cast<agl::utl::IParameterList*>(this), &check->mList,
                                   *name_ptr);
            botw::abi::call<void>(kDestroyFormatFixedStr32, check_name.ptr(), 0u);
            botw::abi::call<void>(kAdvanceResListIter, res_it.ptr());
            botw::abi::call<void>(kAdvanceCheckIter, it.ptr());
            ++idx;
        }
    }

    struct AttArchiveArgSlot {
        gptr<const void> data;
        be<u32> pad{0};
    };
    botw::GuestLocal<AttArchiveArgSlot> apply_arg(AttArchiveArgSlot{archive->mData, 0u});
    const u32 apply_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x54u);
    botw::abi::call<void>(apply_fn, this, apply_arg.ptr());

    auto* prio_param_val =
        botw::abi::call<sead::FixedSafeString<32>*>(kParamGetValuePtr, &mPriorityTypeParam);
    botw::GuestLocal<sead::SafeString> prio_str(sead::SafeString::NoInitTag{});
    botw::abi::call<sead::SafeString*>(kConstructSafeStrFromFixed, prio_str.ptr(), prio_param_val);

    for (s32 i = 0; i < kNumPriorityTypes; ++i) {
        const char* text = botw::abi::call<const char*>(kGetPriorityTypeText, i);
        botw::GuestLocal<sead::SafeString> text_str(sead::SafeString::NoInitTag{});
        auto* text_ss =
            botw::abi::call<sead::SafeString*>(kConstructSafeStr, text_str.ptr(), text, 0u);
        const bool eq = botw::abi::call<u32>(kSafeStrEquals, prio_str.ptr(), text_ss) != 0u;
        botw::abi::call<void>(kDestroySafeStr, text_str.ptr(), 2u);
        if (eq) {
            mPriorityType = i;
            botw::abi::call<void>(kBufferedSafeStrAssignCopy, &mPriorityTypeStr, prio_str.ptr());
            botw::abi::call<void>(kDestroySafeStr, prio_str.ptr(), 2u);
            return true;
        }
    }

    mPriorityType = kPriorityTypeObj;
    const char* default_text = botw::abi::call<const char*>(kGetPriorityTypeText, kPriorityTypeObj);
    botw::GuestLocal<sead::SafeString> default_str(sead::SafeString::NoInitTag{});
    auto* default_ss =
        botw::abi::call<sead::SafeString*>(kConstructSafeStr, default_str.ptr(), default_text, 0u);
    botw::abi::call<void>(kBufferedSafeStrAssignCopy, &mPriorityTypeStr, default_ss);
    botw::abi::call<void>(kDestroySafeStr, default_str.ptr(), 2u);
    botw::abi::call<void>(kDestroySafeStr, prio_str.ptr(), 2u);
    return true;
#else
    (void)heap;
    return false;
#endif
}

BOTW_EXPORT(0x035deac0, &AttClient::parse_);

} // namespace ksys::res
