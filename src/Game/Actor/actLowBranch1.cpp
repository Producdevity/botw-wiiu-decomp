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

[[maybe_unused]] inline u16 readU16(const u8* p) { return *reinterpret_cast<const be<u16>*>(p); }
[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }
[[maybe_unused]] inline f32 readF32(const u8* p) { return *reinterpret_cast<const be<f32>*>(p); }

constexpr u32 kSafeStringVtable = 0x10263910u;

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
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

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<be<f64>>(addr));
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
    const u32 target = static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readGuestPtrOffset(u32 addr, u32 offset) {
#if BOTW_GUEST_LAYOUT
    const u32 target = static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target + offset) : nullptr;
#else
    (void)addr;
    (void)offset;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 readGuestPtrU32(u32 ptrAddr, u32 offset) {
#if BOTW_GUEST_LAYOUT
    u8* base = readGuestPtr(ptrAddr);
    return base != nullptr ? static_cast<u32>(*reinterpret_cast<const be<u32>*>(base + offset))
                           : 0u;
#else
    (void)ptrAddr;
    (void)offset;
    return 0u;
#endif
}

[[maybe_unused]] inline u8 readGuestPtrU8(u32 ptrAddr) {
#if BOTW_GUEST_LAYOUT
    u8* base = readGuestPtr(ptrAddr);
    return base != nullptr ? *base : 0u;
#else
    (void)ptrAddr;
    return 0u;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
    return *reinterpret_cast<const gptr<u8>*>(ptr);
}

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) { *reinterpret_cast<be<u16>*>(ptr) = val; }
[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<be<u32>*>(ptr) = val; }
[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<be<f32>*>(ptr) = val; }
[[maybe_unused]] inline void writePtr(u8* ptr, u8* val) { *reinterpret_cast<gptr<u8>*>(ptr) = val; }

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
    if (std::isnan(val)) {
        return std::numeric_limits<s32>::min();
    }
    if (val <= -2147483648.0f) {
        return std::numeric_limits<s32>::min();
    }
    if (val >= 2147483648.0f) {
        return std::numeric_limits<s32>::max();
    }
    return static_cast<s32>(val);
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

[[maybe_unused]] inline u32 resolveActorLink(u8* link, u8* actorRef, u32 rttiStringAddr) {
    if (static_cast<s32>(readU32(link + 0x04u)) == -1) {
        callVoid(0x031f9dc0u, actorRef, nullptr);
        return 0u;
    }

    u8* lock = callPtr(0x0378d87cu, readPtr(link));
    u8* actor = callPtr(0x0378d8dcu, readPtr(link), readU32(link + 0x04u), *(link + 0x08u));
    u32 res = 0u;
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, rttiStringAddr);
        }
        if (callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, guestPtr(0x10485cdcu)) == 0u) {
            actor = nullptr;
        }
        res = callU32(0x031f9dc0u, actorRef, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return res;
}

[[maybe_unused]] inline void resetActionState025b(u8* self) {
    writeU32(self + 0x248u, 0u);
    writeU32(self + 0x240u, 0xffffffffu);
    writeU32(self + 0x244u, 0u);
    writeU32(self + 0x23cu, 0xffffffffu);
    if (callU32(0x025b0598u, self) == 0u) {
        *(self + 0x27cu) &= 0xfcu;
    } else {
        *(self + 0x27cu) &= 0xfdu;
    }
}

