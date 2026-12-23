#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
[[maybe_unused]] constexpr u32 kOSBlockSetAddr = 0x04004fd8u;
[[maybe_unused]] constexpr u32 kOSGetCoreIdAddr = 0x04005070u;
[[maybe_unused]] constexpr u32 kOSGetSystemTimeAddr = 0x040050a8u;
[[maybe_unused]] constexpr u32 kOSLockMutexAddr = 0x04005138u;
[[maybe_unused]] constexpr u32 kOSMemoryBarrierAddr = 0x04005140u;
[[maybe_unused]] constexpr u32 kOSUnlockMutexAddr = 0x040051e0u;
[[maybe_unused]] constexpr u32 kGX2DrawIndexedEx2Addr = 0x040045f0u;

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

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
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

[[maybe_unused]] inline void writeGuestU64(u32 addr, u64 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u64>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestF32(u32 addr, f32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<f32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline void writeGuestPtr(u32 addr, const void* ptr) {
#if BOTW_GUEST_LAYOUT
    writeGuestU32(addr, ptr != nullptr ? botw::host_to_guest(ptr) : 0u);
#else
    (void)addr;
    (void)ptr;
#endif
}

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writePtr(u8* p, const void* ptr) { writeU32(p, toGuestAddr(ptr)); }

template <typename... Args> [[maybe_unused]] inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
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

[[maybe_unused]] inline f64 s32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val ^ 0x80000000u);
    return std::bit_cast<f64>(bits) - bias;
}

[[maybe_unused]] inline f64 u32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val);
    return std::bit_cast<f64>(bits) - bias;
}

[[maybe_unused]] inline s32 fctiwz(f64 val) {
    if (std::isnan(val) || val <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    if (val >= 2147483647.0) {
        return 0x7fffffff;
    }
    return static_cast<s32>(val);
}

} // namespace

