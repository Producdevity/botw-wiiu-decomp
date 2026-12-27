// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/GameData/gdtManager.h"

#include "botw/globals.h"

namespace ksys::gdt {

namespace {

#if BOTW_GUEST_LAYOUT
static constexpr u32 kKingEditorInstanceAddr = 0x1047c448u;
static constexpr u32 kAocManagerInstanceAddr = 0x1046cd60u;
static constexpr u32 kEmptyStringAddr = 0x10549fecu;

static constexpr u32 kCreateDualHeap = 0x03624108u;
static constexpr u32 kGetActiveHeap = 0x037d36acu;
static constexpr u32 kAllocHeapBlock = 0x030a5e24u;
static constexpr u32 kOperatorNewHeap = 0x0308e5a0u;
static constexpr u32 kOperatorNewArrayHeap = 0x0308e5b4u;
static constexpr u32 kOperatorDeleteArray = 0x0308e6d4u;
static constexpr u32 kTriggerParamCtor = 0x03208ee8u;
static constexpr u32 kTriggerParamAllocCopyRetry = 0x0320e294u;
static constexpr u32 kTriggerParamGetBoolIdxInner = 0x03208cd4u;
static constexpr u32 kSyncStart = 0x031ffdf0u;
static constexpr u32 kKingEditorLog = 0x03823df4u;
static constexpr u32 kCalcStringHash = 0x030c5d30u;
static constexpr u32 kMubinTryGetUInt = 0x03420c1cu;
static constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
static constexpr u32 kBufferedSafeStringFormatV = 0x030b0df8u;

static constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
static constexpr u32 kLoadRequestDtor = 0x037e5be8u;
static constexpr u32 kSafeStringCopy = 0x030b0cb8u;
static constexpr u32 kResHandleLoad = 0x037e6210u;
static constexpr u32 kResHandleGetResource = 0x037e61a8u;
static constexpr u32 kByamlIterCtorData = 0x0396bdd8u;
static constexpr u32 kByamlIterCtorDefault = 0x0396bd98u;
static constexpr u32 kByamlIterTryGetByKey = 0x0396c2bcu;
static constexpr u32 kByamlIterGetSize = 0x0396ce3cu;
static constexpr u32 kByamlArrayIterCtor = 0x0396d0ecu;
static constexpr u32 kByamlArrayIterGetDataTable = 0x0396d14cu;

static constexpr u32 kSetBool = 0x032002d4u;
static constexpr u32 kSetStr64Array = 0x032035ecu;
static constexpr u32 kSafeStringCtorLocal = 0x03205188u;
static constexpr u32 kSafeStringDtorLocal = 0x032051d8u;
static constexpr u32 kFlagBufGetArg = 0x032052a8u;
static constexpr u32 kFlagBufSetBool = 0x032052b0u;
static constexpr u32 kSafeStringArray9At = 0x0320587cu;
static constexpr u32 kBoolArray9At = 0x03205890u;
static constexpr u32 kTriggerParamGetBool = 0x0320fa14u;
static constexpr u32 kTriggerParamGetStr64Array = 0x0320ffc0u;
static constexpr u32 kTriggerParamSetBool = 0x032163ccu;
static constexpr u32 kVecDelete = 0x0420cd64u;

static constexpr u32 kTriggerParamSize = 0x2fcu;

template <u32 N> struct SafeStringArray {
    sead::SafeString items[N];
};

template <u32 N> struct BoolArray {
    u8 items[N];
};

bool getParam1Bool(const Manager* mgr, u8* out, const sead::SafeString* name) {
    return botw::abi::call<bool>(kTriggerParamGetBool,
                                 static_cast<TriggerParam*>(*mgr->mParamBufferPtr), out, name,
                                 mgr->mParam1Flag, 1u);
}

void setParam2BoolDirect(Manager* mgr, bool value, const sead::SafeString* name) {
    if (mgr->mParam2ReadOnly != 0u)
        return;
    if (botw::abi::call<bool>(kTriggerParamSetBool,
                              static_cast<TriggerParam*>(*mgr->mParamBufferPtr2), value ? 1u : 0u,
                              name, mgr->mParam2Flag, 1u, 1u) &&
        mgr->mParam2HasCopy != 0u) {
        botw::abi::call<bool>(kTriggerParamSetBool,
                              static_cast<TriggerParam*>(*mgr->mFlagBufferPtr2), value ? 1u : 0u,
                              name, mgr->mParam2Flag, 1u, 1u);
    }
}

struct ResLoadRequestBuf {
    u8 data[0x48];
};

struct DirectResourceView {
    gptr<const void> mVtable;
    gptr<const u8> mRawData;
};

struct HeapView {
    BOTW_PAD(0x00, 0x0c);
    gptr<const void> mVtable;
};

void adjustHeapVirtual(HeapView* heap) {
    u32 fn = *botw::guest_to_host<be<u32>>(heap->mVtable.raw() + 0x2cu);
    botw::abi::call<void>(fn, heap);
}

bool checkDerivedTypeVirtual(const void* obj, const void* rtti) {
    u32 vtbl = *reinterpret_cast<const be<u32>*>(obj);
    u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 0x0cu);
    return botw::abi::call<bool>(fn, obj, rtti);
}

void assureTerminationVirtual(const sead::SafeString* str) {
    u32 fn = *botw::guest_to_host<be<u32>>(str->mVtable.raw() + 0x1cu);
    botw::abi::call<void>(fn, str);
}

[[maybe_unused]] bool safeStringEqualsVirtual(const sead::SafeString* lhs,
                                              const sead::SafeString* rhs) {
    assureTerminationVirtual(lhs);
    assureTerminationVirtual(lhs);
    const char* a0 = lhs->cstr();
    assureTerminationVirtual(rhs);
    const char* b0 = rhs->cstr();
    if (a0 == b0)
        return true;

    const char* a = lhs->cstr();
    const char* b = rhs->cstr();
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

struct SaveInitArg {
    gptr<sead::Heap> heap;
    be<u32> field_04;
    be<u32> field_08;
    be<u32> field_0c;
    be<u32> field_10;
    be<u32> thread_priority;
    be<u32> stack_size;
    be<u32> affinity;
    sead::SafeString save_common;
    sead::SafeString save_act;
    u8 is_demo;
    BOTW_PAD(0x31, 3);
    sead::SafeString save_dir;
    be<u32> field_3c;
    be<u32> field_40;
};
BOTW_CHECK_SIZE(SaveInitArg, 0x44);
#endif

} // namespace

void Manager::init(sead::Heap* heap, sead::Framework* framework) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x040050a8u);
    botw::abi::call<void>(0x040050a8u);

    {
        botw::GuestLocal<sead::SafeString> heap_name(botw::guest_rodata_cstr("GameDataHeap"));
        mHeap = botw::abi::call<sead::Heap*>(0x03625220u, 0x004d0000u, heap_name.ptr(), heap, 0u,
                                             4u, 1u, 1u);
    }

    u8* log_buf =
        botw::abi::call<u8*>(kOperatorNewHeap, 0x3068u, static_cast<sead::Heap*>(mHeap), 4);
    if (log_buf) {
        *reinterpret_cast<be<u32>*>(log_buf + 0) = 0u;
        *reinterpret_cast<be<u32>*>(log_buf + 4) = 0u;
        botw::abi::call<void>(0x0420cbd8u, log_buf + 8, 3u, 1040u, 0x03205dfcu);
        botw::abi::call<void>(0x0420cbd8u, log_buf + 3128, 3u, 1040u, 0x03205f04u);
        botw::abi::call<void>(0x04211384u, log_buf + 6248, 3072u);
        botw::abi::call<void>(0x0420cbd8u, log_buf + 6248, 192u, 16u, 0x03205db0u);
        botw::abi::call<void>(0x04211384u, log_buf + 9320, 3072u);
        botw::abi::call<void>(0x0420cbd8u, log_buf + 9320, 192u, 16u, 0x03205eb0u);
    }
    mLogBuf = log_buf;
    botw::abi::call<void>(0x0324e6acu, static_cast<sead::Heap*>(mHeap));

    botw::GuestLocal<SaveInitArg> save_arg;
    save_arg->heap = mHeap;
    save_arg->field_04 = 0x00200000u;
    save_arg->field_08 = 0x00100000u;
    save_arg->field_0c = 0x200u;
    save_arg->field_10 = 0x00010000u;
    save_arg->thread_priority = *botw::guest_to_host<be<u32>>(0x1027ac80u);
    save_arg->stack_size = 4096u;
    save_arg->affinity = 0u;
    save_arg->save_common = sead::SafeString(botw::guest_rodata_cstr("save_common"));
    save_arg->save_act = sead::SafeString(botw::guest_rodata_cstr("save_act"));
    save_arg->is_demo = 0u;
    save_arg->save_dir = sead::SafeString(botw::guest_to_host<const char>(0x10263a00u));
    save_arg->field_3c = 0u;
    save_arg->field_40 = 0u;

    save_arg->thread_priority = botw::abi::call<u32>(0x030bcb98u, 18u);
    save_arg->stack_size = 12288u;
    save_arg->affinity = 2u;

    {
        botw::GuestLocal<sead::SafeString> show_str(botw::guest_rodata_cstr("Show_2017_1st"));
        const auto* build_type = botw::abi::call<const sead::SafeString*>(0x030addc0u);
        save_arg->is_demo = safeStringEqualsVirtual(build_type, show_str.ptr()) ? 1u : 0u;
    }
    {
        botw::GuestLocal<sead::SafeString> rid_str(botw::guest_rodata_cstr("RID_Demo"));
        const auto* build_type = botw::abi::call<const sead::SafeString*>(0x030addc0u);
        if (safeStringEqualsVirtual(build_type, rid_str.ptr())) {
            save_arg->is_demo = 1u;
            botw::GuestLocal<sead::SafeString> dir_str(botw::guest_rodata_cstr("Save/RID_Demo/"));
            botw::abi::call<void>(kSafeStringCopy, &save_arg->save_dir, dir_str.ptr());
        }
    }

    save_arg->field_3c = 0u;
    if (botw::abi::call<u32>(0x037d36d4u) != 0u)
        save_arg->field_40 = 0x00080000u;

    void* save_mgr = *botw::guest_to_host<gptr<void>>(0x1046d618u);
    botw::abi::call<void>(0x0324ecb0u, save_mgr, save_arg.ptr());

    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    auto* factory_guard = botw::guest_to_host<be<u32>>(0x1054c6f4u);
    u8* factory = botw::guest_to_host<u8>(0x1054c5d0u);
    if (static_cast<u32>(*factory_guard) == 0u) {
        *factory_guard = 1u;
        *reinterpret_cast<be<u32>*>(factory + 0x00) = 0u;
        *reinterpret_cast<be<u32>*>(factory + 0x04) = 0u;
        *reinterpret_cast<be<u32>*>(factory + 0x08) = 0x1054c5d0u;
        *reinterpret_cast<be<u32>*>(factory + 0x0c) = 0u;
        botw::abi::call<void>(0x030a594cu, factory + 0x10);
        *reinterpret_cast<be<u32>*>(factory + 0x24) = 0x10263950u;
        *reinterpret_cast<be<u32>*>(factory + 0x4c) = 0x1027a5dcu;
        *reinterpret_cast<be<u32>*>(factory + 0x1c) = 0x1027a614u;
        *reinterpret_cast<be<u32>*>(factory + 0x28) = 32u;
        *reinterpret_cast<be<u32>*>(factory + 0x20) = 0x1054c5d0u + 0x2cu;
        botw::abi::call<void>(kBufferedSafeStringInit, factory + 0x20);
        const u32 str_top = static_cast<u32>(*reinterpret_cast<be<u32>*>(factory + 0x20));
        *botw::guest_to_host<u8>(str_top) = nul;
        *reinterpret_cast<be<f32>*>(factory + 0x50) = 5.0f;
        *reinterpret_cast<be<u32>*>(factory + 0x24) = 0x10296810u;
        *reinterpret_cast<be<u32>*>(factory + 0x4c) = 0x10296bacu;
        *reinterpret_cast<be<u32>*>(factory + 0x54) = 0x000c0000u;
        *reinterpret_cast<be<u32>*>(factory + 0x1c) = 0x10296ae0u;
        botw::abi::call<void>(0x0323e934u, factory + 0x58);
        botw::abi::call<void>(0x0420ce6cu, botw::guest_to_host<void>(0x1046d5a4u));
    }

    {
        botw::GuestLocal<sead::SafeString> ext(botw::guest_rodata_cstr("bgdata"));
        botw::abi::call<void>(0x037fbbf4u, factory, ext.ptr());
    }

    {
        botw::GuestLocal<sead::SafeString> save_heap_name(botw::guest_rodata_cstr("SaveAreaHeap"));
        mSaveAreaHeap =
            botw::abi::call<sead::Heap*>(0x03625220u, 0x00242000u, save_heap_name.ptr(),
                                         static_cast<sead::Heap*>(mHeap), 0u, 4u, -1, 0u);
    }

    botw::abi::call<void>(0x03258f68u,
                          static_cast<void*>(*botw::guest_to_host<gptr<void>>(0x1046d618u)));
    botw::abi::call<void>(
        0x03823df8u, static_cast<void*>(*botw::guest_to_host<gptr<void>>(kKingEditorInstanceAddr)),
        reinterpret_cast<u8*>(this) + 4);

    {
        botw::GuestLocal<sead::FixedSafeString<1024>> path(sead::SafeString::NoInitTag{});
        path->mStringTop = path->mBuffer;
        path->mVtable = gptr<const void>::from_raw(0x10263950u);
        path->mBufferSize = 1024;
        botw::abi::call<void>(kBufferedSafeStringInit, path.ptr());
        *const_cast<char*>(path->cstr()) = static_cast<char>(nul);
        path->mVtable = gptr<const void>::from_raw(0x10296aa8u);
        botw::abi::call<void>(0x030b0e10u, path.ptr(), botw::guest_rodata_cstr("%s/%s.%s"),
                              botw::guest_rodata_cstr("GameData"),
                              botw::guest_rodata_cstr("gamedata"), botw::guest_rodata_cstr("sarc"));
        botw::abi::call<void>(0x03200d10u, this, path.ptr(), static_cast<sead::Heap*>(mHeap));
    }

    {
        botw::GuestLocal<sead::FixedSafeString<1024>> path(sead::SafeString::NoInitTag{});
        path->mStringTop = path->mBuffer;
        path->mVtable = gptr<const void>::from_raw(0x10263950u);
        path->mBufferSize = 1024;
        botw::abi::call<void>(kBufferedSafeStringInit, path.ptr());
        *const_cast<char*>(path->cstr()) = static_cast<char>(nul);
        path->mVtable = gptr<const void>::from_raw(0x10296aa8u);
        botw::abi::call<void>(0x030b0e10u, path.ptr(), botw::guest_rodata_cstr("%s/%s.byml"),
                              botw::guest_rodata_cstr("GameData"),
                              botw::guest_rodata_cstr("ShopGameDataInfo"));
        botw::abi::call<void>(0x032012c4u, this, path.ptr());
    }

    mParamBufferPtr = &mFlagBuffer1;
    mParamBufferPtr2 = &mFlagBuffer1;
    mFlagBufferPtr1 = &mFlagBuffer;
    mFlagBufferPtr2 = &mFlagBuffer;

    void* method_tree_mgr =
        *reinterpret_cast<const gptr<void>*>(reinterpret_cast<const u8*>(framework) + 0x20);
    botw::abi::call<void>(0x032089b8u, mCriticalSection, method_tree_mgr);
    botw::abi::call<void>(0x0309f8acu, mCriticalSection);
    if (void* cb = static_cast<void*>(mInitCallback)) {
        u32 vtbl = *reinterpret_cast<const be<u32>*>(cb);
        u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 0x0cu);
        botw::abi::call<void>(fn, cb, mCriticalSection, 0u);
    }
    *reinterpret_cast<be<u32>*>(mCriticalSection + 0x44) = 0u;
    botw::abi::call<void>(0x0309f8bcu, mCriticalSection);

    mBitFlags = static_cast<u32>(mBitFlags) & ~1u;
    botw::abi::call<void>(0x03201514u, this);
    mField73c = 0u;
    mBitFlags = static_cast<u32>(mBitFlags) | 0x1000u;
