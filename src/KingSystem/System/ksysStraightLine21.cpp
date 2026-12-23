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

[[maybe_unused]] constexpr u32 kOSGetCoreIdAddr = 0x04005070u;
[[maybe_unused]] constexpr u32 kOSGetSystemTimeAddr = 0x040050a8u;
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

[[maybe_unused]] inline s32 readGuestS32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*botw::guest_to_host<botw::be<s32>>(addr));
#else
    (void)addr;
    return 0;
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

[[maybe_unused]] inline f32 u32RandToUnitF32(u32 randVal, u32 biasAddr, u32 scaleAddr) {
    const u32 mantissaBits = (randVal >> 9u) | 0x3f800000u;
    return (std::bit_cast<f32>(mantissaBits) - readGuestF32(biasAddr)) * readGuestF32(scaleAddr);
}

[[maybe_unused]] inline u8* getDualRingEntry(u8* self, u32 idx) {
    u8* lock = self + 0x04u;
    callVoid(0x030bb668u, lock);
    const u32 count0 = readU32(self + 0x48u);
    if (static_cast<s32>(count0 + readU32(self + 0x60u)) < 1) {
        callVoid(0x030bb69cu, lock);
        return nullptr;
    }
    if (static_cast<s32>(idx) < static_cast<s32>(count0)) {
        u8* base0 = readPtr(self + 0x4cu);
        if (idx < count0) {
            base0 += idx * 0x24cu;
        }
        callVoid(0x030bb69cu, lock);
        return base0;
    }
    const u32 diff = idx - count0;
    u8* base1 = readPtr(self + 0x5cu);
    if (diff < readU32(self + 0x58u)) {
        base1 += diff * 0x24cu;
    }
    callVoid(0x030bb69cu, lock);
    return base1;
}

template <typename ValT>
[[maybe_unused]] inline u32 setGdtParam(u8* mgr, ValT value, const u8* name, u32 setterAddr,
                                        u32 buf1Off, u32 buf2Off, u32 flagOff, u32 hasCopyOff,
                                        u32 readOnlyOff) {
    if (((readU32(mgr + 0x730u) >> 18u) & 1u) != 0u) {
        return 0u;
    }
    if (readU8(mgr + readOnlyOff) == 0u) {
        const u32 res = callU32(setterAddr, readPtr(readPtr(mgr + buf1Off)), value, name,
                                readU8(mgr + flagOff), 1u, 0u);
        if (res != 0u && readU8(mgr + hasCopyOff) != 0u) {
            callVoid(setterAddr, readPtr(readPtr(mgr + buf2Off)), value, name,
                     readU8(mgr + flagOff), 1u, 0u);
        }
        return res;
    }
    return 0u;
}

[[maybe_unused]] inline void dispatchWeightedBranch(u8* self, u32 offA, u32 offB, u32 fnLow,
                                                    u32 fnMid, u32 fnHigh) {
    const u32 randVal = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    u8* tableObj = readPtr(self + 0x134u);
    const u32 idx = readU32(self + 0x144u);
    const f32 r = u32RandToUnitF32(randVal, 0x102d6b30u, 0x102d6b34u);

    const u32 count = readU32(tableObj + 0x1b8u);
    u8* entryA = readPtr(tableObj + 0x1bcu);
    if (idx < count) {
        entryA += idx * 0x7cu;
    }
    u8* entryB = readPtr(tableObj + 0x1bcu);
    if (idx < count) {
        entryB += idx * 0x7cu;
    }

    const f32 thresh = readF32(entryA + offA);
    const f32 span = readF32(entryB + offB);
    if (r < thresh) {
        callVoid(fnLow, self);
        return;
    }
    if (r < thresh + span) {
        callVoid(fnMid, self);
        return;
    }
    callVoid(fnHigh, self);
}

[[maybe_unused]] inline void updateGdtFlagBit0(u8* self, u32 flagIdOff) {
    botw::GuestLocal<std::array<u8, 4>> outBuf{};
    writeU8(outBuf.ptr()->data(), 0u);

    u8* gdt = readGuestPtr(0x1046d5b0u);
    const u32 id = readU32(self + flagIdOff);
    u8 flag = 0u;
    if (((readU32(gdt + 0x730u) >> 15u) & 1u) == 1u || id == 0xffffffffu) {
        if ((id >> 24u) == readU32(gdt + 0x740u)) {
            callVoid(0x0320f994u, readPtr(readPtr(gdt + 0x710u)), outBuf.ptr()->data(),
                     id & 0xffffffu, readU8(gdt + 0x714u));
            flag = readU8(outBuf.ptr()->data());
        }
    } else {
        callVoid(0x0320f994u, readPtr(readPtr(gdt + 0x710u)), outBuf.ptr()->data(), id,
                 readU8(gdt + 0x714u));
        flag = readU8(outBuf.ptr()->data());
    }

    const u32 state = readU32(self + 0x18u);
    if (flag == 0u) {
        writeU32(self + 0x18u, state & 0xfffffffeu);
        return;
    }
    writeU32(self + 0x18u, state | 1u);
}

template <typename KeyOrIdx>
[[maybe_unused]] inline void resolveByamlIterEntry(const u8* self, u8* outIter, KeyOrIdx keyOrIdx,
                                                   u32 lookupFnAddr) {
    botw::GuestLocal<std::array<u8, 8>> entry{};
    callVoid(0x0396cf14u, entry.ptr()->data());
    if (callS32(lookupFnAddr, self, entry.ptr()->data(), keyOrIdx) != 0) {
        const u8 kind = readU8(entry.ptr()->data() + 4u);
        if (kind == 0xc0u || kind == 0xc1u) {
            const u8* dataBase = readPtr(self);
            callVoid(0x0396bec8u, outIter, dataBase, dataBase + readS32(entry.ptr()->data()));
            return;
        }
        if (kind == 0xffu) {
            callVoid(0x0396bec8u, outIter, readPtr(self), nullptr);
            return;
        }
    }
    callVoid(0x0396bd98u, outIter);
}

} // namespace

