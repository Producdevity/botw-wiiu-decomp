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

struct GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};

[[maybe_unused]] constexpr u32 kGX2CallDisplayListAddr = 0x04004590u;
[[maybe_unused]] constexpr u32 kGX2DrawIndexedExAddr = 0x040045e8u;
[[maybe_unused]] constexpr u32 kAXSetVoiceLpfAddr = 0x04004ae8u;
[[maybe_unused]] constexpr u32 kAXSetVoiceLpfCoefsAddr = 0x04004af0u;
[[maybe_unused]] constexpr u32 kMEMAllocFromAllocatorAddr = 0x04004f60u;
[[maybe_unused]] constexpr u32 kMEMFreeToAllocatorAddr = 0x04004f98u;
[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*botw::guest_to_host<botw::be<u16>>(addr));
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

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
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

[[maybe_unused]] inline void writeGuestPtr(u32 addr, const u8* val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = botw::host_to_guest(val);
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

[[maybe_unused]] inline u64 readU64(const u8* p) {
    return static_cast<u64>(*reinterpret_cast<const botw::be<u64>*>(p));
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

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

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

template <typename... Args> [[maybe_unused]] inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ull;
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

template <typename... Args> [[maybe_unused]] inline void tailCallVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

[[maybe_unused]] inline f64 s32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val ^ 0x80000000u);
    return std::bit_cast<f64>(bits) - bias;
}

