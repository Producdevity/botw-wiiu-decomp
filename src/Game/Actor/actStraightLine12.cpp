#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>

namespace {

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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
    return *reinterpret_cast<const gptr<u8>*>(ptr);
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<be<u32>*>(ptr) = val; }

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<be<f32>*>(ptr) = val; }

[[maybe_unused]] inline void writePtr(u8* ptr, u8* val) { *reinterpret_cast<gptr<u8>*>(ptr) = val; }

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr, cstrAddr);
    writeU32(ptr + 4u, kSafeStringVtable);
}

[[maybe_unused]] inline s32 ppcFloatToS32(f32 val) {
    if (std::isnan(val) || val <= -2147483648.0f) {
        return std::numeric_limits<s32>::min();
    }
    if (val >= 2147483648.0f) {
        return std::numeric_limits<s32>::max();
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline f32 ppcS32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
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

[[maybe_unused]] inline u32 pickRandomInRange(u32 minVal, u32 maxVal) {
    if (minVal == maxVal) {
        return minVal;
    }
    const u32 randVal = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const u32 range = maxVal - minVal;
    return static_cast<u32>((static_cast<u64>(randVal) * static_cast<u64>(range)) >> 32) + minVal;
}

[[maybe_unused]] inline bool isActorKindOf(u8* actor, u32 guardAddr, u32 typeAddr, u32 rttiAddr,
                                           u32 vtableFieldOffset) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(typeAddr, rttiAddr);
    }
    return actor != nullptr && callU32(readU32(readPtr(actor + vtableFieldOffset) + 0x0cu), actor,
                                       guestPtr(typeAddr)) != 0u;
}

[[maybe_unused]] inline void initEffectSpawnDesc(u8* desc, u8* self) {
    std::fill_n(desc, 0x30u, u8{0});
    writeU32(desc + 0x00u, 0xffffffffu);
    writeU32(desc + 0x04u, 0xffffffffu);
    *(desc + 0x17u) = 1u;
    *(desc + 0x18u) = 1u;
    *(desc + 0x19u) = 1u;
    callVoid(0x02b6ccecu, desc, self);
}

[[maybe_unused]] inline void emitTargetOffsetLog(u8* self, u32 queryKeyAddr, u32 rttiAddr,
                                                 u32 ctorDbgAddr, u32 dtorDbgAddr, u32 fieldKeyAddr,
                                                 u32 successTagAddr, u32 failTagAddr) {
    botw::GuestLocal<std::array<u8, 0x6a8>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeSafeString(buf + 0x00u, queryKeyAddr);
    if (callU32(0x037b82e8u, self, buf + 0x00u) != 0u) {
        u8* target = readPtr(readPtr(self + 0x20u));
        if (readGuestU32(0x10486fbcu) == 0u) {
            writeGuestU32(0x10486fbcu, 1u);
            writeGuestU32(0x1048712cu, rttiAddr);
        }
        if (target == nullptr ||
            callU32(readU32(readPtr(target) + 0x0cu), target, guestPtr(0x1048712cu)) == 0u) {
            target = nullptr;
        }
        if (target != nullptr) {
            callVoid(0x0420cbd8u, buf + 0x1cu, 0x20u, 0x34u, ctorDbgAddr);
            writeU32(buf + 0x69cu, 0u);
            writeU32(buf + 0x10u, readGuestU32(0x10549dd0u));
            writeU32(buf + 0x14u, readGuestU32(0x10549dd4u));
            writeU32(buf + 0x18u, readGuestU32(0x10549dd8u));

            const u32 offsetInfo = callU32(0x02b482e0u, target, readPtr(self));
            callVoid(0x02b48f70u, target, buf + 0x10u, offsetInfo);

            writeSafeString(buf + 0x08u, fieldKeyAddr);
            callVoid(0x030ec7dcu, buf + 0x1cu, buf + 0x10u, buf + 0x08u, 0xffffffffu);
            callVoid(0x037b8284u, self, guestPtr(successTagAddr), buf + 0x1cu);
            callVoid(0x0420cd64u, buf + 0x1cu, 0x20u, 0x34u, dtorDbgAddr, 0u, 0u);
            return;
        }
    }

    callVoid(0x037b8284u, self, guestPtr(failTagAddr), 0u);
}

} // namespace

