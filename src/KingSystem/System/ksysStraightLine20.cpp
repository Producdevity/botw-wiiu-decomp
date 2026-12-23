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

[[maybe_unused]] constexpr u32 kOSGetSystemTimeAddr = 0x040050a8u;
[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kFixedSafeStringVtblAddr = 0x10263950u;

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

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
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

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

[[maybe_unused]] inline u8 readU8(const u8* ptr) { return *ptr; }

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
    return *reinterpret_cast<const botw::gptr<u8>*>(ptr);
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(ptr) = val;
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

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

[[maybe_unused]] inline f64 s32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val ^ 0x80000000u);
    return std::bit_cast<f64>(bits) - bias;
}

[[maybe_unused]] inline f64 u32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val);
    return std::bit_cast<f64>(bits) - bias;
}

[[maybe_unused]] inline u32 floatToS32TruncBits(f32 val) {
    if (!(val >= -2147483648.0f)) {
        return 0x80000000u;
    }
    if (val >= 2147483648.0f) {
        return 0x7fffffffu;
    }
    return static_cast<u32>(static_cast<s32>(val));
}

[[maybe_unused]] inline void initFixedSafeString(u8* buf, u32 capacity) {
    writeU32(buf + 0x00u, toGuestAddr(buf + 0x0cu));
    writeU32(buf + 0x04u, kFixedSafeStringVtblAddr);
    writeU32(buf + 0x08u, capacity);
    callVoid(0x030b0fbcu, buf);
    writeU8(readPtr(buf + 0x00u), readGuestU8(0x10263a00u));
}