[[maybe_unused]] inline s32 ppcFctiwz(f64 val) {
    if (std::isnan(val)) {
        return static_cast<s32>(0x80000000u);
    }
    if (val >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (val <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline u8* popFreeEntryHelper(u8* self) {
    callVoid(0x030bb668u, self);
    const s32 count = readS32(self + 0x44u);
    if (count < 1) {
        callVoid(0x030bb69cu, self);
        return nullptr;
    }
    const s32 nextCount = count - 1;
    writeS32(self + 0x44u, nextCount);
    u8* entry = readPtr(readPtr(self + 0x4cu) + static_cast<u32>(nextCount) * 4u);
    if (entry != nullptr) {
        const u32 used = readU32(self + 0x50u);
        const u32 cap = readU32(self + 0x54u);
        if (static_cast<s32>(used) < static_cast<s32>(cap)) {
            writePtr(readPtr(self + 0x58u) + used * 4u, entry);
            writeU32(self + 0x50u, readU32(self + 0x50u) + 1u);
        }
    }
    callVoid(0x030bb69cu, self);
    return entry;
}

[[maybe_unused]] inline void dispatchRectMajorHelper(const u8* self, u8* ctx, u32 x0, u32 x1,
                                                     u32 y0, u32 y1, u32 extra) {
    const u32 flagBit = readU32(self + 0x1cu) & 1u;
    const u32 mode = (flagBit != 0u) ? 0xcu : 0u;
    const u32 flagBool = (flagBit != 0u) ? 1u : 0u;
    if ((y1 - y0) < (x1 - x0)) {
        callVoid(0x03928ae4u, ctx, y0, y1, x0, x1, 0u, extra, mode, flagBool);
        return;
    }
    callVoid(0x03928ae4u, ctx, x0, x1, y0, y1, 1u, extra, mode, flagBool);
}

[[maybe_unused]] inline u32 queryHandleValueHelper(const u8* key, u32 lookupAddr) {
    u8* mgr = readGuestPtr(0x1046ce48u);
    if (key == nullptr || mgr == nullptr) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 12>> handle{};
    if (callU32(lookupAddr, mgr, handle.ptr()->data()) == 0u) {
        callVoid(0x031f9d70u, handle.ptr()->data(), 2u);
        return 0u;
    }
    const u32 result = callU32(0x030dffacu, handle.ptr()->data(), key);
    callVoid(0x031f9d70u, handle.ptr()->data(), 2u);
    return result;
}

[[maybe_unused]] inline void handleChannelResultHelper(u32 chanId, s32 status, u32 okState,
                                                       u32 abortState) {
    u8* mgr = callPtr(0x03c1ca68u);
    u8* slot = callPtr(0x03c1c9d4u, mgr, chanId);
    if (status == 0) {
        writeU32(slot + 0x08u, okState);
        callVoid(0x03c1cab4u, slot, chanId, 0u);
    } else if (status == -2) {
        writeU8(slot + 0x05u, 0u);
        writeU32(slot + 0x10u, abortState);
        return;
    } else {
        writeU32(slot + 0x08u, 0u);
        callVoid(0x03c1cab4u, slot, chanId, static_cast<u32>(status));
    }
    writeU8(slot + 0x05u, 0u);
}

} // namespace

namespace ksys {

void getItemInfo_0377dc7c(const u8* self, u8* outInfo, u32 catIdx, u32 itemIdx) {
    if (readS32(self + 0x4d8u) < 1) {
        botw::GuestLocal<GuestSafeString> emptyStr{};
        emptyStr.ptr()->cstr = 0x103187e0u;
        emptyStr.ptr()->vtbl = kSafeStringVtblAddr;
        callVoid(0x030b0cb8u, outInfo, emptyStr.ptr());
        writeU32(outInfo + 0x08u, 0u);
        writeU8(outInfo + 0x0cu, 1u);
        return;
    }
    u8* cat = readPtr(self + 0x4dcu);
    if (catIdx < readU32(self + 0x4d8u)) {
        cat += catIdx * 0x9cu;
    }
    u8* item = readPtr(cat + 0x50u);
    if (itemIdx < readU32(cat + 0x4cu)) {
        item += itemIdx * 0x50u;
    }
    callVoid(0x030b0cb8u, outInfo, item + 0x0cu);
    writeU32(outInfo + 0x08u, readU32(item + 0x20u));
    writeU8(outInfo + 0x0cu, readU8(item + 0x30u));
}

u32 tryLockThreeMutexes_03845230(u8* self) {
    if (callU32(0x030bb670u, self + 0x17cu) == 0u) {
        return 0u;
    }
    if (callU32(0x030bb670u, self + 0x104u) == 0u) {
        callVoid(0x030bb69cu, self + 0x17cu);
        return 0u;
    }
    if (callU32(0x030bb670u, self + 0x140u) == 0u) {
        callVoid(0x030bb69cu, self + 0x104u);
        callVoid(0x030bb69cu, self + 0x17cu);
        return 0u;
    }
    return 1u;
}

void dispatchRectMajorA_03928508(const u8* self, u8* ctx, u32 x0, u32 x1, u32 y0, u32 y1,
                                 u32 extra) {
    dispatchRectMajorHelper(self, ctx, x0, x1, y0, y1, extra);
}

void dispatchRectMajorB_039292cc(const u8* self, u8* ctx, u32 x0, u32 x1, u32 y0, u32 y1,
                                 u32 extra) {
    dispatchRectMajorHelper(self, ctx, x0, x1, y0, y1, extra);
}

void ensureNodeInserted_0336f8ac(u8* mgr, u8* node, u8* val_2, u8* val_3) {
    botw::GuestLocal<std::array<u8, 8>> outBuf{};
    u8* outPtr = outBuf.ptr()->data();
    if (readU32(node + 0x8cu) != 0u || readU32(node + 0x90u) != 0u) {
        callVoid(0x0336f800u, mgr, node, outPtr, val_3);
        u8* found = readPtr(outPtr);
        if (found != nullptr && readU32(found + 0x0cu) == readU32(outPtr + 0x04u)) {
            return;
        }
    }
    callVoid(0x0336f6dcu, mgr, val_2, node, outPtr, val_3);
}

u32 queryHandleValueA_0339bd88(const u8* key) { return queryHandleValueHelper(key, 0x03172584u); }

u32 queryHandleValueB_0339be40(const u8* key) { return queryHandleValueHelper(key, 0x03172cc0u); }

void flushTraceEntry_0355f7e4(u8* self) {
    u8* holder = readPtr(self + 0x30u);
    if (holder != nullptr) {
        u8* entry = readPtr(holder);
        if (entry != nullptr && readU32(entry + 0x0cu) == readU32(holder + 0x04u)) {
            u8* logger = readPtr(entry + 0x10u);
            callVoid(0x03b9f470u, logger, guestPtr(0x102e2bc8u), readU32(readPtr(entry + 0x14u)));
            u8* curEntry = readPtr(holder);
            callVoid(0x03ba12a8u, logger, curEntry, guestPtr(0x102e2bc8u),
                     readU32(readPtr(curEntry + 0x14u)));
            callVoid(0x03b95ad8u, readPtr(holder), 0x1eu);
        }
    }
    writeU8(self + 0x34u, 0u);
}

void stepEaseCurve_0370bf1c(u8* self, f64 dt) {
    const f32 one = readGuestF32(0x1030ad00u);
    if (!(readF32(self + 0x0cu) < one)) {
        return;
    }
    const f32 rate = readF32(self + 0x08u);
    const f32 cur = readF32(self + 0x00u);
    f32 next = static_cast<f32>(std::fma(static_cast<f64>(rate), dt, static_cast<f64>(cur)));
    writeF32(self + 0x00u, next);
    if (!(next < one)) {
        tailCallVoid(0x0370be80u, self);
        return;
    }
    if (readU8(self + 0x11u) == 0u) {
        const f32 half = readGuestF32(0x1030ad0cu);
        if (next < half) {
            const f32 dbl = next + next;
            next = (dbl * dbl) * half;
        } else {
            const f32 rem = one - next;
            const f32 dbl = rem + rem;
            next = static_cast<f32>(-std::fma(static_cast<f64>(dbl * dbl), static_cast<f64>(half),
                                              -static_cast<f64>(one)));
        }
    }
    const f32 prev = readF32(self + 0x04u);
    const f32 ratio = (one - next) / (one - prev);
    writeU8(self + 0x10u, 1u);
    writeF32(self + 0x04u, next);
    writeF32(self + 0x0cu, one - ratio);
}

void destroyDerivedActorSub_03771cd4(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x18cu, 0x10316b90u);
    writeU32(self + 0x220u, 0x10316bb0u);
    writeU32(self + 0x238u, 0x10316ba0u);
    writeU32(self + 0x18cu, 0x10316a60u);
    writeU32(self + 0x238u, 0x10316a70u);
    writeU32(self + 0x220u, 0x10316a80u);
    callVoid(0x037e58bcu, self + 0x220u, 0u);
    writeU32(self + 0x18cu, 0x1030e39cu);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u8* createResourceTask_037da3b0(u8* self, u32 a1, u32 a2, u32 a3, u32 a4) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x110u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    botw::GuestLocal<GuestSafeString> nameStr{};
    nameStr.ptr()->cstr = 0x1031e078u;
    nameStr.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x030df8c0u, self, a1, a2, a3, a4, nameStr.ptr());
    writeU32(self + 0x0cu, 0x1031e080u);
    u8* flagPtr = self + 0x108u;
    if (toGuestAddr(flagPtr) == 0u) {
        flagPtr = callPtr(0x0308e578u, 1u);
    }
    if (flagPtr != nullptr) {
        writeU8(flagPtr, 1u);
    }
    writeU32(self + 0x10cu, 0xffffffffu);
    return self;
}

void drawRenderCmd_03973780(const u8* cmd, u8* ctx, u8* fallbackArg, u32 subState,
                            u32 useDisplayList) {
    u16 flags = readU16(cmd + 0x04u);
    const u32 hiBits = static_cast<u32>(flags & 0xc000u) >> 14u;
    if (readU8(ctx + 0x0du) != hiBits || readU8(ctx + 0x0eu) != subState) {
        callVoid(0x03a4d630u, ctx, hiBits, subState);
        flags = readU16(cmd + 0x04u);
    }
    const u32 count = static_cast<u32>(flags) & 0x3fffu;
    if (count == 0u || useDisplayList == 0u) {
        callVoid(0x03c09ce4u, fallbackArg);
        return;
    }
    callVoid(kGX2CallDisplayListAddr, readPtr(cmd), count);
}

u32 dispatchDualTarget_032052b0(const u8* self, u32 a1, u32 a2, u32 a3, u32 a4) {
    if (readU8(self + 0x0au) != 0u) {
        return 0u;
    }
    const u32 res =
        callU32(0x032163ccu, readPtr(readPtr(self + 0x00u)), a1, a2, readU8(self + 0x08u), a3, a4);
    if (res != 0u && readU8(self + 0x09u) != 0u) {
        callVoid(0x032163ccu, readPtr(readPtr(self + 0x04u)), a1, a2, readU8(self + 0x08u), a3, a4);
    }
    return res;
}

u8* getOrCreateSingletonB_032bc91c(u8* heap) {
    u8* inst = readGuestPtr(0x1046d6c8u);
    if (inst == nullptr) {
        u8* mem = callPtr(0x0308e5b4u, 0x2cu, heap, 4u);
        const u32 subAddr = toGuestAddr(mem) + 0x1cu;
        if (subAddr != 0u) {
            callVoid(0x030a59d4u, mem + 0x1cu, heap, 3u);
            writeU32(mem + 0x28u, 0x102a6cd0u);
        }
        writeGuestU32(0x1046d6ccu, subAddr);
        if (mem != nullptr) {
            callVoid(0x032bd74cu, mem);
            writeU32(mem + 0x18u, 0x102a6abcu);
        }
        writeGuestPtr(0x1046d6c8u, mem);
        inst = mem;
    }
    return inst;
}

u32 checkDistanceThreshold_03335ab8(const u8* self, const u8* pos, u32 unused2, u32 unused3,
                                    const u8* info) {
    (void)unused2;
    (void)unused3;
    const u32 ok = callU32(0x03487148u, readPtr(info + 0x94u));
    if (ok == 0u || ((readU32(info + 0x58u) >> 15u) & 0x1fu) == 1u ||
        ((readU32(info + 0x58u) >> 15u) & 0x1fu) == 8u) {
        if (readF32(pos + 0x04u) > readF32(self + 0x24cu) * readGuestF32(0x102b2e00u)) {
            return 0u;
        }
    }
    return 1u;
}

void setMappedEventName_0351c434(u8* self, const u8* evt) {
    const u32 code = readU32(evt);
    if (code > 0x1au && code < 0x1fu) {
        const u8 mapped = readGuestU8(0x102d609du + code);
        botw::GuestLocal<GuestSafeString> nameStr{};
        nameStr.ptr()->cstr = readGuestU32(0x10470000u + static_cast<u32>(mapped) * 4u);
        nameStr.ptr()->vtbl = kSafeStringVtblAddr;
        callVoid(0x03548710u, self + 0x0cu, readPtr(evt + 0x08u), nameStr.ptr(), 0u);
        writeU32(self + 0x140u, static_cast<u32>(mapped));
    }
}

u8* popPoolNode_03572d34(u8* self) {
    if (readS32(self + 0x5cu) < readS32(self + 0x68u)) {
        u8* node = readPtr(self + 0x60u);
        if (node == nullptr) {
            callVoid(0x0308e7e8u, self + 0x54u, 0x54u);
            writeS32(self + 0x5cu, readS32(self + 0x5cu) + 1);
            return nullptr;
        }
        writePtr(self + 0x60u, readPtr(node));
        callVoid(0x03572f28u, node);
        writeU32(node + 0x58u, 0u);
        writeU32(node + 0x54u, 0u);
        callVoid(0x0308e7e8u, self + 0x54u, node + 0x54u);
        writeS32(self + 0x5cu, readS32(self + 0x5cu) + 1);
        return node;
    }
    return nullptr;
}

void destroySingletonC_035f8f94(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x0cu, 0x102f6b48u);
    if (self == readGuestPtr(0x1047b050u)) {
        writeGuestU32(0x1047b050u, 0u);
        u8* sub = readGuestPtr(0x1047b04cu);
        if (sub != nullptr) {
            writeU32(sub, 0x102f68a0u);
            callVoid(0x030bb614u, sub + 0x70u, 2u);
        }
        writeGuestU32(0x1047b04cu, 0u);
    }
    callVoid(0x030a5ab4u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void destroyAudioSubSys_03621dc8(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    if (toGuestAddr(self) + 0x688u != 0u) {
        callVoid(0x0420cd64u, self + 0x694u, 1u, 0x10u, 0x03621b2cu, 0u, 0u);
        callVoid(0x03625fe0u, self + 0x688u, 0u);
    }
    callVoid(0x037d6a30u, self + 0x65cu, 2u);
    callVoid(0x0420cd64u, self + 0x14u, 8u, 0x2cu, 0x03621db4u, 0u, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void cancelOrQueueLoad_037e6fc0(u8* self) {
    if (callU32(0x037e5f50u, self) == 0u) {
        return;
    }
    writeU8(self, static_cast<u8>((readU8(self) & 0xfcu) | 4u));
    u8* handle = nullptr;
    if (callU32(0x036295e4u, self + 0x0cu) == 0u) {
        handle = readPtr(self + 0x08u);
    } else {
        callVoid(0x0362951cu, self + 0x0cu);
        handle = readPtr(self + 0x08u);
        if (handle == nullptr) {
            callVoid(0x037fbff0u);
            botw::GuestLocal<botw::be<u32>> statusBuf{14u};
            callVoid(0x037e5f5cu, self, statusBuf.ptr());
            return;
        }
    }
    if (handle != nullptr) {
        callVoid(0x037eed08u, readGuestPtr(0x1047c3c8u), self);
    }
}

u32 dispatchLoaderTask_037f2c58(const u8* self, u8* task) {
    u8* owner = readPtr(task + 0x0cu);
    if (callU32(0x037fbcf8u) != 0u) {
        callVoid(0x037fbff0u);
    }
    const u32 idx = callU32(0x037ef368u, self, task + 0xe4u);
    u8* arr = readPtr(self + 0x118u);
    if (idx < readU32(self + 0x114u)) {
        arr += idx * 4u;
    }
    const u32 res = callU32(0x037e7f88u, readPtr(arr), task);
    if (callU32(0x037fbcf8u) != 0u) {
        callVoid(0x037fbff0u);
    }
    botw::GuestLocal<botw::be<u32>> resBuf{res};
    callVoid(0x037e5f5cu, owner, resBuf.ptr());
    return 1u;
}

void initSingletonD_037fc328(u8* heap) {
    if (readGuestPtr(0x1047c3d0u) == nullptr) {
        u8* mem = callPtr(0x0308e5b4u, 0x14u, heap, 4u);
        const u32 subAddr = toGuestAddr(mem) + 4u;
        if (subAddr != 0u) {
            callVoid(0x030a59d4u, mem + 4u, heap, 3u);
            writeU32(mem + 0x10u, 0x10320704u);
        }
        writeGuestU32(0x1047c3d4u, subAddr);
        if (mem == nullptr) {
            writeGuestU32(0x1047c3d0u, 0u);
        } else {
            writeU32(mem, 0x103206f4u);
            writeGuestPtr(0x1047c3d0u, mem);
        }
    }
}

void destroyObjE_0397b45c(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x0cu, 0x103487acu);
    writeU32(self + 0x310u, 0x103487bcu);
    if (readU32(self + 0x31cu) != 0u) {
        callVoid(0x03a4d6dcu, self + 0x31cu);
    }
    if (toGuestAddr(self) + 0x4bcu != 0u) {
        writeU32(self + 0x4c8u, 0x10348708u);
        writeU32(self + 0x4ccu, 0x10348718u);
        callVoid(0x03abdcd4u, self + 0x4bcu);
        callVoid(0x030a5ab4u, self + 0x4bcu, 0u);
    }
    callVoid(0x0397affcu, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u8* initObjF_03983d84(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x294u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03a1fee0u, self);
    u8* sub = self + 0x26cu;
    if (toGuestAddr(sub) == 0u) {
        sub = callPtr(0x0308e578u, 0x0cu);
    }
    if (sub != nullptr) {
        writeU32(sub + 0x04u, 0u);
        writeU32(sub + 0x00u, 0u);
        writeU32(sub + 0x08u, 0x103494b8u);
    }
    writeU32(self + 0x278u, 0u);
    writeU32(self + 0x01cu, 0x10349ce4u);
    writeU32(self + 0x27cu, 0u);
    writeU32(self + 0x018u, 0x10349bdcu);
    writeU32(self + 0x274u, 0x10349d1cu);
    callVoid(0x03983d60u, self);
    return self;
}

void dispatchSaveAction_031beb90(u8* self, u8* a1, u8* a2) {
    botw::GuestLocal<botw::be<u32>> statusBuf{0u};
    botw::GuestLocal<std::array<u8, 0xc8u>> streamBuf{};
    u8* streamPtr = streamBuf.ptr()->data();
    writeU32(streamPtr + 0xc4u, 0x1028f908u);
    callVoid(0x031f9818u, streamPtr);
    const u32 res = callU32(0x03792364u, readGuestPtr(0x1047c250u));
    callVoid(0x031bda18u, self, 0u, 0u);

    botw::GuestLocal<GuestSafeString> strA{};
    strA.ptr()->cstr = 0x1028fbe4u;
    strA.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x031f9870u, streamPtr, self + 0xd4u, strA.ptr(), 0x30u, 7u);

    botw::GuestLocal<botw::be<u32>> valBuf{callU32(0x031beb70u, self)};
    botw::GuestLocal<GuestSafeString> strB{};
    strB.ptr()->cstr = 0x1028fbe0u;
    strB.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x031f9870u, streamPtr, valBuf.ptr(), strB.ptr(), 4u, 0u);

    writePtr(a2 + 0x04u, self + 0x0cu);
    const u32 vtbl = readU32(self + 0x17cu);
    callVoid(readGuestU32(vtbl + 0x54u), self, a1, res, a2, statusBuf.ptr());
}

void initRenderTarget_0340db94(u8* self, u8* val_1, u32 val_2) {
    botw::GuestLocal<GuestSafeString> labelStr{};
    labelStr.ptr()->cstr = 0x102c0dccu;
    labelStr.ptr()->vtbl = kSafeStringVtblAddr;
    u8* target = callPtr(0x030a5fa0u, 0u, labelStr.ptr(), val_1, 4u, 1u, 0u);
    writeU32(self + 0x174u, val_2);
    writeU32(self + 0x1cu, readU32(self + 0x1cu) & 0xfffffffdu);
    writeU32(self + 0x18u, readU32(self + 0x18u) & 0xfffffffcu);
    writePtr(self + 0x14u, target);

    u8* sysMgr = readGuestPtr(0x1047ec78u);
    if (sysMgr != nullptr) {
        callVoid(0x0340cfd4u, self, readPtr(readPtr(sysMgr + 0x1cu)) + 0x7b8u);
        callVoid(0x030c1e78u, self + 0xc8u, self + 0xb0u);
        const u32 v0 = readGuestU32(0x102c0db8u);
        const u32 v1 = readGuestU32(0x102c0db0u);
        writeU8(self + 0xc8u, 1u);
        writeU32(self + 0x160u, v1);
        writeU32(self + 0x15cu, v0);
    }
    callVoid(0x0340d1b8u, self, readPtr(self + 0x14u), 0u);
    u8* sub = readPtr(self + 0x14u);
    const u32 vtbl = readU32(sub + 0x0cu);
    callVoid(readGuestU32(vtbl + 0x2cu), sub);
}

f32 lookupEnvCurve_03c252f4(f64 val, const u8* obj) {
    const f32 limit = readGuestF32(0x103dabd8u);
    const f32 zeroVal = readGuestF32(0x103dab70u);
    const f32 k0 = readGuestF32(0x103dabd0u);
    const f32 k1 = readGuestF32(0x103dabd4u);

    f32 scaled = 0.0f;
    if (!(val > static_cast<f64>(limit))) {
        const f64 clamped = (val >= 0.0) ? val : static_cast<f64>(zeroVal);
        scaled = static_cast<f32>(clamped * static_cast<f64>(k0));
    } else {
        scaled = limit * k0;
    }
    const f32 fmaVal = static_cast<f32>(
        std::fma(static_cast<f64>(scaled), static_cast<f64>(k1), static_cast<f64>(k0)));
    const s32 idx = ppcFctiwz(static_cast<f64>(fmaVal));
    const u32 tableIdx = readU32(obj);
    const u32 tableAddr = readGuestU32(0x1047f1e4u + tableIdx * 4u);
    const f32 sample = readGuestF32(tableAddr + static_cast<u32>(idx) * 4u);
    if (sample > limit) {
        return limit;
    }
    return (sample >= 0.0f) ? sample : zeroVal;
}

u8* initAudioSys_03c39888(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x178u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x174u, 0x103dd9a0u);
    callVoid(0x04217f6cu, self, 1u, 1u);
    writeU8(self + 0x24u, 0u);
    writeU8(self + 0x27u, 0u);
    writeU8(self + 0x26u, 0u);
    writeU8(self + 0x28u, 0u);
    writeU8(self + 0x25u, 0u);

    u8* sub = self + 0x2cu;
    if (toGuestAddr(sub) == 0u) {
        sub = callPtr(0x0308e578u, 0x144u);
    }
    if (sub != nullptr) {
        callVoid(0x0420cbd8u, sub + 0x2cu, 2u, 0x18u, 0x03c44478u);
        callVoid(0x0420cbd8u, sub + 0x74u, 2u, 0x50u, 0x03c444ccu);
        callVoid(0x03c397acu, sub);
    }
    return self;
}

u32 findAndDispatchTrack_03c2bc8c(u8* self, const u8* checkPtr, u32 a2, u32 a3) {
    if (checkPtr == nullptr) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 12>> iterBuf{};
    botw::GuestLocal<std::array<u8, 16>> infoBuf{};
    callVoid(0x03c3445cu, iterBuf.ptr()->data());
    if (callU32(0x03c3a3ecu, iterBuf.ptr()->data(), infoBuf.ptr()->data(), a2) != 0u &&
        callU32(0x03c2ab30u, self, readU32(infoBuf.ptr()->data()),
                readU32(infoBuf.ptr()->data() + 0x04u), a3, 8u, 0u) != 0u) {
        return 1u;
    }
    return 0u;
}

f32 midiNoteToFreqScale_03c311c4(s32 note) {
    if (note == 127) {
        return readGuestF32(0x103dc0a4u);
    }
    if (note == 126) {
        return readGuestF32(0x103dc0a8u);
    }
    const f32 denom = readGuestF32(0x103dc0acu);
    const f64 bias = readGuestF64(0x103dc080u);
    if (note < 50) {
        const f32 numer = static_cast<f32>(s32ToF64Sub(static_cast<u32>(note * 2 + 1), bias));
        return (numer * readGuestF32(0x103dc098u)) / denom;
    }
    const f32 diffF = static_cast<f32>(s32ToF64Sub(static_cast<u32>(126 - note), bias));
    return (readGuestF32(0x103dc0b0u) / diffF) / denom;
}

u32 allocSaveHandle_03ca88f8(u8* self) {
    if (readU32(self + 0x48u) == 0u) {
        u8* mem = callPtr(kMEMAllocFromAllocatorAddr, readPtr(self + 0x04u), 0x24u);
        if (mem == nullptr) {
            return 0xff676981u;
        }
        u8* obj = callPtr(0x03caed14u, 0x24u, mem);
        u8* handle = (obj != nullptr) ? callPtr(0x03cac694u, obj, readPtr(self + 0x60u)) : nullptr;
        writePtr(self + 0x48u, handle);
        if (handle == nullptr) {
            callVoid(kMEMFreeToAllocatorAddr, readPtr(self + 0x04u), mem);
            return 0xff676981u;
        }
    }
    return 0u;
}

u8* initAudioNode_03c0fa78(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xc4u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03c0f3ccu, self);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x04u, 0x103d4a4cu);

    u8* sub = self + 0x10u;
    if (toGuestAddr(sub) == 0u) {
        sub = callPtr(0x0308e578u, 0xacu);
    }
    if (sub != nullptr) {
        callVoid(0x03c0f4d4u, sub, 0u, 0u, 0x0cu, 0u, 0u, 0u, 1u);
        writeU32(sub + 0x34u, 0u);
    }
    writeU32(self + 0xc0u, 0u);
    callVoid(0x03c0fa38u, self, 1u, 1u);
    return self;
}