namespace sead {

void dispatchSubEntry039b2480(u8* self, u32 param, const u8* entry) {
    u8* const mgr = readPtr(self + 0x1f0u);
    u8* arr = readPtr(mgr + 0x08u);
    const u32 idx = static_cast<u32>(readU8(entry));
    if (idx < readU32(mgr + 0x04u)) {
        arr += idx * 0x3444u;
    }
    u8* const subObj = readPtr(arr + 0x2e5cu);
    callVoid(0x0397760cu, subObj, param);
    if ((readU8(self + 0x1096u) & 4u) != 0u) {
        callVoid(0x03978b84u, subObj, param, static_cast<u32>(readU8(entry)), self + 0x08u);
    }
    callVoid(0x039b2324u, self, param, entry);
}

u32 appendQueueNode03a8a2b0(u8* self, u8* node) {
    if (readU32(node + 0x10cu) == 0u && readU32(node + 0x108u) == 0u) {
        callVoid(0x030bb668u, self + 0x62cu);
        callVoid(0x0308e7e8u, self + 0x1c4u, node + readS32(self + 0x1d0u));
        writeU32(self + 0x1ccu, readU32(self + 0x1ccu) + 1u);
        callVoid(0x030bb69cu, self + 0x62cu);
        return 1u;
    }
    return 0u;
}

void applyUniformVecPair03a0a94c(const u8* self) {
    u8* const target = readPtr(self + 0x04u) + 0x04u;
    botw::GuestLocal<std::array<u8, 32>> vecs{};
    u8* const buf = vecs.ptr()->data();
    const f32 padVal = readGuestF32(0x10356d38u);
    writeU32(buf + 0x00u, readU32(self + 0x08u));
    writeU32(buf + 0x04u, readU32(self + 0x0cu));
    writeF32(buf + 0x08u, padVal);
    writeF32(buf + 0x0cu, padVal);
    writeU32(buf + 0x10u, readU32(self + 0x10u));
    writeU32(buf + 0x14u, readU32(self + 0x14u));
    writeU32(buf + 0x18u, readU32(self + 0x18u));
    writeU32(buf + 0x1cu, readU32(self + 0x1cu));
    callVoid(0x03a83f6cu, target, readPtr(target + 0x04u), 0x15u, buf + 0x00u, 0u, 1u);
    callVoid(0x03a83f6cu, target, readPtr(target + 0x04u), 0x16u, buf + 0x10u, 0u, 1u);
}

void logEnumLabel03a1bbd4([[maybe_unused]] u8* unusedSelf, u32 enumIdx, u32 enableFlag) {
    if (enableFlag == 0u) {
        return;
    }
    botw::GuestLocal<std::array<u8, 0x418>> stackBuf{};
    u8* const base = stackBuf.ptr()->data();
    u8* const safeStr = base + 0x00u;
    u8* const bufStr = base + 0x08u;
    writePtr(bufStr + 0x00u, bufStr + 0x0cu);
    writeU32(bufStr + 0x04u, 0x10263950u);
    writeU32(bufStr + 0x08u, 0x400u);
    callVoid(0x030b0fbcu, bufStr);
    writeU8(readPtr(bufStr + 0x00u), readGuestU8(0x10263a00u));
    writeU32(safeStr + 0x00u, readGuestU32(0x1047e49cu + enumIdx * 4u));
    writeU32(safeStr + 0x04u, 0x10263910u);
    writeU32(bufStr + 0x04u, 0x10359538u);
    callVoid(0x03a1bb74u, bufStr, safeStr);
}

void applyNodeUniform03a5ace4(u8* self, u8* dispList, s32 idx) {
    u8* const target = self + static_cast<u32>(idx) * 0x878u + 0xb8cu;
    callVoid(0x030c078cu, target, dispList);
    botw::GuestLocal<std::array<u8, 0x30>> stackData{};
    u8* const vec = stackData.ptr()->data() + 0x00u;
    u8* const state = stackData.ptr()->data() + 0x10u;
    callVoid(0x030c4190u, state, target);
    callVoid(0x030c44ccu, state, dispList, target);
    const f32 valA = readGuestF32(0x1035f504u);
    const f32 valB = readGuestF32(0x1035f520u);
    writeF32(vec + 0x00u, valA);
    writeF32(vec + 0x04u, valA);
    writeF32(vec + 0x08u, valA);
    writeF32(vec + 0x0cu, valB);
    callVoid(0x03a76690u, target, dispList, 1u, vec, 0u);
}

void recordCoreTimestamp039fcb90(u8* self, u32 tag) {
    static constexpr std::array<u32, 3> kSlotMap = {1u, 0u, 2u};
    const u32 coreId = callU32(kOSGetCoreIdAddr);
    const u32 slot = kSlotMap[readGuestU32(0x1054aba0u + coreId * 4u)];
    if (readU8(self + slot + 0x6344u) == 0u) {
        writeU32(self + slot * 4u + 0x6338u, tag);
        writeU64(self + slot * 8u + 0x6320u, callU64(kOSGetSystemTimeAddr));
    }
}

void initBufferCopy03a4dc14(u8* self, u32 size, u32 src, s32 allocSize, u32 param) {
    callVoid(0x03a4d91cu, self);
    if (size != 0u) {
        writeU32(self + 0x00u, src);
        const u32 aligned = static_cast<u32>(allocSize + 7) & 0xfffffff8u;
        writeU32(self + 0x04u, size);
        u8* buf = nullptr;
        if (aligned != 0u) {
            buf = callPtr(0x03a53784u, aligned);
        }
        writePtr(self + 0x08u, buf);
        const u32 tag = callU32(0x03a5377cu, param);
        botw::GuestLocal<std::array<u8, 8>> tagPair{};
        writeU32(tagPair.ptr()->data() + 0x00u, tag);
        writeU32(tagPair.ptr()->data() + 0x04u, tag);
        callVoid(0x03a537e4u, readPtr(self + 0x08u), readU32(self + 0x00u), size,
                 tagPair.ptr()->data());
        writeU8(self + 0x10u, readU8(self + 0x10u) | 1u);
    }
}

void drawIndexedPass03a6d1ec([[maybe_unused]] u32 unused0, u8* dispList, const u8* state,
                             u8* regTarget) {
    u8* val = readPtr(state + 0x4cu);
    if (readU32(state + 0x48u) > 5u) {
        val += 0x3cu;
    }
    callVoid(0x03a833ecu, regTarget, dispList, val, 0xffffffffu, 0u);
    callVoid(0x03a84740u, readGuestPtr(0x1047ec50u) + 0x5b0u, dispList);
    u8* const gpuState = readGuestPtr(0x1047ebc0u);
    if (readU32(gpuState + 0x3c8u) != 0u) {
        callVoid(kGX2DrawIndexedEx2Addr, readU32(gpuState + 0x3b8u), readU32(gpuState + 0x3c8u),
                 readU32(gpuState + 0x3b4u),
                 readU32(gpuState + 0x3bcu) + readU32(gpuState + 0x3c0u), 0u, 1u, 0u);
    }
}

void submitMeshDraw039d146c(u8* self, u32 param, const u8* entry, u32 extra) {
    if (callU32(0x039cf7c0u, self) != 0u && readS32(readPtr(self + 0x214u) + 0x8cu) > 0) {
        callVoid(0x03b3c058u, readPtr(self + 0x214u), param, static_cast<u32>(readU8(entry)),
                 extra);
        callVoid(0x03b3cc0cu, readPtr(self + 0x214u), param, static_cast<u32>(readU8(entry)),
                 readPtr(entry + 0x1b0u), extra);
        callVoid(0x03b3c078u, readPtr(self + 0x214u), static_cast<u32>(readU8(entry)));
    }
}

u8* getEntryChecked03a00830(u8* self, s32 idx) {
    u8* const mutex = self + 0x54u;
    callVoid(0x030bb668u, mutex);
    if (idx < readS32(self + 0x04u) && idx >= 0) {
        u8* const base = readPtr(self + 0x14u);
        callVoid(0x030bb69cu, mutex);
        return base + idx * 0xa8;
    }
    callVoid(0x030bb69cu, mutex);
    return nullptr;
}

void flushRenderTargetA03a148d4(u8* self) {
    if (callU32(0x03a126a8u, self) != 0u) {
        botw::GuestLocal<std::array<u8, 0x18>> stackData{};
        u8* const str = stackData.ptr()->data() + 0x00u;
        u8* const ctx = stackData.ptr()->data() + 0x08u;
        writeU32(str + 0x00u, 0x10358264u);
        writeU32(str + 0x04u, 0x10263910u);
        callVoid(0x03a049b4u, readGuestPtr(0x1047e3f8u), str, 3u);
        if (readGuestPtr(0x1047ec48u) != nullptr) {
            callVoid(0x03a4d518u, ctx);
            callVoid(0x03ae23f4u, readGuestPtr(0x1047ec48u), ctx);
            callVoid(0x03a4d5b0u, ctx, 2u);
        }
        callVoid(0x03a04a50u, readGuestPtr(0x1047e3f8u));
    }
}

void flushRenderTargetB03a14970(u8* self) {
    if (callU32(0x03a126a8u, self) != 0u) {
        botw::GuestLocal<std::array<u8, 0x18>> stackData{};
        u8* const str = stackData.ptr()->data() + 0x00u;
        u8* const ctx = stackData.ptr()->data() + 0x08u;
        writeU32(str + 0x00u, 0x10358274u);
        writeU32(str + 0x04u, 0x10263910u);
        callVoid(0x03a049b4u, readGuestPtr(0x1047e3f8u), str, 3u);
        if (readGuestPtr(0x1047ec48u) != nullptr) {
            callVoid(0x03a4d518u, ctx);
            callVoid(0x03ae245cu, readGuestPtr(0x1047ec48u), ctx);
            callVoid(0x03a4d5b0u, ctx, 2u);
        }
        callVoid(0x03a04a50u, readGuestPtr(0x1047e3f8u));
    }
}

void allocUniformTable03a837f4(u8* self, s32 count, u8* heap) {
    u8* const table = callPtr(0x0308e5a0u, 8u, heap, 4u);
    writePtr(self + 0x00u, table);
    u8* const buf = callPtr(0x0308e5b4u, static_cast<u32>(count * 0x0c), heap, 4u);
    writePtr(table + 0x00u, buf);
    writeU16(readPtr(self + 0x00u) + 0x04u, static_cast<u16>(count));
    writeU16(readPtr(self + 0x00u) + 0x06u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x08u, 0u);
    writeU8(self + 0x22u, readU8(self + 0x22u) | 1u);
}

void initRandomRangeTimer02b3cc08(u8* self) {
    s32 val = readS32(self + 0x0cu);
    const s32 maxVal = readS32(self + 0x10u);
    if (val < maxVal) {
        const u32 randVal = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
        const u32 diff = static_cast<u32>(maxVal - val);
        const u32 scaled =
            static_cast<u32>((static_cast<u64>(randVal) * static_cast<u64>(diff)) >> 32u);
        val = static_cast<s32>(scaled + static_cast<u32>(val));
    }
    const f32 outVal =
        static_cast<f32>(s32ToF64Sub(static_cast<u32>(val), readGuestF64(0x101addd8u)));
    const f32 zVal = readGuestF32(0x101adde0u);
    writeF32(self + 0x04u, outVal);
    writeF32(self + 0x00u, outVal);
    writeF32(self + 0x08u, zVal);
}

u32 checkWorldFlag02c00204() {
    botw::GuestLocal<std::array<u8, 12>> handle{};
    u8* const buf = handle.ptr()->data();
    writeU8(buf + 0x00u, 0u);
    writeU32(buf + 0x04u, 0u);
    writeU8(buf + 0x08u, 0u);
    u8* const mgr = readGuestPtr(0x1046ce48u);
    if (mgr == nullptr || callU32(0x03172584u, mgr, buf) == 0u) {
        callVoid(0x031f9d70u, buf, 2u);
        return 1u;
    }
    const u32 res = callU32(0x0339713cu, buf) ^ 1u;
    callVoid(0x031f9d70u, buf, 2u);
    return res & 0xffu;
}

void triggerActorAnim02d7f0e8(u8* actor) {
    u32 animNameAddr = 0u;
    if (callU32(0x02e18ea4u, 0u) == 0u) {
        animNameAddr = 0x101e71c0u;
    } else {
        animNameAddr = 0x101e71d8u;
        if (callU32(0x02e18e94u, 0u) != 0u) {
            callVoid(0x02d4b14cu, actor, guestPtr(0x101e71ccu), 0u, readGuestF32(0x101e6f80u));
            return;
        }
    }
    callVoid(0x02d4b14cu, actor, guestPtr(animNameAddr), 0u, readGuestF32(0x101e6f80u));
}

void updateActorCarryPos02e71e90(u8* self, u32 paramA, u32 paramB) {
    callVoid(0x02e7e840u, self, paramB, 0u);
    callVoid(0x02e7d2e4u, self, paramA, 1u);
    u8* const sub = readPtr(self + 0x330u);
    writeU32(sub + 0x1cu, readU32(self + 0x334u));
    writeU32(sub + 0x20u, readU32(self + 0x338u));
    writeU8(sub + 0x44u, readU8(sub + 0x44u) | 0x10u);
    writeU32(sub + 0x24u, readGuestU32(0x1021796cu));
    callVoid(0x02e71e6cu, self, paramA, paramB);
}

u32 isAnimFinishedOrIdle02e74d00(u8* self) {
    u8* const sub = readPtr(self + 0x18u);
    if (sub != nullptr) {
        const u32 count = callU32(0x03c457dcu, sub);
        const f32 countF = static_cast<f32>(u32ToF64Sub(count, readGuestF64(0x10217bb8u)));
        return (readF32(sub + 0x0cu) == countF) ? 1u : 0u;
    }
    u32 res = 1u;
    if (readPtr(self + 0x00u) != nullptr) {
        res = callU32(0x03a30930u, readPtr(self + 0x00u), 0u);
    }
    return res;
}

void destroyNodeTypeA02e934a0(u8* self, u32 deleteFlag) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x3cu, 0x1021a148u);
    botw::GuestLocal<std::array<u8, 8>> emptyStr{};
    writeU32(emptyStr.ptr()->data() + 0x00u, 0x10263a00u);
    writeU32(emptyStr.ptr()->data() + 0x04u, 0x10263910u);
    callVoid(0x030b0cb8u, self + 0x4cu, emptyStr.ptr()->data());
    writeU32(self + 0x58u, 0xffffffffu);
    writeU32(self + 0x60u, 0xffffffffu);
    writeU32(self + 0x54u, 0xffffffffu);
    writeU32(self + 0x5cu, 0xffffffffu);
    callVoid(0x02e92c40u, self, 0u);
    if ((deleteFlag & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void destroyNodeTypeB02e94038(u8* self, u32 deleteFlag) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x3cu, 0x1021a250u);
    botw::GuestLocal<std::array<u8, 8>> emptyStr{};
    writeU32(emptyStr.ptr()->data() + 0x00u, 0x10263a00u);
    writeU32(emptyStr.ptr()->data() + 0x04u, 0x10263910u);
    callVoid(0x030b0cb8u, self + 0x4cu, emptyStr.ptr()->data());
    writeU32(self + 0x58u, 0xffffffffu);
    writeU32(self + 0x60u, 0xffffffffu);
    writeU32(self + 0x54u, 0xffffffffu);
    writeU32(self + 0x5cu, 0xffffffffu);
    callVoid(0x02e92c40u, self, 0u);
    if ((deleteFlag & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u32 postMessageLocked02ef7b08(u8* self, u8* msg) {
    if (readPtr(self + 0x04u) == nullptr || msg == nullptr) {
        return 0u;
    }
    callVoid(0x030c08e0u, readGuestPtr(0x1046c92cu));
    callVoid(0x03c49050u, readPtr(readPtr(self + 0x04u) + 0x0cu), msg);
    callVoid(0x030c0900u, readGuestPtr(0x1046c92cu));
    return 1u;
}

void dispatchEventAction0300a114(u8* self, u32 paramA, u32 paramB) {
    botw::GuestLocal<std::array<u8, 4>> handle{};
    u8* const buf = handle.ptr()->data();
    callVoid(0x02db08ecu, buf);
    if (callU32(0x037d5468u, readGuestPtr(0x1047c350u)) == 0u) {
        callVoid(0x02db0940u, buf, self + 0x118u, paramA, paramB, 0u);
        callVoid(0x02db092cu, buf, 2u);
    } else {
        callVoid(0x02db09a0u, buf);
        callVoid(0x02db092cu, buf, 2u);
    }
}

void createMainHeap03046f1c(u8* parentHeap) {
    u32 heapSize = 0x1480000u;
    if (callU32(0x030adc50u) == 1u || callU32(0x030adc50u) == 2u) {
        heapSize = 0x1580000u;
    }
    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    writeU32(nameStr.ptr()->data() + 0x00u, 0x10259ae4u);
    writeU32(nameStr.ptr()->data() + 0x04u, 0x10263910u);
    u8* const heap = callPtr(0x030a5fa0u, heapSize, nameStr.ptr()->data(), parentHeap, 4u, 1u, 1u);
    writeGuestPtr(0x1046bd90u, heap);
    writePtr(readGuestPtr(0x1047b054u) + 0x1cu, heap);
}

void resetWorldState03050cb8(u8* self) {
    writeU32(self + 0x40814u, readU32(self + 0x40814u) & 0x7fffffffu);
    writeU32(self + 0x40810u, readU32(self + 0x40810u) | 1u);
    callVoid(0x0304e5d8u, self, guestPtr(0x105481c8u));
    writeU32(self + 0x40810u, (readU32(self + 0x40810u) & 0xfffffffeu) | 2u);
    callVoid(0x0304e7a0u, self, guestPtr(0x105481c8u));
    callVoid(0x0308a388u, readGuestF32(0x1025a8a8u));
}

u32 checkHeapOverflow030c8a98(u8* self) {
    const u32 oldSize = readU32(self + 0x48u);
    if (oldSize != 0u) {
        callVoid(kOSLockMutexAddr, self + 0x04u);
        const u32 used = callU32(0x03c2c960u, self + 0x34u);
        callVoid(kOSUnlockMutexAddr, self + 0x04u);
        if (((oldSize ^ (oldSize + used)) & 0xe0000000u) != 0u) {
            return 1u;
        }
    }
    return 0u;
}

u8* createTaskObj030de9e8(u8* self, u32 paramA, u32 paramB, u32 paramC) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x34u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x030a59d4u, self, paramA, paramB);
    writeU32(self + 0x0cu, 0x1027d1a4u);
    callVoid(0x04211384u, self + 0x10u, 0x24u);
    callVoid(0x030de8d4u, self, paramC);
    return self;
}

void destroyEnvObject03b2942c(u8* self, u32 deleteFlag) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x18u, 0x10373f34u);
    writeU32(self + 0x1cu, 0x10373e54u);
    if (readPtr(self + 0xb0u) != nullptr) {
        u8* const heap = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u), readPtr(self + 0xb0u));
        callVoid(readU32(readPtr(heap + 0x0cu) + 0x3cu), heap, readPtr(self + 0xb0u));
        writeU32(self + 0xacu, 0u);
        writeU32(self + 0xb0u, 0u);
    }
    callVoid(0x03b37fc8u, self + 0xecu, 2u);
    callVoid(0x03a90c4cu, self, 0u);
    if ((deleteFlag & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void initDefaultMat34Table03b10fd4() {
    const f32 cZero = readGuestF32(0x10370708u);
    const f32 cOne = readGuestF32(0x1037070cu);
    const f32 cHalf = readGuestF32(0x10370864u);
    const f32 cNegHalf = readGuestF32(0x10370890u);
    writeGuestF32(0x105979fcu, cOne);
    writeGuestF32(0x10597a00u, cZero);
    writeGuestF32(0x10597a04u, cZero);
    writeGuestF32(0x10597a08u, cZero);
    writeGuestF32(0x10597a0cu, cZero);
    writeGuestF32(0x10597a10u, cZero);
    writeGuestF32(0x10597a14u, cOne);
    writeGuestF32(0x10597a18u, cZero);
    writeGuestF32(0x10597a1cu, cZero);
    writeGuestF32(0x10597a20u, cOne);
    writeGuestF32(0x10597a24u, cZero);
    writeGuestF32(0x10597a28u, cZero);
    writeGuestF32(0x10597a2cu, cZero);
    writeGuestF32(0x10597a30u, cZero);
    writeGuestF32(0x10597a34u, cZero);
    writeGuestF32(0x10597a38u, cOne);
    writeGuestF32(0x10597a3cu, cHalf);
    writeGuestF32(0x10597a40u, cZero);
    writeGuestF32(0x10597a44u, cZero);
    writeGuestF32(0x10597a48u, cHalf);
    writeGuestF32(0x10597a4cu, cZero);
    writeGuestF32(0x10597a50u, cNegHalf);
    writeGuestF32(0x10597a54u, cZero);
    writeGuestF32(0x10597a58u, cHalf);
    writeGuestF32(0x10597a5cu, cZero);
    writeGuestF32(0x10597a60u, cZero);
    writeGuestF32(0x10597a64u, cHalf);
    writeGuestF32(0x10597a68u, cHalf);
    writeGuestF32(0x10597a6cu, cZero);
    writeGuestF32(0x10597a70u, cZero);
    writeGuestF32(0x10597a74u, cZero);
    writeGuestF32(0x10597a78u, cOne);
}

void drawPass03abfb5c(u8* dispList, u32 a, u32 b, u32 c, u8* str) {
    u8* const mgr = readGuestPtr(0x1047ed58u);
    u32 idx = 0x0du;
    if (callU32(0x030c05bcu, str, guestPtr(0x1054a51cu)) != 0u) {
        idx = 2u;
    }
    u8* target = nullptr;
    if (idx < readU32(mgr + 0x14u)) {
        target = readPtr(readPtr(mgr + 0x1cu) + idx * 4u);
    }
    callVoid(0x03a7ad10u, target, dispList, 1u);
    callVoid(0x03abf90cu, dispList, target, a, b, c, str);
}

u8* constructSoundChannel03b4ae70(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xa44u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03b28234u, self);
    writeU32(self + 0x04u, 0x103a3ee8u);
    writeU32(self + 0x28u, 0x103a3ef8u);
    writeU32(self + 0x00u, 0x103a3ed0u);
    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    writeU32(nameStr.ptr()->data() + 0x00u, 0x103a3ec4u);
    writeU32(nameStr.ptr()->data() + 0x04u, 0x10263910u);
    callVoid(0x03b3f408u, self + 0x04u, nameStr.ptr()->data());
    writeU8(self + 0xa3cu, 0u);
    writeU8(self + 0xa3fu, 1u);
    writeU8(self + 0xa3eu, 0u);
    writeU8(self + 0xa3du, 0u);
    return self;
}

void drawPassByMode03ac67f0(u8* dispList, const u8* cfg, u32 a, u32 b, u32 c) {
    u32 idx = 2u;
    const u32 mode = readU32(cfg + 0xd8u);
    if (mode < 4u) {
        idx = static_cast<u32>(readGuestU8(0x1036a2a8u + mode));
    }
    u8* const mgr = readGuestPtr(0x1047ed58u);
    u8* target = nullptr;
    if (idx < readU32(mgr + 0x14u)) {
        target = readPtr(readPtr(mgr + 0x1cu) + idx * 4u);
    }
    callVoid(0x03a7ad10u, target, dispList, 1u);
    callVoid(0x03ac5a08u, dispList, target, cfg, a, b, c);
}

void syncSoundParams03ae6204(u8* self) {
    u8* const src = readPtr(self + 0x4cu);
    if (src != nullptr) {
        botw::GuestLocal<std::array<u8, 24>> outBuf{};
        u8* const buf = outBuf.ptr()->data();
        callVoid(0x03b3fdb8u, src, buf + 0x00u, buf + 0x04u, buf + 0x08u, buf + 0x0cu, buf + 0x10u);
        if (readPtr(self + 0x19cu) != nullptr) {
            writeF32(readPtr(self + 0x19cu) + 0xdcu,
                     readF32(buf + 0x0cu) * readGuestF32(0x1036dc5cu));
            writeU32(readPtr(self + 0x19cu) + 0xd4u, readU32(buf + 0x00u));
            writeU32(readPtr(self + 0x19cu) + 0xd8u, readU32(buf + 0x04u));
            u8* const dst = readPtr(self + 0x19cu);
            writeU32(dst + 0xe0u, readU32(buf + 0x10u));
            writeU32(dst + 0xe4u, readU32(buf + 0x14u));
            writeU32(readPtr(self + 0x19cu) + 0xe8u, readU32(buf + 0x08u));
        }
    }
}

u32 submitCmdAndBarrier03aecb38(u8* self, u8* cmd, u32 a, u32 b, u32 c) {
    if (readU8(self + 0x701u) != 0u) {
        writeU8(cmd + 0x0du, 4u);
        callVoid(kOSMemoryBarrierAddr);
        if (callU32(0x03aebdd8u, self, cmd, a, b, c) != 0u) {
            callVoid(0x03aec544u, self, cmd);
            callVoid(0x03aecaf0u, self, cmd);
            return 1u;
        }
    }
    return 0u;
}

void initRenderBuffer03accafc(u8* self, u8* heap) {
    u8* const mem = callPtr(0x0308e5a0u, 0x1398u, heap, 4u);
    u8* const obj = (mem != nullptr) ? callPtr(0x03aa3898u, mem) : nullptr;
    writePtr(self + 0x98u, obj);
    callVoid(0x03aa4378u, obj, 1u, heap, 0u);
    writeU8(readPtr(self + 0x98u) + 0x1b8u, 1u);
    u8* sub = readPtr(self + 0x98u);
    if (sub != nullptr) {
        sub += 4u;
    }
    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    writeU32(nameStr.ptr()->data() + 0x00u, 0x1036ada4u);
    writeU32(nameStr.ptr()->data() + 0x04u, 0x10263910u);
    callVoid(0x03ad41f4u, self + 0x14u, sub, nameStr.ptr()->data());
}

u8* acquireClearedSlot03b1219c(u8* self) {
    const u32 count = readU32(self + 0x08u);
    if (static_cast<s32>(count) > 0x0f) {
        return nullptr;
    }
    u8* arr = readPtr(self + 0x04u);
    if (count < readU32(self + 0x00u)) {
        arr += count * 4u;
    }
    u8* const entry = readPtr(arr);
    callVoid(kOSBlockSetAddr, readPtr(entry + 0x04u), 0u, readU32(entry + 0x00u) * 0x0cu);
    writeU32(entry + 0x08u, 0u);
    writeU32(self + 0x08u, readU32(self + 0x08u) + 1u);
    return entry;
}

void applyPassUniforms03b1b458(u8* self, u8* dispList, u32 idx) {
    u8* target = readPtr(self + 0x194u);
    if (idx < readU32(self + 0x190u)) {
        target += idx * 0x1708u;
    }
    u8* const sub = target + 0x938u;
    callVoid(0x030c078cu, sub, dispList);
    botw::GuestLocal<std::array<u8, 0x28>> stackData{};
    u8* const vec = stackData.ptr()->data() + 0x00u;
    u8* const state = stackData.ptr()->data() + 0x10u;
    callVoid(0x030c4190u, state, sub);
    callVoid(0x030c44ccu, state, dispList, sub);
    const f32 fillVal = readGuestF32(0x10371750u);
    writeF32(vec + 0x00u, fillVal);
    writeF32(vec + 0x04u, fillVal);
    writeF32(vec + 0x08u, fillVal);
    writeF32(vec + 0x0cu, fillVal);
    callVoid(0x03a76690u, sub, dispList, 1u, vec, 0u);
}

void scaleDimensions03acd224(const u8* self, u8* sizeOut) {
    const f32 w =
        static_cast<f32>(s32ToF64Sub(readU32(sizeOut + 0x04u), readGuestF64(0x1036ad38u)));
    s32 scaledW = fctiwz(static_cast<f64>(w * readF32(self + 0xb8u)));
    if (scaledW < 1) {
        scaledW = 1;
    }
    writeU32(sizeOut + 0x04u, static_cast<u32>(scaledW));
    const f32 h =
        static_cast<f32>(s32ToF64Sub(readU32(sizeOut + 0x08u), readGuestF64(0x1036ad38u)));
    s32 scaledH = fctiwz(static_cast<f64>(h * readF32(self + 0xbcu)));
    if (scaledH < 1) {
        scaledH = 1;
    }
    writeU32(sizeOut + 0x08u, static_cast<u32>(scaledH));
}

u32 lookupMapEntry0317a664(u8* self, const u8* keyStr) {
    botw::GuestLocal<std::array<u8, 16>> stackData{};
    u8* const base = stackData.ptr()->data();
    writePtr(base + 0x00u, keyStr);
    writeU32(base + 0x04u, 0x10263910u);
    const u32 hashVal = callU32(0x0318040cu, base + 0x00u);
    writeU32(base + 0x08u, 0u);
    writeU32(base + 0x0cu, hashVal);
    u8* node = callPtr(0x0317b630u, self + 0x98u, readPtr(self + 0x98u), base + 0x08u);
    if (node != nullptr) {
        node += 0x0cu;
    }
    if (node == nullptr) {
        return 0u;
    }
    return readU32(node);
}

void initSystemHeap031a1ff8(u8* self, u8* parentHeap) {
    callVoid(0x0319fb1cu, parentHeap);
    callVoid(0x0319fe10u, readGuestPtr(0x1046d21cu), parentHeap);
    callVoid(0x0308eaccu, self + 0x50u, 8u, parentHeap, 4u);
    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    writeU32(nameStr.ptr()->data() + 0x00u, 0x1028d130u);
    writeU32(nameStr.ptr()->data() + 0x04u, 0x10263910u);
    u8* const heap = callPtr(0x030a5fa0u, 0x180000u, nameStr.ptr()->data(), parentHeap, 4u, 1u, 1u);
    writePtr(self + 0x5cu, heap);
}

u32 copyFixedRingChunk031f99e0(u8* self, u8* dst, u8* cursorPtr, u32 len) {
    const u32 cursor = readU32(cursorPtr);
    if (static_cast<s32>(cursor + len - 1u) > 0xbf) {
        return 0u;
    }
    u8* src = self + 0x04u;
    if (cursor < 0xc0u) {
        src += cursor;
    }
    callVoid(kOSBlockMoveAddr, dst, src, len, 0u);
    writeU32(cursorPtr, readU32(cursorPtr) + len);
    return 1u;
}

void updateTimeOfDayAnim0325f06c(const u8* self) {
    u8* const animObj = readPtr(readPtr(self + 0x00u) + 0x394u);
    u8* const timeMgr = readGuestPtr(0x1046e118u);
    if (animObj != nullptr && timeMgr != nullptr) {
        const u32 rem = readU32(timeMgr + 0x1cu) % 300u;
        const f32 remF = static_cast<f32>(u32ToF64Sub(rem, readGuestF64(0x10299540u)));
        const f32 frame = (remF + readF32(timeMgr + 0x18u)) / readGuestF32(0x10299548u);
        callVoid(0x0370e50cu, animObj, 0u, 1u, frame);
    }
}

u32 tryApplyConfig03306f8c(u8* self, u32 paramA, u32 paramB) {
    if (callU32(0x032e07b8u, self, paramA) == 0u ||
        callU32(0x0331d704u, self + 0x100u, paramA, paramB) == 0u) {
        return 0u;
    }
    callVoid(0x03306f04u, self, readPtr(self + 0x04u) + 0x1f8u);
    return 1u;
}

s32 getEdgeEndpointSign033a6f98(u8* self) {
    u8* const list = callPtr(0x0314e9f4u, self);
    if (callPtr(0x0314daf0u, list, 0u) == self) {
        return 1;
    }
    s32 res = 0;
    const s32 count = static_cast<s32>(callU32(0x0314dae8u, list));
    if (callPtr(0x0314daf0u, list, static_cast<u32>(count - 1)) == self) {
        res = -1;
    }
    return res;
}

u8* createNodeObj03491198(u8* self, u32 a1, u32 a2, u32 a3, u32 a4, [[maybe_unused]] u32 unusedA5,
                          u32 a6) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x94u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x034930b4u, self, a1, a3, a4, 1u, a6);
    const u32 gval = readGuestU32(0x102c9dccu);
    writeU32(self + 0x8cu, a2);
    writeU32(self + 0x90u, gval);
    writeU32(self + 0x10u, 0x102c9e58u);
    writeU32(self + 0x0cu, 0x102c9dd0u);
    return self;
}