namespace ksys {

void combineVec3AbsMax_031a25a8(u8* dst, const u8* src) {
    const f32 neg = readGuestF32(0x1028d174u);
    const f32 pos = readGuestF32(0x1028d170u);

    const f32 a0 = readF32(dst + 0x00u);
    const f32 b0 = readF32(src + 0x00u);
    const f32 sa0 = (a0 >= 0.0f) ? pos : neg;
    const f32 sb0 = (b0 >= 0.0f) ? pos : neg;
    const f32 a1Pre = readF32(dst + 0x04u);
    const f32 sa1 = (a1Pre >= 0.0f) ? pos : neg;
    if (sa0 == sb0) {
        const f32 absA0 = std::fabs(a0);
        const f32 absB0 = std::fabs(b0);
        const f32 max0 = ((absB0 - absA0) >= 0.0f) ? absB0 : absA0;
        writeF32(dst + 0x00u, sa0 * max0);
    } else {
        writeF32(dst + 0x00u, a0 + b0);
    }

    const f32 b1 = readF32(src + 0x04u);
    const f32 sb1 = (b1 >= 0.0f) ? pos : neg;
    const f32 a1 = readF32(dst + 0x04u);
    const f32 a2Pre = readF32(dst + 0x08u);
    const f32 sa2 = (a2Pre >= 0.0f) ? pos : neg;
    if (sa1 == sb1) {
        const f32 absA1 = std::fabs(a1);
        const f32 absB1 = std::fabs(b1);
        const f32 max1 = ((absB1 - absA1) >= 0.0f) ? absB1 : absA1;
        writeF32(dst + 0x04u, sa1 * max1);
    } else {
        writeF32(dst + 0x04u, a1 + b1);
    }

    const f32 b2 = readF32(src + 0x08u);
    const f32 sb2 = (b2 >= 0.0f) ? pos : neg;
    const f32 a2 = readF32(dst + 0x08u);
    if (sa2 != sb2) {
        writeF32(dst + 0x08u, a2 + b2);
        return;
    }
    const f32 absA2 = std::fabs(a2);
    const f32 absB2 = std::fabs(b2);
    const f32 max2 = ((absB2 - absA2) >= 0.0f) ? absB2 : absA2;
    writeF32(dst + 0x08u, sa2 * max2);
}

u32 readShaderParamValue_033ea870(u8* dst, const u8* src, u32 type, u32 markUsed) {
    botw::GuestLocal<botw::be<u16>> slotIdx(static_cast<u16>(0u));
    botw::GuestLocal<botw::be<u32>> blockPtr(0u);

    if (markUsed != 0u) {
        callVoid(0x039961e0u, blockPtr.ptr(), slotIdx.ptr());
        u8* block = guestPtr(static_cast<u32>(*blockPtr.ptr()));
        u8* entry = readPtr(block + 0x44u) + static_cast<u32>(*slotIdx.ptr()) * 0x0cu;
        writeU8(block, static_cast<u8>(readU8(block) | 1u));
        writeU16(entry + 0x06u, static_cast<u16>(readU16(entry + 0x06u) | 2u));
    }

    if (type == 0x0cu) {
        writeU32(dst, readU32(src));
        return 4u;
    }
    if (type == 0x0fu) {
        writeU32(dst + 0x00u, readU32(src + 0x00u));
        writeU32(dst + 0x04u, readU32(src + 0x04u));
        writeU32(dst + 0x08u, readU32(src + 0x08u));
        writeU32(dst + 0x0cu, readU32(src + 0x0cu));
        return 0x10u;
    }
    return 0u;
}

u32 initOverlayArenaHeaps_034ed5e4(u8* self, u8* parentHeap) {
    if (parentHeap != nullptr) {
        writeU8(self + 0x10u, static_cast<u8>(readU8(self + 0x10u) & 0xfdu));

        botw::GuestLocal<GuestSafeString> nameA;
        nameA->cstr = 0x102cf930u;
        nameA->vtbl = kSafeStringVtblAddr;
        u8* heapA = callPtr(0x030a5e24u, 0x0c200000u, nameA.ptr(), parentHeap, 4u, 1u, 0u);
        writePtr(self + 0x18u, heapA);
        if (heapA != nullptr) {
            callVoid(0x034ed524u, self);

            botw::GuestLocal<GuestSafeString> nameB;
            nameB->cstr = 0x102cf93cu;
            nameB->vtbl = kSafeStringVtblAddr;
            u8* heapB = callPtr(0x030a5e24u, 0x0fd00000u, nameB.ptr(), parentHeap, 4u, 1u, 0u);
            writePtr(self + 0x1cu, heapB);
            if (heapB != nullptr) {
                return 1u;
            }
        }
    }
    return 0u;
}

void destroyActorMgr_031fb6dc(u8* self, u32 flags) {
    if (self != nullptr) {
        callVoid(0x0420cd64u, self + 0x998u, 0x40u, 0x20u, 0x031fe948u, 0u, 0u);
        callVoid(0x030dfefcu, self + 0x978u, 0u);
        callVoid(0x030dfefcu, self + 0x95cu, 0u);
        callVoid(0x0420cd64u, self + 0x53cu, 8u, 0x84u, 0x031fe870u, 0u, 0u);
        callVoid(0x0420cd64u, self + 0x11cu, 8u, 0x84u, 0x031fe870u, 0u, 0u);
        if (static_cast<u32>(toGuestAddr(self) + 0x98u) != 0u) {
            callVoid(0x030dea80u, self + 0xb0u, 2u);
        }
        if (static_cast<u32>(toGuestAddr(self) + 0x14u) != 0u) {
            callVoid(0x030dea80u, self + 0x2cu, 2u);
        }
        if ((flags & 1u) != 0u) {
            callVoid(0x0308e6d0u, self);
        }
    }
}

u32 setupTimelineNode_033a6964(u8* self, u8* node) {
    u8* handle = callPtr(0x0314e9f4u, node);
    u32 idx = 0u;
    writePtr(self + 0x1cu, handle);
    if (callPtr(0x0314daf0u, handle, 0u) != node) {
        idx = callU32(0x0314dae8u, readPtr(self + 0x1cu)) - 1u;
    }

    const f32 fIdx = static_cast<f32>(s32ToF64Sub(idx, readGuestF64(0x102b9ea0u)));
    callVoid(0x033a609cu, fIdx, self);
    if (callS32(0x0314dae8u, readPtr(self + 0x1cu)) == 1 && callS32(0x0314e9fcu, node) == 0) {
        callVoid(0x0314d6a0u, node);
        callVoid(0x033a6960u);
        callVoid(0x033a5ea8u, self);
        return 0u;
    }
    return 1u;
}

u8* createDebugPrimitive_034d1090(u8* self, u8* heap, u32 color, u32 userData) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x40u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x3cu, 0x102cd250u);
    writeU32(self + 0x04u, color);
    writeU32(self + 0x08u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x0cu, readGuestU32(0x10549dd4u));
    writeU32(self + 0x10u, readGuestU32(0x10549dd8u));
    writeU32(self + 0x14u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x18u, readGuestU32(0x10549dd4u));
    writeU32(self + 0x1cu, readGuestU32(0x10549dd8u));
    writeU32(self + 0x20u, readGuestU32(0x10549c08u));
    writeU32(self + 0x24u, readGuestU32(0x10549c0cu));
    writeU32(self + 0x28u, readGuestU32(0x10549c10u));
    writeU32(self + 0x2cu, readGuestU32(0x10549c14u));
    writeU32(self + 0x38u, userData);
    writeU8(self + 0x30u, 0u);
    writeU8(self + 0x31u, 0u);
    writeU8(self + 0x32u, 0u);
    writeU32(self + 0x34u, 0u);
    if (heap != nullptr) {
        writePtr(self + 0x00u, heap);
    }
    return callPtr(0x034d00ecu, self);
}