void updateVoiceLpf_03c22a08(u8* self, const u8* params, u32 force) {
    const u16 lpfMode = static_cast<u16>(readU8(params + 0x14cu));
    if (force == 0u && lpfMode == readU16(self + 0x13eu)) {
        if (lpfMode == 1u) {
            botw::GuestLocal<std::array<u8, 4>> coefBuf{};
            callVoid(0x03c2298cu, coefBuf.ptr()->data(), coefBuf.ptr()->data() + 0x02u,
                     readU16(params + 0x15au), 1u);
            callVoid(kAXSetVoiceLpfCoefsAddr, readPtr(self + 0x08u), readU16(coefBuf.ptr()->data()),
                     readU16(coefBuf.ptr()->data() + 0x02u));
        }
        return;
    }
    botw::GuestLocal<std::array<u8, 8>> lpfBuf{};
    writeU16(lpfBuf.ptr()->data(), lpfMode);
    if (lpfMode == 1u) {
        writeU16(lpfBuf.ptr()->data() + 0x02u, 0u);
        callVoid(0x03c2298cu, lpfBuf.ptr()->data() + 0x04u, lpfBuf.ptr()->data() + 0x06u,
                 readU16(params + 0x15au), 1u);
    }
    callVoid(kAXSetVoiceLpfAddr, readPtr(self + 0x08u), lpfBuf.ptr()->data());
    writeU16(self + 0x13eu, lpfMode);
}