#else
    (void)heap;
    (void)framework;
#endif
}

void Manager::allocRetryBuffer(sead::Heap* parent_heap) {
#if BOTW_GUEST_LAYOUT
    if (static_cast<TriggerParam*>(mRetryBuffer) != nullptr)
        return;
    botw::GuestLocal<sead::SafeString> heap_name(botw::guest_rodata_cstr("RetryBuffer"));
    auto* heap = botw::abi::call<HeapView*>(kCreateDualHeap, 0x100000u, &*heap_name, parent_heap,
                                            0u, -1, false);
    auto* param = botw::abi::call<TriggerParam*>(kOperatorNewHeap, kTriggerParamSize, heap, 4);
    if (param)
        param = botw::abi::call<TriggerParam*>(kTriggerParamCtor, param);
    mRetryBuffer = param;
    botw::abi::call<void>(kTriggerParamAllocCopyRetry, param,
                          static_cast<TriggerParam*>(mFlagBuffer1), heap);
    adjustHeapVirtual(heap);
#else
    (void)parent_heap;
#endif
}

void Manager::syncStart() {
#if BOTW_GUEST_LAYOUT
    void* editor = *botw::guest_to_host<gptr<void>>(kKingEditorInstanceAddr);
    if (*reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(editor) + 0x64u) == 0u)
        return;

    if (botw::abi::call<sead::Heap*>(kGetActiveHeap) == nullptr)
        return;

    constexpr u32 kSyncBufSize = 0x1a000u;
    auto* com_heap = static_cast<HeapView*>(static_cast<void*>(mComHeap));
    if (com_heap == nullptr) {
        botw::GuestLocal<sead::SafeString> heap_name(sead::SafeString::fromGuestAddr(0x10296bfcu));
        sead::Heap* parent = botw::abi::call<sead::Heap*>(kGetActiveHeap);
        mComHeap = botw::abi::call<sead::Heap*>(kAllocHeapBlock, kSyncBufSize + 0x400u,
                                                heap_name.ptr(), parent, 4u, 1, 0u);
        com_heap = static_cast<HeapView*>(static_cast<void*>(mComHeap));
        if (com_heap == nullptr)
            return;
    } else {
        const u32 get_free_size_fn = *botw::guest_to_host<be<u32>>(com_heap->mVtable.raw() + 0x7cu);
        if (botw::abi::call<u32>(get_free_size_fn, com_heap) < kSyncBufSize)
            return;
    }

    void* buf = botw::abi::call<void*>(kOperatorNewArrayHeap, kSyncBufSize, com_heap, 4);
    u8* flag_buf = reinterpret_cast<u8*>(static_cast<TriggerParam*>(mFlagBuffer));
    const s32 step = static_cast<s32>(mSyncStep);

    struct SyncStepDesc {
        u32 fn_addr;
        u32 buf_offset;
        u32 str_addr;
        u32 count;
    };
    static constexpr SyncStepDesc kSteps[18] = {
        {0x03206488u, 0x04u, 0x10296c48u, 0u},   {0x0320665cu, 0x10u, 0x10296d34u, 0u},
        {0x03206830u, 0x1cu, 0x10296d50u, 0u},   {0x03206a98u, 0x28u, 0x10296c08u, 32u},
        {0x03206d08u, 0x34u, 0x10296c64u, 64u},  {0x03206f78u, 0x40u, 0x10296d6cu, 256u},
        {0x03207170u, 0x4cu, 0x10296c84u, 2u},   {0x03207368u, 0x58u, 0x10296ca4u, 3u},
        {0x03207560u, 0x64u, 0x10296cc4u, 4u},   {0x0320776cu, 0x70u, 0x10296d8cu, 0u},
        {0x03207928u, 0x7cu, 0x10296ce4u, 0u},   {0x03207ae4u, 0x88u, 0x10296d04u, 0u},
        {0x03207d40u, 0x94u, 0x10296dacu, 32u},  {0x03207fa4u, 0xa0u, 0x10296dd0u, 64u},
        {0x03208208u, 0xacu, 0x10296c24u, 256u}, {0x032083ecu, 0xb8u, 0x10296df4u, 2u},
        {0x032085d0u, 0xc4u, 0x10296e18u, 3u},   {0x032087b4u, 0xd0u, 0x10296e3cu, 4u},
    };

    if (static_cast<u32>(step) <= 17u) {
        const auto& desc = kSteps[step];
        u8* buf_field = flag_buf + desc.buf_offset;
        const char* label = botw::guest_to_host<const char>(desc.str_addr);
        if (desc.count != 0u)
            botw::abi::call<void>(desc.fn_addr, this, buf_field, buf, label, desc.count);
        else
            botw::abi::call<void>(desc.fn_addr, this, buf_field, buf, label);
        mSyncStep = step + 1;
    } else {
        const u32 get_name_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x14u);
        const char* name = botw::abi::call<const char*>(get_name_fn, this);
        void* log_editor = *botw::guest_to_host<gptr<void>>(kKingEditorInstanceAddr);
        botw::abi::call<void>(kKingEditorLog, log_editor, name,
                              botw::guest_to_host<const char>(0x10296d24u), nullptr, 0u);
        mBitFlags = (static_cast<u32>(mBitFlags) | SyncFlags) & ~SyncOnLoadEnd;
    }

    botw::abi::call<void>(kOperatorDeleteArray, buf);
