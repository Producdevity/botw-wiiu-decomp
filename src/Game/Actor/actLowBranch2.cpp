#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtable = 0x10263910u;
[[maybe_unused]] constexpr u32 kOSGetCoreIdAddr = 0x04005070u;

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
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(p));
}

[[maybe_unused]] inline void writeU16(u8* p, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(p) = val;
}
[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(p) = val;
}
[[maybe_unused]] inline void writeU64(u8* p, u64 val) {
    *reinterpret_cast<botw::be<u64>*>(p) = val;
}
[[maybe_unused]] inline void writeF32(u8* p, f32 val) {
    *reinterpret_cast<botw::be<f32>*>(p) = val;
}
[[maybe_unused]] inline void writePtr(u8* p, u8* val) {
    *reinterpret_cast<botw::gptr<u8>*>(p) = val;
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

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr, cstrAddr);
    writeU32(ptr + 4u, kSafeStringVtable);
}

[[maybe_unused]] inline void copyActorPos(u8* dst, const u8* actor) {
    writeU32(dst + 0x00u, readU32(actor + 0x204u));
    writeU32(dst + 0x04u, readU32(actor + 0x214u));
    writeU32(dst + 0x08u, readU32(actor + 0x224u));
}

[[maybe_unused]] inline void copyVec3(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
}