u32 startStreamPlayback_03c18998(u8* self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    if (readU8(self + 0x145u) == 0u && readGuestU8(0x1047f1dcu) != 0u &&
        callU32(0x03c18788u, self, a1, a3, a4, a7) != 0u &&
        callU32(0x03c18990u, self, a1, a5, a6) != 0u) {
        writeU32(self + 0x13cu, a2);
        writeU8(self + 0x145u, 1u);
        writePtr(self + 0x104u, self + 0x108u);
        return 1u;
    }
    return 0u;
}

s32 readStreamData_03c94134(u8* self, u32 a1, u8* offset64Out, u8* sizeOut) {
    if (offset64Out == nullptr || sizeOut == nullptr) {
        return static_cast<s32>(0xff676984u);
    }
    u8* ctx = readPtr(self + 0x34u);
    botw::GuestLocal<botw::be<u32>> wordsBuf{readU32(ctx + 0x4b0u)};
    const s32 status = callS32(0x03cababcu, readPtr(ctx), a1, readU32(ctx + 0x4a8u), wordsBuf.ptr(),
                               readU32(ctx + 0x4acu), readU32(sizeOut));
    if (status == 0x1e848a) {
        const s64 cur = static_cast<s64>(readU64(offset64Out));
        const s64 delta = static_cast<s64>(readS32(sizeOut));
        writeU64(offset64Out, static_cast<u64>(cur + delta));
        writeU32(sizeOut, static_cast<u32>(*wordsBuf.ptr()) << 2u);
    }
    return status;
}

