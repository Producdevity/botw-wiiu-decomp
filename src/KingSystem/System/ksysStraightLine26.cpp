#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace {

struct [[maybe_unused]] GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};

struct [[maybe_unused]] GuestVaList {
    u8 gpr;
    u8 fpr;
    std::array<u8, 2> pad;
    botw::be<u32> overflowArgArea;
    botw::be<u32> regSaveArea;
};

struct [[maybe_unused]] GuestRegSaveArea {
    std::array<botw::be<u32>, 8> gprs;
    std::array<botw::be<f64>, 8> fprs;
};

[[maybe_unused]] constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
[[maybe_unused]] constexpr u32 kOSTlsGetValueAddr = 0x04005288u;
[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;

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
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writePtr(u8* p, const u8* v) {
    *reinterpret_cast<botw::gptr<const u8>*>(p) = v;
}

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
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

[[maybe_unused]] inline u8* allocFromMemoryRouter(u32 allocSize) {
    u8* slot = callPtr(kOSTlsGetValueAddr, guestPtr(0x1045cc14u));
    u8* router = readPtr(slot);
    u8* heap = readPtr(router + 0x2cu);
    return callPtr(readGuestU32(readU32(heap) + 0x14u), heap, allocSize);
}

[[maybe_unused]] inline u8* resolveIndexedDispatchTarget(u8* self, u32 key, u32 subKey,
                                                         u32* outSubArg) {
    botw::GuestLocal<botw::be<u32>> idxBuf{};
    if (callS32(0x039466a8u, self, idxBuf.ptr(), key, subKey) == 0) {
        return nullptr;
    }
    const u32 idx = static_cast<u32>(*idxBuf.ptr());
    u8* arr = readPtr(self + 0x08u);
    if (idx < readU32(self + 0x04u)) {
        arr += idx * 4u;
    }
    u8* entry = readPtr(arr);
    *outSubArg = callU32(0x0394670cu, self, subKey);
    return entry;
}

[[maybe_unused]] inline void eraseTreeNodeCommon(u8* tree, u32 key, u32 initIterAFn,
                                                 u32 initIterBFn, u32 ptrAAddr0, u32 ptrAAddr1,
                                                 u32 ptrBAddr0, u32 ptrBAddr1) {
    botw::GuestLocal<std::array<botw::be<u32>, 2>> pairA{};
    (*pairA.ptr())[0] = readGuestU32(ptrAAddr0);
    (*pairA.ptr())[1] = readGuestU32(ptrAAddr1);
    botw::GuestLocal<std::array<u8, 16>> iterA{};
    callVoid(initIterAFn, iterA.ptr(), tree, pairA.ptr());

    botw::GuestLocal<std::array<botw::be<u32>, 2>> pairB{};
    (*pairB.ptr())[0] = readGuestU32(ptrBAddr0);
    (*pairB.ptr())[1] = readGuestU32(ptrBAddr1);
    botw::GuestLocal<std::array<u8, 16>> iterB{};
    callVoid(initIterBFn, iterB.ptr(), tree, pairB.ptr());

    u8* node = callPtr(0x02c4dd38u, tree, readPtr(tree), key);
    if (node != nullptr) {
        callVoid(readGuestU32(readU32(iterA.ptr()->data()) + 0x0cu), iterA.ptr(),
                 readPtr(node + 0x18u), 0u);
        u8* nextRoot = callPtr(0x02c4e0c4u, tree, readPtr(tree), key);
        writePtr(tree, nextRoot);
        if (nextRoot != nullptr) {
            writeU32(nextRoot + 0x08u, 1u);
        }
    }
}

[[maybe_unused]] inline u8* loadSectionResourceHelper(u8* handleBuf, u8* strBuf, u8* entryMgr,
                                                      u32 subOffset, u32 strAddr, u32 pathAddr) {
    callVoid(0x037e5bfcu, handleBuf);
    botw::GuestLocal<GuestSafeString> str{};
    str.ptr()->cstr = strAddr;
    str.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x030b0cb8u, strBuf, str.ptr());
    writeU8(strBuf + 0x11u, 0u);
    botw::GuestLocal<std::array<u8, 140>> pathBuf{};
    callVoid(0x0343f1d0u, pathBuf.ptr(), guestPtr(pathAddr));
    u8* res = callPtr(0x037e6210u, entryMgr + subOffset, pathBuf.ptr(), handleBuf, 0u);
    if (readGuestU32(0x10485eecu) == 0u) {
        writeGuestU32(0x10485eecu, 1u);
        writeGuestU32(0x104868ecu, 0x102c5b24u);
    }
    if (res == nullptr || callS32(readGuestU32(readU32(res) + 0x0cu), res) == 0) {
        res = nullptr;
    }
    return res;
}

} // namespace

