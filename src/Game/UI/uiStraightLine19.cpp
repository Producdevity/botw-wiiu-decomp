#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kOSGetTimeAddr = 0x040050c8u;
[[maybe_unused]] constexpr u32 kOSTicksToCalendarTimeAddr = 0x040051d8u;

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readGuestS32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*botw::guest_to_host<be<s32>>(addr));
#else
    (void)addr;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *p;
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(p));
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(p));
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(p));
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(p));
#else
    (void)p;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 val) {
#if BOTW_GUEST_LAYOUT
    *p = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU16(u8* p, u16 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u16>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeS32(u8* p, s32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<s32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeF32(u8* p, f32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<f32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* p, const u8* val) {
#if BOTW_GUEST_LAYOUT
    writeU32(p, botw::host_to_guest(val));
#else
    (void)p;
    (void)val;
#endif
}

template <typename... Args> [[maybe_unused]] inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> [[maybe_unused]] inline s32 callS32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
#endif
}

template <typename... Args> [[maybe_unused]] inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ull;
#endif
}

template <typename... Args> [[maybe_unused]] inline f32 callF32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
#endif
}

template <typename... Args> [[maybe_unused]] inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> [[maybe_unused]] inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

[[maybe_unused]] inline void handlePageActionCommon(u8* page, u32 strAddr) {
    if (((readU8(readPtr(page + 0x1b70u) + 0x33u) >> 1) & 1u) != 0u) {
        botw::GuestLocal<std::array<u8, 8>> msgBuf;
        u8* msg = msgBuf.ptr()->data();
        writeU32(msg + 0x00u, strAddr);
        writeU32(msg + 0x04u, 0x10263910u);
        callVoid(0x02fa0594u, page, msg, guestPtr(0x10540e58u), guestPtr(0x10540e60u));
    }
    const u32 state = readU32(page + 0x1c30u);
    if (state == 0x8fu) {
        writeU32(page + 0x1c24u, 7u);
        callVoid(readGuestU32(readU32(page + 0x0cu) + 0x34u), page, 0xffffffffu);
    } else if (state == 0x90u) {
        writeU32(page + 0x1c24u, 3u);
        callVoid(0x02fa08ecu, page);
    }
}

[[maybe_unused]] inline u8* resolveActorWrapper(u8* wrapper) {
    u8* actor = readPtr(wrapper + 0x04u);
    if (actor == nullptr) {
        return nullptr;
    }
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x1027d3b0u);
    }
    if (callS32(readGuestU32(readU32(actor + 0xe8u) + 0x0cu), actor, guestPtr(0x10485cdcu)) == 0 ||
        actor == nullptr) {
        return nullptr;
    }
    return actor;
}

[[maybe_unused]] inline void dispatchResourceSlotCommon(u8* mgr, u32 baseMode, u32 fallbackMode,
                                                        u32 slotOffset, u32 applyFnAddr) {
    u8* ctx = callPtr(0x030a078cu, mgr);
    callVoid(0x030bb668u, ctx);
    u8* holder = readPtr(mgr + 0x00u);
    u8* target = nullptr;
    if (holder != nullptr) {
        target = readPtr(holder + 0x10u);
    }
    if (readU32(mgr + 0x64u) == 0u) {
        callVoid(0x030a079cu, mgr, baseMode, mgr + slotOffset);
        callVoid(0x030bb69cu, ctx);
    } else if (target == nullptr) {
        callVoid(0x030a079cu, mgr, fallbackMode, mgr + slotOffset);
        callVoid(0x030bb69cu, ctx);
    } else {
        u8* res = callPtr(readGuestU32(readU32(target + 0x70u) + 0xa4u), target, fallbackMode);
        callVoid(applyFnAddr, res, mgr + slotOffset);
        callVoid(0x030bb69cu, ctx);
    }
}

[[maybe_unused]] inline u8* findNamedSubActorCommon(u8* actor, u32 nameAddr) {
    botw::GuestLocal<std::array<u8, 12>> stackBuf;
    u8* buf = stackBuf.ptr()->data();
    writeU32(buf + 0x00u, 0u);
    writeU32(buf + 0x04u, nameAddr);
    writeU32(buf + 0x08u, 0x10263910u);
    callVoid(0x0315bce4u, readPtr(actor + 0x390u), buf + 0x00u, buf + 0x04u);
    u8* res = readPtr(readPtr(buf + 0x00u));
    if (readGuestU32(0x1048dc40u) == 0u) {
        writeGuestU32(0x1048dc40u, 1u);
        writeGuestU32(0x1048dc44u, 0x101afa8cu);
    }
    if (res == nullptr ||
        callS32(readGuestU32(readU32(res) + 0x0cu), res, guestPtr(0x1048dc44u)) == 0) {
        return nullptr;
    }
    return res;
}

} // namespace