namespace uking {

u8* createNamedActor_027250e4(u8* self) {
    botw::GuestLocal<std::array<u8, 0xe0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeU32(buf + 0x14u, 0u);
    writeU32(buf + 0xdcu, 0x1011dd18u);
    callVoid(0x031f9818u, buf + 0x18u);

    writeU32(buf + 0x08u, readU32(readPtr(self + 0x28u)));
    writeSafeString(buf + 0x00u, 0x1011df24u);
    callVoid(0x031f9870u, buf + 0x18u, buf + 0x08u, buf + 0x00u, 4u, 0u);

    writeU32(buf + 0x0cu, readU32(readPtr(self + 0x24u)));
    writeSafeString(buf + 0x00u, 0x1011df30u);
    callVoid(0x031f9870u, buf + 0x18u, buf + 0x0cu, buf + 0x00u, 4u, 0u);

    writeU32(buf + 0x10u, readU32(readPtr(self + 0x2cu)));
    writeSafeString(buf + 0x00u, 0x1011df48u);
    callVoid(0x031f9870u, buf + 0x18u, buf + 0x10u, buf + 0x00u, 4u, 0u);

    writeSafeString(buf + 0x00u, 0x1011df3cu);
    callVoid(0x031f9870u, buf + 0x18u, readPtr(self + 0x4cu), buf + 0x00u, 0xcu, 4u);

    callVoid(readU32(readPtr(self + 0x40u) + 0x1cu), self + 0x3cu);
    u8* actor = callPtr(0x037b5cb8u, readGuestPtr(0x1047c2b8u), readPtr(self + 0x3cu),
                        readPtr(readGuestPtr(0x10463f6cu) + 0x10u), buf + 0x14u, 1u, 0u);

    if (!isActorKindOf(actor, 0x10485cd8u, 0x10485cdcu, 0x1011dd08u, 0xe8u)) {
        return nullptr;
    }
    return actor;
}

u32 updateLineOfSightRay_0260f124(u8* self) {
    callVoid(0x037924b4u, self + 0xd8u);
    if (readF32(self + 0xd8u) > readGuestF32(0x100f6874u)) {
        return 0u;
    }

    u8* ray = readPtr(self + 0x12cu);
    if (ray == nullptr) {
        botw::GuestLocal<std::array<u8, 0x3c>> localBuf;
        u8* buf = localBuf.ptr()->data();

        writeU32(buf + 0x18u, 0xfu);
        u8* actor = readPtr(self);
        u8* mgr = readPtr(readPtr(actor + 0x3a0u) + 0xd8u);
        ray = callPtr(0x034cc2f8u, mgr, buf + 0x18u);
        writePtr(self + 0x12cu, ray);
        if (ray == nullptr) {
            callVoid(0x0260dfe8u, self);
            return 0u;
        }

        actor = readPtr(self);
        writeU32(buf + 0x00u, readU32(actor + 0x204u));
        writeU32(buf + 0x04u, readU32(actor + 0x214u));
        writeU32(buf + 0x08u, readU32(actor + 0x224u));

        static constexpr std::array<u32, 5> kRayLayers = {0u, 2u, 8u, 9u, 10u};
        for (std::size_t i = 0; i < kRayLayers.size(); ++i) {
            u8* layerSlot = buf + 0x1cu + static_cast<u32>(i) * 4u;
            writeU32(layerSlot, kRayLayers[i]);
            callVoid(0x034c9b4cu, readPtr(self + 0x12cu), layerSlot);
        }

        actor = readPtr(self);
        writeU32(buf + 0x30u, readU32(actor + 0x200u));
        writeU32(buf + 0x34u, readU32(actor + 0x210u));
        writeU32(buf + 0x38u, readU32(actor + 0x220u));
        callVoid(0x034c9e7cu, static_cast<f64>(readGuestF32(0x100f6934u)), readPtr(self + 0x12cu),
                 buf + 0x00u, buf + 0x30u);
        callVoid(0x034cc330u, readPtr(self + 0x12cu), 0u);
        return 0u;
    }

    if (readU32(ray + 0x50u) == 1u) {
        const u8 hitFlag = *(ray + 0x20u);
        callVoid(0x034cc350u, ray);
        writePtr(self + 0x12cu, nullptr);
        callVoid(0x0260dfe8u, self);
        return static_cast<u32>(hitFlag ^ 1u);
    }

    return 0u;
}

void enterRandomTimerAction_025df308(u8* self) {
    writeF32(self + 0x44u, ppcS32BiasToF32(readU32(readPtr(self + 0x28u)), 0x100f0670u));

    const u32 minVal = readU32(readPtr(self + 0x2cu));
    const u32 maxVal = readU32(readPtr(self + 0x30u));
    const u32 randVal = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const u32 chosen =
        static_cast<u32>((static_cast<u64>(randVal) * static_cast<u64>(maxVal - minVal)) >> 32) +
        minVal;
    writeF32(self + 0x48u, ppcS32BiasToF32(chosen, 0x100f0670u));

    botw::GuestLocal<std::array<u8, 0x690>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x08u, 0x20u, 0x34u, 0x025e0eecu);
    writeU32(buf + 0x688u, 0u);