void handleChannelResultA_03c1cbe0(u32 chanId, s32 status) {
    handleChannelResultHelper(chanId, status, 4u, 2u);
}

void handleChannelResultB_03c1cc9c(u32 chanId, s32 status) {
    handleChannelResultHelper(chanId, status, 6u, 3u);
}

void enqueueVoiceParamCmd_03c2a338(u8* self, u32 val) {
    writeU32(self, val);
    u8* queue = (readU8(self + 0x194u) == 0u) ? callPtr(0x03c1e3a8u) : callPtr(0x03c1e350u);
    u8* cmd = callPtr(0x03c14f18u, queue, 0x18u);
    if (cmd != nullptr) {
        writeU32(cmd + 0x04u, 2u);
        writeU32(cmd + 0x14u, val);
        writeU32(cmd + 0x10u, readU32(self + 0x190u));
        callVoid(0x03c15034u, queue, cmd);
    }
}

u32 initAlignedBuffer_03c29274(u8* self, u32 addr, u32 size) {
    if (readU32(self) != 0u) {
        callVoid(0x03c290f0u, self);
    }
    const u32 aligned = (addr + 3u) & 0xfffffffcu;
    const u32 end = addr + size;
    if (aligned <= end) {
        u8* mem = callPtr(0x042176dcu, aligned, end - aligned, 0u);
        writePtr(self, mem);
        if (mem != nullptr && callU32(0x03c28c80u, self) != 0u) {
            return 1u;
        }
    }
    return 0u;
}