[[maybe_unused]] inline void getActorParamVec3(u8* self, u8* outVec3, bool check4cc, u32 fallbackFn,
                                               const std::array<u32, 5>& offsets) {
    if (check4cc) {
        if (callU32(readU32(readPtr(self + 0xe8u) + 0x4ccu), self) != 0u) {
            callVoid(fallbackFn, self, outVec3);
            return;
        }
    }
    if (callU32(0x0339488cu, self + 0x610u, 0xbc723f22u) == 0u) {
        callVoid(fallbackFn, self, outVec3);
        return;
    }

    constexpr std::array<u32, 5> kVtableOffsets = {0x73cu, 0x744u, 0x74cu, 0x754u, 0x75cu};
    constexpr std::array<u32, 5> kParamIndices = {0x0cu, 0x0eu, 0x0fu, 0x10u, 0x11u};

    for (size_t i = 0; i < kVtableOffsets.size(); ++i) {
        if (callU32(readU32(readPtr(self + 0xe8u) + kVtableOffsets[i]), self) != 0u) {
            u8* mgr = readPtr(readPtr(self + 0x39cu) + 0x78u);
            u8* arr = readPtr(mgr + 0x244u);
            if (readU32(mgr + 0x240u) > kParamIndices[i]) {
                arr += kParamIndices[i] * 4u;
            }
            copyVec3(outVec3, readPtr(arr) + offsets[i]);
            return;
        }
    }

    writeU32(outVec3 + 0x00u, readGuestU32(0x10549dd0u));
    writeU32(outVec3 + 0x04u, readGuestU32(0x10549dd4u));
    writeU32(outVec3 + 0x08u, readGuestU32(0x10549dd8u));
}

[[maybe_unused]] inline void applyMagneForceParams(u8* self, u8* mgr, u8* pairBuf) {
    callVoid(0x02e2a240u, mgr, readF32(readPtr(self + 0x10u)));
    callVoid(0x02e2a1b8u, mgr, self + 0x68u, readF32(readPtr(self + 0x1cu)));
    writeU32(pairBuf + 0x00u, readU32(readPtr(self + 0x20u)));
    writeU32(pairBuf + 0x04u, readU32(readPtr(self + 0x24u)));
    callVoid(0x02e2a224u, mgr, pairBuf);
    callVoid(0x02e2a258u, mgr, readF32(readPtr(self + 0x28u)));
}

[[maybe_unused]] inline void resetChannel11c(u8* self) {
    *(self + 0x11cu) = 0u;
    callVoid(0x0378da14u, self + 0x100u);
    callVoid(readU32(readPtr(self + 0x120u) + 0x1cu), self + 0x100u);
}

} // namespace