    writeSafeString(buf + 0x00u, 0x100f0680u);
    u8* subObj = callPtr(0x0294e940u, readPtr(self));
    callVoid(0x030ec7dcu, buf + 0x08u, subObj, buf + 0x00u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x100f0678u), buf + 0x08u);

    u8* handle = callPtr(0x0294bf4cu, readPtr(self));
    if (callU32(0x03396390u, handle) != 0u) {
        u8* actor = readPtr(self);
        if (isActorKindOf(actor, 0x104867bcu, 0x104867b8u, 0x100f0658u, 0xe8u)) {
            writeU32(actor + 0xa0cu, readU32(actor + 0xa0cu) | 2u);
        }
    }

    callVoid(0x0420cd64u, buf + 0x08u, 0x20u, 0x34u, 0x025e0f88u, 0u, 0u);
}

void logMountedActorFields_0252680c(u8* self, u8* tagStr) {
    u8* actor = readPtr(self);
    if (!isActorKindOf(actor, 0x10486440u, 0x104864a4u, 0x100d6b40u, 0xe8u)) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x6a8>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x20u, 0x20u, 0x34u, 0x0252b820u);
    writeU32(buf + 0x6a0u, 0u);

    u8* strObj = callPtr(readU32(readPtr(actor + 0xe8u) + 0x524u), actor);
    writeSafeString(buf + 0x00u, 0x100d6bb8u);
    callVoid(readU32(readPtr(strObj + 0x04u) + 0x1cu), strObj);
    callVoid(0x030ec604u, buf + 0x20u, readPtr(strObj), buf + 0x00u, 0u, 0xffffffffu);

    callVoid(readU32(readPtr(actor + 0xe8u) + 0x52cu), actor, buf + 0x08u);
    writeSafeString(buf + 0x00u, 0x100d6bacu);
    callVoid(0x030ec7dcu, buf + 0x20u, buf + 0x08u, buf + 0x00u, 0xffffffffu);

    callVoid(readU32(readPtr(actor + 0xe8u) + 0x534u), actor, buf + 0x14u);
    writeSafeString(buf + 0x00u, 0x100d6ba0u);
    callVoid(0x030ec7dcu, buf + 0x20u, buf + 0x14u, buf + 0x00u, 0xffffffffu);

    callVoid(readU32(readPtr(tagStr + 0x04u) + 0x1cu), tagStr);
    callVoid(0x037b8284u, self, readPtr(tagStr), buf + 0x20u);
    callVoid(0x0420cd64u, buf + 0x20u, 0x20u, 0x34u, 0x0252b8bcu, 0u, 0u);
}