#endif
}

void Manager::startSyncOnLoadEnd() {
#if BOTW_GUEST_LAYOUT
    const u32 flags = static_cast<u32>(mBitFlags);
    if ((flags & SyncFlags) == 0u || (flags & SyncOnLoadEnd) != 0u)
        return;
    u32 get_name_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x14u);
    const char* name = botw::abi::call<const char*>(get_name_fn, this);
    void* editor = *botw::guest_to_host<gptr<void>>(kKingEditorInstanceAddr);
    botw::abi::call<void>(kKingEditorLog, editor, name, botw::guest_rodata_cstr("[LoadEnd]"),
                          nullptr, 0u);
    mBitFlags = (static_cast<u32>(mBitFlags) & ~SyncFlags) | SyncOnLoadEnd;
    mSyncStep = 0;
    botw::abi::call<void>(kSyncStart, this);
#endif
}

u32 Manager::getRevivalFlagHandle(const sead::SafeString& actor_name,
                                  const map::MubinIter* mubin_iter) const {
#if BOTW_GUEST_LAYOUT
    if ((static_cast<u32>(mBitFlags) & DisableRevival) != 0u)
        return 0xffffffffu;

    const sead::SafeString* map_name = nullptr;
    if (auto* provider = static_cast<void*>(mMapNameProvider)) {
        u32 vtbl = *reinterpret_cast<const be<u32>*>(provider);
        u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 0x0cu);
        map_name = botw::abi::call<const sead::SafeString*>(fn, provider);
    } else {
        map_name = botw::guest_to_host<const sead::SafeString>(kEmptyStringAddr);
    }

    botw::GuestLocal<be<u32>> hash_id(0u);
    botw::GuestLocal<sead::SafeString> key_hash_id(botw::guest_rodata_cstr("HashId"));
    botw::abi::call<void>(kMubinTryGetUInt, mubin_iter, &*hash_id, &*key_hash_id);

    assureTerminationVirtual(map_name);
    const char* map_cstr = map_name->cstr();
    assureTerminationVirtual(&actor_name);
    const char* actor_cstr = actor_name.cstr();

    botw::GuestLocal<sead::FixedSafeString<128>> flag_name(sead::SafeString::NoInitTag{});
    flag_name->mStringTop = flag_name->mBuffer;
    flag_name->mVtable = gptr<const void>::from_raw(0x10263950u);
    flag_name->mBufferSize = 128;
    botw::abi::call<void>(kBufferedSafeStringInit, &*flag_name);
    flag_name->mVtable = gptr<const void>::from_raw(0x10296958u);
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    *const_cast<char*>(flag_name->cstr()) = static_cast<char>(nul);
    flag_name->mVtable = gptr<const void>::from_raw(0x10296af0u);
    struct VaList {
        u8 gpr;
        u8 fpr;
        u8 pad[2];
        be<u32> overflow_arg_area;
        be<u32> reg_save_area;
    };
    botw::GuestLocal<VaList> va_list;
    va_list->gpr = 2;
    va_list->fpr = 0;
    (void)map_cstr;
    (void)actor_cstr;
    botw::abi::call<void>(kBufferedSafeStringFormatV, &*flag_name,
                          botw::guest_rodata_cstr("%s_%s_%u"), va_list.ptr());

    if ((static_cast<u32>(mBitFlags) & NoFlagsLoaded) != 0u)
        return 0xffffffffu;

    assureTerminationVirtual(&*flag_name);
    const u32 hash = botw::abi::call<u32>(kCalcStringHash, flag_name->cstr());
    auto* param = static_cast<TriggerParam*>(*mParamBufferPtr);
    const u32 idx =
        botw::abi::call<u32>(kTriggerParamGetBoolIdxInner, reinterpret_cast<u8*>(param) + 4, hash);
    return (static_cast<u32>(mFlagHandleVersion) << 24) | idx;