u32 allocAndInitCodec_03c9f804(u8* self, u32 a1, u32 size, u8* allocator) {
    if (size != 0u) {
        u8* buf = callPtr(kMEMAllocFromAllocatorAddr, allocator, size);
        writePtr(self + 0x20u, buf);
        if (buf == nullptr) {
            return 0xff676981u;
        }
    }
    if (callU32(0x03c9a5d0u, self, a1, allocator) == 0u) {
        writeU32(self + 0x2cu, size);
        writeU32(self + 0x24u, 0u);
        writeU32(self + 0x28u, 0u);
        return 0u;
    }
    return 0xff676981u;
}

u32 popPendingVoice_03c2f010(u8* self) {
    if (readU32(self + 0x19cu) != 0u) {
        return 1u;
    }
    u8* list = readPtr(self + 0x198u);
    if (list != nullptr && readU32(list + 0x14u) != 0u) {
        botw::GuestLocal<botw::be<u32>> headBuf{};
        u8* headNode = readPtr(list + 0x18u);
        writePtr(reinterpret_cast<u8*>(headBuf.ptr()), headNode);
        u8* voice = headNode - 0x1ac4u;
        callVoid(0x03c0e708u, list + 0x14u, headBuf.ptr());
        if (toGuestAddr(voice) != 0u) {
            writePtr(self + 0x19cu, voice);
            return 1u;
        }
    }
    return 0u;
}