namespace uking::ui {

void handlePageMessageB_02fa0be0(u8* page) {
    if (((readU8(readPtr(page + 0x1b70u) + 0x33u) >> 1) & 1u) != 0u) {
        botw::GuestLocal<std::array<u8, 8>> msgBuf;
        u8* msg = msgBuf.ptr()->data();
        writeU32(msg + 0x00u, 0x1023c5b4u);
        writeU32(msg + 0x04u, 0x10263910u);
        callVoid(0x02fa0594u, page, msg, guestPtr(0x10540e58u), guestPtr(0x10540e60u));
    }
    const u32 state = readU32(page + 0x1c30u);
    if (state == 0x8fu) {
        writeU32(page + 0x1c24u, 7u);
        callVoid(readGuestU32(readU32(page + 0x0cu) + 0x34u), page, 0xffffffffu);
    } else if (state == 0x90u) {
        writeU32(page + 0x1c28u, 3u);
        callVoid(0x03625e5cu, page + 0xd0u, guestPtr(0x105412a8u));
    }
}

u32 handleActorEventMsg_02b07b38(u8* actor, u8* eventMsg) {
    u8* msgPtr = callPtr(readGuestU32(readU32(eventMsg) + 0x24u), eventMsg);
    const u32 msgType = readU32(msgPtr);
    if (msgType == 0x4000002u) {
        if (((readU32(actor + 0x364u) >> 5) & 1u) == 0u) {
            callVoid(0x0359baa8u, actor, guestPtr(0x101aa434u), 0u);
        }
    } else if (msgType == 0x4000003u) {
        if (((readU32(actor + 0x364u) >> 5) & 1u) == 0u) {
            callVoid(0x0359baa8u, actor, guestPtr(0x101aa440u), 0u);
        }
    } else {
        return callU32(0x02009720u, actor, eventMsg);
    }
    return 1u;
}

void initUiSubSystemTask_02c5a230(u8* task) {
    u32 ctx = 0u;
    u8* mgr = readGuestPtr(0x1046f428u);
    if (readU32(mgr + 0xbcu) != 0u) {
        ctx = readGuestU32(readU32(mgr + 0xc4u));
    }
    if (readU32(task + 0x40u) == 0u) {
        botw::GuestLocal<std::array<u8, 24>> argBuf;
        u8* args = argBuf.ptr()->data();
        writeU32(args + 0x00u, readU32(task + 0x44u));
        writeU32(args + 0x04u, 0u);
        writeU32(args + 0x08u, 0u);
        writeU32(args + 0x0cu, ctx);
        writePtr(args + 0x10u, task + 0x10u);
        writeU8(args + 0x14u, 1u);
        u8* handle = callPtr(0x03416fd4u, args);
        writePtr(task + 0x40u, handle);
        u8* globalMgr = readGuestPtr(0x1047aff0u);
        if (globalMgr != nullptr) {
            u32 strObj = readGuestU32(0x1047bf14u);
            if (strObj != 0u) {
                strObj += 0x10u;
            }
            u8* target = readPtr(globalMgr + 0x38u);
            callVoid(readGuestU32(readU32(target) + 0xacu), target, guestPtr(strObj), 0u);
        }
    }
}

u32 trySetActorSubParam_02e59d7c(u8* procHandle, u8* paramVal) {
    u8* actor = callPtr(0x0378de50u, procHandle, 0u, 0u);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x102161d8u);
    }
    if (actor == nullptr ||
        callS32(readGuestU32(readU32(actor + 0xe8u) + 0x0cu), actor, guestPtr(0x10485cdcu)) == 0 ||
        actor == nullptr) {
        return 0u;
    }
    callVoid(0x03c6fe5cu, actor + 0x1f8u, paramVal);
    return 1u;
}

void refreshUiValueDisplay_02e9d080(u8* ctrl) {
    callVoid(0x02e9d070u, ctrl);
    const s32 val = readS32(ctrl + 0x00u);
    u8* mgr = readGuestPtr(readGuestU32(readGuestU32(0x1046d5b0u) + 0x710u));
    if (readS32(mgr + 0xf4u) != 0 && 0 < val) {
        callVoid(readGuestU32(readGuestU32(0x1052bca0u) + 0x1cu), guestPtr(0x1052bc9cu));
        botw::GuestLocal<std::array<u8, 84>> stackBuf;
        u8* buf = stackBuf.ptr()->data();
        callVoid(0x02eac084u, buf + 0x04u, guestPtr(0x10219614u), readGuestU32(0x1052bc9cu), val);
        writeU8(buf + 0x00u, 0u);
        if (callS32(0x02e1db70u, buf + 0x00u, buf + 0x04u) != 0) {
            callVoid(0x02e9cf54u, ctrl, static_cast<u32>(readU8(buf + 0x00u)));
        }
    }
}