#else
    (void)actor_name;
    (void)mubin_iter;
    return 0xffffffffu;
#endif
}

void Manager::loadShopGameDataInfo(const sead::SafeString& path) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<ResLoadRequestBuf> req;
    botw::abi::call<void>(kLoadRequestCtor, &*req);
    {
        botw::GuestLocal<sead::SafeString> requester(botw::guest_rodata_cstr("gdtManager"));
        botw::abi::call<void>(kSafeStringCopy, req->data + 0x08, &*requester);
    }
    req->data[0x1a] = 0;

    void* loaded = botw::abi::call<void*>(kResHandleLoad, mShopGameDataInfoHandle, &path, &*req);

    auto* res_rtti_guard = botw::guest_to_host<be<u32>>(0x10485f08u);
    auto* res_rtti = botw::guest_to_host<be<u32>>(0x1048b0d8u);
    if (static_cast<u32>(*res_rtti_guard) == 0u) {
        *res_rtti_guard = 1u;
        *res_rtti = 0x102968e0u;
    }

    if (loaded && checkDerivedTypeVirtual(loaded, res_rtti)) {
        void* raw_res = botw::abi::call<void*>(kResHandleGetResource, mShopGameDataInfoHandle);
        auto* direct_rtti_guard = botw::guest_to_host<be<u32>>(0x10485eecu);
        auto* direct_rtti = botw::guest_to_host<be<u32>>(0x104868ecu);
        if (static_cast<u32>(*direct_rtti_guard) == 0u) {
            *direct_rtti_guard = 1u;
            *direct_rtti = 0x102967d0u;
        }
        if (raw_res && checkDerivedTypeVirtual(raw_res, direct_rtti)) {
            auto* direct = static_cast<DirectResourceView*>(raw_res);
            botw::GuestLocal<ByamlIterStorage> root;
            botw::GuestLocal<ByamlIterStorage> iter;
            botw::GuestLocal<ByamlIterStorage> hashes;
            botw::abi::call<void>(kByamlIterCtorData, &*root,
                                  static_cast<const u8*>(direct->mRawData));
            botw::abi::call<void>(kByamlIterCtorDefault, &*iter);
            botw::abi::call<void>(kByamlIterCtorDefault, &*hashes);

            if (botw::abi::call<bool>(kByamlIterTryGetByKey, &*root, &*iter,
                                      botw::guest_rodata_cstr("ShopAreaInfo"))) {
                botw::abi::call<bool>(kByamlIterTryGetByKey, &*iter, &mShopAreaInfoValues,
                                      botw::guest_rodata_cstr("Values"));
                if (botw::abi::call<bool>(kByamlIterTryGetByKey, &*iter, &*hashes,
                                          botw::guest_rodata_cstr("Hashes"))) {
                    botw::GuestLocal<gptr<const u8>> arr_iter;
                    botw::abi::call<void>(kByamlArrayIterCtor, &*arr_iter,
                                          static_cast<const u8*>(hashes->mRootNode));
                    mShopAreaInfoHashes =
                        botw::abi::call<const void*>(kByamlArrayIterGetDataTable, &*arr_iter);
                }
            }
            botw::abi::call<s32>(kByamlIterGetSize, &mShopAreaInfoValues);
            botw::abi::call<s32>(kByamlIterGetSize, &*hashes);

            if (botw::abi::call<bool>(kByamlIterTryGetByKey, &*root, &*iter,
                                      botw::guest_rodata_cstr("SoldOutInfo"))) {
                botw::abi::call<bool>(kByamlIterTryGetByKey, &*iter, &mShopSoldOutInfoValues,
                                      botw::guest_rodata_cstr("Values"));
                if (botw::abi::call<bool>(kByamlIterTryGetByKey, &*iter, &*hashes,
                                          botw::guest_rodata_cstr("Hashes"))) {
                    botw::GuestLocal<gptr<const u8>> arr_iter;
                    botw::abi::call<void>(kByamlArrayIterCtor, &*arr_iter,
                                          static_cast<const u8*>(hashes->mRootNode));
                    mShopSoldOutInfoHashes =
                        botw::abi::call<const void*>(kByamlArrayIterGetDataTable, &*arr_iter);
                }
            }
            botw::abi::call<s32>(kByamlIterGetSize, &mShopSoldOutInfoValues);
            botw::abi::call<s32>(kByamlIterGetSize, &*hashes);
        }
    }

    botw::abi::call<void>(kLoadRequestDtor, &*req, 0);