bool openEffectFileB_037aabb4(u8* self, u8* resData, u8* heap, u32 optA, u32 optB, u32 optC,
                              u32 optD) {
    u8* mgr = readGuestPtr(0x1047c2b8u);
    if (readPtr(mgr + 0x30u) != nullptr) {
        callVoid(0x03840334u, readPtr(mgr + 0x30u), readU32(self + 0x3c0u), 0u);
    }

    u8* handle = callPtr(0x03984e0cu, resData, optA, optB, heap, optC, optD, 0u);
    writePtr(self + 0x330u, handle);

    u8* mgrPost = readGuestPtr(0x1047c2b8u);
    if (readPtr(mgrPost + 0x30u) != nullptr) {
        callVoid(0x03840394u, readPtr(mgrPost + 0x30u));
        handle = readPtr(self + 0x330u);
    }

    u8* passHandle = nullptr;
    if (handle != nullptr) {
        writePtr(handle + 0xa8u, self + 0x454u);
        passHandle = readPtr(self + 0x330u);
    }
    callVoid(0x037aaa70u, self, passHandle);

    botw::GuestLocal<GuestSafeString> labelStr;
    labelStr->cstr = 0x1031abc0u;
    labelStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x03987854u, readPtr(self + 0x330u), labelStr.ptr());
    return readPtr(self + 0x330u) != nullptr;
}

void enqueueResourceRequest_034f6a3c(u8* self, u8* req) {
    callVoid(0x034f69b0u, self, req);
    u8* sub = readPtr(self + 0x14u);
    callVoid(0x038e9fc4u, sub);

    botw::GuestLocal<std::array<u8, 8>> pair{};
    writeU32(pair.ptr()->data() + 0x00u, readU32(self + 0x10u));
    writeU32(pair.ptr()->data() + 0x04u, readU32(sub + 0x0cu));
    callVoid(0x034f1930u, req, pair.ptr()->data());
    callVoid(0x038e9f78u, readPtr(self + 0x14u));

    if (readS32(self + 0x88u) < readS32(self + 0x94u)) {
        u8* node = readPtr(self + 0x8cu);
        if (node == nullptr) {
            callVoid(0x0308e7e8u, self + 0x80u, 4u);
            writeU32(self + 0x88u, readU32(self + 0x88u) + 1u);
        } else {
            writePtr(self + 0x8cu, readPtr(node));
            writeU32(node + 0x08u, 0u);
            writePtr(node + 0x00u, req);
            writeU32(node + 0x04u, 0u);
            callVoid(0x0308e7e8u, self + 0x80u, node + 0x04u);
            writeU32(self + 0x88u, readU32(self + 0x88u) + 1u);
        }
    }
}

void dispatchWeightedBranchA_0351fc8c(u8* self) {
    dispatchWeightedBranch(self, 0x38u, 0x48u, 0x0351f49cu, 0x0351fa94u, 0x0351fbe8u);
}