void commitActiveUiPane_02ea2298(u8* ctrl, u32 param2, u32 param3, s32 markFlag) {
    u8* pane = readPtr(ctrl + 0x48cu);
    if (pane == nullptr) {
        callVoid(0x02ea21c8u, ctrl, param3);
        pane = readPtr(ctrl + 0x48cu);
        if (pane == nullptr) {
            return;
        }
    }
    callVoid(readGuestU32(readU32(pane + 0x3cu) + 0xbcu), pane);
    botw::GuestLocal<std::array<u8, 4>> localBuf;
    writeU32(localBuf.ptr()->data(), param2);
    callVoid(0x02e92268u, readPtr(ctrl + 0x48cu), localBuf.ptr()->data());
    callVoid(0x02e92794u, readPtr(ctrl + 0x48cu), 1u);
    callVoid(0x02e9297cu, readPtr(ctrl + 0x48cu), 1u);
    if (markFlag != 0) {
        u8* cur = readPtr(ctrl + 0x48cu);
        writeU32(cur + 0x2cu, readU32(cur + 0x2cu) | 0x100u);
    }
    writeU32(ctrl + 0x48cu, 0u);
    callVoid(0x02ea21c8u, ctrl);
}

void applySelectedEntry_02f1aed0(u8* ctrl, s32 entryIdx) {
    if (entryIdx != -1) {
        botw::GuestLocal<std::array<u8, 4>> floatBuf;
        writeF32(floatBuf.ptr()->data(), readGuestF32(0x102255e8u));
        callVoid(0x030852e4u, entryIdx, floatBuf.ptr()->data());
        callVoid(0x02ecfc68u, readF32(floatBuf.ptr()->data()), ctrl + 0xb8u);
        writeS32(ctrl + 0xc4u, entryIdx);
        if (readU32(ctrl + 0xa4u) != 0u) {
            s32 count = callS32(0x02f1ae94u, entryIdx);
            if (0 < count) {
                count -= 1;
            }
            u8* target = readPtr(ctrl + 0xa4u);
            const f32 countFloat = static_cast<f32>(static_cast<f64>(count));
            callVoid(readGuestU32(readU32(target + 0x14u) + 0xbcu), target, countFloat);
        }
        writeU32(ctrl + 0xc8u, 0u);
    }
}

void handlePageMessageC_02fa0d88(u8* page) { handlePageActionCommon(page, 0x1023c5bcu); }

void handlePageMessageD_02fa1120(u8* page) { handlePageActionCommon(page, 0x1023c5ccu); }

void handlePageMessageE_02fa12c0(u8* page) { handlePageActionCommon(page, 0x1023c5d4u); }

void updatePageCounter_02fd6e7c(u8* page) {
    if (callS32(0x02fd65dcu, page, 4u) != 0) {
        u8* mgr = readGuestPtr(readGuestU32(readGuestU32(0x1046d5b0u) + 0x710u));
        if (readS32(mgr + 0x108u) != 0) {
            botw::GuestLocal<std::array<u8, 16>> strBuf;
            u8* buf = strBuf.ptr()->data();
            const s32 prev = readS32(page + 0x1bc8u);
            writeU32(buf + 0x00u, 0x10246ba4u);
            writeU32(buf + 0x04u, 0x10263910u);
            writeU32(buf + 0x08u, readU32(page + 0x1bccu));
            writeU32(buf + 0x0cu, 0x10263910u);
            const s32 next =
                callS32(0x02fd6a3cu, readPtr(page + 0x1b78u), buf + 0x00u, buf + 0x08u);
            writeS32(page + 0x1bc8u, next);
            if (prev < next) {
                u8* sub = readPtr(page + 0x1bd4u);
                if (sub != nullptr) {
                    callVoid(readGuestU32(readU32(sub + 0x14u) + 0xacu), sub,
                             readGuestF32(0x10246b74u));
                }
            }
        }
    }
}

u8 queryActorStateA_030e005c(u8* wrapper, u8* outBuf) {
    u8* actor = resolveActorWrapper(wrapper);
    if (actor != nullptr) {
        return static_cast<u8>(callU32(0x0378dce8u, outBuf, actor, 0u) & 0xffu);
    }
    callVoid(0x0378da14u, outBuf);
    return 0u;
}

u8 queryActorStateB_030e0120(u8* wrapper, u8* outBuf) {
    u8* actor = resolveActorWrapper(wrapper);
    if (actor != nullptr) {
        return static_cast<u8>(callU32(0x0378dce8u, outBuf, actor, 1u) & 0xffu);
    }
    callVoid(0x0378da14u, outBuf);
    return 0u;
}

bool testActorFlagBit_030e11b4(u8* wrapper, u32 bitIdx) {
    u8* actor = resolveActorWrapper(wrapper);
    if (actor != nullptr) {
        const u32 shift = bitIdx & 0x3fu;
        const u32 mask = (shift < 32u) ? ((1u << shift) & 0xffu) : 0u;
        return (static_cast<u32>(readU8(actor + 0x42du)) & mask) != 0u;
    }
    return false;
}