namespace uking {

u32 pollChannelEvent_02ae803c(u8* self, u8* outArgA, u32 /*unused*/, u8* outArgB, u8* outArgC,
                              u8* outArgD, u8* outArgE) {
    u8* mgr = readPtr(self + 0x08u);
    if (*(self + 0xe8u) != 0u) {
        writeU32(outArgC, 8u);
        writeU32(outArgD, 7u);
        writeU32(outArgA, 0u);
        writeU32(outArgB, 0u);
        writeU32(outArgE, 4u);
        *(self + 0xe8u) = 0u;
        callVoid(0x0378da14u, self + 0xccu);
        callVoid(readU32(readPtr(self + 0xecu) + 0x1cu), self + 0xccu);
        resetChannel11c(self);
        if (callU32(0x02c19940u, mgr) == 0u) {
            *(self + 0x190u) |= 0x20u;
        }
        return 1u;
    }

    if (callU32(0x02c19940u, mgr) == 0u) {
        if (*(self + 0x11cu) != 0u) {
            resetChannel11c(self);
            writeU32(outArgC, 8u);
            writeU32(outArgD, 6u);
            writeU32(outArgA, 0u);
            writeU32(outArgB, 0u);
            writeU32(outArgE, 1u);
            *(self + 0x190u) |= 0x10u;
            return 1u;
        }
        return 0u;
    }

    u8* entry = callPtr(0x02c19904u, mgr, 0u);
    if (entry == nullptr) {
        if (*(self + 0x11cu) != 0u) {
            resetChannel11c(self);
            writeU32(outArgC, 8u);
            writeU32(outArgD, 6u);
            writeU32(outArgA, 0u);
            writeU32(outArgB, 0u);
            writeU32(outArgE, 1u);
            *(self + 0x190u) |= 0x10u;
            return 1u;
        }
        return 0u;
    }

    if (*(self + 0x160u) != 0u && callU32(0x0378daccu, self + 0x168u, entry + 0x34u) != 0u) {
        return 0u;
    }

    if ((readU32(entry + 0x18u) & 2u) != 0u) {
        if (*(self + 0x11cu) == 0u) {
            writeU32(outArgC, 8u);
            writeU32(outArgD, 7u);
            writeU32(outArgA, 0u);
            writeU32(outArgB, 0u);
            writeU32(outArgE, 0u);
            return 1u;
        }
        resetChannel11c(self);
        writeU32(outArgC, 8u);
        writeU32(outArgD, 8u);
        writeU32(outArgA, 0u);
        writeU32(outArgB, 0u);
        writeU32(outArgE, 0u);
        return 1u;
    }

    if (*(self + 0x11cu) != 0u) {
        resetChannel11c(self);
        if ((readU32(entry + 0x18u) & 1u) != 0u) {
            writeU32(outArgC, 8u);
            writeU32(outArgD, 6u);
            writeU32(outArgA, 0u);
            writeU32(outArgB, 0u);
            writeU32(outArgE, 0u);
            return 1u;
        }
    }

    return 0u;
}

void updateTargetHitOrLookAt_02450c98(u8* self) {
    u8* link = callPtr(0x031f6990u, readPtr(self));
    if (callU32(0x0378db34u, link) == 0u) {
        return;
    }

    u8* hitInfo = callPtr(0x0339d56cu, readPtr(self), self + 0x5cu, self + 0x54u);
    if (hitInfo == nullptr) {
        botw::GuestLocal<std::array<u8, 0xa0>> localBuf;
        u8* buf = localBuf.ptr()->data();

        u8* actorRef = buf + 0x00u;
        u8* fmtStr = buf + 0x10u;
        u8* textBuf = buf + 0x1cu;

        writePtr(fmtStr + 0x00u, textBuf);
        writeU32(fmtStr + 0x04u, 0x10263950u);
        writeU32(fmtStr + 0x08u, 0x80u);
        callVoid(0x030b0fbcu, fmtStr);

        const u8 emptyChar = readGuestU8(0x10263a00u);
        *readPtr(fmtStr) = emptyChar;
        writeU32(fmtStr + 0x04u, 0x100b9270u);

        callVoid(readU32(readPtr(self + 0x60u) + 0x1cu), self + 0x5cu);
        callVoid(0x030b0f34u, fmtStr, guestPtr(0x100b92d0u), readPtr(self + 0x5cu));
        if (*readPtr(self + 0x54u) != emptyChar) {
            callVoid(readU32(readPtr(self + 0x58u) + 0x1cu), self + 0x54u);
            callVoid(0x030b0f34u, fmtStr, guestPtr(0x100b92d4u), readPtr(self + 0x54u));
        }

        *(actorRef + 0x00u) = 0u;
        writeU32(actorRef + 0x04u, 0u);
        *(actorRef + 0x08u) = 0u;

        resolveActorLink(link, actorRef, 0x100b92a8u);

        u8* targetPos = callPtr(0x030e3a9cu, actorRef);
        callVoid(0x03c6fe5cu, targetPos, self + 0x10u);
        callVoid(0x031f9d70u, actorRef, 2u);
        return;
    }

    botw::GuestLocal<std::array<u8, 0x60>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* hitVec = buf + 0x00u;
    u8* rotMat = buf + 0x10u;
    u8* rotVec = buf + 0x20u;
    u8* tmpPos = buf + 0x30u;

    callVoid(0x031380f0u, rotMat, hitInfo);
    copyVec3(hitVec, hitInfo + 0x38u);
    callVoid(0x0243f28cu, tmpPos, self + 0x40u, rotMat, hitVec);
    callVoid(0x03c6fe5cu, tmpPos, self + 0x10u);

    copyVec3(hitVec, hitInfo + 0x38u);
    if (callU32(readU32(readPtr(self + 0x0cu) + 0x114u), self, hitVec) != 0u) {
        copyVec3(hitVec, hitInfo + 0x38u);
        const u32 vfn = readU32(readPtr(self + 0x0cu) + 0x11cu);
        callVoid(0x031380f0u, rotVec, hitInfo);
        callVoid(vfn, self, hitVec, readF32(rotVec + 0x04u));
    }
}

u32 tryStartRandomActionWithPos_027f1624(u8* self) {
    botw::GuestLocal<std::array<u8, 0x6b0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    bool canStart = true;
    writeSafeString(buf, 0x10138da8u);
    if (callU32(0x037b82e8u, self, buf) != 0u) {
        writeSafeString(buf, 0x10138da8u);
        if (callU32(0x037b82e8u, self, buf) != 0u) {
            u8* action = callPtr(readU32(readPtr(self + 0x0cu) + 0xd4u), self);
            if (callU32(readU32(readPtr(action + 0x0cu) + 0x2cu), action) == 0u &&
                callU32(readU32(readPtr(action + 0x0cu) + 0x24u), action) == 0u) {
                canStart = false;
            }
        } else {
            canStart = false;
        }
    }

    if (!canStart) {
        return 0u;
    }

    callVoid(0x027f15c4u, self);
    callVoid(0x0378da14u, self + 0xfcu);

    const u32 randVal = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const f32 unitFloat = std::bit_cast<f32>((randVal >> 9) | 0x3f800000u);
    const f32 baseF = readGuestF32(0x10138d9cu);
    const f32 randTime =
        std::fmaf(unitFloat - baseF, readGuestF32(0x10138da0u), readGuestF32(0x10138da4u));
    const f32 defaultF = readGuestF32(0x10138d78u);

    writeF32(self + 0xb0u, defaultF);
    writeF32(self + 0xacu, randTime);
    writeF32(self + 0xa8u, randTime);

    u8* aiParamMgr = readPtr(readPtr(readPtr(self) + 0x39cu) + 0x78u);
    u8* arrPtr = readPtr(aiParamMgr + 0x244u);
    if (readU32(aiParamMgr + 0x240u) > 0x2au) {
        arrPtr += 0x2au * 4u;
    }
    u8* entry = readPtr(arrPtr);
    if (entry == nullptr) {
        writeF32(self + 0xccu, baseF);
        writeF32(self + 0xd0u, baseF);
        writeF32(self + 0xd4u, readGuestF32(0x10138d58u));
    } else {
        const f32 entryTime = readF32(entry + 0x4cu);
        writeF32(self + 0xd4u, defaultF);
        writeF32(self + 0xccu, entryTime);
        writeF32(self + 0xd0u, entryTime);
    }

    *(self + 0x10au) = *readPtr(self + 0x5cu);
    *(self + 0x1c0u) = *readPtr(self + 0x50u);
    callVoid(0x027f0e6cu, self, 0u, 0u, 0u);

    u8* actor = readPtr(self);
    u8* subObj = readPtr(actor + 0x3a0u);
    if (subObj != nullptr) {
        if (callU32(readU32(readPtr(actor + 0xe8u) + 0x41cu), actor) != 0u) {
            writeU32(buf + 0x14u, 0x28u);
            callVoid(0x034c0df0u, subObj, buf + 0x14u);
        }
        actor = readPtr(self);
    }

    copyActorPos(buf + 0x08u, actor);
    callVoid(0x0420cbd8u, buf + 0x18u, 0x20u, 0x34u, 0x027f94bcu);
    writeU32(buf + 0x18u + 0x680u, 0u);
    writeSafeString(buf, 0x10138dbcu);
    callVoid(0x030ec7dcu, buf + 0x18u, buf + 0x08u, buf, 0xffffffffu);
    writeSafeString(buf, 0x10138db0u);
    callVoid(0x030ec7dcu, buf + 0x18u, buf + 0x08u, buf, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x10138da8u), buf + 0x18u);
    callVoid(0x0420cd64u, buf + 0x18u, 0x20u, 0x34u, 0x027f9558u, 0u, 0u);
    return 1u;
}