void dispatchWeightedBranchB_0351fe34(u8* self) {
    dispatchWeightedBranch(self, 0x58u, 0x68u, 0x0351fa94u, 0x0351fbe8u, 0x0351fd74u);
}

void applyDrawState_036f3d5c(u8* self, u8* drawCtx) {
    const u32 coreId = callU32(kOSGetCoreIdAddr);
    const u32 slotIdx = readGuestU32(0x1054aba0u + coreId * 4u);
    u8* state = readPtr(self + 0x360u);
    if (slotIdx < readU32(self + 0x35cu)) {
        state += slotIdx * 0x103cu;
    }

    callVoid(0x030c078cu, state, drawCtx);
    u32 flag = 0u;
    if (((readU32(self + 0x944u) >> 15u) & 1u) != 0u && callS32(0x036f3d10u, self) != 0) {
        flag = 1u;
    }

    botw::GuestLocal<std::array<u8, 28>> backup{};
    u8* backupPtr = callPtr(0x030c4190u, backup.ptr()->data(), state);
    callVoid(0x03a76b2cu, readGuestF32(0x10309f94u), state, drawCtx, 0u, 2u, guestPtr(0x1054a4fcu),
             0u, backupPtr, flag ^ 1u);
}

void updateCameraAspect_0386cf60(u8* self) {
    if (callS32(0x0396af74u, self + 0xc0u) == -1) {
        return;
    }

    u8* mgr = readGuestPtr(0x1047ec78u);
    u8* ptrSlot = readPtr(mgr + 0x24u);
    const u32 idx = readU32(self + 0x04u);
    if (idx < readU32(mgr + 0x20u)) {
        ptrSlot += idx * 4u;
    }

    u8* viewport = readPtr(ptrSlot);
    if (viewport != nullptr) {
        u8* camInfo = callPtr(0x0396b19cu, self + 0xc0u);
        if (camInfo != nullptr) {
            writeU32(self + 0xb8u, readU32(camInfo + 0x6cu));
            const u32 v70 = readU32(camInfo + 0x70u);
            writeU8(self + 0x08u, 1u);
            writeU32(self + 0xbcu, v70);
            callVoid(0x030c16d0u, self + 0x08u, readF32(camInfo + 0x68u));
            writeU8(self + 0x08u, 1u);
            writeU32(self + 0x9cu, readU32(camInfo + 0x60u));
            writeU32(self + 0xa0u, readU32(camInfo + 0x64u));
            const f32 w = readF32(viewport + 0x20u) - readF32(viewport + 0x18u);
            const f32 h = readF32(viewport + 0x24u) - readF32(viewport + 0x1cu);
            writeF32(self + 0xb4u, w / h);
        }
    }
}

void registerSortedItem_038cd160(u8* self, u32 key, const u8* srcItem) {
    const u64 res = callU64(0x038cd104u, self, key);
    const u32 idx = static_cast<u32>(res >> 32u);
    u8* listPtr = guestPtr(static_cast<u32>(res & 0xffffffffull));
    if (idx == 0xffffffffu) {
        return;
    }

    u8* dst = readPtr(self + 0x24u);
    if (idx < readU32(self + 0x20u)) {
        dst += idx * 0x38u;
    }
    for (u32 i = 0u; i < 13u; ++i) {
        writeU32(dst + i * 4u, readU32(srcItem + i * 4u));
    }
    writeU8(dst + 0x34u, readU8(srcItem + 0x34u));

    if (readS32(listPtr + 0x08u) < readS32(listPtr + 0x00u)) {
        const u64 res2 = callU64(0x038cd144u, self, listPtr);
        const u32 idx2 = static_cast<u32>(res2 >> 32u);
        u8* listPtr2 = guestPtr(static_cast<u32>(res2 & 0xffffffffull));
        u8* slot = readPtr(listPtr2 + 0x04u);
        if (idx2 < readU32(listPtr2 + 0x00u)) {
            slot += idx2 * 4u;
        }
        writePtr(slot, dst);
    }
}

u32 consumeResourceCount_03163240(u8* self, u8* inOutNeeded) {
    const u32 cur = readU32(self + 0x18u);
    const u32 needed = readU32(inOutNeeded);
    if (cur == 0u) {
        return ((0u - needed) & ~needed) >> 31u;
    }

    u32 rem = cur - needed;
    if (static_cast<s32>(rem) < 0) {
        rem = 0u;
    }
    writeU32(inOutNeeded, (needed + rem) - cur);

    const f64 bias = readGuestF64(0x10288eb0u);
    const f32 fRem = static_cast<f32>(s32ToF64Sub(rem, bias));
    const f32 fMax = static_cast<f32>(s32ToF64Sub(readU32(self + 0x1cu), bias));
    const f32 fMin = readGuestF32(0x10288ebcu);

    if (fRem < fMin) {
        writeS32(self + 0x18u, ppcFctiwz(static_cast<f64>(fMin)));
    } else {
        const f32 clamped = (fMax < fRem) ? fMax : fRem;
        writeS32(self + 0x18u, ppcFctiwz(static_cast<f64>(clamped)));
    }
    return (cur != rem) ? 1u : 0u;
}

u32 setGdtParam2Bool_032002d4(u8* mgr, u32 value, const u8* name) {
    return setGdtParam(mgr, value, name, 0x032163ccu, 0x70cu, 0x710u, 0x714u, 0x715u, 0x716u);
}

u32 setGdtParam1Bool_03203b7c(u8* mgr, u32 value, const u8* name) {
    return setGdtParam(mgr, value, name, 0x032163ccu, 0x6fcu, 0x700u, 0x704u, 0x705u, 0x706u);
}