void updateDialogButtons_02fe3ea4(u8* page, s32 mode, u8* labelText) {
    callVoid(0x02fe3d80u, page, 2u);
    callVoid(0x02fe3d80u, page, 5u);
    if (mode == 4 && callS32(0x0306133cu) != 0) {
        callVoid(0x02fe3d80u, page, 3u);
    }
    if (mode != -1) {
        callVoid(0x02fe3d80u, page, 1u);
        callVoid(0x02fe3d80u, page, 4u);
    }
    callVoid(0x02e6d924u, page + 0x1df8u, labelText);
    u8* sub = readPtr(page + 0x1f24u);
    if (sub != nullptr) {
        callVoid(readGuestU32(readU32(sub + 0x10u) + 0x34u), sub, 1u);
    }
}

void rebuildUiHeapWorker_0306513c(u8* mgr) {
    if (readU32(mgr + 0x04u) == 0u) {
        u8* sub = readPtr(mgr + 0x1cu);
        if (sub != nullptr) {
            callVoid(readGuestU32(readU32(sub + 0x0cu) + 0x24u), sub);
            writeU32(mgr + 0x18u, 0u);
            writeU32(mgr + 0x1cu, 0u);
        }
        if (readU32(mgr + 0x0cu) != 0u && readU32(mgr + 0x14u) != 0u) {
            botw::GuestLocal<std::array<u8, 8>> nameBuf;
            u8* name = nameBuf.ptr()->data();
            writeU32(name + 0x00u, 0x1025b5a0u);
            writeU32(name + 0x04u, 0x10263910u);
            const u32 parentHeap = callU32(0x03046fb4u);
            u8* newHeap = callPtr(0x030a5fa0u, 0x227100u, name, parentHeap, 4u, 0xffffffffu, 0u);
            writePtr(mgr + 0x1cu, newHeap);
            writeU32(mgr + 0x04u, 1u);
        }
    }
}

u32 dispatchAllocRequest_03096cc0(u8* allocator, u8* owner, u32 argA, u32 unusedArg, u32 argB) {
    (void)unusedArg;
    if (readU8(allocator + 0x4cu) == 0u || owner == nullptr) {
        return 0u;
    }
    const u64 pair = callU64(0x03096cb8u, allocator, owner, argB);
    const u32 hi = static_cast<u32>(pair >> 32);
    const u32 lo = static_cast<u32>(pair & 0xffffffffu);
    const u32 res = callU32(readGuestU32(readU32(allocator + 0x50u) + 0x64u), hi, lo, argA);
    callVoid(0x03096ae8u, allocator, owner, res);
    if (res != 0u) {
        callVoid(0x03096af0u, allocator, owner, allocator);
    }
    return res;
}

u32 requestActorAction1_030e0a38(u8* wrapper, u8* paramVal) {
    u8* actor = resolveActorWrapper(wrapper);
    if (actor != nullptr) {
        return callU32(0x03797a04u, actor, 1u, paramVal, 0u);
    }
    return 0u;
}

void syncResourceSlot0A_0309d37c(u8* mgr) {
    dispatchResourceSlotCommon(mgr, 0u, 1u, 0x74u, 0x0309f92cu);
}

void syncResourceSlot0B_0309fd64(u8* mgr) {
    dispatchResourceSlotCommon(mgr, 0u, 1u, 0x74u, 0x0309f92cu);
}

void syncResourceSlot2_0309fe1c(u8* mgr) {
    dispatchResourceSlotCommon(mgr, 2u, 3u, 0xc8u, 0x0309f9a8u);
}

u32 queryActorSubObjA_030e06d8(u8* wrapper, u8* key) {
    u8* actor = resolveActorWrapper(wrapper);
    if (actor != nullptr) {
        return callU32(0x0371afc0u, readPtr(readPtr(actor + 0x39cu) + 0x68u), key);
    }
    return 0u;
}

u32 queryActorSubObjB_030e0790(u8* wrapper, u8* key) {
    u8* actor = resolveActorWrapper(wrapper);
    if (actor != nullptr) {
        return callU32(0x0371b140u, readPtr(readPtr(actor + 0x39cu) + 0x68u), key);
    }
    return 0u;
}

u32 sleepWrappedActor_030e0bd0(u8* wrapper, u32 reason) {
    u8* actor = resolveActorWrapper(wrapper);
    if (actor != nullptr) {
        callVoid(0x0378a24cu, actor, reason);
        return 1u;
    }
    return 0u;
}

u32 wakeUpWrappedActor_030e0c88(u8* wrapper, u32 reason) {
    u8* actor = resolveActorWrapper(wrapper);
    if (actor != nullptr) {
        callVoid(0x0378a540u, actor, reason);
        return 1u;
    }
    return 0u;
}