[[maybe_unused]] inline f32 ppcS32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline s32 ppcFctiwz(f32 val) {
    if (std::isnan(val) || val <= -2147483648.0f) {
        return std::numeric_limits<s32>::min();
    }
    if (val >= 2147483648.0f) {
        return std::numeric_limits<s32>::max();
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline f32 invSqrtNormLenSq(f32 lenSq, f32 threshold, f32 halfConst,
                                             f32 threeConst) {
    if (threshold < lenSq) {
        const f64 est = 1.0 / std::sqrt(static_cast<f64>(lenSq));
        const f32 estSq = static_cast<f32>(est * est);
        const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfConst));
        const f32 corr = static_cast<f32>(-std::fma(
            static_cast<f64>(estSq), static_cast<f64>(lenSq), -static_cast<f64>(threeConst)));
        return corr * halfEst;
    }
    return threshold;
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

template <typename... Args> [[maybe_unused]] inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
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

[[maybe_unused]] inline void releaseHandleIfValid(u8* handleSlot, u32 tagAddr) {
    u8* handle = readPtr(handleSlot);
    if (handle != nullptr && readU32(handle + 0x0cu) == readU32(handleSlot + 0x04u)) {
        u8* owner = readPtr(handle + 0x10u);
        callVoid(0x03b9f470u, owner, guestPtr(tagAddr), readU32(readPtr(handle + 0x14u)));
        u8* cur = readPtr(handleSlot);
        callVoid(0x03ba12a8u, owner, cur, guestPtr(tagAddr), readU32(readPtr(cur + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(handleSlot), 0xffffffffu);
    }
}

[[maybe_unused]] inline void syncNamedEntryHandle(u8* self, u8* handlePtr, u32 keyFnAddr,
                                                  u32 primaryKeyAddr, u32 fallbackKeyAddr) {
    if (handlePtr == nullptr) {
        return;
    }
    const u32 keyId = callU32(keyFnAddr, self);
    u8* mgr = readPtr(readGuestPtr(0x1047c390u) + 0x50u);
    u8* entry = callPtr(0x03596a28u, mgr, keyId);
    if (entry == nullptr) {
        botw::GuestLocal<std::array<u8, 8u>> zeroHandle;
        u8* zeroBuf = zeroHandle.ptr()->data();
        writeU32(zeroBuf + 0x00u, 0u);
        writeU32(zeroBuf + 0x04u, 0u);
        callVoid(0x0359bb54u, readPtr(self), guestPtr(primaryKeyAddr), zeroBuf);
        u8* inner = readPtr(handlePtr);
        if (inner == nullptr || readU32(inner + 0x0cu) != readU32(handlePtr + 0x04u)) {
            callVoid(0x0359bb54u, readPtr(self), guestPtr(fallbackKeyAddr), handlePtr);
        }
        return;
    }

    botw::GuestLocal<std::array<u8, 0x18u>> localBuf;
    u8* buf = localBuf.ptr()->data();
    u8* zeroBuf = buf + 0x00u;
    u8* primaryStr = buf + 0x08u;
    u8* fallbackStr = buf + 0x10u;

    writeU32(zeroBuf + 0x00u, 0u);
    writeU32(zeroBuf + 0x04u, 0u);
    writeSafeString(primaryStr, primaryKeyAddr);
    callVoid(0x03595f64u, entry, primaryStr, zeroBuf);
    u8* inner = readPtr(handlePtr);
    if (inner == nullptr || readU32(inner + 0x0cu) != readU32(handlePtr + 0x04u)) {
        writeSafeString(fallbackStr, fallbackKeyAddr);
        callVoid(0x03595f64u, entry, fallbackStr, handlePtr);
    }
}

[[maybe_unused]] inline u32 roundFloatWithBias(f32 val, f32 cmpVal, u32 biasAddr, bool roundUp) {
    s32 intVal = ppcFctiwz(val);
    const f32 back = ppcS32BiasToF32(static_cast<u32>(intVal), biasAddr);
    if (roundUp) {
        if (back != val && cmpVal <= val) {
            intVal += 1;
        }
    } else {
        if (back != val && val < cmpVal) {
            intVal -= 1;
        }
    }
    return static_cast<u32>(intVal);
}

[[maybe_unused]] inline u32 readMgrEntryField(u8* actor, u32 fieldOffset) {
    u8* mgr = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    u8* arr = readPtr(mgr + 0x244u);
    if (readU32(mgr + 0x240u) > 8u) {
        arr += 0x20u;
    }
    return readU32(readPtr(arr) + fieldOffset);
}

} // namespace

namespace uking {

void updatePathProgress_02510f3c(u8* self, u8* posVec) {
    u8* rail = readPtr(self + 0x40u);
    if (rail == nullptr) {
        callVoid(0x02510ef4u, self, posVec);
        return;
    }

    if (callU32(0x0314dbf0u, rail) == 0u) {
        const s32 intVal = ppcFctiwz(readF32(self + 0x5cu));
        const f32 val = ppcS32BiasToF32(static_cast<u32>(intVal), 0x100d4470u);
        callVoid(0x0314e2f8u, rail, posVec, val);
        return;
    }

    const f32 rawVal = readF32(self + 0x5cu);
    const s32 signVal = static_cast<s32>(static_cast<s8>(*(self + 0x64u)));
    const f32 modeFloat = ppcS32BiasToF32(static_cast<u32>(signVal), 0x100d4470u);
    const f32 threshold = readGuestF32(0x100d4408u);
    const u32 rounded = roundFloatWithBias(rawVal, threshold, 0x100d4470u, modeFloat < threshold);
    const f32 result = ppcS32BiasToF32(rounded, 0x100d4470u);
    callVoid(0x0314e2f8u, rail, posVec, result);
}

void computeQuantizedPos_02861970(u8* outVec, u8* targetPtr) {
    const f32 zeroVal = readGuestF32(0x101489a0u);
    u8* target = readPtr(targetPtr);
    const f32 posConst = readGuestF32(0x101489a4u);

    f32 posX = zeroVal;
    f32 posZ = zeroVal;
    f32 signX = posConst;
    f32 signZ = posConst;

    if (target == nullptr) {
        const f32 negConst = readGuestF32(0x101489a8u);
        signZ = (posZ >= 0.0f) ? posConst : negConst;
    } else {
        u8* sub = readPtr(target + 0x4fcu);
        if (sub != nullptr) {
            posX = readF32(sub + 0x38u);
            posZ = readF32(sub + 0x40u);
        } else {
            posX = readF32(target + 0x204u);
            posZ = readF32(target + 0x224u);
        }
        const f32 negConst = readGuestF32(0x101489a8u);
        if (posX < zeroVal) {
            signX = negConst;
        }
        signZ = (posZ >= 0.0f) ? posConst : negConst;
    }

    const f32 step = readGuestF32(0x101489acu);
    const f32 divX = std::fabs(posX) / step;
    const u32 qx = roundFloatWithBias(divX, zeroVal, 0x101489b0u, false);
    const f32 divZ = std::fabs(posZ) / step;
    const u32 qz = roundFloatWithBias(divZ, zeroVal, 0x101489b0u, false);
    const f32 bias = readGuestF32(0x101489b8u);

    const f32 outX = (ppcS32BiasToF32(qx, 0x101489b0u) * step + bias) * signX;
    const f32 outZ = (ppcS32BiasToF32(qz, 0x101489b0u) * step + bias) * signZ;
    writeF32(outVec + 0x00u, outX);
    writeF32(outVec + 0x04u, zeroVal);
    writeF32(outVec + 0x08u, outZ);
}

void calcStopForLimitedTime_0240026c(u8* self) {
    u8* worldMgr = readGuestPtr(0x1047c258u);
    u8* actor = readPtr(self);
    u8* timerPtr = readPtr(self + 0x24u);
    const u32 coreId = callU32(kOSGetCoreIdAddr);
    const u32 slotIdx = readGuestU32(0x1054aba0u + coreId * 4u);
    u8* slotPtr = worldMgr + 0xc0u;
    if (slotIdx < 3u) {
        slotPtr += slotIdx * 4u;
    }

    if (callU32(0x02034490u, self + 0x2cu, readF32(timerPtr), readF32(readPtr(slotPtr))) != 0u) {
        *(self + 0x0bu) |= 4u;
        if (*readPtr(self + 0x18u) != 0u) {
            callVoid(0x030ea2ccu, self);
        }
    }

    botw::GuestLocal<std::array<u8, 0x90u>> matLocal;
    u8* matA = matLocal.ptr()->data() + 0x00u;
    u8* matB = matLocal.ptr()->data() + 0x30u;
    u8* matC = matLocal.ptr()->data() + 0x60u;

    if (*readPtr(self + 0x10u) == 0u) {
        callVoid(0x037985e0u, actor, matA);
    } else {
        callVoid(0x03c6fe5cu, actor + 0x1f8u, matA);
    }

    u8* posVec = readPtr(self + 0x28u);
    callVoid(0x03c7006cu, matB, readF32(posVec + 0x00u), readF32(posVec + 0x04u),
             readF32(posVec + 0x08u));

    u8* body = readPtr(actor + 0xf4u);
    if (body != nullptr) {
        u8* parent = readGuestPtr(0x1047c3d8u);
        u8* refMtx = readPtr(parent + 0xf0u);
        if (refMtx != nullptr && *readPtr(self + 0x14u) != 0u) {
            callVoid(0x034d3b80u, matC, refMtx, actor + 0x3b8u, matB);
            callVoid(0x03c6fe5cu, matC, matB);
        }
        writeU32(matA + 0x0cu, readU32(matB + 0x0cu));
        writeU32(matA + 0x1cu, readU32(matB + 0x1cu));
        writeU32(matA + 0x2cu, readU32(matB + 0x2cu));
        callVoid(0x03489a80u, body, matA, readGuestF32(0x100aa35cu));
    }
}

void requestNamedActors_02858d04(u8* self) {
    u8* mgr = readGuestPtr(0x1047c244u);
    if (mgr == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x48u>> localBuf;
    u8* buf = localBuf.ptr()->data();
    u8* outActorPtr = buf + 0x00u;
    u8* optVal = buf + 0x04u;
    u8* reqDesc = buf + 0x08u;
    u8* strBuf = buf + 0x18u;

    if (callU32(0x0378da88u, self + 0x20u) == 0u) {
        writeU32(outActorPtr, 0u);
        callVoid(0x033927c8u, strBuf, guestPtr(0x101477a4u), readPtr(self), outActorPtr,
                 guestPtr(0x10549dd0u));
        writeU32(optVal, 8u);
        writeU32(reqDesc + 0x00u, 0x1014778cu);
        writePtr(reqDesc + 0x04u, strBuf);
        writeU16(reqDesc + 0x08u, 0u);
        writeU16(reqDesc + 0x0au, 0xffffu);
        writeU32(reqDesc + 0x0cu, 0x03392aa4u);
        callVoid(0x0378fb68u, mgr, guestPtr(0x104e9a54u), reqDesc, optVal);
        u8* actor = readPtr(outActorPtr);
        if (actor != nullptr) {
            callVoid(0x0378dce8u, self + 0x20u, actor, 0u);
        }
    }

    if (callU32(0x0378da88u, self + 0x2cu) == 0u) {
        writeU32(outActorPtr, 0u);
        callVoid(0x033927c8u, strBuf, guestPtr(0x101477a4u), readPtr(self), outActorPtr,
                 guestPtr(0x10549dd0u));
        writeU32(optVal, 8u);
        writeU32(reqDesc + 0x00u, 0x1014778cu);
        writePtr(reqDesc + 0x04u, strBuf);
        writeU16(reqDesc + 0x08u, 0u);
        writeU16(reqDesc + 0x0au, 0xffffu);
        writeU32(reqDesc + 0x0cu, 0x03392aa4u);
        callVoid(0x0378fb68u, mgr, guestPtr(0x104e9aa0u), reqDesc, optVal);
        u8* actor = readPtr(outActorPtr);
        if (actor != nullptr) {
            callVoid(0x0378dce8u, self + 0x2cu, actor, 0u);
        }
    }
}

void dispatchBehaviorMsg_02ae4c9c(u8* self) {
    if (callU32(0x02ae0e8cu, self) == 0u) {
        return;
    }

    const u32 rawCount = callU32(0x02ae4910u, self);
    writeF32(self + 0x20u, ppcS32BiasToF32(rawCount, 0x101a8640u));

    botw::GuestLocal<std::array<u8, 0x24u>> localBuf;
    u8* buf = localBuf.ptr()->data();
    u8* msgBuf = buf + 0x00u;
    u8* queryBuf = buf + 0x14u;

    writeU32(queryBuf + 0x00u, 0u);
    writeU32(queryBuf + 0x04u, 0u);
    writeU32(queryBuf + 0x08u, 0xffffffffu);

    const u32 found = callU32(0x02ae12b4u, self, queryBuf, 3u);
    const s32 count =
        (found != 0u) ? readS32(queryBuf + 0x00u) : static_cast<s32>(callU32(0x02ae119cu, self));
    if (count > 0) {
        writeU32(msgBuf + 0x00u, 3u);
        writeU32(msgBuf + 0x04u, static_cast<u32>(count));
        writeU32(msgBuf + 0x08u, 0u);
        u32 flags = 0u;
        writeU32(msgBuf + 0x10u, 0xffffffffu);
        if (callU32(0x02ae49ccu, self) != 0u) {
            flags |= 2u;
        }
        if (found != 0u) {
            flags |= 8u;
            writeU32(msgBuf + 0x08u, readU32(queryBuf + 0x04u));
            writeU32(msgBuf + 0x10u, readU32(queryBuf + 0x08u));
        }
        writeU32(msgBuf + 0x0cu, flags);
        callVoid(0x02af8df4u, self, msgBuf);
    }

    if (callU32(0x0383f634u, self + 0xb8u) == 0u) {
        callVoid(0x0383e968u, readPtr(self + 0x04u), guestPtr(0x101a86acu), 2u, self + 0xb8u);
        callVoid(0x0383e968u, readPtr(self + 0x04u), guestPtr(0x101a86a4u), 2u, self + 0xb8u);
    }
    writeU16(self, readU16(self) | 8u);
}

void handleHitActor_020b907c(u8* self, u8* otherActor) {
    if (otherActor == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x18u>> handleLocal;
    u8* handle = handleLocal.ptr()->data();
    writeU32(handle + 0x00u, 0xffffffffu);
    writeU32(handle + 0x04u, 0u);
    writeU32(handle + 0x08u, 0u);
    writeU32(handle + 0x0cu, 0u);
    writeU32(handle + 0x10u, 0x100158a4u);

    u8* targetHandle = readPtr(otherActor + 0x1c4u);
    u8* foundObj = nullptr;
    if (targetHandle != nullptr) {
        foundObj = callPtr(0x03180344u, targetHandle, handle);
    }

    if (foundObj == nullptr) {
        u8* worldMgr = readGuestPtr(0x1047c258u);
        if ((readU32(self + 0x278u) & 0x400u) != 0u) {
            const u32 coreId = callU32(0x020077c4u);
            const u32 slotIdx = readGuestU32(0x1054aba0u + coreId * 4u);
            u8* slotPtr = worldMgr + 0xd8u;
            if (slotIdx < 3u) {
                slotPtr += slotIdx * 4u;
            }
            const f32 nextTimer = readF32(self + 0x274u) + readF32(readPtr(slotPtr));
            writeF32(self + 0x274u, nextTimer);
            if (readF32(readPtr(self + 0x1cu)) <= nextTimer) {
                u8* msg = callPtr(0x020b7d6cu, self);
                writeU32(msg + 0x00u, 8u);
                callVoid(0x020b7e0cu, self, msg);
                writeU32(self + 0x278u, readU32(self + 0x278u) & 0xfffffbffu);
            }
        }
    } else if (readU32(foundObj + 0x94u) == 2u) {
        writeU32(self + 0x274u, readGuestU32(0x100158f0u));
        u8* msg = callPtr(0x020b7d6cu, self);
        writeU32(msg + 0x00u, 7u);
        callVoid(0x020b7e0cu, self, msg);
        writeU32(self + 0x278u, readU32(self + 0x278u) | 0x400u);
    }

    callVoid(0x03180688u, handle, 0u);
}

void updateWolfLinkState_0298b9b0(u8* self) {
    if (readGuestPtr(0x104634acu) == nullptr || readGuestPtr(0x1046d5b0u) == nullptr) {
        callVoid(0x030731ecu, 0xfu);
        callVoid(0x030ea2e0u, self);
        return;
    }

    const u8 flags = *(self + 0x38u);
    if ((flags & 0x20u) != 0u) {
        callVoid(0x030731ecu, 0x1au);
        callVoid(0x030ea2e0u, self);
        return;
    }
    if ((flags & 1u) != 0u && (flags & 4u) == 0u) {
        callVoid(0x0298b834u, self);
        return;
    }
    if ((flags & 2u) == 0u && (flags & 8u) != 0u) {
        callVoid(0x030731ecu, 0x19u);
        callVoid(0x030ea2e0u, self);
        return;
    }
    callVoid(0x0298b8dcu, self);
}

void calcWolfLinkBattleRoot_0298e27c(u8* self) {
    if (callU32(0x0298ce28u, self) == 0u) {
        callVoid(0x030ea2ccu, self);
        return;
    }
    if (callU32(0x0298d49cu, self) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 8u>> keyStr;
    writeSafeString(keyStr.ptr()->data(), 0x101750ecu);
    if (callU32(0x037b82e8u, self, keyStr.ptr()->data()) == 0u) {
        return;
    }

    callVoid(0x0298ca64u, self);
    if (readF32(readPtr(self + 0x38u) + 0x9f4u) <= readGuestF32(0x1017503cu)) {
        if (callU32(0x0298daa8u, self) != 0u) {
            callVoid(0x0298e170u, self);
            return;
        }
        if (callU32(0x024ba198u, readPtr(self + 0x38u)) != 0u) {
            writeF32(self + 0x34u, readF32(self + 0x34u) + readF32(readPtr(self + 0x24u)));
        }
        const u32 rng = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
        const f32 rngFloat =
            std::bit_cast<f32>((rng >> 9u) | 0x3f800000u) - readGuestF32(0x10174ff0u);
        const f32 threshold = readF32(readPtr(self + 0x24u)) + readF32(self + 0x34u);
        if (rngFloat <= threshold) {
            writeU32(self + 0x34u, readGuestU32(0x10174fecu));
            callVoid(0x0298e1c4u, self);
            return;
        }
        callVoid(0x0298c694u, self);
    }
}

void handleMessage_02673c0c(u8* self, s32 msgType, u8* msgArg) {
    if (msgType != 11) {
        callVoid(0x026fbbd8u, self, static_cast<u32>(msgType), msgArg);
        return;
    }

    botw::GuestLocal<std::array<u8, 0x20u>> localBuf;
    u8* buf = localBuf.ptr()->data();

    static constexpr std::array<u32, 4> kKeyAddrs = {
        0x101060d8u,
        0x101060c0u,
        0x101060c8u,
        0x101060e8u,
    };

    bool noneMatched = false;
    for (size_t i = 0; i < kKeyAddrs.size(); ++i) {
        u8* keyStr = buf + i * 8u;
        writeSafeString(keyStr, kKeyAddrs[i]);
        if (callU32(0x037b82e8u, self, keyStr) != 0u) {
            break;
        }
        if (i + 1u == kKeyAddrs.size()) {
            noneMatched = true;
        }
    }

    if (noneMatched) {
        callVoid(0x02673020u, self);
    }

    u8* sub = callPtr(0x0294f338u, readPtr(self));
    if (sub != nullptr) {
        callVoid(0x02498cccu, sub, readPtr(msgArg), 0x80u);
    }
    callVoid(0x0378dc60u, self + 0x2c0u, readPtr(msgArg));
}

void releaseThreeHandles_026cb70c(u8* self) {
    releaseHandleIfValid(self + 0x30u, 0x10112934u);
    releaseHandleIfValid(self + 0x38u, 0x10112934u);
    releaseHandleIfValid(self + 0x40u, 0x10112934u);
}

void enterAnimalPreAttack_024d6424(u8* self) {
    const s32 base = readS32(readPtr(self + 0x20u));
    const s32 upper = base + 15;
    const s32 minVal = (base < upper) ? base : upper;
    const s32 maxVal = (upper < base) ? base : upper;

    writeU32(self + 0x34u, static_cast<u32>(minVal));
    writeU32(self + 0x38u, static_cast<u32>(maxVal));

    if (minVal == maxVal) {
        writeF32(self + 0x30u, ppcS32BiasToF32(static_cast<u32>(minVal), 0x100ca458u));
    } else {
        const u32 rng = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
        const u32 span = static_cast<u32>(maxVal - minVal);
        const u32 hi = static_cast<u32>((static_cast<u64>(rng) * static_cast<u64>(span)) >> 32u);
        writeF32(self + 0x30u, ppcS32BiasToF32(hi + static_cast<u32>(minVal), 0x100ca458u));
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> posBuf;
    u8* pos = posBuf.ptr()->data();
    copyActorPos(pos, readPtr(self));
    const f32 dist = callF32(0x03c6fd44u, pos, readPtr(self + 0x2cu));
    if (readF32(readPtr(self + 0x24u)) < dist && callU32(0x024d60e8u, self) == 0u) {
        callVoid(0x024d62d4u, self);
        return;
    }
    callVoid(0x024d637cu, self);
}

void setSubActorIndex_02479bf8(u8* self, u32 idx) {
    if (readU32(self + 0x914u) == idx) {
        return;
    }
    writeU32(self + 0x914u, idx);
    releaseHandleIfValid(self + 0x8ccu, 0x100bfee4u);
    releaseHandleIfValid(self + 0x8d4u, 0x100bfefcu);

    if (idx != 0xffffffffu) {
        u8* namePtr = readGuestPtr(0x1046316cu + idx * 4u);
        const u64 pair = callU64(0x031abb78u, self, namePtr);
        writeU64(self + 0x8ccu, pair);
        callVoid(0x0359bb54u, self, namePtr, self + 0x8d4u);
    }
}

u32 checkTargetInRange_02a30f00(u8* self) {
    u8* sub = readPtr(self + 0x84u);
    if (readU32(sub + 0x20u) == 0x17u) {
        botw::GuestLocal<std::array<u8, 0x20u>> localBuf;
        u8* buf = localBuf.ptr()->data();
        u8* handle = buf + 0x00u;
        u8* typeOut = buf + 0x0cu;
        u8* queryOut = buf + 0x10u;

        callVoid(0x0347d69cu, readGuestPtr(0x1046fe50u), handle, queryOut,
                 readGuestF32(0x10502df0u));
        if (callU32(0x03473414u, handle) != 0u) {
            const u32 elem = callU32(0x03473bc0u, handle);
            writeU32(typeOut, 1u);
            const f32 angle = callF32(0x03465f94u, typeOut, elem);
            if (readGuestF32(0x101886b8u) < std::fabs(angle) ||
                callU32(0x03473bc0u, handle) == 0x13u) {
                callVoid(0x0347339cu, handle, 2u);
                return 0u;
            }
        }
        callVoid(0x0347339cu, handle, 2u);
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> posBuf;
    u8* pos = posBuf.ptr()->data();
    writeU32(pos + 0x00u, readU32(self + 0x9cu));
    writeU32(pos + 0x04u, readU32(self + 0xacu));
    writeU32(pos + 0x08u, readU32(self + 0xbcu));

    if (readU32(sub + 0x20u) != 0x13u) {
        const f32 distSq = callF32(0x03c6fcc8u, sub + 0x08u, pos);
        const f32 radius = readGuestF32(0x10502df0u);
        if (distSq <= radius * radius) {
            return 1u;
        }
    }
    return 0u;
}

void syncEffectHandleA_0217ac88(u8* self) {
    syncNamedEntryHandle(self, readPtr(self + 0x54u), 0x0217a8e0u, 0x10036b60u, 0x10036b68u);
}

void syncEffectHandleB_02586b84(u8* self) {
    syncNamedEntryHandle(self, readPtr(self + 0xc8u), 0x02586600u, 0x100e5938u, 0x100e5940u);
}

void updateMarkerHandle_0264f5bc(u8* self) {
    u8* handle = readPtr(self + 0x24u);
    if (handle == nullptr || readU32(handle + 0x0cu) != readU32(self + 0x28u)) {
        const u64 pair = callU64(0x031abb78u, readPtr(self), guestPtr(0x101000c4u));
        writeU64(self + 0x24u, pair);
        handle = readPtr(self + 0x24u);
    }

    u8* actor = readPtr(self);
    const u32 posX = readU32(actor + 0x204u);
    const u32 posY = readU32(actor + 0x214u);
    const u32 posZ = readU32(actor + 0x224u);

    u8* globalObj = readGuestPtr(0x1046d6d8u);
    f32 scale = 0.0f;
    if (globalObj == nullptr || readPtr(globalObj + 0x14u) == nullptr) {
        const f32 base = readGuestF32(0x10100020u);
        scale = base + base;
    } else {
        const f32 base = readF32(readPtr(globalObj + 0x14u) + 0x41cu);
        scale = base + base;
    }

    if (handle != nullptr && readU32(handle + 0x0cu) == readU32(self + 0x28u)) {
        writeU32(handle + 0x64u, posX);
        writeU32(handle + 0x68u, posY);
        writeU32(handle + 0x6cu, posZ);
        writeF32(handle + 0x70u, scale);
        writeF32(handle + 0x74u, scale);
        writeU32(handle + 0x138u, readU32(handle + 0x138u) | 4u);
        writeF32(handle + 0x78u, scale);
    }
}

void updateTargetLockInfo_027a2288(u8* self) {
    u8* sub = callPtr(0x0294c9c8u, readPtr(self));
    if (sub == nullptr) {
        return;
    }

    u8* targetObj = readPtr(readPtr(self) + 0x404u);
    if (readPtr(self + 0xb4u) == nullptr || targetObj == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x24u>> localBuf;
    u8* buf = localBuf.ptr()->data();
    u8* tagBuf = buf + 0x00u;
    u8* strBuf = buf + 0x04u;
    u8* vecA = buf + 0x0cu;
    u8* vecB = buf + 0x18u;

    u8* nameCstr = callPtr(0x033aade8u, sub);
    writePtr(strBuf + 0x00u, nameCstr);
    writeU32(strBuf + 0x04u, kSafeStringVtable);

    if (*nameCstr != readGuestU8(0x10263a00u)) {
        f32 val = callF32(0x033aac90u, sub, readPtr(self));
        if (val <= readGuestF32(0x1012efdcu)) {
            val = readGuestF32(0x1012f068u);
        }
        writeF32(self + 0xb0u, val);
        callVoid(0x030b0cb8u, targetObj + 0x78u, strBuf);
        callVoid(0x033aa28cu, sub, vecA, vecB);
        copyVec3(self + 0xb8u, vecA);
        copyVec3(self + 0xc4u, vecB);
        writePtr(readPtr(self + 0xb4u) + 0xaf8u, self + 0xb8u);
        writeU32(tagBuf, 0x08000077u);
        callVoid(0x030e9a28u, self, readPtr(readPtr(self) + 0x3d8u), tagBuf, self + 0xb0u);
    }
}

void requestActorCreation_02a07a64(u8* self, u8* actorName, u8* initArg) {
    callVoid(0x030bb668u, self + 0x14u);
    const s32 count = readS32(self + 0x54u);
    if (count < 5) {
        u8* slot = self + 0x4ecu;
        if (static_cast<u32>(count) < 5u) {
            slot += static_cast<u32>(count) * 8u;
        }
        if (readPtr(slot) == nullptr && *(slot + 4u) == 0u) {
            botw::GuestLocal<std::array<u8, 0xe4u>> localBuf;
            u8* buf = localBuf.ptr()->data();
            u8* flagByte = buf + 0x00u;
            u8* modeVal = buf + 0x04u;
            u8* strA = buf + 0x08u;
            u8* strB = buf + 0x10u;
            u8* paramWrapper = buf + 0x18u;
            u8* paramPack = buf + 0x1cu;

            writeU32(paramWrapper + 0x00u, 0u);
            writeU32(paramWrapper + 0xc8u, 0x101869a0u);
            callVoid(0x031f9818u, paramPack);
            writeSafeString(strA, 0x10186bacu);
            *flagByte = 1u;
            callVoid(0x031f9870u, paramPack, flagByte, strA, 1u, 3u);
            writeSafeString(strB, 0x10186ba8u);
            writeU32(modeVal, 3u);
            callVoid(0x031f9870u, paramPack, modeVal, strB, 4u, 0u);

            if (callU32(0x037b5e8cu, readGuestPtr(0x1047c2b8u), actorName, initArg, slot,
                        paramWrapper, 0u, 2u) != 0u) {
                writeU32(self + 0x54u, readU32(self + 0x54u) + 1u);
            }
        }
    }
    callVoid(0x030bb69cu, self + 0x14u);
}

void emitAttack_023ba7a4(u8* self) {
    u8* actor = readPtr(self);
    if (actor == nullptr) {
        return;
    }

    u32 atkAttr = 0x200u;
    u32 atkType = 0x1000u;
    if (readU32(readPtr(self + 0x10u)) == 1u) {
        atkType = 0x10000u;
        atkAttr = 0x8200u;
    }
    if (*readPtr(self + 0x14u) != 0u) {
        atkAttr |= 0x10000008u;
    }
    if (*readPtr(self + 0x18u) != 0u) {
        atkAttr |= 8u;
    }

    u8* atkMgr = callPtr(0x02c199c0u, actor);
    const u32 val2c = readMgrEntryField(actor, 0x2cu);
    const u32 val3c = readMgrEntryField(actor, 0x3cu);
    const u32 valc8 = readMgrEntryField(actor, 0xc8u);
    callVoid(0x02c14f90u, atkMgr, atkType, atkAttr, val2c, val3c, 0u, 1u, 0xffffffffu, 0u, 1u,
             valc8, readGuestF32(0x1009fa6cu));
}

bool checkTargetNear_025de254(u8* self) {
    if (readS32(readPtr(self + 0xd0u)) > 0) {
        u8* actor = readPtr(self);
        if (callU32(0x03797790u, actor, 0x29u) != 0u) {
            u8* curActor = readPtr(self);
            botw::GuestLocal<std::array<u8, 0x30u>> localBuf;
            u8* buf = localBuf.ptr()->data();
            u8* distBuf = buf + 0x00u;
            u8* posA = buf + 0x04u;
            u8* handle = buf + 0x10u;
            u8* posB = buf + 0x24u;

            writeU32(distBuf, readGuestU32(0x100f0398u));
            copyActorPos(posA, curActor);
            copyVec3(posB, posA);
            if (callU32(0x02b63638u, distBuf, posB) == 1u ||
                readF32(readPtr(self + 0xd4u)) <= readF32(distBuf)) {
                u8* obj = readPtr(actor + 0x38cu);
                if (obj != nullptr) {
                    writeU32(handle + 0x00u, 0xffffffffu);
                    writeU32(handle + 0x04u, 0u);
                    writeU32(handle + 0x08u, 0u);
                    writeU32(handle + 0x0cu, 0u);
                    writeU32(handle + 0x10u, 0x101b1198u);
                    const u32 found = callU32(0x03180344u, obj + 0x04u, handle);
                    callVoid(0x03180688u, handle, 0u);
                    return found == 0u;
                }
            }
        }
    }
    return false;
}

u32 checkCondition_0264f6f4(u8* self) {
    if (callU32(0x0378da88u, self + 0x44u) == 0u) {
        return 0u;
    }

    u8* g = readGuestPtr(0x1047be88u);
    u8* sub = nullptr;
    if (readU32(g + 0x45cu) > 6u) {
        sub = readPtr(readPtr(g + 0x464u) + 0x18u);
    }

    const u32 resA = callU32(0x02b68d54u, readPtr(self), self + 0x44u, readF32(sub + 0x3ce54u));

    botw::GuestLocal<std::array<u8, 0x14u>> localBuf;
    u8* buf = localBuf.ptr()->data();
    u8* handle = buf + 0x00u;
    u8* keyStr = buf + 0x0cu;

    u32 ret = 0u;
    writeSafeString(keyStr, 0x101000d0u);
    if (callU32(0x037b82e8u, self, keyStr) != 0u) {
        *(handle + 0x08u) = 0u;
        *(handle + 0x00u) = 0u;
        writeU32(handle + 0x04u, 0u);
        callVoid(0x02d41c94u, handle);
        const u32 resB = callU32(0x02d3e344u, handle);
        callVoid(0x031f9d70u, handle, 2u);
        if (resB != 0u && resA != 0u) {
            ret = 1u;
        }
    }
    return ret;
}

void updateBindTargets_027b9414(u8* self) {
    u8* mgr = readPtr(readPtr(self) + 0x3d0u);
    u8* targetA = nullptr;
    u8* targetB = nullptr;
    if (mgr != nullptr) {
        botw::GuestLocal<std::array<u8, 8u>> keyStr;
        writeSafeString(keyStr.ptr()->data(), 0x101310a8u);
        targetA = callPtr(0x03171cd8u, readPtr(readPtr(self) + 0x3d0u), keyStr.ptr()->data());
        writeSafeString(keyStr.ptr()->data(), 0x101310b0u);
        targetB = callPtr(0x03171cd8u, readPtr(readPtr(self) + 0x3d0u), keyStr.ptr()->data());
    }

    u8* sub = readPtr(self + 0x38u);
    const u8 emptyChar = readGuestU8(0x10263a00u);
    if (*readPtr(sub + 0x594u) == emptyChar || *readPtr(sub + 0x5e0u) == emptyChar) {
        if (targetA != nullptr) {
            callVoid(0x03170798u, targetA, 0u);
        }
        if (targetB != nullptr) {
            callVoid(0x03170798u, targetB, 0u);
        }
    } else {
        if (targetA != nullptr) {
            callVoid(0x03170798u, targetA, self + 0x190u);
        }
        if (targetB != nullptr) {
            callVoid(0x03170798u, targetB, self + 0x190u);
        }
    }
}

void updateAsyncTaskState_029f3ae8(u8* self) {
    u8* mutex = self + 0x58u;
    callVoid(0x030bb668u, mutex);
    if (callU32(0x029fbd38u, readGuestPtr(0x10463578u)) == 0u) {
        const u32 state = readU32(self + 0x94u);
        if (state == 1u) {
            botw::GuestLocal<std::array<u8, 4u>> argBuf;
            writeU32(argBuf.ptr()->data(), 1u);
            u8* task = callPtr(0x034cc2f8u, 0u, argBuf.ptr()->data());
            writePtr(self + 0x00u, task);
            writeU32(self + 0x94u, task == nullptr ? 0u : 2u);
        } else if (state == 3u) {
            callVoid(0x034cc330u, readPtr(self + 0x00u), 0u);
            writeU32(self + 0x94u, 4u);
        } else if (state == 5u) {
            callVoid(0x029ef414u, self);
            writeU32(self + 0x94u, 0u);
        }
    } else {
        callVoid(0x029ef414u, self);
        writeU32(self + 0x94u, 0u);
        *(self + 0x04u) = *(self + 0x98u);
    }
    callVoid(0x030bb69cu, mutex);
}

} // namespace uking

BOTW_EXPORT(0x02510f3c, &uking::updatePathProgress_02510f3c);
BOTW_EXPORT(0x02861970, &uking::computeQuantizedPos_02861970);
BOTW_EXPORT(0x0240026c, &uking::calcStopForLimitedTime_0240026c);
BOTW_EXPORT(0x02858d04, &uking::requestNamedActors_02858d04);
BOTW_EXPORT(0x02ae4c9c, &uking::dispatchBehaviorMsg_02ae4c9c);
BOTW_EXPORT(0x020b907c, &uking::handleHitActor_020b907c);
BOTW_EXPORT(0x0298b9b0, &uking::updateWolfLinkState_0298b9b0);
BOTW_EXPORT(0x0298e27c, &uking::calcWolfLinkBattleRoot_0298e27c);
BOTW_EXPORT(0x02673c0c, &uking::handleMessage_02673c0c);
BOTW_EXPORT(0x026cb70c, &uking::releaseThreeHandles_026cb70c);
BOTW_EXPORT(0x024d6424, &uking::enterAnimalPreAttack_024d6424);
BOTW_EXPORT(0x02479bf8, &uking::setSubActorIndex_02479bf8);
BOTW_EXPORT(0x02a30f00, &uking::checkTargetInRange_02a30f00);
BOTW_EXPORT(0x0217ac88, &uking::syncEffectHandleA_0217ac88);
BOTW_EXPORT(0x02586b84, &uking::syncEffectHandleB_02586b84);
BOTW_EXPORT(0x0264f5bc, &uking::updateMarkerHandle_0264f5bc);
BOTW_EXPORT(0x027a2288, &uking::updateTargetLockInfo_027a2288);
BOTW_EXPORT(0x02a07a64, &uking::requestActorCreation_02a07a64);
BOTW_EXPORT(0x023ba7a4, &uking::emitAttack_023ba7a4);
BOTW_EXPORT(0x025de254, &uking::checkTargetNear_025de254);
BOTW_EXPORT(0x0264f6f4, &uking::checkCondition_0264f6f4);
BOTW_EXPORT(0x027b9414, &uking::updateBindTargets_027b9414);
BOTW_EXPORT(0x029f3ae8, &uking::updateAsyncTaskState_029f3ae8);