void initActorPoseOffsets_024c46a0(u8* self, u8* actor) {
    if ((readU32(self + 0xe4u) & 1u) == 1u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x64>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeSafeString(buf + 0x0cu, 0x100c7ff4u);
    writeSafeString(buf + 0x14u, 0x100c7fe4u);
    u8* hitA = callPtr(0x0339a630u, actor, buf + 0x0cu, buf + 0x14u, 0u);
    if (hitA != nullptr) {
        *(buf + 0x28u) = 0u;
        writeU32(buf + 0x2cu, 0u);
        *(buf + 0x30u) = 0u;
        callVoid(0x03138570u, hitA, buf + 0x28u);
        callVoid(0x030e005cu, buf + 0x28u, self + 0x04u);
        callVoid(0x031f9d70u, buf + 0x28u, 2u);
    }

    writeSafeString(buf + 0x14u, 0x100c7ff4u);
    writeSafeString(buf + 0x0cu, 0x100c7fecu);
    u8* hitB = callPtr(0x0339a630u, actor, buf + 0x14u, buf + 0x0cu, 0u);
    if (hitB != nullptr) {
        *(buf + 0x1cu) = 0u;
        writeU32(buf + 0x20u, 0u);
        *(buf + 0x24u) = 0u;
        callVoid(0x03138570u, hitB, buf + 0x1cu);
        if (callU32(0x030e005cu, buf + 0x1cu, self + 0x10u) != 0u) {
            writeU32(buf + 0x00u, readU32(actor + 0x204u));
            writeU32(buf + 0x04u, readU32(actor + 0x214u));
            writeU32(buf + 0x08u, readU32(actor + 0x224u));
            u8* mtxPtr = callPtr(0x030e3a9cu, buf + 0x1cu);
            callVoid(0x03c6ff74u, mtxPtr, buf + 0x34u);
            callVoid(0x03c6fdb4u, buf + 0x34u, buf + 0x00u, buf + 0x00u);
            writeU32(self + 0xa4u, readU32(buf + 0x00u));
            writeU32(self + 0xacu, readU32(buf + 0x08u));
            writeU32(self + 0xa8u, readGuestU32(0x100c7fe0u));
            writeU32(self + 0xd4u, readU32(buf + 0x04u));
        }
        callVoid(0x031f9d70u, buf + 0x1cu, 2u);
    }

    const u32 posX = readU32(actor + 0x204u);
    const f32 posY = readF32(actor + 0x214u);
    const u32 posZ = readU32(actor + 0x224u);
    writeU32(self + 0xbcu, posX);
    writeF32(self + 0xc0u, posY);
    writeU32(self + 0xb0u, posX);
    writeF32(self + 0xb4u, posY - readF32(self + 0xd4u));
    writeU32(self + 0xb8u, posZ);
    writeU32(self + 0xc4u, posZ);

    callVoid(0x024c4674u, self);
    writeU32(self + 0xe4u, readU32(self + 0xe4u) | 1u);
}

void enterTimerWithTargetOffset_025f5190(u8* self) {
    u8* actor = readPtr(self);
    if (isActorKindOf(actor, 0x104867bcu, 0x104867b8u, 0x100f2810u, 0xe8u)) {
        const u32 rawVal =
            callU32(0x02001e54u, static_cast<f64>(readF32(readPtr(self + 0x24u))), actor + 0xa84u);
        const f32 timerVal = ppcS32BiasToF32(rawVal, 0x100f2820u);
        writeF32(actor + 0x9f4u, timerVal);
        writeF32(actor + 0x9f8u, timerVal);
        writeU32(actor + 0x9fcu, readGuestU32(0x100f2828u));
    }

    botw::GuestLocal<std::array<u8, 0x6b0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* vec = readPtr(self + 0x28u);
    writeU32(buf + 0x08u, readU32(vec + 0x00u));
    writeF32(buf + 0x0cu, readF32(vec + 0x04u) + readGuestF32(0x100f282cu));
    writeU32(buf + 0x10u, readU32(vec + 0x08u));

    callVoid(0x0420cbd8u, buf + 0x20u, 0x20u, 0x34u, 0x025f55e0u);
    writeU32(buf + 0x6a0u, 0u);

    writeSafeString(buf + 0x00u, 0x100f2844u);
    callVoid(0x030ec7dcu, buf + 0x20u, buf + 0x08u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x100f2838u);
    u8* target = callPtr(0x0294bf4cu, readPtr(self));
    callVoid(0x030ec8d0u, buf + 0x20u, target, buf + 0x00u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x100f2830u), buf + 0x20u);
    callVoid(0x0420cd64u, buf + 0x20u, 0x20u, 0x34u, 0x025f567cu, 0u, 0u);
}