s32 readAudioPacket_03c93908(u8* self, u32 a1, u8* buf, const u8* posPtr, const u8* lenPtr) {
    if (buf == nullptr || posPtr == nullptr || lenPtr == nullptr) {
        return static_cast<s32>(0xff676984u);
    }
    const u64 packed = callU64(0x03c94424u, self + 0x08u, a1, buf, posPtr, lenPtr);
    const s32 status = static_cast<s32>(packed >> 32u);
    const u32 lowVal = static_cast<u32>(packed);
    if (status >= 0) {
        callVoid(0x03c93858u, self, lowVal, readU32(posPtr), readU32(posPtr + 0x04u),
                 readU32(lenPtr));
        writeU32(self, 7u);
    }
    return status;
}

u32 getTextureDims_03c9e1fc(u8* self, u8* outW, u8* outH) {
    const u16 wAlt = static_cast<u16>(readU32(self + 0x3c0u) >> 16u);
    const u16 hAlt = static_cast<u16>(readU32(self + 0x3c4u) >> 16u);
    const u16 wDef = static_cast<u16>(callU32(0x03c9af9cu, self + 0x128u));
    const u16 hDef = static_cast<u16>(callU32(0x03c9b024u, self + 0x128u));
    if (outW == nullptr || outH == nullptr) {
        return 0xff676984u;
    }
    if (readU32(self + 0x180u) == 0x74783367u) {
        writeU16(outW, wAlt);
        writeU16(outH, hAlt);
    } else {
        writeU16(outW, wDef);
        writeU16(outH, hDef);
    }
    return 0u;
}

} // namespace ksys