void pushActorQueueMsg_02b7da58(u8* actor, u8* msg) {
    if (readGuestU32(0x104867bcu) == 0u) {
        writeGuestU32(0x104867bcu, 1u);
        writeGuestU32(0x104867b8u, 0x101b0960u);
    }
    if (actor == nullptr ||
        callS32(readGuestU32(readU32(actor + 0xe8u) + 0x0cu), actor, guestPtr(0x104867b8u)) == 0 ||
        actor == nullptr) {
        callVoid(0x037b4dd0u);
        return;
    }
    callVoid(0x031271f0u, actor + 0xbf0u, msg);
}

u32 copyActorTag_02b8c110(u8* dstObj, u8* srcWrapper) {
    if (readGuestU32(0x104865b4u) == 0u) {
        writeGuestU32(0x104865b4u, 1u);
        writeGuestU32(0x10486c48u, 0x101b18c4u);
    }
    if (srcWrapper == nullptr ||
        callS32(readGuestU32(readU32(srcWrapper) + 0x0cu), srcWrapper, guestPtr(0x10486c48u)) ==
            0 ||
        srcWrapper == nullptr) {
        return 0u;
    }
    return callU32(0x0378daccu, srcWrapper + 0x04u, dstObj + 0x14u);
}

u32 bindWrapperField_02dafe44(u8* dstObj, u8* srcWrapper) {
    if (readGuestU32(0x10491354u) == 0u) {
        writeGuestU32(0x10491354u, 1u);
        writeGuestU32(0x10491358u, 0x101e9534u);
    }
    if (srcWrapper == nullptr ||
        callS32(readGuestU32(readU32(srcWrapper) + 0x0cu), srcWrapper, guestPtr(0x10491358u)) ==
            0 ||
        srcWrapper == nullptr) {
        return 0u;
    }
    writeU32(dstObj + 0x08u, readU32(srcWrapper + 0x04u));
    return 1u;
}

void updatePaneVisibility_02ed0e70(u8* ctrl, u32 frameIdx) {
    u8* pane = readPtr(ctrl + 0x00u);
    if (pane != nullptr) {
        if (frameIdx == 0xffffffffu) {
            callVoid(0x03a31b10u, pane, 0u, 1u);
            return;
        }
        callVoid(0x03a31898u, pane, 0u, 1u, 1u);
        u8* sub = readPtr(ctrl + 0x04u);
        if (sub != nullptr) {
            const f32 frameFloat = static_cast<f32>(static_cast<f64>(static_cast<s32>(frameIdx)));
            callVoid(readGuestU32(readU32(sub + 0x14u) + 0xbcu), sub, frameFloat);
        }
    }
}

u32 dispatchActorParam_030e0984(u8* wrapper, u8* paramVal) {
    u8* actor = resolveActorWrapper(wrapper);
    if (actor != nullptr) {
        return callU32(0x0378a374u, actor, paramVal);
    }
    return 0u;
}

u32 queryActorFlagVal_030e70e0(u8* wrapper, u8* paramVal) {
    u8* actor = resolveActorWrapper(wrapper);
    if (actor != nullptr) {
        return callU32(0x03397df8u, actor, paramVal);
    }
    return 0u;
}

void resetUiQueueEntries_02b3a7f8(u8* queue) {
    if (readU32(queue + 0x08u) == 0u) {
        if (readU32(queue + 0x04u) == 1u) {
            return;
        }
    } else {
        writeU32(queue + 0x04u, 0u);
        writeU8(queue + 0x1au, 1u);
        writeU32(queue + 0x08u, 0u);
    }
    botw::GuestLocal<std::array<u8, 4>> tagBuf;
    u8* tag = tagBuf.ptr()->data();
    writeU32(tag, 8u);
    callVoid(0x02b3a79cu, queue, tag);
    writeU32(tag, 10u);
    callVoid(0x02b3a79cu, queue, tag);
    writeU32(tag, 2u);
    callVoid(0x02b3a79cu, queue, tag);
    writeU32(tag, 0x0cu);
    callVoid(0x02b3a79cu, queue, tag);
    writeU8(queue + 0x1au, 1u);
}

u32 setupActorNamePair_02b5b918(u8* slot, u8* actor, u8* primaryName, u8* secondaryName) {
    if (readU32(slot + 0x08u) == 0u) {
        callVoid(0x030b0cb8u, slot + 0x10u, primaryName);
        writeU16(slot + 0x1au, 0xffffu);
        writeU16(slot + 0x18u, 0xffffu);
        callVoid(0x030b0cb8u, slot + 0x38u, secondaryName);
        writeU16(slot + 0x40u, 0xffffu);
        writeU16(slot + 0x42u, 0xffffu);
        return callU32(0x02b5b878u, slot, readU32(actor + 0x330u));
    }
    return 0u;
}