namespace ksys {

void formatAndReportDebug_038a68d4(const u8* fmt, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    botw::GuestLocal<GuestRegSaveArea> regSave{};
    (*regSave.ptr()).gprs[0] = toGuestAddr(fmt);
    (*regSave.ptr()).gprs[1] = a1;
    (*regSave.ptr()).gprs[2] = a2;
    (*regSave.ptr()).gprs[3] = a3;
    (*regSave.ptr()).gprs[4] = a4;
    (*regSave.ptr()).gprs[5] = a5;
    (*regSave.ptr()).gprs[6] = a6;
    (*regSave.ptr()).gprs[7] = a7;
    (*regSave.ptr()).fprs[0] = f1;
    (*regSave.ptr()).fprs[1] = f2;
    (*regSave.ptr()).fprs[2] = f3;
    (*regSave.ptr()).fprs[3] = f4;
    (*regSave.ptr()).fprs[4] = f5;
    (*regSave.ptr()).fprs[5] = f6;
    (*regSave.ptr()).fprs[6] = f7;
    (*regSave.ptr()).fprs[7] = f8;

    botw::GuestLocal<std::array<botw::be<u32>, 8>> overflowArea{};
    botw::GuestLocal<GuestVaList> vaList{};
    vaList.ptr()->gpr = 1u;
    vaList.ptr()->fpr = 0u;
    vaList.ptr()->pad = {0u, 0u};
    vaList.ptr()->overflowArgArea = toGuestAddr(overflowArea.ptr());
    vaList.ptr()->regSaveArea = toGuestAddr(regSave.ptr());

    botw::GuestLocal<std::array<u8, 0x40cu>> msgBuf{};
    callVoid(0x038a7dd0u, msgBuf.ptr(), guestPtr(0x10330319u));
    callVoid(0x030b0df8u, msgBuf.ptr(), fmt, vaList.ptr());
    u8* reporter = readPtr(readPtr(readGuestPtr(0x1046f428u) + 0x1fcu) + 0xa4u);
    if (reporter != nullptr) {
        callVoid(readGuestU32(readU32(msgBuf.ptr()->data() + 0x04u) + 0x1cu), msgBuf.ptr());
        callVoid(0x033c2fc4u, reporter, readPtr(msgBuf.ptr()->data()));
    }
}

u8* createTaskEntry_0371fa20(u8* mgr, u32 a1, u32 a2, const u8* pathBuf, u32 a4, u32 a5) {
    u8* entry = callPtr(0x0371e6d8u, mgr, a1, pathBuf);
    if (readU8(pathBuf) != 0u) {
        callVoid(0x037433a4u, entry);
        callVoid(0x03743bb0u, entry, readU32(mgr + 0xacu), 0u, 0x1du);
        writeU32(entry + 0x64u, 0u);
        botw::GuestLocal<GuestSafeString> strA{};
        strA.ptr()->cstr = 0x1030d664u;
        strA.ptr()->vtbl = kSafeStringVtblAddr;
        botw::GuestLocal<GuestSafeString> strB{};
        strB.ptr()->cstr = 0x1030d660u;
        strB.ptr()->vtbl = kSafeStringVtblAddr;
        callVoid(readGuestU32(readU32(entry + 0x0cu) + 0x1cu), entry + 0x08u);
        botw::GuestLocal<GuestSafeString> strC{};
        strC.ptr()->cstr = readU32(entry + 0x08u);
        strC.ptr()->vtbl = kSafeStringVtblAddr;
        callVoid(0x0373a7d0u, mgr, entry, 0u, strA.ptr(), strB.ptr(), strC.ptr(), a2, a4, a5);
    }
    return entry;
}

void refreshResourceEntry_0387db98(u8* self) {
    callVoid(0x030bb668u, self + 0x34u);
    if (readU8(self + 0x24u) != 0u) {
        writeU8(self + 0x24u, 0u);
        callVoid(0x0383f67cu, self);
        botw::GuestLocal<std::array<botw::be<u32>, 2>> outArr{};
        callVoid(0x03780028u, readGuestPtr(0x1047c210u), self + 0x28u, 0u, outArr.ptr(), 0u, 0u, 0u,
                 1u);
        botw::GuestLocal<std::array<botw::be<u32>, 3>> vec{};
        (*vec.ptr())[0] = readU32(self + 0x28u);
        (*vec.ptr())[1] = static_cast<u32>((*outArr.ptr())[0]);
        (*vec.ptr())[2] = readU32(self + 0x30u);
        callVoid(readGuestU32(readU32(self + 0x70u) + 0x1cu), self, vec.ptr());
        writeU32(self + 0x10u, static_cast<u32>((*vec.ptr())[0]));
        writeU32(self + 0x18u, static_cast<u32>((*vec.ptr())[2]));
        writeU32(self + 0x14u, static_cast<u32>((*vec.ptr())[1]));
        writeU8(self + 0x1cu, 1u);
    }
    callVoid(0x030bb69cu, self + 0x34u);
}

void dispatchEffectPos_034b36a4(const u8* self, u32 param) {
    botw::GuestLocal<std::array<u8, 0x24u>> ctxBuf{};
    u8* ctx = ctxBuf.ptr()->data();
    writeU32(ctx + 0x00u, readGuestU32(0x10549dd0u));
    writeU32(ctx + 0x04u, readGuestU32(0x10549dd4u));
    writeU32(ctx + 0x08u, readGuestU32(0x10549dd8u));
    writeU32(ctx + 0x0cu, readGuestU32(0x102cbd00u));
    writeU32(ctx + 0x10u, 0u);
    callVoid(readGuestU32(readGuestU32(0x10549ff0u) + 0x1cu), guestPtr(0x10549fecu));
    writeU32(ctx + 0x00u, readU32(self + 0x10u));
    writeU32(ctx + 0x04u, readU32(self + 0x14u));
    writeU32(ctx + 0x08u, readU32(self + 0x18u));
    writeU32(ctx + 0x0cu, readU32(self + 0x04u));
    writeU32(ctx + 0x10u, 0u);
    writeU32(ctx + 0x14u, readGuestU32(0x10549fecu));
    writeU32(ctx + 0x18u, 0u);
    writeU32(ctx + 0x1cu, 0u);
    writeU8(ctx + 0x20u, 0u);
    u8* res = callPtr(0x034b3510u, ctx, param);
    callVoid(0x034b3350u, res, self + 0x1cu);
}

u32 registerResourceNode_0352749c(u8* self, u32 key, u32 arg) {
    u8* lock = self + 0x14u;
    callVoid(0x030bb668u, lock);
    u8* found = callPtr(0x0352725cu, self, key);
    if (found == nullptr) {
        u8* node = callPtr(0x0351a7d8u, key, arg);
        if (node == nullptr) {
            callVoid(0x030bb69cu, lock);
            return 0u;
        }
        callVoid(readGuestU32(readU32(node) + 0x44u), node);
        writeU32(node + 0x130u, 1u);
        callVoid(0x0308e7e8u, self + 0x04u, node + readS32(self + 0x10u));
        writeU32(self + 0x0cu, readU32(self + 0x0cu) + 1u);
    } else {
        writeU32(found + 0x130u, readU32(found + 0x130u) + 1u);
    }
    callVoid(0x030bb69cu, lock);
    return 1u;
}

void recordGridSample_035cff64(u8* self, const u8* pos) {
    const s32 mode = callS32(readGuestU32(readU32(self + 0x20u) + 0xe4u), self);
    const f32 x = readF32(pos);
    const f32 z = readF32(pos + 0x08u);
    const s32 cellX = callS32(0x035c9ba8u, x);
    const s32 cellZ = callS32(0x035c9c2cu, z);
    const s32 subIdx = callS32(0x035c9cb0u, x, z);
    const s32 bucket = (mode * 8 + cellZ) * 10 + cellX;
    const u32 bucketOff = static_cast<u32>(bucket) * 4u;
    const u32 nextCount = readGuestU32(0x104733e4u + bucketOff) + 1u;
    writeGuestU32(0x104733e4u + bucketOff, nextCount);
    if (nextCount <= readGuestU32(0x102ebbb8u + bucketOff)) {
        const u32 subOff = static_cast<u32>(bucket * 16 + subIdx) * 4u;
        writeGuestU32(0x10473664u + subOff, readGuestU32(0x10473664u + subOff) + 1u);
    }
}

void dispatchWorldPosEvent_0366af7c(u8* self, const u8* pos) {
    callVoid(0x0366ae0cu, self);
    botw::GuestLocal<std::array<u8, 0x20u>> pktBuf{};
    u8* pkt = pktBuf.ptr()->data();
    writeU32(pkt + 0x00u, readGuestU32(0x10559dd0u));
    writeU32(pkt + 0x04u, readGuestU32(0x10559dd4u));
    writeU32(pkt + 0x08u, readGuestU32(0x10559dd8u));
    writeU8(pkt + 0x0cu, 1u);
    writeU32(pkt + 0x00u, readU32(pos + 0x00u));
    writeU32(pkt + 0x04u, readU32(pos + 0x04u));
    writeU32(pkt + 0x08u, readU32(pos + 0x08u));
    writeU32(pkt + 0x10u, readU32(pkt + 0x00u));
    writeU32(pkt + 0x14u, readU32(pkt + 0x04u));
    writeU32(pkt + 0x18u, readU32(pkt + 0x08u));
    writeU32(pkt + 0x1cu, readU32(pkt + 0x0cu));
    callVoid(0x0393f310u, pkt + 0x10u);
    callVoid(0x0393f990u, pkt);
    u8* globalObj = readGuestPtr(0x1047be88u);
    u8* target = nullptr;
    if (readU32(globalObj + 0x45cu) > 8u) {
        target = readPtr(readPtr(globalObj + 0x464u) + 0x20u);
    }
    callVoid(readGuestU32(readU32(target + 0x08u) + 0x6cu), target, pos);
}

u32 lookupTableEntryB_034da690(u8* outA, u8* outB, u8* table, const u8* idPtr) {
    const s32 id = readS32(idPtr);
    if (id == -1) {
        writeU32(outA, 0u);
        writeU32(outB, 0u);
        return 1u;
    }
    botw::GuestLocal<std::array<u8, 512>> scratch{};
    u8* sub =
        callPtr(readGuestU32(readU32(table) + 0xb4u), table, static_cast<u32>(id), scratch.ptr());
    return callU32(0x034da75cu, outA, outB, sub, idPtr);
}

u32 openTaskResource_031498f0(u8* self, u32 arg) {
    botw::GuestLocal<std::array<u8, 8>> pathBuf{};
    writeU8(pathBuf.ptr()->data(), 0u);
    callVoid(readGuestU32(readU32(self + 0x08u) + 0x1cu), self + 0x04u);
    u8* entry = createTaskEntry_0371fa20(readGuestPtr(0x1047c184u), readU32(self + 0x04u), arg,
                                         pathBuf.ptr()->data(), toGuestAddr(self + 0x6a4u), 1u);
    writePtr(self + 0x6a8u, entry);
    if (entry == nullptr) {
        writeU16(self + 0x688u, 7u);
        return 0u;
    }
    writeU16(self + 0x688u, readU8(pathBuf.ptr()->data()) == 0u ? 5u : 2u);
    return 1u;
}

void submitTargetMsg_034a3000(u8* self, u32 msg) {
    callVoid(0x03c6fe5cu, msg, self + 0x58u);
    u8* owner = readPtr(self);
    if (callS32(0x03485c18u, owner) == 0) {
        botw::GuestLocal<std::array<u8, 68>> msgBuf{};
        callVoid(0x034a2a6cu, msgBuf.ptr(), msg);
        u8* sub = readPtr(owner + 0x5cu) + 0xe0u;
        callVoid(readGuestU32(readU32(sub) + 0x9cu), sub, msgBuf.ptr());
        return;
    }
    callVoid(0x0349ec2cu, self, 0x20u);
}

u8* constructWorkerA_034b9e58(u8* self, u32 a1, u32 a2) {
    if (self == nullptr) {
        self = allocFromMemoryRouter(0x270u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x037fc7a4u, self, 0u, a1, a2);
    writeU32(self + 0x08u, 0x102cc190u);
    writeU32(self + 0x0cu, 0x102cc1a8u);
    writeU32(self + 0x00u, 0x102cc0a8u);
    writeU32(self + 0x10u, 0x102cc1d0u);
    writeU32(self + 0x14u, 0x102cc1e8u);
    return self;
}

u8* constructWorkerB_034cfcd8(u8* self, u32 a1, u32 a2) {
    if (self == nullptr) {
        self = allocFromMemoryRouter(0x180u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x037fc7a4u, self, 1u, a1, a2);
    writeU32(self + 0x08u, 0x102cd164u);
    writeU32(self + 0x0cu, 0x102cd17cu);
    writeU32(self + 0x00u, 0x102cd07cu);
    writeU32(self + 0x10u, 0x102cd1a4u);
    writeU32(self + 0x14u, 0x102cd1bcu);
    return self;
}

u32 bindKeyedEntry_036015ac(u8* self, u32 key, u8* table, u8* nameStr) {
    botw::GuestLocal<std::array<u8, 8>> handleBuf{};
    callVoid(readGuestU32(readU32(nameStr + 0x04u) + 0x1cu), nameStr);
    callVoid(0x03a38ad0u, table, handleBuf.ptr(), readU32(nameStr));
    if (readU32(handleBuf.ptr()->data()) == 0u) {
        return 0u;
    }
    writeU32(self + 0x214u, key);
    callVoid(0x036005e4u, self + 0x1ccu, key, table, nameStr);
    callVoid(0x03601550u, self, key);
    return 1u;
}

u32 formatEntryName_0371e88c(const u8* self, u8* outStr, u8* dstEntry, u8* nameStr, u32 val) {
    if ((readU8(self + 0x20u) & 5u) != 0u) {
        return 0u;
    }
    callVoid(readGuestU32(readU32(nameStr + 0x04u) + 0x1cu), nameStr);
    callVoid(0x030b0e10u, outStr, guestPtr(0x1030d354u), readU32(nameStr));
    callVoid(0x030b0cb8u, dstEntry + 0x08u, nameStr);
    writeU32(dstEntry + 0x04u, val);
    writeU8(dstEntry + 0x00u, 1u);
    writeU8(dstEntry + 0x1cu, 0u);
    return 1u;
}

void updateEntityStatus_0328a11c(u8* self) {
    if (callS32(0x032893bcu, self) != 0) {
        u8* statusStr = callPtr(0x032895e4u, self);
        callVoid(0x030b0cb8u, self + 0x634u, statusStr);
        return;
    }
    if (callS32(0x03289108u, self) == 0) {
        callVoid(0x037a335cu, self);
    } else {
        callVoid(readGuestU32(readU32(self + 0xe8u) + 0x4a4u), self);
    }
    callVoid(0x0328966cu, self);
    callVoid(0x03289848u, self);
    callVoid(0x03289d7cu, self);
    callVoid(0x03289f1cu, self);
}

void insertOrIncRef_035122b0(u8* self, const u8* keyPtr, u32 val) {
    const u32 key = readU32(keyPtr);
    u8* lock = self + 0x20u;
    callVoid(0x030bb668u, lock);
    botw::GuestLocal<botw::be<u32>> lookupKey{};
    *lookupKey.ptr() = key;
    u8* existing = callPtr(0x03512088u, self, lookupKey.ptr());
    if (existing != nullptr) {
        writeU32(existing + 0x04u, readU32(existing + 0x04u) + 1u);
        callVoid(0x030bb69cu, lock);
        return;
    }
    botw::GuestLocal<std::array<botw::be<u32>, 3>> insertArgs{};
    (*insertArgs.ptr())[0] = key;
    (*insertArgs.ptr())[1] = 2u;
    (*insertArgs.ptr())[2] = val;
    u8* node = callPtr(0x035120e8u, self, insertArgs.ptr());
    callVoid(0x030bb69cu, lock);
    if (node != nullptr) {
        u8* target = readPtr(node);
        callVoid(readGuestU32(readU32(target) + 0x24u), target, val);
    }
}

u8* constructWorkerC_0396b534(u8* self, u32 a1, u32 a2) {
    if (self == nullptr) {
        self = allocFromMemoryRouter(0x48u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    botw::GuestLocal<std::array<u8, 4>> flagBuf{};
    writeU8(flagBuf.ptr()->data(), 0u);
    callVoid(0x04068f48u, self, a2, 0u, flagBuf.ptr());
    writeU32(self + 0x44u, a1);
    writeU32(self + 0x08u, 0x10346450u);
    writeU32(self + 0x00u, 0x103463f8u);
    writeU32(self + 0x10u, 0x10346490u);
    writeU32(self + 0x0cu, 0x10346470u);
    return self;
}

void transformAndFlag_03994fc8(u8* self, u8* outPair, const u8* params) {
    u8* flagsPtr = readPtr(params + 0x08u);
    writeU32(flagsPtr, readU32(flagsPtr) & 0x33ffffffu);
    u8* vecPtr = readPtr(params);
    botw::GuestLocal<std::array<u8, 64>> argsBuf{};
    u8* args = argsBuf.ptr()->data();
    u8* mat = args + 0x0cu;
    callVoid(0x03c6fe5cu, vecPtr, mat);
    writeU32(args + 0x00u, readU32(readPtr(outPair)));
    writePtr(args + 0x04u, mat);
    writeU32(args + 0x08u, readU32(params + 0x04u));
    callVoid(readGuestU32(readU32(self + 0xe8u) + 0x0cu), self + 0xe8u, args);
    callVoid(0x03c6fe5cu, mat, vecPtr);
    writeU32(outPair + 0x04u, readU32(args + 0x00u));
    writeU8(self + 0xc4u, readU8(self + 0xc4u) | 0x40u);
}

u8 checkFileExists_0324f078(u8* self, u32 arg) {
    u8* mgr = readGuestPtr(0x1046c86cu);
    if (mgr != nullptr) {
        callVoid(readGuestU32(readU32(self + 0x58u) + 0x1cu), self + 0x54u);
        botw::GuestLocal<GuestSafeString> str{};
        str.ptr()->cstr = readU32(self + 0x54u);
        str.ptr()->vtbl = kSafeStringVtblAddr;
        u8* device = callPtr(0x03098b7cu, mgr, str.ptr());
        if (device != nullptr) {
            botw::GuestLocal<std::array<u8, 4>> existsBuf{};
            writeU8(existsBuf.ptr()->data(), 0u);
            callVoid(0x03097234u, device, existsBuf.ptr(), arg);
            return readU8(existsBuf.ptr()->data());
        }
    }
    return 0u;
}

u32 allocHandleSlot_03877ed8(const u8* ownerPtr) {
    u8* owner = readPtr(ownerPtr);
    u8* heap = readPtr(readGuestPtr(0x1047e3f0u) + 0x28u);
    u8* slot = callPtr(readGuestU32(readU32(heap + 0x0cu) + 0x34u), heap, 0x1cu, 4u);
    const u32 defaultF32Bits = readGuestU32(0x1032acd8u);
    if (slot == nullptr) {
        botw::GuestLocal<std::array<u8, 140>> errBuf{};
        callVoid(0x03879500u, errBuf.ptr(), guestPtr(0x1032ad90u),
                 readPtr(readPtr(readPtr(owner + 0x74u) + 0x188u) + 0x0cu) + 0x10u);
        return 0u;
    }
    writeU32(slot + 0x08u, 0xffffffffu);
    writeU32(slot + 0x0cu, defaultF32Bits);
    writeU8(slot + 0x18u, 0u);
    writeU32(slot + 0x04u, 0xffffffffu);
    writeU32(slot + 0x00u, 0u);
    writePtr(owner + 0x3a8u, slot);
    return 1u;
}

u32 writeStreamTaggedU32_03250484(u8* self, u32 unused1, u8* reader, u32 unused2, u32 pos) {
    (void)unused1;
    (void)unused2;
    if (callS32(0x0325aaf4u, self, reader, pos) != 0) {
        const u32 nextPos = pos + 4u;
        if (nextPos + 4u < readU32(self + 0x924u)) {
            botw::GuestLocal<botw::be<u32>> valBuf{};
            *valBuf.ptr() = callU32(readGuestU32(readU32(reader) + 0x8cu), reader);
            callVoid(kOSBlockMoveAddr, readPtr(self + 0x920u) + nextPos, valBuf.ptr(), 4u, 0u);
            return 1u;
        }
    }
    return 0u;
}

u8* constructWorkerD_03454ba0(u8* self, u32 a1, u32 a2) {
    if (self == nullptr) {
        self = allocFromMemoryRouter(0x30u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x0415b620u, self);
    writeU32(self + 0x28u, a2);
    writeU32(self + 0x2cu, 0u);
    const u32 vB = readGuestU32(0x102c8130u);
    writeU8(self + 0x1cu, 0u);
    const u32 vA = readGuestU32(0x102c812cu);
    writeU32(self + 0x00u, 0x102c813cu);
    writeU32(self + 0x14u, vA);
    writeU32(self + 0x24u, a1);
    writeU32(self + 0x20u, vB);
    writeU32(self + 0x18u, vB);
    return self;
}

u32 resolveMappedString_0310e8cc(const u8* self, u8* table) {
    botw::GuestLocal<std::array<u8, 4>> keyBuf{};
    callVoid(0x0396d1f8u, keyBuf.ptr(), readU32(table + 0x04u));
    botw::GuestLocal<std::array<u8, 8>> valBuf{};
    callVoid(0x0396cf14u, valBuf.ptr());
    botw::GuestLocal<botw::be<u32>> outStr{};
    if (callS32(0x0396d364u, keyBuf.ptr(), valBuf.ptr(), readU32(self + 0x38u)) == 0 ||
        callS32(0x0396c300u, table, outStr.ptr(), valBuf.ptr()) == 0) {
        callVoid(readGuestU32(readGuestU32(0x10549ff0u) + 0x1cu), guestPtr(0x10549fecu));
        return readGuestU32(0x10549fecu);
    }
    return static_cast<u32>(*outStr.ptr());
}

u8* constructWorkerE_03457214(u8* self, u32 a1) {
    if (self == nullptr) {
        self = allocFromMemoryRouter(0x80u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x0415a160u, self, a1);
    writeU32(self + 0x08u, 0x102c83a4u);
    writeU32(self + 0x00u, 0x102c834cu);
    const u32 vB = readGuestU32(0x102c8324u);
    writeU32(self + 0x0cu, 0x102c83dcu);
    const u32 vA = readGuestU32(0x102c8320u);
    writeU32(self + 0x74u, vB);
    writeU32(self + 0x70u, vA);
    return self;
}

void initSubConfig_0353542c(u8* self, const u8* src) {
    callVoid(0x03548710u, self + 0x0cu, readU32(src + 0x08u), guestPtr(0x10555fb8u), 0u);
    u8* cfg = callPtr(0x03519568u);
    writeU32(self + 0x134u, readU32(cfg + 0x40u));
    u8* checker = readPtr(readGuestPtr(0x1047c390u) + 0x64u);
    if (checker != nullptr) {
        if (callS32(readGuestU32(readU32(checker) + 0x2cu), checker) != 0) {
            writeU8(self + 0x168u, readU8(self + 0x168u) | 2u);
            return;
        }
        writeU8(self + 0x168u, readU8(self + 0x168u) & 0xfdu);
    }
}

u32 lookupAndStoreHandle_0360b60c(u8* self, u32 unused, u8* keyStr) {
    (void)unused;
    u8* table = callPtr(0x03a37d9cu, readGuestPtr(0x1047e628u));
    if (table == nullptr) {
        return 1u;
    }
    botw::GuestLocal<std::array<u8, 12>> handleBuf{};
    callVoid(readGuestU32(readU32(keyStr + 0x04u) + 0x1cu), keyStr);
    callVoid(0x03a38ad0u, table, handleBuf.ptr(), readU32(keyStr));
    callVoid(0x03a38d9cu, self + 0x404u, handleBuf.ptr());
    return readU32(self + 0x404u) != 0u ? 0u : 2u;
}

u32 applyTuningParamsB_0312912c(u32 unused, u8* target, u8* paramObj, u8* vecArg, u32 flagArg) {
    (void)unused;
    if (readGuestU32(0x104871ecu) == 0u) {
        writeGuestU32(0x104871ecu, 1u);
        writeGuestU32(0x10492624u, 0x102841fcu);
    }
    if (target == nullptr || callS32(readGuestU32(readU32(target + 0x78u) + 0x0cu), target) == 0 ||
        target == nullptr) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 0x14u>> scratchBuf{};
    u8* scratch = scratchBuf.ptr()->data();
    const u32 defaultF32Bits = readGuestU32(0x10284280u);
    writeU32(scratch + 0x04u, defaultF32Bits);
    writeU32(scratch + 0x08u, defaultF32Bits);
    writeU32(scratch + 0x00u, defaultF32Bits);
    writeU32(scratch + 0x0cu, 0x1028437cu);
    writeU32(scratch + 0x10u, kSafeStringVtblAddr);
    callVoid(0x03421128u, paramObj, scratch + 0x00u, scratch + 0x0cu);
    callVoid(0x03c6fdb4u, vecArg, scratch + 0x00u, scratch + 0x00u);
    callVoid(0x0345a03cu, target, vecArg, flagArg, scratch + 0x00u);
    return 1u;
}

void loadResourceSectionB_03430f34(u8* self, u8* heap) {
    botw::GuestLocal<std::array<u8, 80>> handleBuf{};
    u8* handle = handleBuf.ptr()->data();
    u8* res =
        loadSectionResourceHelper(handle, handle + 0x08u, self, 0x54u, 0x102c5cbcu, 0x102c5c9cu);
    u8* mem = callPtr(0x0308e5a0u, 8u, heap, 4u);
    u8* sub = nullptr;
    if (mem != nullptr) {
        sub = callPtr(0x0396bdd8u, mem, readU32(res + 0x04u));
    }
    writePtr(self + 0x88u, sub);
    callVoid(0x037e5be8u, handle, 0u);
}

void loadResourceSectionC_03431054(u8* self, u8* heap) {
    botw::GuestLocal<std::array<u8, 80>> handleBuf{};
    u8* handle = handleBuf.ptr()->data();
    u8* res =
        loadSectionResourceHelper(handle, handle + 0x08u, self, 0x24u, 0x102c5cdcu, 0x102c5cccu);
    u8* mem = callPtr(0x0308e5a0u, 0x43c8u, heap, 4u);
    u8* sub = nullptr;
    if (mem != nullptr) {
        sub = callPtr(0x0343ffb0u, mem);
    }
    writePtr(self + 0x84u, sub);
    callVoid(0x03440318u, sub, readU32(res + 0x04u), heap);
    callVoid(0x037e5be8u, handle, 0u);
}

u32 parseAndCheckThreshold_03165b24(u8* outVal, u8* str) {
    botw::GuestLocal<std::array<u8, 20>> buf{};
    u8* base = buf.ptr()->data();
    writePtr(base + 0x00u, base + 0x0cu);
    writeU32(base + 0x08u, 4u);
    writeU32(base + 0x04u, 0x10263950u);
    callVoid(0x030b0fbcu, base);
    const u8 nul = readGuestU8(0x10263a00u);
    u8* dst = readPtr(base + 0x00u);
    writeU8(dst, nul);
    writeU32(base + 0x04u, 0x102892bcu);
    s32 copyLen = 3;
    callVoid(readGuestU32(readU32(str + 0x04u) + 0x1cu), str);
    u8* src = readPtr(str);
    if (dst != src) {
        const s32 cap = readS32(base + 0x08u);
        if (cap < 4) {
            copyLen = cap - 1;
        }
        callVoid(kOSBlockMoveAddr, dst, src, static_cast<u32>(copyLen), 0u);
        writeU8(dst + copyLen, nul);
    }
    botw::GuestLocal<botw::be<s32>> parsedVal{};
    if (callS32(0x030b3e18u, parsedVal.ptr(), base, 10u) == 0) {
        return 0u;
    }
    const s32 val = static_cast<s32>(*parsedVal.ptr());
    if (outVal != nullptr) {
        writeS32(outVal, val);
    }
    return val > 0x77 ? 1u : 0u;
}

void submitDebugOverlay_0329e2d8(u8* self) {
    if (readU32(self + 0x10u) == 0u || readU32(self + 0x04u) == 0u) {
        return;
    }
    if (callS32(readGuestU32(readU32(self + 0x08u) + 0x5cu), self) == 0) {
        return;
    }
    u8* entry = readPtr(self + 0x04u);
    u8* desc = readPtr(entry);
    const u32 idxA = readU32(desc + 0x1dcu) * 0x10u;
    botw::GuestLocal<std::array<u8, 32>> boxBuf{};
    u8* box = boxBuf.ptr()->data();
    writeU32(box + 0x10u, readGuestU32(0x1054ce60u + idxA));
    writeU32(box + 0x14u, readGuestU32(0x1054ce64u + idxA));
    writeU32(box + 0x18u, readGuestU32(0x1054ce68u + idxA));
    writeU32(box + 0x1cu, readGuestU32(0x1054ce6cu + idxA));

    const u32 idxB = readU32(desc + 0x1dcu) * 0x10u;
    writeU32(box + 0x00u, readGuestU32(0x1054cef0u + idxB));
    writeU32(box + 0x04u, readGuestU32(0x1054cef4u + idxB));
    writeU32(box + 0x08u, readGuestU32(0x1054cef8u + idxB));
    writeU32(box + 0x0cu, readGuestU32(0x1054cefcu + idxB));
    if (((readU16(entry + 0x08u) >> 8u) & 1u) != 0u) {
        writeU32(box + 0x0cu, readGuestU32(0x102a308cu));
    }
    callVoid(0x03490c8cu, readPtr(self + 0x10u), box + 0x10u, box + 0x00u, 1u);
}

void dispatchNodeInfo_034b5a0c(u32 unused, u8* nodeBase) {
    (void)unused;
    if (static_cast<s8>(readU8(nodeBase + 0x18u)) != 1) {
        return;
    }
    u8* node = nodeBase + static_cast<s32>(static_cast<s8>(readU8(nodeBase + 0x10u)));
    if (node == nullptr) {
        return;
    }
    u8* entry = readPtr(node + 0x0cu);
    if (entry == nullptr) {
        return;
    }
    botw::GuestLocal<std::array<u8, 44>> scratchBuf{};
    u8* scratch = scratchBuf.ptr()->data();
    writeU32(scratch + 0x18u, readGuestU32(0x10549dd0u));
    writeU32(scratch + 0x1cu, readGuestU32(0x10549dd4u));
    writeU32(scratch + 0x20u, readGuestU32(0x10549dd8u));
    const u32 emptyCstr = readGuestU32(0x10549fecu);
    writeU32(scratch + 0x08u, emptyCstr);
    writeU32(scratch + 0x0cu, kSafeStringVtblAddr);
    writeU32(scratch + 0x00u, emptyCstr);
    writeU32(scratch + 0x04u, kSafeStringVtblAddr);
    callVoid(0x0348957cu, entry, scratch + 0x18u);
    callVoid(0x03485b3cu, entry, scratch + 0x10u);
    callVoid(0x030b0cb8u, scratch + 0x08u, scratch + 0x10u);
    u8* cb = readPtr(entry + 0x60u);
    if (cb != nullptr) {
        u8* nameStr = callPtr(readGuestU32(readU32(cb) + 0x4cu), cb, entry);
        callVoid(0x030b0cb8u, scratch + 0x00u, nameStr);
    }
    callVoid(0x034a6b28u, readPtr(readGuestPtr(0x1047c3d8u) + 0xf4u), readU32(entry + 0x50u) & 1u,
             entry);
}

u32 allocAndInitSubObj_037a8a34(u8* self, u8* heap) {
    if (callS32(0x03743a58u, readPtr(self + 0x39cu), 0x0bu) != 0) {
        return 1u;
    }
    u8* mem = callPtr(0x0308e5a0u, 0xe0u, heap, 4u);
    if (mem == nullptr) {
        writeU32(self + 0x3a0u, 0u);
        return 0u;
    }
    u8* holder = readPtr(self + 0x39cu);
    callVoid(readGuestU32(readU32(holder + 0x0cu) + 0x1cu), holder + 0x08u);
    botw::GuestLocal<GuestSafeString> str{};
    str.ptr()->cstr = readU32(holder + 0x08u);
    str.ptr()->vtbl = kSafeStringVtblAddr;
    u8* subBase = readPtr(holder + 0x7cu);
    u8* nameArg = callPtr(0x03798bf0u, self);
    u8* subObj = callPtr(0x034bbe98u, mem, str.ptr(), nameArg, subBase + 0x240u, 1u);
    writePtr(self + 0x3a0u, subObj);
    return subObj != nullptr ? 1u : 0u;
}

void destroyCompositeObj_0315abdc(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x0cu, 0x10288404u);
    writeU32(self + 0x20u, 0x102883f4u);
    callVoid(0x0314c454u, self + 0x74u);
    callVoid(0x030ffe88u, self + 0x5cu);
    callVoid(0x037b92e4u, self + 0x44u);
    callVoid(0x03794b1cu, self + 0x2cu);
    u8* child = readPtr(self + 0xa8u);
    if (child != nullptr) {
        callVoid(readGuestU32(readU32(child + 0x04u) + 0x0cu), child, 3u);
    }
    callVoid(0x030eb73cu, self + 0xd8u, 2u);
    callVoid(0x030eb73cu, self + 0xd4u, 2u);
    callVoid(0x0314c5d0u, self + 0x74u, 2u);
    callVoid(0x03100004u, self + 0x5cu, 2u);
    callVoid(0x037b9460u, self + 0x44u, 2u);
    callVoid(0x03794c98u, self + 0x2cu, 2u);
    callVoid(0x037b7d90u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u32 writeStreamWord_0325d580(u8* self, u8* reader) {
    const u32 pos = readU32(self + 0x928u);
    const u32 cap = (readU8(self + 0x938u) == 0u) ? readU32(self + 0x924u) : readU32(self + 0x940u);
    if (pos + 4u >= cap) {
        return 0u;
    }
    botw::GuestLocal<botw::be<u32>> valBuf{};
    *valBuf.ptr() = callU32(readGuestU32(readU32(reader) + 0x14u), reader);
    u8* base = (readU8(self + 0x938u) == 0u) ? readPtr(self + 0x920u) : readPtr(self + 0x93cu);
    callVoid(kOSBlockMoveAddr, base + readU32(self + 0x928u), valBuf.ptr(), 4u, 0u);
    writeU32(self + 0x928u, readU32(self + 0x928u) + 4u);
    return 1u;
}

} // namespace ksys

BOTW_EXPORT(0x038a68d4, &ksys::formatAndReportDebug_038a68d4);
BOTW_EXPORT(0x0371fa20, &ksys::createTaskEntry_0371fa20);
BOTW_EXPORT(0x0387db98, &ksys::refreshResourceEntry_0387db98);
BOTW_EXPORT(0x034b36a4, &ksys::dispatchEffectPos_034b36a4);
BOTW_EXPORT(0x0352749c, &ksys::registerResourceNode_0352749c);
BOTW_EXPORT(0x035cff64, &ksys::recordGridSample_035cff64);
BOTW_EXPORT(0x0366af7c, &ksys::dispatchWorldPosEvent_0366af7c);
BOTW_EXPORT(0x034da690, &ksys::lookupTableEntryB_034da690);
BOTW_EXPORT(0x031498f0, &ksys::openTaskResource_031498f0);
BOTW_EXPORT(0x034a3000, &ksys::submitTargetMsg_034a3000);
BOTW_EXPORT(0x034b9e58, &ksys::constructWorkerA_034b9e58);
BOTW_EXPORT(0x034cfcd8, &ksys::constructWorkerB_034cfcd8);
BOTW_EXPORT(0x036015ac, &ksys::bindKeyedEntry_036015ac);
BOTW_EXPORT(0x0371e88c, &ksys::formatEntryName_0371e88c);
BOTW_EXPORT(0x0328a11c, &ksys::updateEntityStatus_0328a11c);
BOTW_EXPORT(0x035122b0, &ksys::insertOrIncRef_035122b0);
BOTW_EXPORT(0x0396b534, &ksys::constructWorkerC_0396b534);
BOTW_EXPORT(0x03994fc8, &ksys::transformAndFlag_03994fc8);
BOTW_EXPORT(0x0324f078, &ksys::checkFileExists_0324f078);
BOTW_EXPORT(0x03877ed8, &ksys::allocHandleSlot_03877ed8);
BOTW_EXPORT(0x03250484, &ksys::writeStreamTaggedU32_03250484);
BOTW_EXPORT(0x03454ba0, &ksys::constructWorkerD_03454ba0);
BOTW_EXPORT(0x0310e8cc, &ksys::resolveMappedString_0310e8cc);
BOTW_EXPORT(0x03457214, &ksys::constructWorkerE_03457214);
BOTW_EXPORT(0x0353542c, &ksys::initSubConfig_0353542c);
BOTW_EXPORT(0x0360b60c, &ksys::lookupAndStoreHandle_0360b60c);
BOTW_EXPORT(0x0312912c, &ksys::applyTuningParamsB_0312912c);
BOTW_EXPORT(0x03430f34, &ksys::loadResourceSectionB_03430f34);
BOTW_EXPORT(0x03431054, &ksys::loadResourceSectionC_03431054);
BOTW_EXPORT(0x03165b24, &ksys::parseAndCheckThreshold_03165b24);
BOTW_EXPORT(0x0329e2d8, &ksys::submitDebugOverlay_0329e2d8);
BOTW_EXPORT(0x034b5a0c, &ksys::dispatchNodeInfo_034b5a0c);
BOTW_EXPORT(0x037a8a34, &ksys::allocAndInitSubObj_037a8a34);
BOTW_EXPORT(0x0315abdc, &ksys::destroyCompositeObj_0315abdc);
BOTW_EXPORT(0x0325d580, &ksys::writeStreamWord_0325d580);