void logMountedActorBasic_026dab10(u8* self) {
    botw::GuestLocal<std::array<u8, 0x6b0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeSafeString(buf + 0x08u, 0x10263a00u);

    u8* actor = readPtr(self);
    if (isActorKindOf(actor, 0x10486328u, 0x1048632cu, 0x101151bcu, 0xe8u)) {
        u8* namePtr = callPtr(0x0328ab40u, actor);
        callVoid(0x030b0cb8u, buf + 0x08u, namePtr);
        callVoid(0x0328ae98u, actor, buf + 0x10u);
        callVoid(0x0328b1d4u, actor, buf + 0x1cu);
    }

    callVoid(0x0420cbd8u, buf + 0x28u, 0x20u, 0x34u, 0x026db6f0u);
    writeU32(buf + 0x6a8u, 0u);

    writeSafeString(buf + 0x00u, 0x1011527cu);
    callVoid(readU32(readPtr(buf + 0x0cu) + 0x1cu), buf + 0x08u);
    callVoid(0x030ec604u, buf + 0x28u, readPtr(buf + 0x08u), buf + 0x00u, 0u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10115270u);
    callVoid(0x030ec7dcu, buf + 0x28u, buf + 0x10u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10115288u);
    callVoid(0x030ec7dcu, buf + 0x28u, buf + 0x1cu, buf + 0x00u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x10115268u), buf + 0x28u);
    callVoid(0x0420cd64u, buf + 0x28u, 0x20u, 0x34u, 0x026db78cu, 0u, 0u);
}

void resetActorSubStates_025b1c10(u8* self) {
    *(self + 0x27cu) = *(self + 0x27cu) & 0xfcu;
    *readPtr(self) = 0u;

    if (callU32(0x030ea310u, readPtr(self + 0x04u)) == 0u) {
        u8* entryPtr = readPtr(self + 0x248u);
        if (entryPtr != nullptr) {
            u8* inner = readPtr(entryPtr);
            if (inner != nullptr && readU32(self + 0x23cu) == readU32(inner + 0x00u) &&
                readU32(self + 0x240u) == readU32(inner + 0x04u)) {
                callVoid(0x02b38984u, self + 0xc8u, self + 0x23cu, 1u);
            }
        }
        if (((*(self + 0x27cu) >> 2) & 1u) != 0u) {
            u8* owner = readPtr(self + 0x04u);
            callVoid(readU32(readPtr(self + 0x28u) + 0x1cu), self + 0x24u);
            callVoid(0x029592fcu, readPtr(owner), self + 0x194u, readU32(self + 0x24u));
        }
    }

    callVoid(0x025b05e4u, self);
    callVoid(0x0378da14u, self + 0x24cu);
    writeU32(self + 0x244u, 0u);
    writePtr(self + 0x248u, nullptr);
    writeU32(self + 0x240u, 0xffffffffu);
    writeU32(self + 0x23cu, 0xffffffffu);
    callVoid(0x0378da14u, self + 0x258u);

    static constexpr std::array<u32, 5> kSubStateOffsets = {
        0x1b4u, 0xe8u, 0x60u, 0x13cu, 0x208u,
    };
    for (u32 offset : kSubStateOffsets) {
        *(self + offset + 0x1cu) = 0u;
        callVoid(0x0378da14u, self + offset);
        callVoid(readU32(readPtr(self + offset + 0x20u) + 0x1cu), self + offset);
    }
}

u32 tryStartTaggedAction_027f43a0(u8* self) {
    botw::GuestLocal<std::array<u8, 0x6a8>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeSafeString(buf + 0x00u, 0x10138eacu);
    const u32 result = callU32(0x037b82e8u, self, buf + 0x00u);

    bool blocked = true;
    u8* subA = callPtr(readU32(readPtr(self + 0x0cu) + 0xd4u), self);
    if (callU32(readU32(readPtr(subA + 0x0cu) + 0x34u), subA) == 0u) {
        u8* subB = callPtr(readU32(readPtr(self + 0x0cu) + 0xd4u), self);
        if (callU32(readU32(readPtr(subB + 0x0cu) + 0x2cu), subB) == 0u &&
            callU32(readU32(readPtr(subB + 0x0cu) + 0x24u), subB) == 0u) {
            blocked = false;
        }
    }

    if (result == 0u || blocked) {
        *(self + 0x115u) = static_cast<u8>(result);
        callVoid(0x027f15c4u, self);
        writeF32(self + 0x9cu, readF32(self + 0x9cu) + readF32(readPtr(self + 0x2cu)));
        callVoid(0x027f0e6cu, self, 0u, 0u, 1u);

        callVoid(0x0420cbd8u, buf + 0x10u, 0x20u, 0x34u, 0x027f94bcu);
        writeU32(buf + 0x6a0u, 0u);
        writeSafeString(buf + 0x08u, 0x10138ea0u);
        callVoid(0x030ec7dcu, buf + 0x10u, self + 0x74u, buf + 0x08u, 0xffffffffu);
        callVoid(0x037b8284u, self, guestPtr(0x10138eacu), buf + 0x10u);
        callVoid(0x0420cd64u, buf + 0x10u, 0x20u, 0x34u, 0x027f9558u, 0u, 0u);
        return 1u;
    }

    return 0u;
}