u8 raycastActorTarget_02618920(u8* self, u8* targetPos) {
    u8* actor = readPtr(self);
    if (readGuestU32(0x10485ce0u) == 0u) {
        writeGuestU32(0x10485ce0u, 1u);
        writeGuestU32(0x10485ce4u, 0x100f7a74u);
    }
    if (actor == nullptr ||
        callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, guestPtr(0x10485ce4u)) == 0u) {
        return 0u;
    }

    u8* link = callPtr(0x0294e3b8u, actor);
    if (link == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0xa0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* srcPos = buf + 0x00u;
    u8* actorRef = buf + 0x10u;
    u8* queryType = buf + 0x1cu;
    u8* layerVal = buf + 0x20u;
    u8* dstPos = buf + 0x38u;
    u8* rayCtx = buf + 0x44u;

    writeU32(srcPos + 0x00u, readU32(actor + 0x204u));
    writeF32(srcPos + 0x04u, readF32(actor + 0x214u) + readGuestF32(0x100f7a84u));
    writeU32(srcPos + 0x08u, readU32(actor + 0x224u));
    copyVec3(dstPos, targetPos);
    writeU32(queryType, 0x0fu);

    const u32 arg = callU32(0x02b6768cu, actor, 0u);
    callVoid(0x034cc1f8u, rayCtx, arg, queryType);

    *(actorRef + 0x00u) = 0u;
    writeU32(actorRef + 0x04u, 0u);
    *(actorRef + 0x08u) = 0u;

    resolveActorLink(link, actorRef, 0x100f7a54u);

    u8* physBody = callPtr(0x02b74860u, link, 0u);
    if (physBody != nullptr) {
        callVoid(0x034c9f0cu, rayCtx, physBody);
    }

    constexpr std::array<u32, 6> kLayerIds = {8u, 10u, 2u, 9u, 0u, 12u};
    for (size_t i = 0; i < kLayerIds.size(); ++i) {
        writeU32(layerVal + i * 4u, kLayerIds[i]);
        callVoid(0x034c9b4cu, rayCtx, layerVal + i * 4u);
    }

    callVoid(0x034c9df4u, rayCtx, srcPos, dstPos);
    writeU32(rayCtx + 0x54u, 0u);
    const u32 blocked = callU32(0x034cc2ccu, rayCtx, 0u);
    callVoid(0x031f9d70u, actorRef, 2u);
    callVoid(0x034cc278u, rayCtx, 2u);
    return static_cast<u8>((blocked ^ 1u) & 0xffu);
}