BOTW_EXPORT(0x0377dc7c, &ksys::getItemInfo_0377dc7c);
BOTW_EXPORT(0x03845230, &ksys::tryLockThreeMutexes_03845230);
BOTW_EXPORT(0x03928508, &ksys::dispatchRectMajorA_03928508);
BOTW_EXPORT(0x039292cc, &ksys::dispatchRectMajorB_039292cc);
BOTW_EXPORT(0x0336f8ac, &ksys::ensureNodeInserted_0336f8ac);
BOTW_EXPORT(0x0339bd88, &ksys::queryHandleValueA_0339bd88);
BOTW_EXPORT(0x0339be40, &ksys::queryHandleValueB_0339be40);
BOTW_EXPORT(0x0355f7e4, &ksys::flushTraceEntry_0355f7e4);
BOTW_EXPORT(0x0370bf1c, &ksys::stepEaseCurve_0370bf1c);
BOTW_EXPORT(0x03771cd4, &ksys::destroyDerivedActorSub_03771cd4);
BOTW_EXPORT(0x037da3b0, &ksys::createResourceTask_037da3b0);
BOTW_EXPORT(0x03973780, &ksys::drawRenderCmd_03973780);
BOTW_EXPORT(0x032052b0, &ksys::dispatchDualTarget_032052b0);
BOTW_EXPORT(0x032bc91c, &ksys::getOrCreateSingletonB_032bc91c);
BOTW_EXPORT(0x03335ab8, &ksys::checkDistanceThreshold_03335ab8);
BOTW_EXPORT(0x0351c434, &ksys::setMappedEventName_0351c434);
BOTW_EXPORT(0x03572d34, &ksys::popPoolNode_03572d34);
BOTW_EXPORT(0x035f8f94, &ksys::destroySingletonC_035f8f94);
BOTW_EXPORT(0x03621dc8, &ksys::destroyAudioSubSys_03621dc8);
BOTW_EXPORT(0x037e6fc0, &ksys::cancelOrQueueLoad_037e6fc0);
BOTW_EXPORT(0x037f2c58, &ksys::dispatchLoaderTask_037f2c58);
BOTW_EXPORT(0x037fc328, &ksys::initSingletonD_037fc328);
BOTW_EXPORT(0x0397b45c, &ksys::destroyObjE_0397b45c);
BOTW_EXPORT(0x03983d84, &ksys::initObjF_03983d84);
BOTW_EXPORT(0x031beb90, &ksys::dispatchSaveAction_031beb90);
BOTW_EXPORT(0x0340db94, &ksys::initRenderTarget_0340db94);
BOTW_EXPORT(0x03c252f4, &ksys::lookupEnvCurve_03c252f4);
BOTW_EXPORT(0x03c39888, &ksys::initAudioSys_03c39888);
BOTW_EXPORT(0x03c2bc8c, &ksys::findAndDispatchTrack_03c2bc8c);
BOTW_EXPORT(0x03c311c4, &ksys::midiNoteToFreqScale_03c311c4);
BOTW_EXPORT(0x03ca88f8, &ksys::allocSaveHandle_03ca88f8);
BOTW_EXPORT(0x03c0fa78, &ksys::initAudioNode_03c0fa78);
BOTW_EXPORT(0x03c22a08, &ksys::updateVoiceLpf_03c22a08);
BOTW_EXPORT(0x03c18998, &ksys::startStreamPlayback_03c18998);
BOTW_EXPORT(0x03c94134, &ksys::readStreamData_03c94134);
BOTW_EXPORT(0x03c1cbe0, &ksys::handleChannelResultA_03c1cbe0);
BOTW_EXPORT(0x03c1cc9c, &ksys::handleChannelResultB_03c1cc9c);
BOTW_EXPORT(0x03c2a338, &ksys::enqueueVoiceParamCmd_03c2a338);
BOTW_EXPORT(0x03c29274, &ksys::initAlignedBuffer_03c29274);
BOTW_EXPORT(0x03c9f804, &ksys::allocAndInitCodec_03c9f804);
BOTW_EXPORT(0x03c2f010, &ksys::popPendingVoice_03c2f010);
BOTW_EXPORT(0x03c93908, &ksys::readAudioPacket_03c93908);
BOTW_EXPORT(0x03c9e1fc, &ksys::getTextureDims_03c9e1fc);