void finishSpecialAttackHit_0202cf7c(u8* self) {
    if (static_cast<s32>(callU32(0x02af92f4u, self + 0x998u)) == -1) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x70>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* effectDesc = buf + 0x00u;
    u8* matMask = buf + 0x30u;
    u8* hitInfo = buf + 0x3cu;

    callVoid(0x02af92a0u, self + 0x998u);
    callVoid(0x0247c7bcu, self + 0x998u);
    callVoid(0x0333b900u, matMask, 0x13u);

    u8* actor = callPtr(0x033bccd8u, self + 0x930u, 1u);
    if (isActorKindOf(actor, 0x10486440u, 0x104864a4u, 0x100053ccu, 0xe8u)) {
        callVoid(0x0249e93cu, actor, matMask);
    }

    if (callU32(0x0247c810u, self + 0x998u, hitInfo) != 0u) {
        const u32 param = callU32(0x0247c98cu, self + 0x998u);
        callVoid(0x02aff52cu, self + 0xa00u, param, hitInfo);
    }

    initEffectSpawnDesc(effectDesc, self);
    *(effectDesc + 0x15u) = 0u;
    *(effectDesc + 0x16u) = 0u;
    writePtr(effectDesc + 0x28u, matMask);
    callVoid(0x02b6ee5cu, self, effectDesc, self + 0xbfcu);
    callVoid(0x0333bcecu, matMask, 2u);
}