void updateAttackMotionParams_024aa78c(u8* self) {
    if (callPtr(readU32(readPtr(self + 0xe8u) + 0x4a4u), self) == nullptr) {
        return;
    }

    if (*(self + 0x8a0u) != 0u) {
        const s32 mode = static_cast<s32>(readU32(self + 0x874u));
        if (mode == 0 || mode == 2) {
            *(self + 0x950u) = 1u;
            writeU32(self + 0x93cu, readU32(self + 0x878u));
            writeU32(self + 0x948u, readU32(self + 0x880u));
            writeU32(self + 0x94cu, readU32(self + 0x87cu));
            writeU32(self + 0x940u, readU32(self + 0x884u));
            writeU32(self + 0x954u, readU32(self + 0x88cu));
            writeU32(self + 0x958u, readU32(self + 0x890u));
            *(self + 0x944u) = *(self + 0x888u);
            *(self + 0x951u) = (readU32(self + 0x874u) == 2u) ? 1u : 0u;
            writeU32(self + 0x95cu, readU32(self + 0x898u));
            if (*(self + 0x89cu) == 0u) {
                u8* actor = callPtr(readU32(readPtr(self + 0xe8u) + 0x4a4u), self);
                callVoid(0x02c19d74u, readPtr(self + 0x99cu), self,
                         readPtr(readPtr(actor + 0x3a0u) + 0xdcu));
            }
        } else {
            if (callU32(readU32(readPtr(self + 0xe8u) + 0x5c4u), self) != 0u) {
                *(self + 0x950u) = 0u;
                *(self + 0x944u) = 0u;
                writeU32(self + 0x940u, 0xffffffffu);
                writeU32(self + 0x93cu, 0u);
                writeF32(self + 0x948u, readGuestF32(0x100c4f94u));
                *(self + 0x951u) = 0u;
                writeU32(self + 0x954u, 1u);
                writeU32(self + 0x958u, 1u);
                writeU32(self + 0x95cu, 1u);
                u8* actor = callPtr(readU32(readPtr(self + 0xe8u) + 0x4a4u), self);
                callVoid(0x02c1a140u, readPtr(self + 0x99cu),
                         readPtr(readPtr(actor + 0x3a0u) + 0xdcu));
            }
        }
        *(self + 0x8a0u) = 0u;
    }

    if (*(self + 0x950u) == 0u) {
        callVoid(0x024a58c4u, self);
        u16 flags = readU16(self + 0xa14u);
        if ((flags & 8u) != 0u) {
            flags |= 0x400u;
        }
        writeU16(self + 0xa14u, static_cast<u16>(flags & 0xfff7u));
        return;
    }

    u32 mask = readU32(self + 0x93cu);
    if (callU32(0x024a08a8u, self) != 0u) {
        mask |= 0x00120000u;
    }

    const u32 callParam5 =
        (readU32(self + 0x768u) == 9u) ? readU32(self + 0x79cu) : readU32(self + 0x884u);
    const u32 rawVal = callU32(0x0249f908u, self, 0u);
    const f32 argF1 = ppcS32BiasToF32(rawVal, 0x100c4fe0u) * readF32(self + 0x94cu);
    const f32 argF2 = readF32(self + 0x948u) * readF32(self + 0x274u);

    callVoid(0x024a48e8u, self, mask, callParam5, self + 0x944u, readU32(self + 0x954u),
             readU32(self + 0x958u), argF1, argF2);
    writeU16(self + 0xa14u, static_cast<u16>(readU16(self + 0xa14u) | 8u));
}