void spawnUiCompanionActor_02e4f960(u8* mgr) {
    botw::GuestLocal<std::array<u8, 220>> stackBuf;
    u8* buf = stackBuf.ptr()->data();
    writeU32(buf + 0x0cu, 0u);
    writeU32(buf + 0xd4u, 0x10215998u);
    callVoid(0x031f9818u, buf + 0x10u);
    writeU32(buf + 0x08u, 0x10263910u);
    writeU32(buf + 0x04u, 0x10215e38u);
    writeU8(buf + 0x00u, 1u);
    callVoid(0x031f9870u, buf + 0x10u, buf + 0x00u, buf + 0x04u, 1u, 3u);
    u8* actor = callPtr(0x037b5cb8u, readGuestPtr(0x1047c2b8u), guestPtr(0x10215e3cu),
                        readPtr(mgr + 0x10u), buf + 0x0cu, 0u, 0u);
    writePtr(mgr + 0x125cu, actor);
    writeGuestU32(0x10467cb4u, readU32(actor + 0x390u) + 0x74u);
}

void drawProjectedQuad_02efb50c(u8* stream, u32 ptA, u32 ptB, u32 ptC, u32 ptD, u32 color,
                                u32 unusedParam, u32 mode, u8 flagA, u8 flagB, u32 extra) {
    (void)unusedParam;
    botw::GuestLocal<std::array<u8, 36>> ptsBuf;
    u8* pts = ptsBuf.ptr()->data();
    u8* cur = callPtr(0x02efb2b0u, stream, ptA, pts + 0x00u);
    cur = callPtr(0x02efb2b0u, cur, ptB, pts + 0x08u);
    cur = callPtr(0x02efb2b0u, cur, ptC, pts + 0x10u);
    callVoid(0x02efb2b0u, cur, ptD, pts + 0x18u);
    u8* mgr = readGuestPtr(0x1047e650u);
    u32 slotAddr = readU32(mgr + 0x18u);
    if (0x2au < readU32(mgr + 0x14u)) {
        slotAddr += 0x2au * 4u;
    }
    const u32 texArg = readGuestU32(slotAddr);
    callVoid(0x0308a3bcu, pts + 0x00u, pts + 0x08u, pts + 0x10u, pts + 0x18u, texArg, color, mode,
             static_cast<u32>(flagA), static_cast<u32>(flagB), extra);
}

void bindFormattedPaneLabel_03014918(u8* page, u8* labelKey, s32 altMode) {
    botw::GuestLocal<std::array<u8, 24>> stackBuf;
    u8* buf = stackBuf.ptr()->data();
    callVoid(0x03a38bf4u, buf + 0x00u);
    callVoid(0x03082c70u, guestPtr(0x10545848u), labelKey, buf + 0x00u);
    if (altMode == 0) {
        writeU32(buf + 0x10u, 0x10251890u);
        writeU32(buf + 0x14u, 0x10263910u);
        callVoid(0x03082d88u, readPtr(page + 0x18u), buf + 0x10u, buf + 0x00u);
    } else {
        writeU32(buf + 0x08u, 0x10251884u);
        writeU32(buf + 0x0cu, 0x10263910u);
        callVoid(0x03082d88u, readPtr(page + 0x18u), buf + 0x08u, buf + 0x00u);
    }
}

void resetPageGaugeState_03026db8(u8* page) {
    callVoid(0x03026c24u, page);
    callVoid(0x03026c60u, readGuestF32(0x10546584u), page, 0u, readGuestS32(0x10546570u) - 1);
    callVoid(0x0308921cu, 1u, 0u);
    callVoid(0x03a31898u, readPtr(page + 0x1c08u), 0u, 0u, 1u);
    callVoid(0x03a31898u, readPtr(page + 0x1c0cu), 0u, 0u, 1u);
    callVoid(0x03a31898u, readPtr(page + 0x1c10u), 0u, 0u, 1u);
    const f32 val = readGuestF32(0x10254860u);
    writeU32(page + 0x1e8cu, 3u);
    writeF32(page + 0x1c28u, val);
    writeF32(page + 0x1c24u, val);
    writeF32(page + 0x1c1cu, val);
}

void dispatchUiSoundByState_030b2944(u8* emitter, u32 soundId) {
    const u32 mode = readU32(emitter + 0x1cu);
    if (mode < 2u) {
        u8* slot = callPtr(0x04211eecu, emitter, 1u);
        callVoid(0x030b546cu, emitter, soundId, readU32(slot));
        return;
    }
    if (mode < 5u) {
        u8* slot = callPtr(0x04211eecu, emitter, 1u);
        callVoid(0x030b56e0u, emitter, soundId, readU32(slot));
    }
}