void destroyMultiSubObject_02094f48(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x000u, 0x100138f4u);
    writeU32(self + 0x0e8u, 0x100139a4u);
    writeU32(self + 0x0ecu, 0x1001391cu);
    writeU32(self + 0x0f0u, 0x10013904u);

    u8* subA = readPtr(self + 0x1018u);
    if (subA != nullptr) {
        callVoid(readU32(readPtr(subA + 0x24u) + 0x0cu), subA, 3u);
        writePtr(self + 0x1018u, nullptr);
    }

    u8* subB = readPtr(self + 0x101cu);
    if (subB != nullptr) {
        callVoid(readU32(readPtr(subB) + 0x0cu), subB, 3u);
        writePtr(self + 0x101cu, nullptr);
    }

    for (s32 i = 14; i >= 0; --i) {
        callVoid(0x039883bcu, self + 0xd04u + static_cast<u32>(i) * 0x20u, 2u);
    }

    callVoid(0x030bb614u, self + 0xc68u, 2u);
    callVoid(0x02af3f8cu, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u32 getLinkedActorTagName_024a6fbc(u8* self, u8* outStr) {
    if (outStr == nullptr) {
        return 0u;
    }

    if (static_cast<s32>(readU32(self + 0x6a4u)) < 0) {
        callVoid(readU32(readPtr(outStr + 0x04u) + 0x14u), outStr, guestPtr(0x10549fecu));
        return 0u;
    }

    u8* actor = callPtr(readU32(readPtr(self + 0xe8u) + 0x4a4u), self);
    if (!isActorKindOf(actor, 0x10486320u, 0x10486324u, 0x100c4d58u, 0xe8u)) {
        callVoid(readU32(readPtr(outStr + 0x04u) + 0x14u), outStr, guestPtr(0x10549fecu));
        return 0u;
    }

    u8* tagName = callPtr(0x02d36ebcu, actor, readU32(self + 0x6a4u));
    callVoid(readU32(readPtr(outStr + 0x04u) + 0x14u), outStr, tagName);
    return (*readPtr(outStr) != *guestPtr(0x10263a00u)) ? 1u : 0u;
}

void emitTargetOffsetLogA_02810bf0(u8* self) {
    emitTargetOffsetLog(self, 0x1013c6ecu, 0x1013c658u, 0x028110f8u, 0x02811194u, 0x1013c6c8u,
                        0x1013c6d4u, 0x1013c6c0u);
}

void emitTargetOffsetLogB_02811bf4(u8* self) {
    emitTargetOffsetLog(self, 0x1013c974u, 0x1013c8e0u, 0x028120b8u, 0x02812154u, 0x1013c950u,
                        0x1013c95cu, 0x1013c948u);
}

u32 triggerTimedActionFlag_025354b8(u8* self) {
    if (readF32(self + 0x6cu) > readGuestF32(0x100d81c0u)) {
        return 0u;
    }

    if (callU32(readU32(readPtr(self + 0x0cu) + 0x124u), self) != 0u) {
        const u32 chosen = pickRandomInRange(readU32(self + 0x88u), readU32(self + 0x8cu));
        writeF32(self + 0x84u, ppcS32BiasToF32(chosen, 0x100d81c8u));

        u8* actor = readPtr(self);
        u8* sub = readPtr(actor + 0x3b0u);
        writeU32(sub + 0x10u, readU32(sub + 0x10u) | 0x40u);
        writeU32(actor + 0x364u, readU32(actor + 0x364u) | 0x2000u);
        writeU32(actor + 0x364u, readU32(actor + 0x364u) | 0x8000u);
    }

    u8* actor = readPtr(self);
    writeU32(actor + 0x364u, readU32(actor + 0x364u) | 0x08000000u);

    const f32 timerVal = ppcS32BiasToF32(readU32(readPtr(self + 0x3cu)), 0x100d81c8u);
    writeF32(self + 0x6cu, timerVal);
    writeF32(self + 0x70u, timerVal);
    writeU32(self + 0x74u, readGuestU32(0x100d81d0u));
    return 1u;
}

void emitSoundEffectParamsB_026ef69c(u8* self, u8* strObj) {
    botw::GuestLocal<std::array<u8, 0x690>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x08u, 0x20u, 0x34u, 0x026efb24u);
    writeU32(buf + 0x688u, 0u);

    writeSafeString(buf + 0x00u, 0x10118ba0u);
    callVoid(0x030ec7dcu, buf + 0x08u, strObj, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10118bc4u);
    callVoid(0x030ec7dcu, buf + 0x08u, strObj, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10118b8cu);
    callVoid(0x030ec75cu, buf + 0x08u, buf + 0x00u, 0xffffffffu,
             static_cast<f64>(readF32(readPtr(self + 0x2cu))));

    writeSafeString(buf + 0x00u, 0x10118bd4u);
    callVoid(0x030ec75cu, buf + 0x08u, buf + 0x00u, 0xffffffffu,
             static_cast<f64>(readF32(readPtr(self + 0x2cu))));

    writeSafeString(buf + 0x00u, 0x10118be0u);
    const u32 flagA = callU32(0x026ee78cu, self);
    callVoid(0x030ec860u, buf + 0x08u, flagA, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10118b94u);
    const u32 flagB = callU32(0x026ee78cu, self);
    callVoid(0x030ec860u, buf + 0x08u, flagB, buf + 0x00u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x10118bacu), buf + 0x08u);
    callVoid(0x0420cd64u, buf + 0x08u, 0x20u, 0x34u, 0x026efbc0u, 0u, 0u);
}

void initThreeActorBones_024758a4(u8* self, u8* prefixStr, u8* nameStrA, u8* nameStrB,
                                  u8* nameStrC) {
    const u32 flags = readU32(self + 0xea4u);
    if (((flags >> 15) & 1u) == 1u) {
        return;
    }

    writeU32(self + 0xea4u, flags | 0x8000u);

    botw::GuestLocal<std::array<u8, 0x348>> localBuf;
    u8* buf = localBuf.ptr()->data();

    struct BoneSlot {
        u32 localOffset;
        u8* nameStr;
        u32 memberOffset;
    };
    const std::array<BoneSlot, 3> slots = {{
        {0x000u, nameStrA, 0xee8u},
        {0x118u, nameStrB, 0x105cu},
        {0x230u, nameStrC, 0x11d0u},
    }};

    for (const auto& slot : slots) {
        callVoid(readU32(readPtr(prefixStr + 0x04u) + 0x1cu), prefixStr);
        const u32 prefixRaw = readU32(prefixStr);
        callVoid(readU32(readPtr(slot.nameStr + 0x04u) + 0x1cu), slot.nameStr);
        callVoid(0x031cf5fcu, buf + slot.localOffset, prefixRaw, readU32(slot.nameStr),
                 0x100bf6d4u);
        callVoid(0x02b272a0u, self + slot.memberOffset, self, buf + slot.localOffset);
        callVoid(0x02b27414u, self + slot.memberOffset);
    }

    for (s32 i = 2; i >= 0; --i) {
        callVoid(0x031cf8d0u, buf + slots[static_cast<std::size_t>(i)].localOffset, 2u);
    }
}