void spawnEffectAtLinkedTarget_022002a4(u8* self, u8* outTransform) {
    botw::GuestLocal<std::array<u8, 0x1c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* actorRef = buf + 0x00u;
    u8* vecBuf = buf + 0x0cu;

    const u32 scaleVal = readU32(readPtr(self + 0x24u));
    writeU32(vecBuf + 0x00u, scaleVal);
    writeU32(vecBuf + 0x04u, scaleVal);
    writeU32(vecBuf + 0x08u, scaleVal);

    u8* link = callPtr(readU32(readPtr(self + 0x0cu) + 0x104u), self);
    if (callU32(0x0378da88u, link) == 0u) {
        return;
    }

    *(actorRef + 0x00u) = 0u;
    writeU32(actorRef + 0x04u, 0u);
    *(actorRef + 0x08u) = 0u;

    resolveActorLink(link, actorRef, 0x100516a8u);

    callVoid(0x02006918u, actorRef, *readPtr(self + 0x2cu), readPtr(self));
    const u32 p1 = callU32(0x02200234u, self);
    callVoid(0x02006a00u, actorRef, p1, readPtr(self));
    const u32 p2 = callU32(0x02200264u, self);
    callVoid(0x02006a40u, actorRef, p2, readPtr(self));
    s32 frames = static_cast<s32>(callU32(0x02b71800u, readPtr(self)));
    if (frames < 1) {
        frames = 1;
    }

    const f32 scaledF =
        readF32(readPtr(self + 0x28u)) * ppcS32BiasToF32(static_cast<u32>(frames), 0x10051760u);
    const s32 delta = ppcFctiwz(scaledF);
    const u32 baseTime = static_cast<u32>(static_cast<s32>(readU32(readPtr(self + 0x10u))) + delta);

    callVoid(0x020069c0u, actorRef, baseTime, readPtr(self));
    callVoid(0x02006a80u, actorRef, readU32(readPtr(self + 0x1cu)), readPtr(self));
    callVoid(0x02006b18u, actorRef, self + 0x38u, readPtr(self));
    callVoid(0x02006c50u, actorRef, readU32(readPtr(self + 0x20u)), readPtr(self));
    const u32 tailParam = callU32(0x02c1aa44u, self + 0x40u);
    callVoid(0x02006c90u, actorRef, tailParam, readPtr(self));

    if (callU32(0x030e0f04u, actorRef) != 0u) {
        callVoid(0x030e0e24u, actorRef, outTransform, 0u, 0u, vecBuf, 0u, 0u, 0xffffffffu);
    }
    callVoid(0x031f9d70u, actorRef, 2u);
}