u64 queryCurrentCalendarTime_030cad14(u8* outCalendar) {
    callVoid(0x030cab64u, outCalendar);
    const u64 ticks = callU64(kOSGetTimeAddr);
    botw::GuestLocal<std::array<u8, 68>> stackBuf;
    u8* buf = stackBuf.ptr()->data();
    u8* cal = buf + 0x1cu;
    callVoid(kOSTicksToCalendarTimeAddr, ticks, cal);
    callVoid(0x030ca988u, buf + 0x00u, readU32(cal + 0x14u));
    const u32 monthVal = callU32(0x030ca9e0u, static_cast<u32>(readS32(cal + 0x10u) + 1));
    writeU32(buf + 0x04u, monthVal);
    writeU32(buf + 0x18u, monthVal);
    callVoid(0x030caa0cu, buf + 0x08u, readU32(cal + 0x0cu));
    callVoid(0x030caa14u, buf + 0x0cu, readU32(cal + 0x08u));
    callVoid(0x030caa1cu, buf + 0x10u, readU32(cal + 0x04u));
    callVoid(0x030caa24u, buf + 0x14u, readU32(cal + 0x00u));
    callVoid(0x030cac98u, outCalendar, buf + 0x00u, buf + 0x04u, buf + 0x08u, buf + 0x0cu,
             buf + 0x10u, buf + 0x14u);
    return (static_cast<u64>(readU32(outCalendar + 0x00u)) << 32) |
           static_cast<u64>(readU32(outCalendar + 0x04u));
}

void updateTimerCountdown_02b05d90(u8* timer) {
    const s32 ticks = callS32(0x02b05d5cu, timer);
    const f32 seconds = static_cast<f32>(static_cast<f64>(ticks));
    writeU16(timer + 0x00u, static_cast<u16>(readU16(timer + 0x00u) | 0x400u));
    writeF32(timer + 0x10u, seconds);
    if (callS32(0x02b05bf0u, timer) != 0) {
        callVoid(0x02b05cd4u, timer);
        return;
    }
    if (!(readF32(timer + 0x10u) < readGuestF32(0x101aa2f0u))) {
        writeF32(timer + 0x10u, readGuestF32(0x101aa300u));
    }
}

void createActorEventEffect_02b782f4(u8* actor, u32 effectKey, s32 flagCond, u32 paramA,
                                     u32 paramB) {
    u8* mgr = readGuestPtr(0x1046d3acu);
    if (mgr != nullptr) {
        botw::GuestLocal<std::array<u8, 280>> infoBuf;
        u8* info = infoBuf.ptr()->data();
        callVoid(0x031ce948u, info);
        const u32 hash = callU32(0x03394870u, actor, 0xf21f135u);
        callVoid(0x02b77adcu, info, effectKey, flagCond != 0 ? 1u : 0u, hash, paramA, paramB);
        callVoid(0x031c85e8u, mgr, info, actor, 0u);
        callVoid(0x031cf8d0u, info, 2u);
    }
}

void initActorSubMgr_02c28654(u8* ctrl) {
    if (readU32(ctrl + 0x1f8u) == 0u) {
        const u32 heapSizeArg = readU32(ctrl + 0x1f0u);
        botw::GuestLocal<std::array<u8, 8>> nameBuf;
        u8* name = nameBuf.ptr()->data();
        writeU32(name + 0x00u, 0x101c2384u);
        writeU32(name + 0x04u, 0x10263910u);
        const u32 threadId = callU32(0x037d36acu);
        u8* mgr = callPtr(0x03625220u, 0x300000u, name, heapSizeArg, threadId, 4u, 1u, 1u);
        writePtr(ctrl + 0x1f8u, mgr);
        writePtr(readGuestPtr(0x10463f6cu) + 0x10u, mgr);
        writePtr(readGuestPtr(0x1047c2b8u) + 0x10u, readPtr(ctrl + 0x1f8u));
        callVoid(0x0379236cu, readGuestPtr(0x1047c250u), readPtr(ctrl + 0x1f8u));
    }
}

bool isPlayerNearTarget_02c2bd70() {
    u8* player = callPtr(0x02d497c4u, readGuestPtr(0x10463f38u));
    if (player == nullptr) {
        return false;
    }
    botw::GuestLocal<std::array<u8, 24>> vecBuf;
    u8* buf = vecBuf.ptr()->data();
    callVoid(0x02e1a4d0u, buf + 0x0cu, 0u);
    writeF32(buf + 0x00u, readF32(player + 0x204u));
    writeF32(buf + 0x04u, readF32(player + 0x214u));
    writeF32(buf + 0x08u, readF32(player + 0x224u));
    const f32 dist = callF32(0x03c6fcc8u, buf + 0x00u, buf + 0x0cu);
    return dist < readGuestF32(0x101c26fcu);
}

f32 calcScaledActorStat_02d92184(u8* actor) {
    u8* data = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    u32 arrA = readU32(data + 0x244u);
    if (0x15u < readU32(data + 0x240u)) {
        arrA += 0x54u;
    }
    const s32 baseVal = readS32(readGuestPtr(arrA) + 0x85cu);
    u32 arrB = readU32(data + 0x244u);
    if (0x15u < readU32(data + 0x240u)) {
        arrB += 0x54u;
    }
    const s32 scaleVal = readS32(readGuestPtr(arrB) + 0x86cu);
    const s32 factor = callS32(0x02d49908u, readGuestPtr(0x10463f38u));
    const s32 prod = static_cast<s32>(static_cast<u32>(scaleVal) * static_cast<u32>(factor));
    const s32 total = baseVal + (prod / 4);
    return static_cast<f32>(static_cast<f64>(total));
}