void buildAttackDamageParams_0252f078(u8* self, u8* param) {
    u8* actor = readPtr(self);
    auto readIndexedEntry = [&]() -> u8* {
        u8* node = readPtr(readPtr(actor + 0x39cu) + 0x78u);
        u8* arrayBase = readPtr(node + 0x244u);
        if (readU32(node + 0x240u) > 8u) {
            arrayBase += 0x20u;
        }
        return readPtr(arrayBase);
    };

    botw::GuestLocal<std::array<u8, 0x20>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* entryA = readIndexedEntry();
    const f32 scaledDmg =
        ppcS32BiasToF32(readU32(entryA + 0x2cu), 0x100d7228u) * readF32(readPtr(self + 0x28u));
    writeU32(buf + 0x18u, static_cast<u32>(ppcFloatToS32(scaledDmg)));
    writeSafeString(buf + 0x00u, 0x100d7358u);
    callVoid(0x031f9870u, param + 0x04u, buf + 0x18u, buf + 0x00u, 4u, 0u);

    const f32 valueB = ppcS32BiasToF32(readU32(readPtr(self + 0x20u)), 0x100d7228u);
    writeF32(buf + 0x10u, valueB);
    writeSafeString(buf + 0x00u, 0x100d7364u);
    callVoid(0x031f9870u, param + 0x04u, buf + 0x10u, buf + 0x00u, 4u, 2u);

    u8* entryB = readIndexedEntry();
    writeU32(buf + 0x14u, readU32(entryB + 0x5cu));
    writeSafeString(buf + 0x00u, 0x100d7350u);
    callVoid(0x031f9870u, param + 0x04u, buf + 0x14u, buf + 0x00u, 4u, 2u);

    callVoid(0x037b55a4u, static_cast<f64>(readF32(readPtr(self + 0x2cu))), param);
}

} // namespace uking

BOTW_EXPORT(0x027250e4, &uking::createNamedActor_027250e4);
BOTW_EXPORT(0x0260f124, &uking::updateLineOfSightRay_0260f124);
BOTW_EXPORT(0x025df308, &uking::enterRandomTimerAction_025df308);
BOTW_EXPORT(0x0252680c, &uking::logMountedActorFields_0252680c);
BOTW_EXPORT(0x024c46a0, &uking::initActorPoseOffsets_024c46a0);
BOTW_EXPORT(0x025f5190, &uking::enterTimerWithTargetOffset_025f5190);
BOTW_EXPORT(0x026dab10, &uking::logMountedActorBasic_026dab10);
BOTW_EXPORT(0x025b1c10, &uking::resetActorSubStates_025b1c10);
BOTW_EXPORT(0x027f43a0, &uking::tryStartTaggedAction_027f43a0);
BOTW_EXPORT(0x0202cf7c, &uking::finishSpecialAttackHit_0202cf7c);
BOTW_EXPORT(0x02094f48, &uking::destroyMultiSubObject_02094f48);
BOTW_EXPORT(0x024a6fbc, &uking::getLinkedActorTagName_024a6fbc);
BOTW_EXPORT(0x02810bf0, &uking::emitTargetOffsetLogA_02810bf0);
BOTW_EXPORT(0x02811bf4, &uking::emitTargetOffsetLogB_02811bf4);
BOTW_EXPORT(0x025354b8, &uking::triggerTimedActionFlag_025354b8);
BOTW_EXPORT(0x026ef69c, &uking::emitSoundEffectParamsB_026ef69c);
BOTW_EXPORT(0x024758a4, &uking::initThreeActorBones_024758a4);
BOTW_EXPORT(0x0252f078, &uking::buildAttackDamageParams_0252f078);