[[maybe_unused]] inline void resetTrackedHandle(u8* slotPtr, u32 expectedTag, u32 labelAddr,
                                                u32 resetArg) {
    u8* handle = readPtr(slotPtr);
    if (handle != nullptr && readU32(handle + 0x0cu) == expectedTag) {
        u8* owner = readPtr(handle + 0x10u);
        callVoid(0x03b9f470u, owner, guestPtr(labelAddr), readU32(readPtr(handle + 0x14u)));
        u8* curHandle = readPtr(slotPtr);
        callVoid(0x03ba12a8u, owner, curHandle, guestPtr(labelAddr),
                 readU32(readPtr(curHandle + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(slotPtr), resetArg);
    }
}

[[maybe_unused]] inline void updateMaterialParamMask(u8* matEntry, u32 idx) {
    const s32 wordIdx = static_cast<s32>(idx) >> 5;
    writeU16(matEntry + 0x04u, static_cast<u16>(readU16(matEntry + 0x04u) | 4u));
    u8* maskWordPtr = readPtr(matEntry + 0x0cu) + wordIdx * 4;
    writeU32(maskWordPtr, readU32(maskWordPtr) | (1u << (idx & 0x1fu)));
}

[[maybe_unused]] inline u8* resolveAndMarkMaterialParam(u8* self, s32 matIdx, u32 paramIdx) {
    u8* matEntry = readPtr(self + 0xa4u) + matIdx * 0x40;
    const u8 shift = readU8(self + 0xc6u) & 0x3fu;
    const u32 pow2 = (shift < 32u) ? (1u << shift) : 0u;
    const u32 hiBits = ((pow2 - 1u) << 4u) & 0xf0u;
    writeU8(self + 0xc5u, static_cast<u8>(hiBits | (readU8(self + 0xc5u) & 0x0fu)));

    const u8* matData = readPtr(matEntry + 0x00u);
    const s32 tableOff = readS32(matData + 0x34u);
    const u8* paramTable = (tableOff != 0) ? (matData + 0x34u + tableOff) : nullptr;
    const u8* paramDesc = paramTable + paramIdx * 0x14u;
    if (readS32(paramDesc + 0x04u) >= 0) {
        updateMaterialParamMask(matEntry, paramIdx);
        matData = readPtr(matEntry + 0x00u);
    }

    const s32 linkedTableOff = readS32(matData + 0x34u);
    const u32 linkedIdx = static_cast<u32>(readU16(paramDesc + 0x0cu));
    const u8* linkedTable = (linkedTableOff != 0) ? (matData + 0x34u + linkedTableOff) : nullptr;
    if (readS32(linkedTable + linkedIdx * 0x14u + 0x04u) >= 0) {
        updateMaterialParamMask(matEntry, linkedIdx);
    }

    return readPtr(matEntry + 0x28u) + static_cast<u32>(readU16(paramDesc + 0x02u));
}

[[maybe_unused]] inline void writeMaterialParamVec4(u8* self, s32 matIdx, u32 paramIdx,
                                                    const u8* vec4) {
    u8* dst = resolveAndMarkMaterialParam(self, matIdx, paramIdx);
    writeU32(dst + 0x00u, readU32(vec4 + 0x00u));
    writeU32(dst + 0x04u, readU32(vec4 + 0x04u));
    writeU32(dst + 0x08u, readU32(vec4 + 0x08u));
    writeU32(dst + 0x0cu, readU32(vec4 + 0x0cu));
}

[[maybe_unused]] inline void packSlotQuantizedPair(u8* self, s32 idx, const u8* valAPtr,
                                                   const u8* valBPtr, u32 flag, u32 denomAAddr,
                                                   u32 scaleAAddr, u32 minBAddr, u32 maxBAddr,
                                                   u32 scaleBAddr) {
    const s32 slotOffset = idx * 4;
    const f32 ratioA = readF32(valAPtr) / readGuestF32(denomAAddr);
    const u16 quantA =
        static_cast<u16>(floatToS32TruncBits(readGuestF32(scaleAAddr) * ratioA) & 0xffffu);

    u8* slot = readPtr(self + slotOffset);
    writeU16(slot, static_cast<u16>((quantA & 0xfffcu) | (readU16(slot) & 3u)));
    u8* slotFlag = readPtr(self + slotOffset);
    writeU16(slotFlag, static_cast<u16>(readU16(slotFlag) | 1u));

    const f32 minVal = readGuestF32(minBAddr);
    u8* slotMod = readPtr(self + slotOffset);
    if (flag == 0u) {
        writeU16(slotMod, static_cast<u16>(readU16(slotMod) & 0xfffdu));
    } else {
        writeU16(slotMod, static_cast<u16>(readU16(slotMod) | 2u));
    }

    f32 valB = readF32(valBPtr);
    u8* dstSlot = readPtr(self + slotOffset);
    if (valB < minVal) {
        valB = minVal;
    } else {
        const f32 maxVal = readGuestF32(maxBAddr);
        if (maxVal < valB) {
            valB = maxVal;
        }
    }
    const u8 quantB = static_cast<u8>(floatToS32TruncBits(valB * readGuestF32(scaleBAddr)) & 0xffu);
    writeU8(dstSlot + 0x02u, quantB);
}

} // namespace

namespace ksys {

u32 updateNavTimerAndPosition_03322d94(u8* self, u8* navObj, const u8* pos) {
    if (std::isnan(readF32(self + 0x34u))) {
        f32 radius = readF32(self + 0x24u);
        if (!(radius > readGuestF32(0x102b0478u))) {
            radius = readGuestF32(0x102b047cu);
        }

        botw::GuestLocal<std::array<u8, 0x1c>> localBuf;
        u8* buf = localBuf.ptr()->data();
        callVoid(0x0347d69cu, readGuestPtr(0x1046fe50u), buf + 0x04u, buf + 0x10u, self + 0x0cu,
                 radius);
        if (callU32(0x03473414u, buf + 0x04u) == 0u) {
            callVoid(0x0347339cu, buf + 0x04u, 2u);
            return 1u;
        }

        writeU32(buf + 0x00u, readU32(self + 0x28u));
        const u32 navHandle = callU32(0x03473bc0u, buf + 0x04u);
        const f32 dist = callF32(0x03465f94u, buf + 0x00u, navHandle);
        if (readGuestF32(0x102b0498u) < std::fabs(static_cast<f64>(dist))) {
            callVoid(0x0347339cu, buf + 0x04u, 2u);
            return 1u;
        }

        writeF32(self + 0x34u, readF32(pos + 0x00u));
        writeF32(self + 0x38u, readF32(pos + 0x04u));
        writeF32(self + 0x3cu, readF32(pos + 0x08u));
        callVoid(0x0347339cu, buf + 0x04u, 2u);
    }

    const f32 dt = callF32(0x034738bcu, navObj, 0u);
    const f32 nextTimer = readF32(self + 0x2cu) + dt;
    writeF32(self + 0x2cu, nextTimer);
    return !(nextTimer < readF32(self + 0x30u)) ? 1u : 0u;
}

u32 loadResourceWithAlign_037f0950(u8* self, u8* outSize, u8* resArg, u8* mgr) {
    u8* lockObj = self + 0x154u;
    callVoid(0x030bb668u, lockObj);
    if (mgr == nullptr) {
        mgr = readPtr(self + 0x4885b4u);
    }

    botw::GuestLocal<std::array<u8, 0x34>> localBuf;
    u8* buf = localBuf.ptr()->data();
    writeU32(buf + 0x08u, 0u);
    writeU32(buf + 0x04u, 0u);
    writeU32(buf + 0x2cu, 0x1031f644u);
    callVoid(0x04211384u, buf + 0x0cu, 0x20u);
    writeU32(buf + 0x2cu, 0x1031f654u);
    writeU32(buf + 0x30u, 0u);

    if (callU32(0x03096cc0u, mgr, buf + 0x04u, resArg, 0u, 0u) == 0u) {
        callVoid(0x037fbff0u);
        writeU32(buf + 0x2cu, 0x1031f654u);
        u8* handle = readPtr(buf + 0x08u);
        if (handle != nullptr) {
            callVoid(0x03096af8u, handle, buf + 0x04u);
        }
        callVoid(0x030bb69cu, lockObj);
        return 0u;
    }

    writeU32(buf + 0x00u, 0u);
    callVoid(0x03098150u, buf + 0x04u, buf + 0x00u, readPtr(self + 0x150u), 0x10u);
    const u32 rawSize = callU32(0x04215458u, readPtr(self + 0x150u));
    writeU32(outSize, (rawSize + 0x1fu) & 0xffffffe0u);
    writeU32(buf + 0x2cu, 0x1031f654u);
    u8* handle = readPtr(buf + 0x08u);
    if (handle != nullptr) {
        callVoid(0x03096af8u, handle, buf + 0x04u);
    }
    callVoid(0x030bb69cu, lockObj);
    return 1u;
}

void dispatchParamEntry_0343a7dc(u8* ctx, u8* table, u8* entry) {
    if (readU32(entry + 0x240u) == 0u) {
        u8* firstSlot = nullptr;
        if (1u < readU32(table + 0x1cu)) {
            firstSlot = readPtr(readPtr(table + 0x24u) + 0x04u);
        }
        const u32 firstId = readU32(firstSlot);

        botw::GuestLocal<std::array<u8, 0x04>> modeBuf;
        botw::GuestLocal<std::array<u8, 0x8c>> strBuf;
        u8* strPtr = strBuf.ptr()->data();
        initFixedSafeString(strPtr, 0x80u);
        writeU32(strPtr + 0x04u, 0x102c5b74u);
        writeU32(modeBuf.ptr()->data(), 6u);
        callVoid(0x03444294u, strPtr, modeBuf.ptr()->data(), entry);

        const s32 foundIdx = callS32(0x0398665cu, table, strPtr);
        u32 foundId = 0u;
        if (foundIdx >= 0) {
            u8* foundSlot = nullptr;
            if (static_cast<u32>(foundIdx) < readU32(table + 0x1cu)) {
                foundSlot = readPtr(readPtr(table + 0x24u) + static_cast<u32>(foundIdx) * 4u);
            }
            foundId = readU32(foundSlot);
        }
        callVoid(0x03437c7cu, ctx, firstId, foundId, readU32(table + 0xa4u), entry);
    }

    callVoid(0x0343a784u, ctx, table, entry);
}

void resetActionHandles_03586dc8(u8* self) {
    resetTrackedHandle(self + 0x1cu, readU32(self + 0x20u), 0x102e571cu, 0u);
    resetTrackedHandle(self + 0x58u, readU32(self + 0x5cu), 0x102e571cu, 0u);
    writeU32(self + 0x60u, 0u);
    writeU8(self + 0x18cu, static_cast<u8>(readU8(self + 0x18cu) & 0xf7u));
    callVoid(0x03571dd4u, self + 0x178u);
    callVoid(0x03571f68u, self + 0x180u, 0u);
}

void finalizeActionState_03586c70(u8* self) {
    if (readU32(self + 0x18u) == 2u) {
        return;
    }

    resetTrackedHandle(self + 0x1cu, readU32(self + 0x20u), 0x102e571cu, 0xffffffffu);

    u8* globalObj = readGuestPtr(0x1047c390u);
    botw::GuestLocal<std::array<u8, 0x04>> argA;
    writeU32(argA.ptr()->data(), 0u);
    callVoid(0x0357a9ccu, readPtr(globalObj + 0x40u), argA.ptr()->data(), 0u);

    botw::GuestLocal<std::array<u8, 0x04>> argB;
    writeU32(argB.ptr()->data(), 1u);
    callVoid(0x0357a9ccu, readPtr(globalObj + 0x40u), argB.ptr()->data(), 0u);

    if (readPtr(globalObj + 0x28u) != nullptr) {
        callVoid(0x03589dc0u, readPtr(globalObj + 0x28u), readGuestF32(0x104722c8u));
    }

    writeU32(self + 0x18u, 2u);
    writeU8(self + 0x18cu, static_cast<u8>(readU8(self + 0x18cu) | 1u));
    callVoid(0x035867b0u, self);
}

void destroyActorController_032e3750(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x00u, 0x102abd5cu);
    writeU32(self + 0xf0u, 0x102abd6cu);
    writeU32(self + 0xecu, 0x102abd84u);

    if (toGuestAddr(self) + 0x79cu != 0u) {
        writeU32(self + 0x79cu, 0xffffffffu);
        writeU32(self + 0x7a8u, 0u);
        writeU32(self + 0x7a0u, 0xffffffffu);
        writeU32(self + 0x7a4u, 0u);
    }

    callVoid(0x0378da14u, self + 0x788u);
    callVoid(0x032e1cecu, self + 0x720u, 2u);
    callVoid(0x032e36f8u, self + 0x704u, 2u);

    if (toGuestAddr(self) + 0x5b4u != 0u) {
        callVoid(0x0378c734u, self + 0x5ccu);
        callVoid(0x0378c734u, self + 0x5c4u);
        callVoid(0x0378c734u, self + 0x5bcu);
        callVoid(0x0378c734u, self + 0x5b4u);
    }

    callVoid(0x030bb614u, self + 0x578u, 2u);
    callVoid(0x0378da14u, self + 0x56cu);
    callVoid(0x0378da14u, self + 0x560u);
    callVoid(0x0378da14u, self + 0x554u);
    callVoid(0x0378da14u, self + 0x548u);
    callVoid(0x0378da14u, self + 0x53cu);
    callVoid(0x03796418u, self, 0u);

    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void packSlotQuantizedPairA_035bd9f0(u8* self, s32 idx, const u8* valAPtr, const u8* valBPtr,
                                     u32 flag) {
    packSlotQuantizedPair(self, idx, valAPtr, valBPtr, flag, 0x102e932cu, 0x102e9328u, 0x102e9310u,
                          0x102e94d8u, 0x102e9570u);
}

void packSlotQuantizedPairB_03924040(u8* self, s32 idx, const u8* valAPtr, const u8* valBPtr,
                                     u32 flag) {
    packSlotQuantizedPair(self, idx, valAPtr, valBPtr, flag, 0x103394b8u, 0x103394a4u, 0x10339300u,
                          0x103393c8u, 0x103394c8u);
}

f32 calcSequenceProgress_03598118(u8* self) {
    if (callU32(0x03ba9c30u, self + 0x04u) != 0u && callU32(0x03baa190u, self + 0x04u) != 0u) {
        u8* seqHolder = callPtr(0x03baa190u, self + 0x04u);
        u8* seqData = readPtr(seqHolder + 0x04u);
        if (seqData == nullptr) {
            return readGuestF32(0x102e7fd0u);
        }

        const u32 totalTicks = readU32(seqData + readS32(seqData + 0x0cu) + 0x18u);
        if (totalTicks != 0u) {
            const u32 curTicks = callU32(0x03baa104u, self + 0x04u);
            const f32 num = static_cast<f32>(s32ToF64Sub(curTicks, readGuestF64(0x102e7fb8u)));
            const f32 den = static_cast<f32>(u32ToF64Sub(totalTicks, readGuestF64(0x102e7fc8u)));
            return (num * readGuestF32(0x102e7fc0u)) / den;
        }
    }
    return readGuestF32(0x102e7fd0u);
}

u32 setEntryActiveWithPos_033cfec4(u8* self, u8* entry, u32 flag) {
    if (readU32(self + 0x00u) != 3u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> vecBuf;
    u8* vecPtr = vecBuf.ptr()->data();
    writeU32(vecPtr + 0x00u, readU32(entry + 0x10u));
    writeU32(vecPtr + 0x04u, readU32(entry + 0x14u));
    writeU32(vecPtr + 0x08u, readU32(entry + 0x18u));

    if (callU32(0x033cfe7cu, self + 0x2au, vecPtr) == 0u) {
        return 0u;
    }

    u8* slot = callPtr(0x033cac7cu, self, entry);
    if (slot != nullptr) {
        if (flag != 0u) {
            writeU8(slot + 0x02u, static_cast<u8>(readU8(slot + 0x02u) | 1u));
        } else {
            writeU8(slot + 0x02u, static_cast<u8>(readU8(slot + 0x02u) & 0xfeu));
        }
    }

    u8* mgr = callPtr(0x036f3c28u, readGuestPtr(0x1047bf14u));
    callVoid(0x035ceb58u, mgr, static_cast<u32>(readU16(entry + 0x02u)), vecPtr, flag);
    return 1u;
}

u32 invokeNamedSlotAction_03446110(u8* self, u8* val_1, u8* keyArg, u8* val_3) {
    if (self == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x4c>> strBuf;
    u8* strPtr = strBuf.ptr()->data();
    initFixedSafeString(strPtr, 0x40u);
    writeU32(strPtr + 0x04u, 0x102c7274u);
    callVoid(0x03445a18u, strPtr, keyArg);

    const u32 idx = callU32(0x0398665cu, self, strPtr);
    if (idx == 0xffffffffu) {
        return 0u;
    }

    u8* slot = nullptr;
    if (idx < readU32(self + 0x1cu)) {
        slot = readPtr(readPtr(self + 0x24u) + idx * 4u);
    }
    u8* obj = readPtr(slot);
    if (obj != nullptr) {
        return callU32(0x03445ddcu, obj, val_1, val_3);
    }
    return 0u;
}

u32 hasAnySpecialFlag_03288de0() {
    u8* mgr = readGuestPtr(0x1046d5b0u);
    botw::GuestLocal<std::array<u8, 0x03>> flagsBuf;
    u8* flags = flagsBuf.ptr()->data();
    writeU8(flags + 0x00u, 0u);
    writeU8(flags + 0x01u, 0u);
    writeU8(flags + 0x02u, 0u);

    if (mgr != nullptr) {
        botw::GuestLocal<std::array<u8, 0x08>> keyStr;
        u8* key = keyStr.ptr()->data();
        const u8 flagArg = readU8(mgr + 0x714u);
        u8* holder = readPtr(readPtr(mgr + 0x710u));

        writeU32(key + 0x00u, 0x102a1844u);
        writeU32(key + 0x04u, kSafeStringVtblAddr);
        callVoid(0x0320fa78u, holder, flags + 0x00u, key, static_cast<u32>(flagArg), 1u);

        writeU32(key + 0x00u, 0x102a1838u);
        writeU32(key + 0x04u, kSafeStringVtblAddr);
        callVoid(0x0320fa78u, readPtr(readPtr(mgr + 0x710u)), flags + 0x01u, key,
                 static_cast<u32>(readU8(mgr + 0x714u)), 1u);

        writeU32(key + 0x00u, 0x102a1854u);
        writeU32(key + 0x04u, kSafeStringVtblAddr);
        callVoid(0x0320fa78u, readPtr(readPtr(mgr + 0x710u)), flags + 0x02u, key,
                 static_cast<u32>(readU8(mgr + 0x714u)), 1u);
    }

    if (readU8(flags + 0x00u) == 0u && readU8(flags + 0x01u) == 0u && readU8(flags + 0x02u) == 0u) {
        return 0u;
    }
    return 1u;
}

void resetDualHandles_033687b4(u8* self, u32 resetVal) {
    resetTrackedHandle(self + 0x14u, readU32(self + 0x18u), 0x102b52e0u, resetVal);
    resetTrackedHandle(self + 0x1cu, readU32(self + 0x20u), 0x102b52e0u, resetVal);
}

u32 invokeIndexedSlotAction_034462f0(u8* self, u8* indexArg, u8* val_2) {
    if (self == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x04>> modeBuf;
    botw::GuestLocal<std::array<u8, 0x4c>> strBuf;
    u8* strPtr = strBuf.ptr()->data();
    initFixedSafeString(strPtr, 0x40u);
    writeU32(strPtr + 0x04u, 0x102c7274u);
    writeU32(modeBuf.ptr()->data(), 4u);
    callVoid(0x03444294u, strPtr, modeBuf.ptr()->data(), indexArg);

    const u32 idx = callU32(0x0398665cu, self, strPtr);
    if (idx == 0xffffffffu) {
        return 0u;
    }

    u8* slot = nullptr;
    if (idx < readU32(self + 0x1cu)) {
        slot = readPtr(readPtr(self + 0x24u) + idx * 4u);
    }
    u8* obj = readPtr(slot);
    if (obj != nullptr) {
        return callU32(0x0344621cu, obj, val_2);
    }
    return 0u;
}

u32 parseTokenWithFallback_0396ca28(u8* self, u8* outToken, u8* outStatus, u8* ctx) {
    botw::GuestLocal<std::array<u8, 0x08>> resBuf;
    u8* res = resBuf.ptr()->data();
    callVoid(0x0396cf14u, res);
    if (callU32(0x0396c948u, self, res, outStatus, ctx) == 0u) {
        writeU32(outStatus, 0u);
        return callU32(0x0396c904u, self, outToken, ctx);
    }

    const u8 tag = readU8(res + 0x04u);
    if (tag == 0xc0u || tag == 0xc1u) {
        botw::GuestLocal<std::array<u8, 0x08>> tokBuf;
        u8* base = readPtr(self + 0x00u);
        u8* tokPtr = callPtr(0x0396bec8u, tokBuf.ptr()->data(), base, base + readS32(res + 0x00u));
        callVoid(0x0396bf1cu, outToken, tokPtr);
    }
    if (readU8(res + 0x04u) == 0xffu) {
        botw::GuestLocal<std::array<u8, 0x08>> eofBuf;
        u8* tokPtr = callPtr(0x0396bec8u, eofBuf.ptr()->data(), readPtr(self + 0x00u), 0u);
        callVoid(0x0396bf1cu, outToken, tokPtr);
    }
    return 1u;
}

u32 stepFlipBufferTimer_038c2758(u8* self) {
    if ((readU32(self + 0x348u) & 1u) == 0u) {
        return 0u;
    }

    u8* mgr = readPtr(self + 0x08u);
    if (readU32(mgr + 0x1bcu) <= 1u) {
        return 0u;
    }

    u8* bufNode = callPtr(0x0308e8a0u, mgr + 0x1b4u, (readU32(self + 0x1acu) >> 7u) & 1u);
    const u32 bufIdx = (bufNode != nullptr) ? (toGuestAddr(bufNode) - readU32(mgr + 0x1c0u)) : 0u;
    if (callU32(0x03a8a734u, readPtr(self + 0x08u), bufIdx) == 0u) {
        return 0u;
    }

    callVoid(0x03a8a6dcu, readPtr(self + 0x08u), bufIdx, self + 0x194u);
    callVoid(0x03a8a710u, readPtr(self + 0x08u), bufIdx, 0u);
    callVoid(0x03a8a2b0u, readPtr(self + 0x08u), bufIdx);

    const f32 nextTime = readF32(self + 0x18cu) - readGuestF32(0x103321fcu);
    const f32 resetTime = readF32(self + 0x190u);
    const f32 clamped = ((resetTime - nextTime) >= 0.0f) ? resetTime : nextTime;
    writeU32(self + 0x1acu, readU32(self + 0x1acu) ^ 0x80u);
    writeF32(self + 0x18cu, clamped);
    return 1u;
}

u8* initRenderPipelineMgr_038dd500(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x9194u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x9190u, 0x10333fb0u);
    callVoid(0x04211384u, self, 0x8d68u);
    callVoid(0x0420cbd8u, self, 2u, 0x46b4u, 0x038ddad8u);
    writeU32(self + 0x8d68u, 0u);
    writeU32(self + 0x8d6cu, 0u);
    callVoid(0x04211384u, self + 0x8d70u, 8u);

    u8* sub = self + 0x8d78u;
    if (toGuestAddr(sub) == 0u) {
        sub = callPtr(0x0308e578u, 0x410u);
    }
    if (sub != nullptr) {
        callVoid(0x0420cbd8u, sub, 1u, 0x25cu, 0x038ddb54u);
        callVoid(0x03ad417cu, sub + 0x25cu);
        writeU32(sub + 0x27cu, 0x10333cbcu);
        callVoid(0x03ad348cu, sub + 0x280u);
        writeU32(sub + 0x40cu, 0u);
    }

    writeU32(self + 0x918cu, 0u);
    writeU32(self + 0x9188u, 0u);
    return self;
}

void resetPairHandles_0383f67c(u8* self) {
    resetTrackedHandle(self + 0x00u, readU32(self + 0x04u), 0x10325758u, 0xffffffffu);
    resetTrackedHandle(self + 0x08u, readU32(self + 0x0cu), 0x10325770u, 0xffffffffu);
}

u32 evalFlagWithInvert_0311f8b8(u8* self, u32 fallback) {
    if (readU32(self + 0x24u) != 0u) {
        const u32 val = (readU32(self + 0x00u) >> 8u) & 1u;
        if (((readU16(self + 0x06u) >> 2u) & 1u) == 0u) {
            return val;
        }
        return val ^ 1u;
    }

    botw::GuestLocal<std::array<u8, 0x04>> flagBuf;
    u8* flagPtr = flagBuf.ptr()->data();
    writeU8(flagPtr, 0u);
    if (callU32(0x0311f688u, flagPtr, 0u, self) == 0u) {
        return fallback;
    }

    const u32 val = static_cast<u32>(readU8(flagPtr));
    if (((readU16(self + 0x06u) >> 2u) & 1u) == 0u) {
        return val;
    }
    return val ^ 1u;
}

u8* initResourceContext_032e03e8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x100u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0xfcu, 0x102ab488u);
    u8* basePtr = self;
    if (basePtr == nullptr) {
        basePtr = callPtr(0x0308e578u, 4u);
    }
    if (basePtr != nullptr) {
        writeU32(basePtr, 0u);
    }

    writeU32(self + 0x04u, 0u);
    callVoid(0x032f91f4u, self + 0x08u);
    callVoid(0x032f21ccu, self + 0x58u);
    writeU32(self + 0xbcu, 0u);
    writeU32(self + 0xb8u, 0u);

    const f32 initVal = readGuestF32(0x102ab3e8u);
    writeU32(self + 0xc8u, 0u);
    writeF32(self + 0xc4u, initVal);
    writeF32(self + 0xc0u, initVal);
    writeU32(self + 0xccu, 0u);

    const u32 x = readGuestU32(0x10549dd0u);
    const u32 y = readGuestU32(0x10549dd4u);
    const u32 z = readGuestU32(0x10549dd8u);
    const f32 w = readGuestF32(0x102ab43cu);
    writeU32(self + 0xd0u, x);
    writeU32(self + 0xd4u, y);
    writeU32(self + 0xd8u, z);
    writeF32(self + 0xdcu, w);

    writeU32(self + 0xe0u, readGuestU32(0x10549dd0u));
    writeU32(self + 0xe4u, readGuestU32(0x10549dd4u));
    writeU32(self + 0xe8u, readGuestU32(0x10549dd8u));
    writeF32(self + 0xecu, w);

    writeU32(self + 0xf4u, 0u);
    writeU32(self + 0xf8u, 0u);
    writeU32(self + 0xf0u, 4u);
    return self;
}

u32 addNamedResourceEntry_033152b0(u8* self, const u8* name, u8* val_2, u8* val_3) {
    if (name == nullptr) {
        return 0u;
    }

    if (callU32(0x03314cd4u, self, name) != 0u) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> strBuf;
    u8* strPtr = strBuf.ptr()->data();
    writeU8(strPtr + 0x00u, 0u);
    writeU32(strPtr + 0x04u, 0u);
    callVoid(0x031f9dc0u, strPtr, name);
    writeU8(strPtr + 0x08u, 0u);

    if (callU32(0x03314e40u, self, strPtr, val_2, val_3) == 0u) {
        callVoid(0x031f9d70u, strPtr, 2u);
        return 0u;
    }

    callVoid(0x033101f8u, self, name);
    writeU32(self + 0x8cu, 0xffffffffu);
    callVoid(0x031f9d70u, strPtr, 2u);
    return 1u;
}

u32 setupShapeEntry_033a6ad0(u8* self, u8* shape) {
    if (callU32(0x0314e9fcu, shape) != 0u) {
        return callU32(0x033a6964u, self, shape);
    }

    writeU32(self + 0x1cu, callU32(0x0314e9f4u, shape));
    const u32 shapeVal = callU32(0x033a6a50u, shape);
    const f32 fVal = static_cast<f32>(s32ToF64Sub(shapeVal, readGuestF64(0x102b9ea0u)));
    callVoid(0x033a609cu, self, fVal);

    if (callU32(0x0314dae8u, readPtr(self + 0x1cu)) == 1u && callU32(0x0314e9fcu, shape) == 0u) {
        callVoid(0x0314d6a0u, shape);
        callVoid(0x033a6960u);
        callVoid(0x033a5ea8u, self);
        return 0u;
    }
    return 1u;
}

u32 quantizeGridLocalPos_035d0524(u8* outPos, const u8* worldPos, s32 cellX, s32 cellZ) {
    const f32 scale = readGuestF32(0x102ebeecu);
    const f32 cellSize = readGuestF32(0x102ebedcu);
    const f64 bias = readGuestF64(0x102ebee0u);

    const f32 localX = readF32(worldPos + 0x00u) / cellSize -
                       static_cast<f32>(s32ToF64Sub(static_cast<u32>(cellX - 5), bias));
    const f32 localZ = readF32(worldPos + 0x08u) / cellSize -
                       static_cast<f32>(s32ToF64Sub(static_cast<u32>(cellZ - 4), bias));

    const f32 minVal = readGuestF32(0x102ebed8u);
    const f32 maxVal = readGuestF32(0x102ebee8u);
    if (localX < minVal || !(localX < maxVal) || localZ < minVal || !(localZ < maxVal)) {
        return 0u;
    }

    writeU16(outPos + 0x00u, static_cast<u16>(floatToS32TruncBits(localX * scale) & 0xffffu));
    writeU16(outPos + 0x02u,
             static_cast<u16>(floatToS32TruncBits((readF32(worldPos + 0x04u) / cellSize) * scale) &
                              0xffffu));
    writeU16(outPos + 0x04u, static_cast<u16>(floatToS32TruncBits(localZ * scale) & 0xffffu));
    return 1u;
}

void setTrackedBit18_036f22e4(u8* self, u32 enable) {
    const u32 flags = readU32(self + 0x944u);
    if (((flags >> 18u) & 1u) == enable) {
        return;
    }

    if (readPtr(self + 0x2c4u) != nullptr) {
        u8* lockObj = readPtr(self + 0x2c4u) + 0x14u;
        callVoid(0x030bb668u, lockObj);
        if (enable == 0u) {
            writeU32(self + 0x944u, readU32(self + 0x944u) & 0xfffbffffu);
        } else {
            writeU32(self + 0x944u, readU32(self + 0x944u) | 0x40000u);
        }
        callVoid(0x030bb69cu, lockObj);
        return;
    }

    if (enable != 0u) {
        writeU32(self + 0x944u, flags | 0x40000u);
    } else {
        writeU32(self + 0x944u, flags & 0xfffbffffu);
    }
}

void dispatchCollisionPair_034d7358(u8* self, u8* ctx, u8* bodyA, u8* bodyB) {
    callVoid(0x0406c030u, self, ctx, bodyA, bodyB);
    const u32 idxA = callU32(0x03487148u, bodyA);
    const u32 idxB = callU32(0x03487148u, bodyB);

    if (readPtr(bodyA + 0x68u) != nullptr) {
        callVoid(0x034b7024u, readPtr(self + 0x08u), readPtr(bodyA + 0x68u), bodyA, bodyB);
    }
    if (readPtr(bodyB + 0x68u) != nullptr) {
        callVoid(0x034b7024u, readPtr(self + 0x08u), readPtr(bodyB + 0x68u), bodyB, bodyA);
    }

    const u32 baseId = readU32(self + 0x10u);
    u8* pairInfo = callPtr(0x034d7044u, self, idxA - baseId, idxB - baseId);
    if (readPtr(pairInfo + 0x54u) != nullptr) {
        u8* firstBody = bodyA;
        u8* secondBody = bodyB;
        if (idxA != readU32(pairInfo + 0x48u)) {
            firstBody = bodyB;
            secondBody = bodyA;
        }
        callVoid(0x034b7100u, readPtr(self + 0x08u), pairInfo, firstBody, secondBody);
    }
}

void updateAmbientEffectTimer_0363a0f8(u8* self) {
    const u8 flag = static_cast<u8>(callU32(0x036399f4u, self));
    writeU8(self + 0x64u, flag);

    if (callU32(0x036397a0u, self) != 0u && callU32(0x0363981cu, self) == 0u &&
        readU8(self + 0x64u) != 0u) {
        botw::GuestLocal<std::array<u8, 0x04>> distBuf;
        writeF32(distBuf.ptr()->data(), readGuestF32(0x102fec70u));
        callVoid(0x03639a70u, self, distBuf.ptr()->data());
        if (readF32(distBuf.ptr()->data()) < readGuestF32(0x102fecc8u)) {
            botw::GuestLocal<std::array<u8, 0xcc>> msgBuf;
            u8* msg = msgBuf.ptr()->data();
            writeU32(msg + 0x00u, 0u);
            writeU32(msg + 0xc8u, 0x102feb48u);
            callVoid(0x031f9818u, msg + 0x04u);
            callVoid(0x03639b8cu, self, msg, 0u);
            callVoid(0x0363a07cu, self, msg);
        }
    }

    const u32 rnd = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const f32 rndF = std::bit_cast<f32>((rnd >> 9u) | 0x3f800000u);
    writeF32(self + 0x4cu, (rndF - readGuestF32(0x102fec98u)) + readGuestF32(0x102fec88u));
}

u32 tryTransitionActiveState_037a3dd4(u8* self) {
    if (readU8(self + 0x42fu) != 0u) {
        callVoid(0x0379f010u, self, 1u, 8u);
        callVoid(0x0379b6d4u, self, 0u);
        return 1u;
    }

    u8* owner = readPtr(self + 0x4fcu);
    if (owner == nullptr || callU32(0x0313b628u, owner) == 0u) {
        return 0u;
    }

    u32 nextMode = 6u;
    if (callU32(0x0313dab0u, readPtr(readPtr(self + 0x4fcu) + 0x28u)) != 0u) {
        nextMode = 7u;
    }
    callVoid(0x0379f010u, self, 2u, nextMode);
    callVoid(0x0379ba10u, self);
    callVoid(0x0379b6d4u, self, 0u);
    callVoid(0x037978e4u, self, 0x36u);
    return 1u;
}

u32 createAndInitQuestIndicator_034e95bc(u8* self, u8* info, u8* arg) {
    if (readPtr(self + 0x44u) != nullptr) {
        callVoid(0x030b0e10u, arg, guestPtr(0x102cf4dcu));
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x04>> allocOut;
    u8* mem = callPtr(0x0308e5c8u, 0x34u, readPtr(self + 0x3cu), allocOut.ptr()->data());
    u8* indicator = nullptr;
    if (mem != nullptr) {
        indicator = callPtr(0x034de54cu, mem, self, readPtr(self + 0x3cu));
    }
    writeU32(self + 0x44u, toGuestAddr(indicator));

    if (indicator == nullptr) {
        callVoid(0x030b0e10u, arg, guestPtr(0x102cf510u));
        return 0u;
    }
    return callU32(0x034debb0u, indicator, readPtr(self + 0x48u), arg, info + 0x30u);
}

void setMaterialParamF32A_036bab68(u8* self, s32 matIdx, u32 paramIdx, f32 val) {
    u8* dst = resolveAndMarkMaterialParam(self, matIdx, paramIdx);
    writeF32(dst, val);
}

void setLockableFlagBit1_038e442c(u8* self, u32 enable) {
    const u32 flags = readU32(self + 0x08u);
    if (readPtr(self + 0x00u) == nullptr) {
        if (enable == 0u) {
            writeU32(self + 0x08u, flags & 0xfffffffdu);
        } else {
            writeU32(self + 0x08u, flags | 2u);
        }
        return;
    }

    u8* lockObj = guestPtr((flags & 0xfffffffcu) + 0x2f38u);
    callVoid(0x030bb668u, lockObj);
    if (enable == 0u) {
        writeU32(self + 0x08u, readU32(self + 0x08u) & 0xfffffffdu);
    } else {
        writeU32(self + 0x08u, readU32(self + 0x08u) | 2u);
    }
    callVoid(0x030bb69cu, lockObj);
}

void shutdownSystemStages_038e89f0() {
    callVoid(0x037fbce8u, 0u);
    u8* mgr = readGuestPtr(0x1046d5b0u);
    writeU32(mgr + 0x730u, readU32(mgr + 0x730u) | 0x40000u);
    writeU8(mgr + 0x716u, 1u);
    writeU8(mgr + 0x706u, 1u);

    callVoid(kOSGetSystemTimeAddr);
    callVoid(0x037fbff0u);

    u8* resMgr = readGuestPtr(0x1047bf14u);
    if (resMgr != nullptr) {
        callVoid(0x036f3524u, resMgr, 1u);
    }
    callVoid(0x037fbff0u);
    callVoid(kOSGetSystemTimeAddr);
    callVoid(0x037fbff0u);

    u8* audioMgr = readGuestPtr(0x1046f5e0u);
    if (audioMgr != nullptr && readU8(readGuestPtr(0x1047b418u) + 0x15u) != 0u) {
        callVoid(0x03421ff0u, audioMgr);
    }
    callVoid(0x037fbff0u);
    callVoid(kOSGetSystemTimeAddr);
    callVoid(0x037fbff0u);

    botw::GuestLocal<std::array<u8, 0x04>> stageBuf;
    writeU32(stageBuf.ptr()->data(), 4u);
    u8* arenaMgr = readGuestPtr(0x1047c390u);
    callVoid(0x037dce70u, arenaMgr, stageBuf.ptr()->data(), 1u);
    callVoid(0x037dc624u, readGuestPtr(0x1047c390u));
    callVoid(0x037fbff0u);
    callVoid(kOSGetSystemTimeAddr);
    callVoid(0x037fbff0u);

    u8* saveMgr = readGuestPtr(0x1046d59cu);
    if (saveMgr != nullptr) {
        callVoid(0x031ff5f4u, saveMgr);
    }
    callVoid(0x037fbff0u);
}

} // namespace ksys

BOTW_EXPORT(0x03322d94, &ksys::updateNavTimerAndPosition_03322d94);
BOTW_EXPORT(0x037f0950, &ksys::loadResourceWithAlign_037f0950);
BOTW_EXPORT(0x0343a7dc, &ksys::dispatchParamEntry_0343a7dc);
BOTW_EXPORT(0x03586dc8, &ksys::resetActionHandles_03586dc8);
BOTW_EXPORT(0x03586c70, &ksys::finalizeActionState_03586c70);
BOTW_EXPORT(0x032e3750, &ksys::destroyActorController_032e3750);
BOTW_EXPORT(0x035bd9f0, &ksys::packSlotQuantizedPairA_035bd9f0);
BOTW_EXPORT(0x03924040, &ksys::packSlotQuantizedPairB_03924040);
BOTW_EXPORT(0x03598118, &ksys::calcSequenceProgress_03598118);
BOTW_EXPORT(0x033cfec4, &ksys::setEntryActiveWithPos_033cfec4);
BOTW_EXPORT(0x03446110, &ksys::invokeNamedSlotAction_03446110);
BOTW_EXPORT(0x03288de0, &ksys::hasAnySpecialFlag_03288de0);
BOTW_EXPORT(0x033687b4, &ksys::resetDualHandles_033687b4);
BOTW_EXPORT(0x034462f0, &ksys::invokeIndexedSlotAction_034462f0);
BOTW_EXPORT(0x0396ca28, &ksys::parseTokenWithFallback_0396ca28);
BOTW_EXPORT(0x038c2758, &ksys::stepFlipBufferTimer_038c2758);
BOTW_EXPORT(0x038dd500, &ksys::initRenderPipelineMgr_038dd500);
BOTW_EXPORT(0x0383f67c, &ksys::resetPairHandles_0383f67c);
BOTW_EXPORT(0x0311f8b8, &ksys::evalFlagWithInvert_0311f8b8);
BOTW_EXPORT(0x032e03e8, &ksys::initResourceContext_032e03e8);
BOTW_EXPORT(0x033152b0, &ksys::addNamedResourceEntry_033152b0);
BOTW_EXPORT(0x033a6ad0, &ksys::setupShapeEntry_033a6ad0);
BOTW_EXPORT(0x035d0524, &ksys::quantizeGridLocalPos_035d0524);
BOTW_EXPORT(0x036f22e4, &ksys::setTrackedBit18_036f22e4);
BOTW_EXPORT(0x034d7358, &ksys::dispatchCollisionPair_034d7358);
BOTW_EXPORT(0x0363a0f8, &ksys::updateAmbientEffectTimer_0363a0f8);
BOTW_EXPORT(0x037a3dd4, &ksys::tryTransitionActiveState_037a3dd4);
BOTW_EXPORT(0x034e95bc, &ksys::createAndInitQuestIndicator_034e95bc);
BOTW_EXPORT(0x036bab68, &ksys::setMaterialParamF32A_036bab68);
BOTW_EXPORT(0x038e442c, &ksys::setLockableFlagBit1_038e442c);
BOTW_EXPORT(0x038e89f0, &ksys::shutdownSystemStages_038e89f0);
