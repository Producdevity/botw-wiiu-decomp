// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include <cstring>

#include "botw/abi.h"
#include "botw/mem.h"
#include "botw/types.h"
#include "prim/seadSafeString.h"

namespace ksys {

namespace {

struct Patrol {
    BOTW_PAD(0x00, 0x10);
    u8 mField10{};
    u8 mField11{};
    u8 mField12{};
    u8 mField13{};
    sead::FixedSafeString<256> mPath{sead::SafeString::NoInitTag{}};
    BOTW_PAD(0x120, 0x0c);
    be<s32> mListOffset{};
};
BOTW_CHECK_SIZE(Patrol, 0x130);
BOTW_CHECK_OFFSET(Patrol, mField10, 0x10);
BOTW_CHECK_OFFSET(Patrol, mField11, 0x11);
BOTW_CHECK_OFFSET(Patrol, mField12, 0x12);
BOTW_CHECK_OFFSET(Patrol, mField13, 0x13);
BOTW_CHECK_OFFSET(Patrol, mPath, 0x14);
BOTW_CHECK_OFFSET(Patrol, mListOffset, 0x12c);

template <typename T> inline T readField(const void* base, s32 offset) {
#if BOTW_GUEST_LAYOUT
    const u32 ea = botw::host_to_guest(base) + static_cast<u32>(offset);
    be<T> val{};
    std::memcpy(&val, botw::guest_to_host<const void>(ea), sizeof(val));
    return static_cast<T>(val);
#else
    (void)base;
    (void)offset;
    return T{};
#endif
}

template <typename T> inline void writeField(void* base, s32 offset, T value) {
#if BOTW_GUEST_LAYOUT
    const u32 ea = botw::host_to_guest(base) + static_cast<u32>(offset);
    const be<T> val(value);
    std::memcpy(botw::guest_to_host<void>(ea), &val, sizeof(val));
#else
    (void)base;
    (void)offset;
    (void)value;
#endif
}

template <typename T = u8> inline T* fieldPtr(void* base, s32 offset) {
#if BOTW_GUEST_LAYOUT
    const u32 ea = botw::host_to_guest(base) + static_cast<u32>(offset);
    return botw::guest_to_host<T>(ea);
#else
    (void)base;
    (void)offset;
    return nullptr;
#endif
}

template <typename T> inline T readGlobal(u32 guest_addr) {
#if BOTW_GUEST_LAYOUT
    be<T> val{};
    std::memcpy(&val, botw::guest_to_host<const void>(guest_addr), sizeof(val));
    return static_cast<T>(val);
#else
    (void)guest_addr;
    return T{};
#endif
}

template <typename T = u8> inline T* readGlobalPtr(u32 guest_addr) {
#if BOTW_GUEST_LAYOUT
    const u32 raw = readGlobal<u32>(guest_addr);
    return raw ? botw::guest_to_host<T>(raw) : nullptr;
#else
    (void)guest_addr;
    return nullptr;
#endif
}

struct BaseProcInitializerArgs {
    be<s32> queue_size;
    sead::SafeString thread_name;
    gptr<void> task_selector;
};
BOTW_CHECK_SIZE(BaseProcInitializerArgs, 0x10);
BOTW_CHECK_OFFSET(BaseProcInitializerArgs, queue_size, 0x00);
BOTW_CHECK_OFFSET(BaseProcInitializerArgs, thread_name, 0x04);
BOTW_CHECK_OFFSET(BaseProcInitializerArgs, task_selector, 0x0c);

#if BOTW_GUEST_LAYOUT
constexpr u32 kHeapMgrInstance = 0x1046c8b0u;
constexpr u32 kThreadMgrInstance = 0x1046c920u;
constexpr u32 kBaseProcMgrInstance = 0x1047c244u;
constexpr u32 kTaskSelectorInstance = 0x1047c2c0u;
constexpr u32 kHavokWorkerMgrInstance = 0x1047c370u;

constexpr u32 kBaseProcMgrConst0 = 0x1047c2a0u;
constexpr u32 kBaseProcMgrConst1 = 0x1047c2a4u;
constexpr u32 kBaseProcMgrConst2 = 0x1047c2a8u;
constexpr u32 kBaseProcMgrConst4 = 0x1047c2acu;

constexpr u32 kSetCurrentHeap = 0x030aa420u;
constexpr u32 kSafeStringAssign = 0x030b0cb8u;
constexpr u32 kBaseProcMgrCreateInstance = 0x0378e770u;
constexpr u32 kBaseProcMgrInit = 0x0378e978u;
constexpr u32 kTaskSelectorCreateInstance = 0x037b7778u;
constexpr u32 kGetWorkerThreadId = 0x037da06cu;

constexpr u32 kDefaultThreadName = 0x102c1620u;
constexpr u32 kActorCreateName = 0x102c1fe8u;
#endif

} // namespace

void initBaseProcMgr(void* heap) {
#if BOTW_GUEST_LAYOUT
    u32 prev_heap = 1u;
    if (heap) {
        void* heap_mgr = botw::guest_to_host<gptr<void>>(kHeapMgrInstance)->get();
        prev_heap = botw::abi::call<u32>(kSetCurrentHeap, heap_mgr, heap);
    }

    botw::abi::call<void>(kBaseProcMgrCreateInstance, heap);
    botw::abi::call<void>(kTaskSelectorCreateInstance, heap);

    void* worker_mgr = botw::guest_to_host<gptr<void>>(kHavokWorkerMgrInstance)->get();

    botw::GuestLocal<BaseProcInitializerArgs> args;
    args->queue_size = 1024;
    args->thread_name = sead::SafeString::fromGuestAddr(kDefaultThreadName);
    args->task_selector = nullptr;

    botw::GuestLocal<sead::SafeString> thread_name(
        sead::SafeString::fromGuestAddr(kActorCreateName));
    botw::abi::call<void>(kSafeStringAssign, &args->thread_name, thread_name.ptr());

    auto* selector = botw::guest_to_host<gptr<u8>>(kTaskSelectorInstance)->get();
    args->task_selector = selector + 0x10;

    auto* thread_mgr = botw::guest_to_host<gptr<u8>>(kThreadMgrInstance)->get();
    auto* main_thread = reinterpret_cast<gptr<u8>*>(thread_mgr + 0x5c)->get();
    const u32 main_thread_id =
        static_cast<u32>(*reinterpret_cast<const be<u32>*>(main_thread + 0x80));

    const u32 worker_id_1 = botw::abi::call<u32>(kGetWorkerThreadId, worker_mgr, 1);
    const u32 worker_id_2 = botw::abi::call<u32>(kGetWorkerThreadId, worker_mgr, 2);

    void* base_proc_mgr = botw::guest_to_host<gptr<void>>(kBaseProcMgrInstance)->get();
    botw::abi::call<void>(kBaseProcMgrInit, base_proc_mgr, heap, 7u, main_thread_id, worker_id_1,
                          worker_id_2, args.ptr());

    *botw::guest_to_host<be<u32>>(kBaseProcMgrConst0) = 0u;
    *botw::guest_to_host<be<u32>>(kBaseProcMgrConst1) = 1u;
    *botw::guest_to_host<be<u32>>(kBaseProcMgrConst2) = 2u;
    *botw::guest_to_host<be<u32>>(kBaseProcMgrConst4) = 4u;

    if (prev_heap != 1u) {
        void* heap_mgr = botw::guest_to_host<gptr<void>>(kHeapMgrInstance)->get();
        botw::abi::call<void>(kSetCurrentHeap, heap_mgr, prev_heap);
    }
#else
    (void)heap;
#endif
}

BOTW_EXPORT(0x03412158, &initBaseProcMgr);

[[maybe_unused]] Patrol* constructPatrol(Patrol* self) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<Patrol*>(0x0308e578u, static_cast<u32>(sizeof(Patrol)));
        if (!self)
            return nullptr;
    }

    self->mPath.mStringTop = self->mPath.mBuffer;
    writeField<u32>(&self->mPath, 4, sead::SafeString::kWiiUVtable);
    self->mPath.mBufferSize = 256;
    writeField<u32>(&self->mPath, 4, 0x10263950u);
    self->mPath.assureTerminationImpl_();
    writeField<u32>(&self->mPath, 4, 0x102fc2b8u);
    const u8 empty_ch = readGlobal<u8>(0x10263a00u);
    self->mPath.mBuffer[0] = static_cast<char>(empty_ch);
    writeField<u32>(&self->mPath, 4, 0x102fc2e8u);

    const u32 list_addr = botw::host_to_guest(fieldPtr(self, 0x120));
    writeField<u32>(self, 0x120, list_addr);
    writeField<u32>(self, 0x124, list_addr);
    writeField<u32>(self, 0x128, 0u);
    self->mListOffset = -1;

    u8* game_config = readGlobalPtr(0x1047b3fcu);
    self->mField10 = readField<u8>(game_config, 0x319);

    botw::GuestLocal<sead::SafeString> key1(sead::SafeString::fromGuestAddr(0x102fc394u));
    auto* cfg_str1 = fieldPtr<sead::SafeString>(readGlobalPtr(0x1047b3fcu), 0x34c);
    self->mField11 = (cfg_str1->findIndex(*key1) != -1) ? 1u : 0u;

    botw::GuestLocal<sead::SafeString> key2(sead::SafeString::fromGuestAddr(0x102fc3a8u));
    auto* cfg_str2 = fieldPtr<sead::SafeString>(readGlobalPtr(0x1047b3fcu), 0x34c);
    const s32 idx2 = cfg_str2->findIndex(*key2);
    self->mField13 = 0u;
    self->mListOffset = 0;
    self->mField12 = (idx2 != -1) ? 1u : 0u;

    botw::GuestLocal<sead::SafeString> key3(sead::SafeString::fromGuestAddr(0x102fc388u));
    botw::abi::call<s32>(0x030ae15cu, &self->mPath, key3.ptr());
    return self;
#else
    if (!self)
        self = new Patrol{};
    self->mPath.mStringTop = self->mPath.mBuffer;
    self->mPath.mBufferSize = 256;
    self->mPath.mBuffer[0] = '\0';
    self->mField10 = 0u;
    self->mField11 = 0u;
    self->mField12 = 0u;
    self->mField13 = 0u;
    self->mListOffset = 0;
    return self;
#endif
}

BOTW_EXPORT(0x0361d388, &constructPatrol);

} // namespace ksys