u32 setGdtParam1S32_03203c7c(u8* mgr, s32 value, const u8* name) {
    return setGdtParam(mgr, value, name, 0x03216440u, 0x6fcu, 0x700u, 0x704u, 0x705u, 0x706u);
}

u32 setGdtParam1Str_03203e5c(u8* mgr, const u8* value, const u8* name) {
    return setGdtParam(mgr, value, name, 0x03216534u, 0x6fcu, 0x700u, 0x704u, 0x705u, 0x706u);
}

u32 setGdtParam2S32_0320400c(u8* mgr, s32 value, const u8* name) {
    return setGdtParam(mgr, value, name, 0x03216440u, 0x70cu, 0x710u, 0x714u, 0x715u, 0x716u);
}

u32 setGdtParam2Str_032041ec(u8* mgr, const u8* value, const u8* name) {
    return setGdtParam(mgr, value, name, 0x03216534u, 0x70cu, 0x710u, 0x714u, 0x715u, 0x716u);
}

u32 setGdtParam2Str64_032042d0(u8* mgr, const u8* value, const u8* name) {
    return setGdtParam(mgr, value, name, 0x032165a8u, 0x70cu, 0x710u, 0x714u, 0x715u, 0x716u);
}

u32 setGdtParam2Vec3_032043b4(u8* mgr, const u8* value, const u8* name) {
    return setGdtParam(mgr, value, name, 0x0321661cu, 0x70cu, 0x710u, 0x714u, 0x715u, 0x716u);
}