u32 findLockedValue035123f0(u8* self, const u8* keyPtr) {
    const u32 keyVal = readU32(keyPtr);
    u8* const mutex = self + 0x20u;
    callVoid(0x030bb668u, mutex);
    botw::GuestLocal<std::array<u8, 4>> keyBuf{};
    writeU32(keyBuf.ptr()->data(), keyVal);
    u8* const entry = callPtr(0x03512088u, self, keyBuf.ptr()->data());
    if (entry == nullptr) {
        callVoid(0x030bb69cu, mutex);
        return 0u;
    }
    const u32 val = readU32(entry);
    callVoid(0x030bb69cu, mutex);
    return val;
}

void initGlobalStatA03532264() {
    writeGuestF32(0x10555f24u, readGuestF32(0x102d9538u));
    writeGuestF32(0x10555f28u, readGuestF32(0x102d953cu));
    writeGuestU32(0x10555f20u, 0u);
    writeGuestU32(0x10555f2cu, 0x008004efu);
    writeGuestU64(0x10555f10u, callU64(kOSGetSystemTimeAddr));
    writeGuestU32(0x10555f18u, 0u);
    writeGuestU32(0x10555f1cu, 0u);
    writeGuestF32(0x10555f30u, readGuestF32(0x102d9540u));
    writeGuestF32(0x10555f34u, readGuestF32(0x102d9544u));
}