#else
    (void)path;
#endif
}

BOTW_EXPORT(0x032012c4, &Manager::loadShopGameDataInfo);
BOTW_EXPORT(0x03201594, &Manager::init);
BOTW_EXPORT(0x03204b94, &Manager::getRevivalFlagHandle);
BOTW_EXPORT(0x03204d00, &Manager::allocRetryBuffer);
void Manager::allocParam1() {
#if BOTW_GUEST_LAYOUT
    u8* sys = botw::global_at<gptr<u8>, 0x1046ff74u>();
    sead::Heap* parent = *reinterpret_cast<gptr<sead::Heap>*>(sys + 0x20);
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x10296e64u));
    auto* heap = botw::abi::call<HeapView*>(kCreateDualHeap, 0u, name.ptr(), parent, 0u, 1, false);
    auto* param = botw::abi::call<TriggerParam*>(kOperatorNewHeap, kTriggerParamSize, heap, 4);
    if (param)
        param = botw::abi::call<TriggerParam*>(kTriggerParamCtor, param);
    mFlagBuffer1 = param;
    botw::abi::call<void>(0x0320d280u, param, static_cast<TriggerParam*>(mFlagBuffer), heap, 1u);
    adjustHeapVirtual(heap);
#endif
}

void Manager::fixQuestFlags() {
#if BOTW_GUEST_LAYOUT
    {
        botw::GuestLocal<SafeStringArray<2>> flags;
        flags->items[0] = sead::SafeString::fromGuestAddr(0x102970f4u); // DarkWoods_Giant_Clear
        flags->items[1] = sead::SafeString::fromGuestAddr(0x1029725cu); // DarkWoods_Finish
        botw::GuestLocal<BoolArray<2>> values;
        if (getParam1Bool(this, &values->items[0], &flags->items[0]) &&
            getParam1Bool(this, &values->items[1], &flags->items[1]) && values->items[0] != 0u &&
            values->items[1] == 0u) {
            setParam2BoolDirect(this, false, &flags->items[0]);
        }
        botw::abi::call<void>(kVecDelete, flags.ptr(), 2u, 8u, kSafeStringDtorLocal, 0u, 0u);
    }

    {
        botw::GuestLocal<SafeStringArray<7>> flags;
        flags->items[0] = sead::SafeString::fromGuestAddr(0x10297090u); // giant_ball1
        flags->items[1] = sead::SafeString::fromGuestAddr(0x1029709cu); // giant_ball2
        flags->items[2] = sead::SafeString::fromGuestAddr(0x102970a8u); // giant_ball3
        flags->items[3] = sead::SafeString::fromGuestAddr(0x1029710cu); // giant_dungeon
        flags->items[4] = sead::SafeString::fromGuestAddr(
            0x1029711cu); // MainField_DgnObj_RemainsLithogragh_A_02_789666109
        flags->items[5] = sead::SafeString::fromGuestAddr(
            0x10297270u); // MainField_DgnObj_RemainsLithogragh_A_02_2456751716
        flags->items[6] = sead::SafeString::fromGuestAddr(
            0x102972a4u); // MainField_DgnObj_RemainsLithogragh_A_02_1822262999
        botw::GuestLocal<BoolArray<7>> values;
        if (getParam1Bool(this, &values->items[0], &flags->items[0]) &&
            getParam1Bool(this, &values->items[1], &flags->items[1]) &&
            getParam1Bool(this, &values->items[2], &flags->items[2]) &&
            getParam1Bool(this, &values->items[3], &flags->items[3]) &&
            getParam1Bool(this, &values->items[4], &flags->items[4]) &&
            getParam1Bool(this, &values->items[5], &flags->items[5]) &&
            getParam1Bool(this, &values->items[6], &flags->items[6])) {
            if (values->items[0] != 0u && values->items[4] == 0u)
                botw::abi::call<bool>(kSetBool, this, 1u, &flags->items[4]);
            if (values->items[1] != 0u && values->items[5] == 0u)
                botw::abi::call<bool>(kSetBool, this, 1u, &flags->items[5]);
            if (values->items[2] != 0u && values->items[6] == 0u)
                botw::abi::call<bool>(kSetBool, this, 1u, &flags->items[6]);
            if (values->items[0] != 0u && values->items[1] != 0u && values->items[2] != 0u &&
                values->items[3] == 0u) {
                setParam2BoolDirect(this, true, &flags->items[3]);
            }
        }
        botw::abi::call<void>(kVecDelete, flags.ptr(), 7u, 8u, kSafeStringDtorLocal, 0u, 0u);
    }

    {
        botw::GuestLocal<sead::SafeString> bow_flag(
            sead::SafeString::fromGuestAddr(0x102970b4u)); // MainField_Weapon_Bow_071_2178255681
        botw::GuestLocal<u8> bow_val;
        if (getParam1Bool(this, bow_val.ptr(), bow_flag.ptr()) && *bow_val != 0u)
            botw::abi::call<bool>(kSetBool, this, 0u, bow_flag.ptr());
    }

    {
        botw::GuestLocal<SafeStringArray<14>> flags;
        flags->items[0] = sead::SafeString::fromGuestAddr(0x10297150u); // BalladOfHeroes_Step02
        flags->items[1] = sead::SafeString::fromGuestAddr(0x10297168u); // BalladOfHeroes_Step03
        flags->items[2] = sead::SafeString::fromGuestAddr(0x10296f90u); // Defeat_OneHitDungeon001
        flags->items[3] = sead::SafeString::fromGuestAddr(0x10296fa8u); // Defeat_OneHitDungeon002
        flags->items[4] = sead::SafeString::fromGuestAddr(0x10296fc0u); // Defeat_OneHitDungeon003
        flags->items[5] = sead::SafeString::fromGuestAddr(0x10296fd8u); // Defeat_OneHitDungeon004
        flags->items[6] = sead::SafeString::fromGuestAddr(0x10297180u); // Lock_OneHitDungeon001
        flags->items[7] = sead::SafeString::fromGuestAddr(0x10297198u); // Lock_OneHitDungeon002
        flags->items[8] = sead::SafeString::fromGuestAddr(0x102971b0u); // Lock_OneHitDungeon003
        flags->items[9] = sead::SafeString::fromGuestAddr(0x102971c8u); // Lock_OneHitDungeon004
        flags->items[10] =
            sead::SafeString::fromGuestAddr(0x10296ff0u); // BalladOfHeroes_Step02_Dungeon01
        flags->items[11] =
            sead::SafeString::fromGuestAddr(0x10297010u); // BalladOfHeroes_Step02_Dungeon02
        flags->items[12] =
            sead::SafeString::fromGuestAddr(0x10297030u); // BalladOfHeroes_Step02_Dungeon03
        flags->items[13] =
            sead::SafeString::fromGuestAddr(0x102971e0u); // BalladOfHeroes_Step2_Dungeon4
        botw::GuestLocal<BoolArray<14>> values;
        bool all_ok = true;
        for (u32 i = 0; i < 14u; ++i) {
            if (!getParam1Bool(this, &values->items[i], &flags->items[i])) {
                all_ok = false;
                break;
            }
        }
        if (all_ok && values->items[0] != 0u && values->items[1] == 0u) {
            s8 cleared_count = 0;
            bool has_unlocked_cleared = false;
            for (u32 i = 0; i < 4u; ++i) {
                if (values->items[2u + i] != 0u) {
                    ++cleared_count;
                    if (values->items[6u + i] == 0u)
                        has_unlocked_cleared = true;
                }
            }
            if (has_unlocked_cleared && cleared_count > 0) {
                for (s8 i = 0; i < cleared_count; ++i) {
                    const u32 flag_idx = 10u + static_cast<u32>(i);
                    if (values->items[flag_idx] == 0u)
                        botw::abi::call<bool>(kSetBool, this, 1u, &flags->items[flag_idx]);
                }
            }
        }
        botw::abi::call<void>(kVecDelete, flags.ptr(), 14u, 8u, kSafeStringDtorLocal, 0u, 0u);
    }

    {
        botw::GuestLocal<SafeStringArray<4>> flags;
        flags->items[0] = sead::SafeString::fromGuestAddr(0x102972d8u); // IsGet_Armor_005_Head
        flags->items[1] = sead::SafeString::fromGuestAddr(0x10297200u); // IsGet_Armor_005_Upper
        flags->items[2] = sead::SafeString::fromGuestAddr(0x10297218u); // IsGet_Armor_005_Lower
        flags->items[3] = sead::SafeString::fromGuestAddr(0x102972f0u); // CompleteDungeon_Finish
        botw::GuestLocal<BoolArray<4>> values;
        if (getParam1Bool(this, &values->items[0], &flags->items[0]) &&
            getParam1Bool(this, &values->items[1], &flags->items[1]) &&
            getParam1Bool(this, &values->items[2], &flags->items[2]) &&
            getParam1Bool(this, &values->items[3], &flags->items[3]) && values->items[0] != 0u &&
            values->items[1] != 0u && values->items[2] != 0u && values->items[3] == 0u) {
            botw::abi::call<bool>(kSetBool, this, 1u, &flags->items[3]);
        }
        botw::abi::call<void>(kVecDelete, flags.ptr(), 4u, 8u, kSafeStringDtorLocal, 0u, 0u);
    }

    {
        botw::GuestLocal<SafeStringArray<2>> flags;
        flags->items[0] = sead::SafeString::fromGuestAddr(0x10297050u); // NightStoneBreak
        flags->items[1] = sead::SafeString::fromGuestAddr(0x10297060u); // NightStoneDungeonAppear
        botw::GuestLocal<BoolArray<2>> values;
        if (getParam1Bool(this, &values->items[0], &flags->items[0]) &&
            getParam1Bool(this, &values->items[1], &flags->items[1]) && values->items[0] != 0u &&
            values->items[1] == 0u) {
            setParam2BoolDirect(this, false, &flags->items[0]);
        }
        botw::abi::call<void>(kVecDelete, flags.ptr(), 2u, 8u, kSafeStringDtorLocal, 0u, 0u);
    }

    {
        botw::GuestLocal<SafeStringArray<9>> flags;
        flags->items[0] = sead::SafeString::fromGuestAddr(0x10297308u); // Animal_Forest_Finish
        flags->items[1] =
            sead::SafeString::fromGuestAddr(0x102970d8u); // HateeluMini_Treasure_Finish
        flags->items[2] = sead::SafeString::fromGuestAddr(0x10297320u); // Thunder_Sword_Finish
        flags->items[3] = sead::SafeString::fromGuestAddr(0x10297230u); // Relief_Landing_Finish
        flags->items[4] = sead::SafeString::fromGuestAddr(0x10297338u); // Shadow_Sign_Finish
        flags->items[5] = sead::SafeString::fromGuestAddr(0x1029734cu); // MouthofDragon_Finish
        flags->items[6] = sead::SafeString::fromGuestAddr(0x10297364u); // TwoWheels_Finish
        flags->items[7] = sead::SafeString::fromGuestAddr(0x10297078u); // BloodyMoonRelief_Finish
        flags->items[8] = sead::SafeString::fromGuestAddr(0x10297378u); // Rito_BrosRock_Finish
        botw::GuestLocal<BoolArray<9>> values;
        bool all_ok = getParam1Bool(this, &values->items[0], &flags->items[0]) &&
                      getParam1Bool(this, &values->items[1], &flags->items[1]) &&
                      getParam1Bool(this, &values->items[2], &flags->items[2]) &&
                      getParam1Bool(this, &values->items[3], &flags->items[3]);
        if (all_ok) {
            for (u32 i = 4u; i < 9u; ++i) {
                u8* val_ptr = botw::abi::call<u8*>(kBoolArray9At, values.ptr(), i);
                sead::SafeString* flag_ptr =
                    botw::abi::call<sead::SafeString*>(kSafeStringArray9At, flags.ptr(), i);
                const u8 flag_arg = botw::abi::call<u8>(kFlagBufGetArg, &mParamBufferPtr);
                if (!botw::abi::call<bool>(kTriggerParamGetBool,
                                           static_cast<TriggerParam*>(*mParamBufferPtr), val_ptr,
                                           flag_ptr, flag_arg, 1u)) {
                    all_ok = false;
                    break;
                }
            }
        }
        if (all_ok) {
            bool all_complete = true;
            for (u32 i = 0u; i < 9u; ++i) {
                const u8* val_ptr = botw::abi::call<const u8*>(kBoolArray9At, values.ptr(), i);
                if (*val_ptr == 0u) {
                    all_complete = false;
                    break;
                }
            }
            if (all_complete) {
                botw::GuestLocal<sead::SafeString> tmp_str(sead::SafeString::NoInitTag{});
                auto* musician_flag = botw::abi::call<sead::SafeString*>(
                    kSafeStringCtorLocal, tmp_str.ptr(),
                    botw::guest_to_host<const char>(0x10297248u), 0u); // Npc_Musician_Come
                botw::abi::call<bool>(kFlagBufSetBool, &mParamBufferPtr2, 1u, musician_flag, 1u,
                                      1u);
                botw::abi::call<void>(kSafeStringDtorLocal, tmp_str.ptr(), 2);
            }
        }
        botw::abi::call<void>(kVecDelete, flags.ptr(), 9u, 8u, kSafeStringDtorLocal, 0u, 0u);
    }
#endif
}