void emitLinkedActorEvent_024ccb30(u8* self) {
    u8* actor = readPtr(self);
    if (readU32(readPtr(actor + 0x390u) + 0xacu) == 5u ||
        callU32(0x0378da88u, actor + 0x4b4u) == 0u) {
        callVoid(0x028a4decu, self);
        return;
    }

    callVoid(0x024cc9e0u, self);
    actor = readPtr(self);
    writeU32(actor + 0x364u, readU32(actor + 0x364u) | 0x4000u);

    botw::GuestLocal<std::array<u8, 0x6b0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* keyStr = buf + 0x00u;
    u8* valStr = buf + 0x08u;
    u8* subStr = buf + 0x10u;
    u8* subKey = buf + 0x18u;
    u8* paramBuf = buf + 0x20u;

    callVoid(0x0420cbd8u, paramBuf, 0x20u, 0x34u, 0x024cdb04u);
    writeU32(paramBuf + 0x680u, 0u);

    writeSafeString(keyStr, 0x100c91dcu);
    callVoid(0x030ec8d0u, paramBuf, readPtr(self) + 0x4b4u, keyStr, 0xffffffffu);

    u8* targetActor = callPtr(0x0378de50u, readPtr(self) + 0x4b4u, 0u, 0u);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x100c90fcu);
    }

    bool validTarget = false;
    if (targetActor != nullptr && callU32(readU32(readPtr(targetActor + 0xe8u) + 0x0cu),
                                          targetActor, guestPtr(0x10485cdcu)) != 0u) {
        validTarget = true;
    }

    if (validTarget && static_cast<s32>(readU32(readPtr(self + 0xa0u))) >= 0) {
        u8* nameStr = callPtr(0x033943e4u, targetActor);
        writeSafeString(subStr, 0x100c9220u);
        callVoid(readU32(readPtr(nameStr + 0x04u) + 0x1cu), nameStr);
        callVoid(0x030ec604u, paramBuf, readPtr(nameStr), subStr, 0u, 0xffffffffu);
    } else {
        writeSafeString(valStr, 0x100c91d4u);
        writeSafeString(subKey, 0x100c9220u);
        callVoid(readGuestU32(kSafeStringVtable + 0x1cu), valStr);
        callVoid(0x030ec604u, paramBuf, readPtr(valStr), subKey, 0u, 0xffffffffu);
    }

    writeSafeString(keyStr, 0x100c91f4u);
    callVoid(0x030ec860u, paramBuf, 0u, keyStr, 0xffffffffu);

    writeSafeString(keyStr, 0x100c9208u);
    callVoid(0x030ec7dcu, paramBuf, guestPtr(0x10549dd0u), keyStr, 0xffffffffu);

    writeSafeString(keyStr, 0x100c91e8u);
    callVoid(0x030ec7dcu, paramBuf, guestPtr(0x10549dd0u), keyStr, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x100c9214u), paramBuf);
    callVoid(0x0420cd64u, paramBuf, 0x20u, 0x34u, 0x024cdba0u, 0u, 0u);
}

} // namespace uking

BOTW_EXPORT(0x02ae803c, &uking::pollChannelEvent_02ae803c);
BOTW_EXPORT(0x02450c98, &uking::updateTargetHitOrLookAt_02450c98);
BOTW_EXPORT(0x027f1624, &uking::tryStartRandomActionWithPos_027f1624);
BOTW_EXPORT(0x02618920, &uking::raycastActorTarget_02618920);
BOTW_EXPORT(0x024aa78c, &uking::updateAttackMotionParams_024aa78c);
BOTW_EXPORT(0x022002a4, &uking::spawnEffectAtLinkedTarget_022002a4);
BOTW_EXPORT(0x024ccb30, &uking::emitLinkedActorEvent_024ccb30);