BOTW_EXPORT(0x02fa0be0, &uking::ui::handlePageMessageB_02fa0be0);
BOTW_EXPORT(0x02b07b38, &uking::ui::handleActorEventMsg_02b07b38);
BOTW_EXPORT(0x02c5a230, &uking::ui::initUiSubSystemTask_02c5a230);
BOTW_EXPORT(0x02e59d7c, &uking::ui::trySetActorSubParam_02e59d7c);
BOTW_EXPORT(0x02e9d080, &uking::ui::refreshUiValueDisplay_02e9d080);
BOTW_EXPORT(0x02ea2298, &uking::ui::commitActiveUiPane_02ea2298);
BOTW_EXPORT(0x02f1aed0, &uking::ui::applySelectedEntry_02f1aed0);
BOTW_EXPORT(0x02fa0d88, &uking::ui::handlePageMessageC_02fa0d88);
BOTW_EXPORT(0x02fa1120, &uking::ui::handlePageMessageD_02fa1120);
BOTW_EXPORT(0x02fa12c0, &uking::ui::handlePageMessageE_02fa12c0);
BOTW_EXPORT(0x02fd6e7c, &uking::ui::updatePageCounter_02fd6e7c);
BOTW_EXPORT(0x030e005c, &uking::ui::queryActorStateA_030e005c);
BOTW_EXPORT(0x030e0120, &uking::ui::queryActorStateB_030e0120);
BOTW_EXPORT(0x030e11b4, &uking::ui::testActorFlagBit_030e11b4);
BOTW_EXPORT(0x02fe3ea4, &uking::ui::updateDialogButtons_02fe3ea4);
BOTW_EXPORT(0x0306513c, &uking::ui::rebuildUiHeapWorker_0306513c);
BOTW_EXPORT(0x03096cc0, &uking::ui::dispatchAllocRequest_03096cc0);
BOTW_EXPORT(0x030e0a38, &uking::ui::requestActorAction1_030e0a38);
BOTW_EXPORT(0x0309d37c, &uking::ui::syncResourceSlot0A_0309d37c);
BOTW_EXPORT(0x0309fd64, &uking::ui::syncResourceSlot0B_0309fd64);
BOTW_EXPORT(0x0309fe1c, &uking::ui::syncResourceSlot2_0309fe1c);
BOTW_EXPORT(0x030e06d8, &uking::ui::queryActorSubObjA_030e06d8);
BOTW_EXPORT(0x030e0790, &uking::ui::queryActorSubObjB_030e0790);
BOTW_EXPORT(0x030e0bd0, &uking::ui::sleepWrappedActor_030e0bd0);
BOTW_EXPORT(0x030e0c88, &uking::ui::wakeUpWrappedActor_030e0c88);
BOTW_EXPORT(0x02b7da58, &uking::ui::pushActorQueueMsg_02b7da58);
BOTW_EXPORT(0x02b8c110, &uking::ui::copyActorTag_02b8c110);
BOTW_EXPORT(0x02dafe44, &uking::ui::bindWrapperField_02dafe44);
BOTW_EXPORT(0x02ed0e70, &uking::ui::updatePaneVisibility_02ed0e70);
BOTW_EXPORT(0x030e0984, &uking::ui::dispatchActorParam_030e0984);
BOTW_EXPORT(0x030e70e0, &uking::ui::queryActorFlagVal_030e70e0);
BOTW_EXPORT(0x02b3a7f8, &uking::ui::resetUiQueueEntries_02b3a7f8);
BOTW_EXPORT(0x02b5b918, &uking::ui::setupActorNamePair_02b5b918);
BOTW_EXPORT(0x02e4f960, &uking::ui::spawnUiCompanionActor_02e4f960);
BOTW_EXPORT(0x02efb50c, &uking::ui::drawProjectedQuad_02efb50c);
BOTW_EXPORT(0x03014918, &uking::ui::bindFormattedPaneLabel_03014918);
BOTW_EXPORT(0x03026db8, &uking::ui::resetPageGaugeState_03026db8);
BOTW_EXPORT(0x030b2944, &uking::ui::dispatchUiSoundByState_030b2944);
BOTW_EXPORT(0x030cad14, &uking::ui::queryCurrentCalendarTime_030cad14);
BOTW_EXPORT(0x02b05d90, &uking::ui::updateTimerCountdown_02b05d90);
BOTW_EXPORT(0x02b782f4, &uking::ui::createActorEventEffect_02b782f4);
BOTW_EXPORT(0x02c28654, &uking::ui::initActorSubMgr_02c28654);
BOTW_EXPORT(0x02c2bd70, &uking::ui::isPlayerNearTarget_02c2bd70);
BOTW_EXPORT(0x02d92184, &uking::ui::calcScaledActorStat_02d92184);

} // namespace uking::ui