void initGlobalStatB03537d90() {
    writeGuestF32(0x1055603cu, readGuestF32(0x102da950u));
    writeGuestF32(0x10556040u, readGuestF32(0x102da954u));
    writeGuestU32(0x10556038u, 0u);
    writeGuestU32(0x10556044u, 0x008004efu);
    writeGuestU64(0x10556028u, callU64(kOSGetSystemTimeAddr));
    writeGuestU32(0x10556030u, 0u);
    writeGuestU32(0x10556034u, 0u);
    writeGuestF32(0x10556048u, readGuestF32(0x102da958u));
    writeGuestF32(0x1055604cu, readGuestF32(0x102da95cu));
}

BOTW_EXPORT(0x039b2480, &sead::dispatchSubEntry039b2480);
BOTW_EXPORT(0x03a8a2b0, &sead::appendQueueNode03a8a2b0);
BOTW_EXPORT(0x03a0a94c, &sead::applyUniformVecPair03a0a94c);
BOTW_EXPORT(0x03a1bbd4, &sead::logEnumLabel03a1bbd4);
BOTW_EXPORT(0x03a5ace4, &sead::applyNodeUniform03a5ace4);
BOTW_EXPORT(0x039fcb90, &sead::recordCoreTimestamp039fcb90);
BOTW_EXPORT(0x03a4dc14, &sead::initBufferCopy03a4dc14);
BOTW_EXPORT(0x03a6d1ec, &sead::drawIndexedPass03a6d1ec);
BOTW_EXPORT(0x039d146c, &sead::submitMeshDraw039d146c);
BOTW_EXPORT(0x03a00830, &sead::getEntryChecked03a00830);
BOTW_EXPORT(0x03a148d4, &sead::flushRenderTargetA03a148d4);
BOTW_EXPORT(0x03a14970, &sead::flushRenderTargetB03a14970);
BOTW_EXPORT(0x03a837f4, &sead::allocUniformTable03a837f4);
BOTW_EXPORT(0x02b3cc08, &sead::initRandomRangeTimer02b3cc08);
BOTW_EXPORT(0x02c00204, &sead::checkWorldFlag02c00204);
BOTW_EXPORT(0x02d7f0e8, &sead::triggerActorAnim02d7f0e8);
BOTW_EXPORT(0x02e71e90, &sead::updateActorCarryPos02e71e90);
BOTW_EXPORT(0x02e74d00, &sead::isAnimFinishedOrIdle02e74d00);
BOTW_EXPORT(0x02e934a0, &sead::destroyNodeTypeA02e934a0);
BOTW_EXPORT(0x02e94038, &sead::destroyNodeTypeB02e94038);
BOTW_EXPORT(0x02ef7b08, &sead::postMessageLocked02ef7b08);
BOTW_EXPORT(0x0300a114, &sead::dispatchEventAction0300a114);
BOTW_EXPORT(0x03046f1c, &sead::createMainHeap03046f1c);
BOTW_EXPORT(0x03050cb8, &sead::resetWorldState03050cb8);
BOTW_EXPORT(0x030c8a98, &sead::checkHeapOverflow030c8a98);
BOTW_EXPORT(0x030de9e8, &sead::createTaskObj030de9e8);
BOTW_EXPORT(0x03b2942c, &sead::destroyEnvObject03b2942c);
BOTW_EXPORT(0x03b10fd4, &sead::initDefaultMat34Table03b10fd4);
BOTW_EXPORT(0x03abfb5c, &sead::drawPass03abfb5c);
BOTW_EXPORT(0x03b4ae70, &sead::constructSoundChannel03b4ae70);
BOTW_EXPORT(0x03ac67f0, &sead::drawPassByMode03ac67f0);
BOTW_EXPORT(0x03ae6204, &sead::syncSoundParams03ae6204);
BOTW_EXPORT(0x03aecb38, &sead::submitCmdAndBarrier03aecb38);
BOTW_EXPORT(0x03accafc, &sead::initRenderBuffer03accafc);
BOTW_EXPORT(0x03b1219c, &sead::acquireClearedSlot03b1219c);
BOTW_EXPORT(0x03b1b458, &sead::applyPassUniforms03b1b458);
BOTW_EXPORT(0x03acd224, &sead::scaleDimensions03acd224);
BOTW_EXPORT(0x0317a664, &sead::lookupMapEntry0317a664);
BOTW_EXPORT(0x031a1ff8, &sead::initSystemHeap031a1ff8);
BOTW_EXPORT(0x031f99e0, &sead::copyFixedRingChunk031f99e0);
BOTW_EXPORT(0x0325f06c, &sead::updateTimeOfDayAnim0325f06c);
BOTW_EXPORT(0x03306f8c, &sead::tryApplyConfig03306f8c);
BOTW_EXPORT(0x033a6f98, &sead::getEdgeEndpointSign033a6f98);
BOTW_EXPORT(0x03491198, &sead::createNodeObj03491198);
BOTW_EXPORT(0x035123f0, &sead::findLockedValue035123f0);
BOTW_EXPORT(0x03532264, &sead::initGlobalStatA03532264);
BOTW_EXPORT(0x03537d90, &sead::initGlobalStatB03537d90);

} // namespace sead