void setVisibleState_0366f47c(u8* self, u8 visible, u32 flag) {
    if (readPtr(self + 0x2cu) != nullptr) {
        callVoid(0x0348da08u, readPtr(self + 0x2cu), flag, 1u);
    }
    if (((readU8(self + 0x88u) >> 3u) & 1u) != 1u) {
        writeU8(self + 0x30u, static_cast<u8>(visible ^ 1u));
        callVoid(0x0366e440u, self);
    }
    callVoid(0x0366e244u, self);

    u8* handle = readPtr(self + 0x3cu);
    if (handle != nullptr && readU32(handle + 0x0cu) == readU32(self + 0x40u)) {
        u8* owner = readPtr(handle + 0x10u);
        callVoid(0x03b9f470u, owner, guestPtr(0x10302594u), readU32(readPtr(handle + 0x14u)));
        u8* curHandle = readPtr(self + 0x3cu);
        callVoid(0x03ba12a8u, owner, curHandle, guestPtr(0x10302594u),
                 readU32(readPtr(curHandle + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(self + 0x3cu), 0xffffffffu);
    }
}

void updateGdtFlagA_03169a20(u8* self) { updateGdtFlagBit0(self, 0xdcu); }

void updateGdtFlagB_03169b00(u8* self) { updateGdtFlagBit0(self, 0xd8u); }

void destroyActorController_033b015c(u8* self, u32 flags) {
    if (self != nullptr) {
        writeU32(self + 0x00u, 0x102baa0cu);
        writeU32(self + 0xecu, 0x102baa34u);
        writeU32(self + 0xf0u, 0x102baa1cu);
        callVoid(0x0378c734u, self + 0x720u);
        callVoid(0x039883bcu, self + 0x6ccu, 2u);
        callVoid(0x0378da14u, self + 0x6b0u);
        callVoid(0x0378da14u, self + 0x628u);
        callVoid(0x0378da14u, self + 0x61cu);
        callVoid(0x0378da14u, self + 0x610u);
        if (static_cast<u32>(toGuestAddr(self) + 0x578u) != 0u) {
            callVoid(0x0378da14u, self + 0x584u);
            callVoid(0x0378da14u, self + 0x578u);
        }
        callVoid(0x030bb614u, self + 0x53cu, 2u);
        callVoid(0x03796418u, self, 0u);
        if ((flags & 1u) != 0u) {
            callVoid(0x0308e6d0u, self);
        }
    }
}

u32 parseParamFlag_03420a3c(u8* reader, u8* outVal, u8* keyStr) {
    if (callS32(0x03420900u, keyStr, guestPtr(0x10553b18u), 2u) != 0) {
        return callU32(0x0342099cu, reader, outVal, reader, keyStr);
    }

    botw::GuestLocal<std::array<u8, 8>> tempIter{};
    callVoid(0x0396bd98u, tempIter.ptr()->data());
    u32 ok = 0u;
    if (callS32(0x0396c904u, reader, tempIter.ptr()->data(), 0u) != 0 &&
        callS32(0x0342099cu, reader, outVal, tempIter.ptr()->data(), keyStr) != 0) {
        ok = 1u;
    }
    return ok;
}

void initLayoutPanel_03593ae4(u8* self) {
    callVoid(0x038fb898u, self + 0x24u);
    if (callS32(0x037e6128u, self + 0xdfcu) == 0) {
        botw::GuestLocal<GuestSafeString> strA;
        strA->cstr = 0x102e70d8u;
        strA->vtbl = kSafeStringVtblAddr;
        callVoid(0x03593430u, self, self + 0xdfcu, strA.ptr(), 1u, 0u);
    }

    u8* subObj = readPtr(readPtr(readGuestPtr(0x1047c390u) + 0x24u) + 0x04u);
    if (readPtr(subObj) == nullptr) {
        callVoid(0x0359f664u, subObj, readU32(self + 0x0cu), 1u);
    }

    if ((readU8(self + 0xdf8u) & 1u) == 0u) {
        botw::GuestLocal<GuestSafeString> strB;
        strB->cstr = 0x102e70c8u;
        strB->vtbl = kSafeStringVtblAddr;
        callVoid(0x035936e0u, self, strB.ptr(), self + 0xdecu, readU32(self + 0x0cu), 0u);
    }

    callVoid(0x035937ccu, self);
}

u32 findOrMarkByamlKey_035d5fb0(u8* self, const u8* key) {
    botw::GuestLocal<std::array<u8, 8>> iterA{};
    callVoid(0x0396bd98u, iterA.ptr()->data());
    if (callS32(0x0396c2bcu, readPtr(self + 0x10u), iterA.ptr()->data(), key) == 0) {
        botw::GuestLocal<std::array<u8, 8>> entryOut{};
        callVoid(0x035d642cu, guestPtr(readGuestU32(0x1047c184u) + 0x28u), entryOut.ptr()->data(),
                 guestPtr(0x102ed2f4u), key);
        u8* entry = readPtr(entryOut.ptr()->data());
        if (entry != nullptr && readU8(entryOut.ptr()->data() + 0x04u) != 0u) {
            writeU8(entry + 0x2cu, 1u);
        }
    } else {
        botw::GuestLocal<std::array<u8, 8>> iterB{};
        callVoid(0x0396bd98u, iterB.ptr()->data());
        if (callS32(0x0396c2bcu, iterA.ptr()->data(), iterB.ptr()->data(), guestPtr(0x102ed2e8u)) !=
            0) {
            return callU32(0x0396ce3cu, iterB.ptr()->data());
        }
    }
    return 0u;
}

s32 findMipLevel_037cc71c(f32 val, const u8* table) {
    const u8* entries = readPtr(table + 0x04u);
    if (val < readF32(entries + 0x14u)) {
        const u32 count = readU32(table);
        const u32 lastIdx = count - 1u;
        if (lastIdx < count) {
            entries += lastIdx * 0x18u;
        }
        const f32 ratio = val / readF32(entries + 0x14u);
        s32 floorVal = ppcFctiwz(static_cast<f64>(ratio));
        const f32 rounded =
            static_cast<f32>(s32ToF64Sub(static_cast<u32>(floorVal), readGuestF64(0x1031c9a8u)));
        if (rounded != ratio && ratio < readGuestF32(0x1031c998u)) {
            floorVal -= 1;
        }
        u32 bits = static_cast<u32>(floorVal);
        bits |= bits >> 1u;
        bits |= bits >> 2u;
        bits |= bits >> 4u;
        bits |= bits >> 8u;
        bits |= bits >> 16u;
        const s32 lz = callS32(0x030ac2ecu, bits);
        return static_cast<s32>(count) - lz - 1;
    }
    return 0;
}

void pushEventEntry_03841f6c(u8* self, u32 a, u32 b) {
    if (readS32(self + 0xf4u) < readS32(self + 0x100u)) {
        u8* node = readPtr(self + 0xf8u);
        if (node == nullptr) {
            callVoid(0x0308e7e8u, self + 0xecu, 0x0cu);
            writeU32(self + 0xf4u, readU32(self + 0xf4u) + 1u);
        } else {
            writePtr(self + 0xf8u, readPtr(node));
            writeU32(node + 0x10u, 0u);
            writeU32(node + 0x0cu, 0u);
            callVoid(0x0308e7e8u, self + 0xecu, node + 0x0cu);
            writeU32(self + 0xf4u, readU32(self + 0xf4u) + 1u);
        }
        writeU32(node + 0x00u, a);
        writeU32(node + 0x04u, b);
        writeU32(node + 0x08u, readU32(self + 0x6b8u));
        return;
    }

    u8* nullNode = nullptr;
    writeU32(nullNode + 0x04u, b);
    writeU32(nullNode + 0x00u, a);
    writeU32(nullNode + 0x08u, readU32(self + 0x6b8u));
}

u32 findByamlEntryAndValue_0396c948(const u8* self, u8* outInfo, u8* outValue, const u8* key) {
    if (callS32(0x0396bf70u, self) != 0) {
        botw::GuestLocal<std::array<u8, 4>> arrIter{};
        callVoid(0x0396d1f8u, arrIter.ptr()->data(), readU32(self + 0x04u));
        const u8* entry = callPtr(0x0396d3dcu, arrIter.ptr()->data(), key);
        if (entry != nullptr) {
            if (outInfo != nullptr) {
                writeU8(outInfo + 0x04u, readU8(entry + 0x03u));
                writeU32(outInfo + 0x00u, readU32(entry + 0x04u));
            }
            botw::GuestLocal<std::array<u8, 4>> dataIter{};
            const u8* base = readPtr(self);
            callVoid(0x0396cf54u, dataIter.ptr()->data(), base + readS32(base + 0x04u));
            const u32 val = callU32(0x0396cfdcu, dataIter.ptr()->data(), readU32(entry) >> 8u);
            writeU32(outValue, val);
            return 1u;
        }
    }
    return 0u;
}

void setupEffectTarget_031753e8(u8* self, u8* target, u32 arg) {
    writeGuestU32(0x1046e200u, 2u);
    if (target != nullptr) {
        if (callS32(0x031707a0u, target) != 0) {
            callVoid(0x031707b0u, target);
            return;
        }
        u8* sub = callPtr(0x0317097cu, target);
        if (sub != nullptr) {
            const u32 handleVal = callU32(0x03170984u, target);
            botw::GuestLocal<std::array<botw::be<u32>, 2>> pair{};
            (*pair.ptr())[1] = handleVal;
            writeU32(self + 0x6a0u, handleVal);
            writeU32(self + 0x6a4u, readGuestU32(0x1028ae1cu));
            (*pair.ptr())[0] = handleVal;
            callVoid(0x037d6ab8u, self + 0x7e0u, readU32(sub + 0x3d8u), pair.ptr()->data(), arg,
                     1u);
        }
    }
}

s32 getGdtEnumParam_035b7c08(u8* self, const u8* name, u8* outFloat) {
    u8* lock = self + 0x04u;
    callVoid(0x030bb668u, lock);
    u8* entry = callPtr(0x035b79d4u, self, name);
    if (entry == nullptr || (readU32(entry + 0x08u) & 1u) == 0u) {
        callVoid(0x030bb69cu, lock);
        return -1;
    }

    const s32 val = static_cast<s32>(static_cast<s8>(readU8(readPtr(entry + 0x0cu) + 0x37u)));
    if (outFloat != nullptr) {
        const f64 res =
            static_cast<f64>(botw::abi::call<f32>(0x035af91cu, self, 3u, entry, 0u, 0u));
        writeF32(outFloat, static_cast<f32>(res));
    }
    callVoid(0x030bb69cu, lock);
    return val - 1;
}

bool openEffectFileA_037aaad8(u8* self, u8* resData, u32 optA, u32 optB, u32 optC) {
    u8* mgr = readGuestPtr(0x1047c2b8u);
    if (readPtr(mgr + 0x30u) != nullptr) {
        callVoid(0x03840334u, readPtr(mgr + 0x30u), readU32(self + 0x3c0u), 0u);
    }

    u8* handle = callPtr(0x03984d84u, resData, optA, optB, optC, 0u);
    writePtr(self + 0x330u, handle);

    u8* mgrPost = readGuestPtr(0x1047c2b8u);
    if (readPtr(mgrPost + 0x30u) != nullptr) {
        callVoid(0x03840394u, readPtr(mgrPost + 0x30u));
        handle = readPtr(self + 0x330u);
    }

    u8* passHandle = nullptr;
    if (handle != nullptr) {
        writePtr(handle + 0xa8u, self + 0x454u);
        passHandle = readPtr(self + 0x330u);
    }
    callVoid(0x037aaa70u, self, passHandle);

    botw::GuestLocal<GuestSafeString> labelStr;
    labelStr->cstr = 0x1031abb0u;
    labelStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x03987854u, readPtr(self + 0x330u), labelStr.ptr());
    return readPtr(self + 0x330u) != nullptr;
}

u32 finishArchiveLoad_031e9350(u8* self) {
    if (((readU32(self + 0x10cu) >> 14u) & 1u) == 0u) {
        return 1u;
    }
    if (callS32(0x034ef124u, readPtr(self + 0x100u), 0u) != 0) {
        writePtr(self + 0x108u, readPtr(self + 0x100u) + 0x0cu);
        return 1u;
    }
    if (callS32(0x034eee74u, readPtr(self + 0x100u)) == 0 ||
        ((readU32(self + 0x10cu) >> 16u) & 1u) != 0u) {
        callVoid(0x034eedf4u, readPtr(self + 0x100u), 3u);
        writeU32(self + 0x100u, 0u);
        writeU32(self + 0x10cu, readU32(self + 0x10cu) | 0x1000u);
        return 1u;
    }
    return 0u;
}

void destroySystemObj_03303638(u8* self, u32 flags) {
    if (self != nullptr) {
        writeU32(self + 0x00u, 0x102ad154u);
        writeU32(self + 0xecu, 0x102ad17cu);
        writeU32(self + 0xf0u, 0x102ad164u);
        if (static_cast<u32>(toGuestAddr(self) + 0x548u) != 0u) {
            writeU32(self + 0x55cu, 0x102acc04u);
            writeU32(self + 0x564u, 0u);
            callVoid(0x0420cd64u, self + 0x568u, 0x10u, 0x80u, 0x03304100u, 0u, 0u);
            callVoid(0x0385a654u, self + 0x548u, 0u);
        }
        callVoid(0x0378da14u, self + 0x53cu);
        callVoid(0x03796418u, self, 0u);
        if ((flags & 1u) != 0u) {
            callVoid(0x0308e6d0u, self);
        }
    }
}

u8* createSubsystemObj_03321bf0(u8* self, u8* parent) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x550u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03795650u, self, parent);
    writeU32(self + 0x53cu, 0u);
    writeU32(self + 0x00u, 0x102af940u);
    writeU8(self + 0x545u, 0u);
    writeU32(self + 0x0f0u, 0x102af950u);
    writeU32(self + 0x0e8u, 0x102af4a0u);
    const u32 val = readGuestU32(0x102af48cu);
    writeU32(self + 0x0ecu, 0x102af968u);
    writeU8(self + 0x546u, 0u);
    u8* flagPtr = self + 0x54cu;
    writeU32(self + 0x540u, val);
    writeU8(self + 0x544u, 1u);
    writeU8(self + 0x548u, 0u);
    if (toGuestAddr(flagPtr) == 0u) {
        flagPtr = callPtr(0x0308e578u, 4u);
    }
    if (flagPtr != nullptr) {
        writeU32(flagPtr, 0u);
    }
    writeU32(self + 0x10cu, 3u);
    return self;
}