void Manager::fixQuestFlagsDlc2() {
#if BOTW_GUEST_LAYOUT
    const u8* aoc_mgr = botw::global_at<gptr<u8>, kAocManagerInstanceAddr>();
    if ((*reinterpret_cast<const be<u32>*>(aoc_mgr + 0x78u) >> 8) >= 3u)
        return;

    botw::GuestLocal<SafeStringArray<8>> flags;
    flags->items[0] = sead::SafeString::fromGuestAddr(0x1029743cu);
    flags->items[1] = sead::SafeString::fromGuestAddr(0x10297394u);
    flags->items[2] = sead::SafeString::fromGuestAddr(0x10297454u);
    flags->items[3] = sead::SafeString::fromGuestAddr(0x102973b4u);
    flags->items[4] = sead::SafeString::fromGuestAddr(0x102973d4u);
    flags->items[5] = sead::SafeString::fromGuestAddr(0x102973f4u);
    flags->items[6] = sead::SafeString::fromGuestAddr(0x1029746cu);
    flags->items[7] = sead::SafeString::fromGuestAddr(0x1029748cu);

    botw::GuestLocal<BoolArray<8>> values;
    bool all_ok = true;
    for (u32 i = 0; i < 8u; ++i) {
        if (!getParam1Bool(this, &values->items[i], &flags->items[i])) {
            all_ok = false;
            break;
        }
    }

    if (all_ok && values->items[2] != 0u && values->items[7] == 0u) {
        const bool flag6_set = values->items[6] != 0u;
        botw::abi::call<bool>(kSetBool, this, 0u, &flags->items[6]);
        botw::abi::call<bool>(kSetBool, this, 0u, &flags->items[5]);
        botw::abi::call<bool>(kSetBool, this, 0u, &flags->items[4]);
        botw::abi::call<bool>(kSetBool, this, 0u, &flags->items[3]);
        botw::abi::call<bool>(kSetBool, this, 0u, &flags->items[2]);
        if (!flag6_set)
            botw::abi::call<bool>(kSetBool, this, 0u, &flags->items[1]);
        botw::abi::call<bool>(kSetBool, this, 1u, &flags->items[0]);

        botw::GuestLocal<gptr<const char>> out_cstr(nullptr);
        botw::GuestLocal<sead::SafeString> arr_flag(sead::SafeString::fromGuestAddr(0x10297414u));
        if (botw::abi::call<bool>(kTriggerParamGetStr64Array,
                                  static_cast<TriggerParam*>(*mFlagBufferPtr1), out_cstr.ptr(),
                                  arr_flag.ptr(), 5, mParam1Flag, 1u)) {
            botw::GuestLocal<sead::SafeString> lhs(static_cast<const char*>(*out_cstr));
            botw::GuestLocal<sead::SafeString> rhs(sead::SafeString::fromGuestAddr(0x10297424u));
            if (safeStringEqualsVirtual(lhs.ptr(), rhs.ptr())) {
                botw::GuestLocal<sead::SafeString> arr_flag_set(
                    sead::SafeString::fromGuestAddr(0x10297414u));
                botw::abi::call<bool>(kSetStr64Array, this,
                                      botw::guest_to_host<const char>(0x10297390u),
                                      arr_flag_set.ptr(), 5);
            }
        }
    }

    botw::abi::call<void>(kVecDelete, flags.ptr(), 8u, 8u, kSafeStringDtorLocal, 0u, 0u);
#endif
}

BOTW_EXPORT(0x031ffdf0, &Manager::syncStart);
BOTW_EXPORT(0x03200c5c, &Manager::allocParam1);
BOTW_EXPORT(0x032023a0, &Manager::fixQuestFlags);
BOTW_EXPORT(0x032036b8, &Manager::fixQuestFlagsDlc2);
BOTW_EXPORT(0x03204e14, &Manager::startSyncOnLoadEnd);

} // namespace ksys::gdt