u32 updateFadeTimer_03360708(u8* self, const u8* target) {
    const f32 zeroThresh = readGuestF32(0x102b4f40u);
    if (!(readF32(self + 0xacu) > zeroThresh)) {
        writeF32(self + 0xb4u, zeroThresh);
        return 0u;
    }

    if (readGuestF32(0x1046dd14u) < std::fabs(readF32(target + 0x28u)) ||
        readGuestF32(0x1046dd18u) < std::fabs(readF32(target + 0xb4u) - readF32(self + 0xe4u))) {
        writeF32(self + 0xb4u, zeroThresh);
    } else {
        callVoid(0x0379241cu, self + 0xb4u, readGuestF32(0x102b4f48u));
        if (!(readF32(self + 0xb4u) < readGuestF32(0x1046dd1cu))) {
            return 1u;
        }
    }
    return 0u;
}

void updateDebugEntryName_033926f0(u8* self) {
    callVoid(0x030b0cb8u, self + 0x14u, guestPtr(0x10549fecu));
    u8* owner = readPtr(self + 0x24u);
    if (owner != nullptr) {
        callVoid(0x030b0cb8u, self + 0x14u, owner + 0x04u);
        owner = readPtr(self + 0x24u);
        u8* sub = readPtr(readPtr(owner + 0x39cu) + 0x78u);
        if (sub != nullptr) {
            u8* target = readPtr(readPtr(sub + 0x244u));
            if (target != nullptr && readU8(readPtr(target + 0x2cu)) != readGuestU8(0x10263a00u)) {
                callVoid(0x030b0cb8u, self + 0x14u, target + 0x2cu);
                owner = readPtr(self + 0x24u);
            }
        }
        writeU32(self + 0x00u, readU32(owner + 0x204u));
        writeU32(self + 0x04u, readU32(owner + 0x214u));
        writeU32(self + 0x08u, readU32(owner + 0x224u));
    }
    writeU32(self + 0x0cu, readGuestU32(0x102b9064u));
}

} // namespace ksys

BOTW_EXPORT(0x031a25a8, &ksys::combineVec3AbsMax_031a25a8);
BOTW_EXPORT(0x033ea870, &ksys::readShaderParamValue_033ea870);
BOTW_EXPORT(0x034ed5e4, &ksys::initOverlayArenaHeaps_034ed5e4);
BOTW_EXPORT(0x031fb6dc, &ksys::destroyActorMgr_031fb6dc);
BOTW_EXPORT(0x033a6964, &ksys::setupTimelineNode_033a6964);
BOTW_EXPORT(0x034d1090, &ksys::createDebugPrimitive_034d1090);
BOTW_EXPORT(0x037aabb4, &ksys::openEffectFileB_037aabb4);
BOTW_EXPORT(0x034f6a3c, &ksys::enqueueResourceRequest_034f6a3c);
BOTW_EXPORT(0x0351fc8c, &ksys::dispatchWeightedBranchA_0351fc8c);
BOTW_EXPORT(0x0351fe34, &ksys::dispatchWeightedBranchB_0351fe34);
BOTW_EXPORT(0x036f3d5c, &ksys::applyDrawState_036f3d5c);
BOTW_EXPORT(0x0386cf60, &ksys::updateCameraAspect_0386cf60);
BOTW_EXPORT(0x038cd160, &ksys::registerSortedItem_038cd160);
BOTW_EXPORT(0x03163240, &ksys::consumeResourceCount_03163240);
BOTW_EXPORT(0x032002d4, &ksys::setGdtParam2Bool_032002d4);
BOTW_EXPORT(0x03203b7c, &ksys::setGdtParam1Bool_03203b7c);
BOTW_EXPORT(0x03203c7c, &ksys::setGdtParam1S32_03203c7c);
BOTW_EXPORT(0x03203e5c, &ksys::setGdtParam1Str_03203e5c);
BOTW_EXPORT(0x0320400c, &ksys::setGdtParam2S32_0320400c);
BOTW_EXPORT(0x032041ec, &ksys::setGdtParam2Str_032041ec);
BOTW_EXPORT(0x032042d0, &ksys::setGdtParam2Str64_032042d0);
BOTW_EXPORT(0x032043b4, &ksys::setGdtParam2Vec3_032043b4);
BOTW_EXPORT(0x0366f47c, &ksys::setVisibleState_0366f47c);
BOTW_EXPORT(0x03169a20, &ksys::updateGdtFlagA_03169a20);
BOTW_EXPORT(0x03169b00, &ksys::updateGdtFlagB_03169b00);
BOTW_EXPORT(0x033b015c, &ksys::destroyActorController_033b015c);
BOTW_EXPORT(0x03420a3c, &ksys::parseParamFlag_03420a3c);
BOTW_EXPORT(0x03593ae4, &ksys::initLayoutPanel_03593ae4);
BOTW_EXPORT(0x035d5fb0, &ksys::findOrMarkByamlKey_035d5fb0);
BOTW_EXPORT(0x037cc71c, &ksys::findMipLevel_037cc71c);
BOTW_EXPORT(0x03841f6c, &ksys::pushEventEntry_03841f6c);
BOTW_EXPORT(0x0396c948, &ksys::findByamlEntryAndValue_0396c948);
BOTW_EXPORT(0x031753e8, &ksys::setupEffectTarget_031753e8);
BOTW_EXPORT(0x035b7c08, &ksys::getGdtEnumParam_035b7c08);
BOTW_EXPORT(0x037aaad8, &ksys::openEffectFileA_037aaad8);
BOTW_EXPORT(0x031e9350, &ksys::finishArchiveLoad_031e9350);
BOTW_EXPORT(0x03303638, &ksys::destroySystemObj_03303638);
BOTW_EXPORT(0x03321bf0, &ksys::createSubsystemObj_03321bf0);
BOTW_EXPORT(0x03360708, &ksys::updateFadeTimer_03360708);
BOTW_EXPORT(0x033926f0, &ksys::updateDebugEntryName_033926f0);
