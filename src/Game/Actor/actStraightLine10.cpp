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

template <std::size_t N>
[[maybe_unused]] inline void fillGuestU32Offsets(u32 baseAddr, const std::array<u32, N>& offsets,
                                                 u32 val) {
    for (u32 offset : offsets) {
        writeGuestU32(baseAddr + offset, val);
    }
}

[[maybe_unused]] inline void initActorStaticBlock532(u32 baseAddr, u32 srcAt04, u32 srcAt08,
                                                     u32 srcGroup28, u32 srcGroup33,
                                                     u32 srcGroup15) {
    const u32 valAt04 = readGuestU32(srcAt04);
    const u32 valAt08 = readGuestU32(srcAt08);
    const u32 valGroup28 = readGuestU32(srcGroup28);
    const u32 valGroup33 = readGuestU32(srcGroup33);
    const u32 valGroup15 = readGuestU32(srcGroup15);

    writeGuestU32(baseAddr + 0x000u, 0u);
    writeGuestU32(baseAddr + 0x004u, valAt04);
    writeGuestU32(baseAddr + 0x008u, valAt08);
    writeGuestU32(baseAddr + 0x00cu, 0x008004efu);

    static constexpr std::array<u32, 28> kOffsets28 = {
        0x010u, 0x014u, 0x018u, 0x020u, 0x024u, 0x028u, 0x074u, 0x078u, 0x084u, 0x088u,
        0x090u, 0x098u, 0x0a0u, 0x0a8u, 0x0b0u, 0x0b4u, 0x0c0u, 0x0c4u, 0x0d8u, 0x0e8u,
        0x0f4u, 0x104u, 0x110u, 0x120u, 0x130u, 0x134u, 0x138u, 0x13cu,
    };
    static constexpr std::array<u32, 33> kOffsets33 = {
        0x01cu, 0x03cu, 0x050u, 0x054u, 0x058u, 0x05cu, 0x060u, 0x064u, 0x068u, 0x070u, 0x07cu,
        0x080u, 0x094u, 0x09cu, 0x0a4u, 0x0b8u, 0x0bcu, 0x0c8u, 0x0d0u, 0x0d4u, 0x0dcu, 0x0e0u,
        0x0e4u, 0x0f0u, 0x0f8u, 0x0fcu, 0x100u, 0x108u, 0x114u, 0x118u, 0x11cu, 0x124u, 0x128u,
    };
    static constexpr std::array<u32, 15> kOffsets15 = {
        0x02cu, 0x030u, 0x034u, 0x038u, 0x040u, 0x044u, 0x048u, 0x04cu,
        0x06cu, 0x08cu, 0x0acu, 0x0ccu, 0x0ecu, 0x10cu, 0x12cu,
    };
    static constexpr std::array<u32, 3> kOffsetsTail = {
        0x140u,
        0x144u,
        0x148u,
    };

    fillGuestU32Offsets(baseAddr, kOffsets28, valGroup28);
    fillGuestU32Offsets(baseAddr, kOffsets33, valGroup33);
    fillGuestU32Offsets(baseAddr, kOffsets15, valGroup15);
    fillGuestU32Offsets(baseAddr, kOffsetsTail, valAt08);
}

[[maybe_unused]] inline u32 pickRandomInRange(u32 minVal, u32 maxVal) {
    if (minVal == maxVal) {
        return minVal;
    }
    const u32 randVal = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const u32 range = maxVal - minVal;
    return static_cast<u32>((static_cast<u64>(randVal) * static_cast<u64>(range)) >> 32) + minVal;
}

[[maybe_unused]] inline void logActorMountFields(u8* self, u32 keyVec2, u32 keyVec1, u32 keyStr,
                                                 u32 fallbackStr, u32 logTag) {
    u8* actor = readPtr(self);
    if (readGuestU32(0x10486348u) == 0u) {
        writeGuestU32(0x10486348u, 1u);
        writeGuestU32(0x104864bcu, 0x10136d54u);
    }
    if (actor != nullptr &&
        callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, guestPtr(0x104864bcu)) == 0u) {
        actor = nullptr;
    }

    botw::GuestLocal<std::array<u8, 0x6b4>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x30u, 0x20u, 0x34u, 0x027e8b08u);
    writeU32(buf + 0x6b0u, 0u);

    if (actor != nullptr) {
        u8* strObj = callPtr(readU32(readPtr(actor + 0xe8u) + 0x524u), actor);
        writeSafeString(buf + 0x00u, keyStr);
        callVoid(readU32(readPtr(strObj + 0x04u) + 0x1cu), strObj);
        callVoid(0x030ec604u, buf + 0x30u, readPtr(strObj), buf + 0x00u, 0u, 0xffffffffu);

        callVoid(readU32(readPtr(actor + 0xe8u) + 0x52cu), actor, buf + 0x18u);
        callVoid(readU32(readPtr(actor + 0xe8u) + 0x534u), actor, buf + 0x24u);

        writeSafeString(buf + 0x00u, keyVec1);
        callVoid(0x030ec7dcu, buf + 0x30u, buf + 0x18u, buf + 0x00u, 0xffffffffu);

        writeSafeString(buf + 0x00u, keyVec2);
        callVoid(0x030ec7dcu, buf + 0x30u, buf + 0x24u, buf + 0x00u, 0xffffffffu);

        callVoid(0x037b8284u, self, guestPtr(logTag), buf + 0x30u);
        callVoid(0x0420cd64u, buf + 0x30u, 0x20u, 0x34u, 0x027e8ba4u, 0u, 0u);
    } else {
        writeSafeString(buf + 0x08u, keyStr);
        writeSafeString(buf + 0x10u, fallbackStr);
        callVoid(readGuestU32(0x1026392cu), buf + 0x10u);
        callVoid(0x030ec604u, buf + 0x30u, readPtr(buf + 0x10u), buf + 0x08u, 0u, 0xffffffffu);

        writeSafeString(buf + 0x08u, keyVec1);
        callVoid(0x030ec7dcu, buf + 0x30u, guestPtr(0x10549dd0u), buf + 0x08u, 0xffffffffu);

        writeSafeString(buf + 0x08u, keyVec2);
        callVoid(0x030ec7dcu, buf + 0x30u, guestPtr(0x10549dd0u), buf + 0x08u, 0xffffffffu);

        callVoid(0x037b8284u, self, guestPtr(logTag), buf + 0x30u);
        callVoid(0x0420cd64u, buf + 0x30u, 0x20u, 0x34u, 0x027e8ba4u, 0u, 0u);
    }
}

} // namespace

namespace uking {

void initActorStatic_02454d0c() {
    initActorStaticBlock532(0x104c86acu, 0x100b9d54u, 0x100b9d58u, 0x100b9cf8u, 0x100b9d5cu,
                            0x100b9d60u);
}

void initActorStatic_029e526c() {
    initActorStaticBlock532(0x104fb960u, 0x101846e0u, 0x101846e4u, 0x101846e8u, 0x101846ecu,
                            0x101846f0u);
}

void initActorStatic_02a4b610() {
    initActorStaticBlock532(0x10503dd4u, 0x1018b274u, 0x1018b278u, 0x1018b27cu, 0x1018b280u,
                            0x1018b284u);
}

void initActorStatic_02a63b8c() {
    initActorStaticBlock532(0x10504e1cu, 0x10190a54u, 0x10190a58u, 0x10190a5cu, 0x10190a60u,
                            0x10190a64u);
}

void initActorStatic_02a64e74() {
    initActorStaticBlock532(0x10504f78u, 0x10190fc0u, 0x10190fc4u, 0x10190fc8u, 0x10190fccu,
                            0x10190fd0u);
}

void initActorStatic_02a65224() {
    initActorStaticBlock532(0x105050c4u, 0x1019105cu, 0x10191060u, 0x10191064u, 0x10191068u,
                            0x1019106cu);
}

void initActorStatic_02a655b0() {
    initActorStaticBlock532(0x10505210u, 0x101910f8u, 0x101910fcu, 0x10191100u, 0x10191104u,
                            0x10191108u);
}

void initActorStatic_02a8a814() {
    initActorStaticBlock532(0x10506f3cu, 0x10199ea4u, 0x10199ea8u, 0x10199eacu, 0x10199eb0u,
                            0x10199eb4u);
}

void initActorStatic_02a8c100() {
    initActorStaticBlock532(0x105071d4u, 0x1019a2a8u, 0x1019a2acu, 0x1019a2b0u, 0x1019a2b4u,
                            0x1019a2b8u);
}

void initActorStatic_02a8c448() {
    initActorStaticBlock532(0x10507320u, 0x1019a334u, 0x1019a338u, 0x1019a33cu, 0x1019a340u,
                            0x1019a344u);
}

void initActorStatic_02a9197c() {
    initActorStaticBlock532(0x10507934u, 0x1019b654u, 0x1019b658u, 0x1019b65cu, 0x1019b660u,
                            0x1019b664u);
}

void initActorStatic_02a99f44() {
    initActorStaticBlock532(0x10507ec0u, 0x1019d970u, 0x1019d974u, 0x1019d978u, 0x1019d97cu,
                            0x1019d980u);
}

void applyRotatedActorDamage_02735d88(u8* self) {
    u8* actor = readPtr(self);
    botw::GuestLocal<std::array<u8, 0x48>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* posBuf = buf + 0x00u;
    u8* rotBuf = buf + 0x18u;
    u8* matBuf = buf + 0x24u;

    const f32 defaultAxis = readGuestF32(0x10120884u);
    const f32 yaw = readF32(readPtr(self + 0x1bcu)) * readGuestF32(0x101208a0u);
    writeF32(rotBuf + 0x00u, defaultAxis);
    writeF32(rotBuf + 0x04u, yaw);
    writeF32(rotBuf + 0x08u, defaultAxis);

    const f32 posX = readF32(actor + 0x204u);
    const f32 posY = readF32(actor + 0x214u);
    const f32 posZ = readF32(actor + 0x224u) + readGuestF32(0x1012088cu);
    writeF32(posBuf + 0x00u, posX);
    writeF32(posBuf + 0x04u, posY);
    writeF32(posBuf + 0x08u, posZ);

    callVoid(0x020344ecu, matBuf, rotBuf);

    const f32 m00 = readF32(matBuf + 0x00u);
    const f32 m01 = readF32(matBuf + 0x04u);
    const f32 m02 = readF32(matBuf + 0x08u);
    const f32 m10 = readF32(matBuf + 0x0cu);
    const f32 m11 = readF32(matBuf + 0x10u);
    const f32 m12 = readF32(matBuf + 0x14u);
    const f32 m20 = readF32(matBuf + 0x18u);
    const f32 m21 = readF32(matBuf + 0x1cu);
    const f32 m22 = readF32(matBuf + 0x20u);

    const f32 termY = m11 * posY;
    const f32 termX = m01 * posY;
    const f32 termZ = m21 * posY;
    const f32 accumX = std::fmaf(m00, posX, termX);
    const f32 accumY = std::fmaf(m10, posX, termY);
    const f32 newX = std::fmaf(m02, posZ, accumX);
    const f32 newY = std::fmaf(m12, posZ, accumY);
    const f32 accumZ = std::fmaf(m20, posX, termZ);
    const f32 newZ = std::fmaf(m22, posZ, accumZ);

    writeF32(posBuf + 0x00u, newX);
    writeF32(posBuf + 0x04u, newY);
    writeF32(posBuf + 0x08u, newZ);

    const u32 rawVal = callU32(readU32(readPtr(actor + 0xe8u) + 0xf4u), actor);
    const f32 scaled = readF32(readPtr(self + 0x1b8u)) * ppcS32BiasToF32(rawVal, 0x101208a8u);
    const s32 deltaHp = ppcFloatToS32(scaled);

    u8* hpPtr = callPtr(readU32(readPtr(actor + 0xe8u) + 0x2bcu), actor);
    writeU32(hpPtr, readU32(hpPtr) - static_cast<u32>(deltaHp));

    callVoid(0x02735d08u, self);

    u8* mgr = readPtr(self + 0x20u);
    if (mgr != nullptr && readU32(actor + 0x43cu) == 0u) {
        callVoid(readU32(readPtr(self + 0x144u) + 0x1cu), self + 0x140u);
        const u32 paramD = readU32(self + 0x140u);
        callVoid(readU32(readPtr(self + 0xf8u) + 0x1cu), self + 0xf4u);
        const u32 paramE = readU32(self + 0xf4u);
        const f32 rate = readF32(readPtr(self + 0x1b8u));
        callVoid(0x0327048cu, mgr, posBuf, 0u, paramD, paramE, 0u, 0u, static_cast<f64>(rate));
    }
}

void configureCollisionFilter_029ad94c(u8* unusedSelf, u8* collider) {
    (void)unusedSelf;
    botw::GuestLocal<std::array<be<u32>, 24>> slots;
    be<u32>* slotData = slots.ptr()->data();

    static constexpr std::array<u32, 13> kMaskBits = {
        2u, 1u, 3u, 4u, 5u, 6u, 7u, 8u, 9u, 10u, 11u, 12u, 13u,
    };
    u32 mask = 0u;
    for (std::size_t i = 0; i < kMaskBits.size(); ++i) {
        slotData[i] = kMaskBits[i];
        mask = callU32(0x034b9fb0u, mask, &slotData[i]);
    }

    const u32 state = callU32(0x03487148u, collider);
    slotData[13] = state;
    callVoid(0x034877bcu, collider, &slotData[13], mask);

    static constexpr std::array<u32, 8> kLayerIndices = {
        0u, 1u, 2u, 4u, 11u, 12u, 13u, 16u,
    };
    for (std::size_t i = 0; i < kLayerIndices.size(); ++i) {
        slotData[14 + i] = kLayerIndices[i];
        callVoid(0x034878b0u, collider, &slotData[14 + i]);
    }
}

void getIndexedOffsetVec_028b47a4(u8* outVec, u8* obj) {
    botw::GuestLocal<std::array<u8, 108>> vecsBuf;
    u8* vecs = vecsBuf.ptr()->data();

    callVoid(0x0420cbd8u, vecs, 9u, 0xcu, 0x028b603cu);
    for (u32 i = 0; i < 9u; ++i) {
        const u8* src = readPtr(obj + 0x130u + i * 4u);
        u8* dst = vecs + i * 12u;
        writeU32(dst + 0x00u, readU32(src + 0x00u));
        writeU32(dst + 0x04u, readU32(src + 0x04u));
        writeU32(dst + 0x08u, readU32(src + 0x08u));
    }

    const u32 index = readU32(readPtr(obj + 0x15cu));
    const u8* chosen = vecs + (index < 9u ? index * 12u : 0u);
    const f32 adjustedY = readF32(chosen + 0x04u) - readGuestF32(0x10155e28u);

    writeU32(outVec + 0x00u, readU32(chosen + 0x00u));
    writeF32(outVec + 0x04u, adjustedY);
    writeU32(outVec + 0x08u, readU32(chosen + 0x08u));
}

void emitSoundEffectParamsA_026eea2c(u8* self) {
    botw::GuestLocal<std::array<u8, 0x6b0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x026ee968u, self, buf + 0x14u);
    callVoid(0x026ee9b0u, self, buf + 0x08u);
    callVoid(0x026ee474u, self, buf + 0x20u);
    callVoid(0x0420cbd8u, buf + 0x2cu, 0x20u, 0x34u, 0x026efb24u);
    writeU32(buf + 0x6acu, 0u);

    writeSafeString(buf + 0x00u, 0x10118a9cu);
    callVoid(0x030ec7dcu, buf + 0x2cu, buf + 0x08u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10118aa8u);
    callVoid(0x030ec7dcu, buf + 0x2cu, buf + 0x08u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10118a78u);
    callVoid(0x030ec75cu, buf + 0x2cu, buf + 0x00u, 0xffffffffu,
             static_cast<f64>(readF32(readPtr(self + 0x2cu))));

    writeSafeString(buf + 0x00u, 0x10118ab8u);
    callVoid(0x030ec75cu, buf + 0x2cu, buf + 0x00u, 0xffffffffu,
             static_cast<f64>(readF32(readPtr(self + 0x2cu))));

    writeSafeString(buf + 0x00u, 0x10118ac4u);
    const u32 flagA = callU32(0x026ee78cu, self);
    callVoid(0x030ec860u, buf + 0x2cu, flagA, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10118a90u);
    const u32 flagB = callU32(0x026ee78cu, self);
    callVoid(0x030ec860u, buf + 0x2cu, flagB, buf + 0x00u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x10118a80u), buf + 0x2cu);
    callVoid(0x0420cd64u, buf + 0x2cu, 0x20u, 0x34u, 0x026efbc0u, 0u, 0u);
}

void enterActorLinkCheck_027020f0(u8* self) {
    if (readPtr(self + 0x10cu) == nullptr) {
        callVoid(readU32(readPtr(self + 0x0cu) + 0x144u), self, readPtr(self));
        return;
    }

    botw::GuestLocal<std::array<u8, 0x6a4>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x20u, 0x20u, 0x34u, 0x02707394u);
    writeU32(buf + 0x6a0u, 0u);

    writeSafeString(buf + 0x00u, 0x1011a6c0u);
    callVoid(0x030ec7dcu, buf + 0x20u, self + 0x20u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x1011a698u);
    callVoid(0x030ec7dcu, buf + 0x20u, guestPtr(0x10549dd0u), buf + 0x00u, 0xffffffffu);

    u8* linkedActor0 = callPtr(0x0313c2dcu, readPtr(self + 0x10cu), 0u);
    writeSafeString(buf + 0x00u, 0x1011a6ccu);
    callVoid(0x030ecec8u, buf + 0x20u, linkedActor0, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x1011a6a4u);
    callVoid(readU32(readGuestPtr(0x10549ff0u) + 0x1cu), guestPtr(0x10549fecu));
    callVoid(0x030ec604u, buf + 0x20u, readGuestPtr(0x10549fecu), buf + 0x00u, 0u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x1011a6b4u), buf + 0x20u);

    if (callU32(0x026fd298u, self) == 0u && *(self + 0x8du) == 0u) {
        callVoid(0x0339bd58u, readPtr(self));
        u8* linkedActor1 = callPtr(0x0313c2dcu, readPtr(self + 0x10cu), 0u);
        if (callU32(0x03394870u, linkedActor1, 0x170cf1e2u) != 0u) {
            u8* linkedActor2 = callPtr(0x0313c2dcu, readPtr(self + 0x10cu), 0u);
            callVoid(0x0378dce8u, self + 0x98u, linkedActor2, 0u);
            u8* linkedActor3 = callPtr(0x0313c2dcu, readPtr(self + 0x10cu), 0u);
            const u32 posX = readU32(linkedActor3 + 0x204u);
            const u32 posY = readU32(linkedActor3 + 0x214u);
            const u32 posZ = readU32(linkedActor3 + 0x224u);
            writeU32(buf + 0x08u, posX);
            writeU32(buf + 0x0cu, posY);
            writeU32(buf + 0x10u, posZ);
            writeU32(self + 0xa8u, posX);
            writeU32(self + 0xacu, posY);
            writeU32(self + 0xb0u, posZ);
            writeU32(buf + 0x14u, posX);
            writeU32(buf + 0x18u, posY);
            writeU32(buf + 0x1cu, posZ);
            callVoid(0x0420cd64u, buf + 0x20u, 0x20u, 0x34u, 0x02707430u, 0u, 0u);
            return;
        }
    } else {
        u8* actor = readPtr(self);
        writeU32(actor + 0x364u, readU32(actor + 0x364u) | 0x20u);
        callVoid(0x0339bd70u, readPtr(self));
    }

    callVoid(0x0420cd64u, buf + 0x20u, 0x20u, 0x34u, 0x02707430u, 0u, 0u);
}

u32 createTypedActor_02714290(u8* self) {
    botw::GuestLocal<std::array<u8, 0xec>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeU32(buf + 0x20u, 0u);
    writeU32(buf + 0xe8u, 0x1011b800u);
    callVoid(0x031f9818u, buf + 0x24u);

    *(buf + 0x08u) = *readPtr(self + 0x34u);
    writeSafeString(buf + 0x00u, 0x1011b850u);
    callVoid(0x031f9870u, buf + 0x24u, buf + 0x08u, buf + 0x00u, 1u, 3u);

    writeU32(buf + 0x10u, callU32(0x02714220u, self));
    writeSafeString(buf + 0x00u, 0x1011b864u);
    callVoid(0x031f9870u, buf + 0x24u, buf + 0x10u, buf + 0x00u, 4u, 0u);

    writeU32(buf + 0x14u, callU32(0x02714250u, self));
    writeSafeString(buf + 0x00u, 0x1011b870u);
    callVoid(0x031f9870u, buf + 0x24u, buf + 0x14u, buf + 0x00u, 4u, 0u);

    writeU32(buf + 0x18u, readU32(readPtr(self + 0x20u)));
    writeSafeString(buf + 0x00u, 0x1011b838u);
    callVoid(0x031f9870u, buf + 0x24u, buf + 0x18u, buf + 0x00u, 4u, 0u);

    writeSafeString(buf + 0x00u, 0x1011b844u);
    writeU32(buf + 0x0cu, readGuestU32(0x1011b834u));
    callVoid(0x031f9870u, buf + 0x24u, buf + 0x0cu, buf + 0x00u, 4u, 2u);

    writeU32(buf + 0x1cu, readU32(readPtr(self + 0x2cu)));
    writeSafeString(buf + 0x00u, 0x1011b87cu);
    callVoid(0x031f9870u, buf + 0x24u, buf + 0x1cu, buf + 0x00u, 4u, 0u);

    callVoid(readU32(readPtr(self + 0x40u) + 0x1cu), self + 0x3cu);

    u8* created = callPtr(0x037b5cb8u, readGuestPtr(0x1047c2b8u), readPtr(self + 0x3cu),
                          readPtr(readGuestPtr(0x10463f6cu) + 0x10u), buf + 0x20u, 1u, 0u);
    if (created == nullptr) {
        return 0u;
    }

    if (readGuestU32(0x104864c8u) == 0u) {
        writeGuestU32(0x104864c8u, 1u);
        writeGuestU32(0x104864ccu, 0x1011b820u);
    }

    const u32 isMatchingType =
        callU32(readU32(readPtr(created + 0xe8u) + 0x0cu), created, guestPtr(0x104864ccu));
    if (isMatchingType == 0u) {
        callVoid(0x0378a374u, created, 0u);
        return 0u;
    }

    writePtr(self + 0x44u, created);
    return 1u;
}

void logMountInfoPrimary_027e8240(u8* self) {
    logActorMountFields(self, 0x10136d84u, 0x10136d90u, 0x10136d9cu, 0x10136d74u, 0x10136d7cu);
}

void logMountInfoSecondary_027e84ac(u8* self) {
    logActorMountFields(self, 0x10136db0u, 0x10136dbcu, 0x10136dd4u, 0x10136da8u, 0x10136dc8u);
}

void enterNPCReaction_027b37a0(u8* self) {
    const u32 reactionId = readU32(readPtr(self + 0x20u));
    if (reactionId > 2u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x68c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x08u, 0x20u, 0x34u, 0x027b43e4u);
    writeU32(buf + 0x688u, 0u);

    if (reactionId == 0u) {
        writeSafeString(buf + 0x00u, 0x101302d0u);
        callVoid(0x030ec7dcu, buf + 0x08u, readPtr(self + 0x38u), buf + 0x00u, 0xffffffffu);
        callVoid(0x037b8284u, self, guestPtr(0x101302fcu), buf + 0x08u);
    } else if (reactionId == 1u) {
        writeSafeString(buf + 0x00u, 0x101302d8u);
        callVoid(readU32(readPtr(self + 0x34u) + 0x1cu), self + 0x30u);
        callVoid(0x030ec604u, buf + 0x08u, readPtr(self + 0x30u), buf + 0x00u, 0u, 0xffffffffu);
        callVoid(0x037b8284u, self, guestPtr(0x1013030cu), buf + 0x08u);
    } else {
        writeSafeString(buf + 0x00u, 0x101302e4u);
        callVoid(readU32(readPtr(self + 0x2cu) + 0x1cu), self + 0x28u);
        callVoid(0x030ec604u, buf + 0x08u, readPtr(self + 0x28u), buf + 0x00u, 0u, 0xffffffffu);

        writeSafeString(buf + 0x00u, 0x101302f0u);
        u8* vecPtr = callPtr(0x02b62a40u);
        callVoid(0x030ec7dcu, buf + 0x08u, vecPtr, buf + 0x00u, 0xffffffffu);
        callVoid(0x037b8284u, self, guestPtr(0x1013031cu), buf + 0x08u);
    }

    callVoid(0x0420cd64u, buf + 0x08u, 0x20u, 0x34u, 0x027b4480u, 0u, 0u);
}

void startActorTimedActionA_025c3c14(u8* self, u8* param) {
    writeU32(self + 0x28cu, readU32(self + 0x28cu) & 0xfffffff7u);

    u8* targetActor = readPtr(param);
    if (callU32(0x03396390u, targetActor) == 0u) {
        u8* node = callPtr(0x0294f338u, readPtr(self));
        if (node != nullptr) {
            callVoid(0x02498cccu, node, targetActor, 4u);
        }
    }

    const u32 chosen = pickRandomInRange(readU32(self + 0xa0u), readU32(self + 0xa4u));
    *(self + 0xa8u) = 0u;
    writeF32(self + 0x9cu, ppcS32BiasToF32(chosen, 0x100ed698u));

    const f32 timerVal = ppcS32BiasToF32(readU32(readPtr(self + 0x48u)), 0x100ed698u);
    writeF32(self + 0x240u, timerVal);
    writeF32(self + 0x244u, timerVal);
    writeU32(self + 0x248u, readGuestU32(0x100ed6a8u));

    botw::GuestLocal<std::array<u8, 0x68c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x08u, 0x20u, 0x34u, 0x025cb524u);
    writeU32(buf + 0x688u, 0u);

    writeSafeString(buf + 0x00u, 0x100ed75cu);
    callVoid(0x030ec7dcu, buf + 0x08u, param + 0x34u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x100ed750u);
    callVoid(0x030ec8d0u, buf + 0x08u, readPtr(param), buf + 0x00u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x100ed768u), buf + 0x08u);
    callVoid(0x025c35e0u, self, param + 0x34u);
    callVoid(0x0420cd64u, buf + 0x08u, 0x20u, 0x34u, 0x025cb5c0u, 0u, 0u);
}

void emitActorCounterAction_02724e08(u8* self) {
    botw::GuestLocal<std::array<u8, 0x6cc>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x48u, 0x20u, 0x34u, 0x02725918u);
    writeU32(buf + 0x6c8u, 0u);

    callVoid(readU32(readPtr(self + 0x0cu) + 0x12cu), self, buf + 0x10u);
    writeSafeString(buf + 0x00u, 0x1011df04u);
    callVoid(0x030ec7dcu, buf + 0x48u, buf + 0x10u, buf + 0x00u, 0xffffffffu);

    u8* actor = readPtr(self);
    if (readGuestU32(0x104867bcu) == 0u) {
        writeGuestU32(0x104867bcu, 1u);
        writeGuestU32(0x104867b8u, 0x1011dd48u);
    }
    if (actor != nullptr &&
        callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, guestPtr(0x104867b8u)) != 0u) {
        callVoid(readU32(readPtr(self + 0x48u) + 0x1cu), self + 0x44u);
        callVoid(0x02725518u, buf + 0x1cu, guestPtr(0x1011dedcu), readU32(self + 0x44u),
                 readU32(self + 0x54u));
        u8* entry = callPtr(0x031271f0u, actor + 0xbf0u, buf + 0x1cu);
        writeSafeString(buf + 0x08u, 0x1011deecu);
        callVoid(0x030ec8d0u, buf + 0x48u, entry, buf + 0x08u, 0xffffffffu);
    }

    writeSafeString(buf + 0x00u, 0x1011def8u);
    callVoid(0x030ec604u, buf + 0x48u, nullptr, buf + 0x00u, 10u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x1011ded4u);
    callVoid(0x030ec67cu, buf + 0x48u, readU32(self + 0x54u), buf + 0x00u, 0xffffffffu);

    const u32 actionArg = callU32(readU32(readPtr(self + 0x0cu) + 0x13cu), self);
    writeSafeString(buf + 0x00u, 0x1011dee4u);
    callVoid(0x030ec67cu, buf + 0x48u, actionArg, buf + 0x00u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x1011df10u), buf + 0x48u);
    writeU32(self + 0x54u, readU32(self + 0x54u) + 1u);
    callVoid(0x0420cd64u, buf + 0x48u, 0x20u, 0x34u, 0x027259b4u, 0u, 0u);
}

void startActorTimedActionB_025caaf0(u8* self, u8* param) {
    writeU32(self + 0x28cu, readU32(self + 0x28cu) & 0xfffffff7u);

    const u32 chosen = pickRandomInRange(readU32(self + 0xa0u), readU32(self + 0xa4u));
    u8* actor = readPtr(self);
    *(self + 0xa8u) = 0u;
    writeU32(self + 0x24cu, readGuestU32(0x100ed68cu));
    writeF32(self + 0x9cu, ppcS32BiasToF32(chosen, 0x100ed698u));
    callVoid(0x0378da14u, self + 0x2cu);

    botw::GuestLocal<std::array<u8, 0x68c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x08u, 0x20u, 0x34u, 0x025cb524u);
    writeU32(buf + 0x688u, 0u);

    writeSafeString(buf + 0x00u, 0x100edd3cu);
    callVoid(0x030ec7dcu, buf + 0x08u, param + 0x34u, buf + 0x00u, 0xffffffffu);

    callVoid(readU32(readPtr(self + 0x0cu) + 0x154u), self);

    u8* sub = readPtr(actor + 0x38cu);
    if (sub != nullptr) {
        u8* inner = readPtr(sub + 0x1c4u);
        if (inner != nullptr) {
            u8* flagPtr = callPtr(readU32(readPtr(inner + 0x38u) + 0x84u), inner);
            if (flagPtr != nullptr) {
                *flagPtr |= 1u;
            }
        }
    }

    writeU32(self + 0x258u, readGuestU32(0x100edd38u));
    callVoid(0x037b8284u, self, guestPtr(0x100edd48u), buf + 0x08u);
    callVoid(0x025c35e0u, self, param + 0x34u);
    callVoid(0x0420cd64u, buf + 0x08u, 0x20u, 0x34u, 0x025cb5c0u, 0u, 0u);
}

u32 handleActorMsgEvent_029968a0(u8* self, u8* msg) {
    const u32 msgType = readU32(msg);

    botw::GuestLocal<std::array<u8, 0x6a0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x1cu, 0x20u, 0x34u, 0x0299a4c4u);
    writeU32(buf + 0x69cu, 0u);

    if (msgType == 0xeu) {
        writeSafeString(buf + 0x04u, 0x1017617cu);
        callVoid(0x030ec67cu, buf + 0x1cu, 2u, buf + 0x04u, 0xffffffffu);
        callVoid(0x037b8284u, self, guestPtr(0x10176170u), buf + 0x1cu);
        callVoid(0x0339bd70u, readPtr(self));
        callVoid(0x0420cd64u, buf + 0x1cu, 0x20u, 0x34u, 0x0299a560u, 0u, 0u);
        return 1u;
    }
    if (msgType == 0xdu) {
        *(self + 0xbcu) = 0u;
        callVoid(0x0378da14u, self + 0xa0u);
        callVoid(readU32(readPtr(self + 0xc0u) + 0x1cu), self + 0xa0u);
        writeSafeString(buf + 0x0cu, 0x1017617cu);
        writeU32(buf + 0x00u, readU32(self + 0xc4u));
        callVoid(0x030ec67cu, buf + 0x1cu, readU32(buf + 0x00u), buf + 0x0cu, 0xffffffffu);
        callVoid(0x037b8284u, self, guestPtr(0x10176170u), buf + 0x1cu);
        callVoid(0x0339bd70u, readPtr(self));
        callVoid(0x0420cd64u, buf + 0x1cu, 0x20u, 0x34u, 0x0299a560u, 0u, 0u);
        return 1u;
    }
    if (msgType == 0xfu) {
        writeSafeString(buf + 0x14u, 0x1017617cu);
        callVoid(0x030ec67cu, buf + 0x1cu, 4u, buf + 0x14u, 0xffffffffu);
        callVoid(0x037b8284u, self, guestPtr(0x10176170u), buf + 0x1cu);
        callVoid(0x0339bd70u, readPtr(self));
        callVoid(0x0420cd64u, buf + 0x1cu, 0x20u, 0x34u, 0x0299a560u, 0u, 0u);
        return 1u;
    }

    callVoid(0x0420cd64u, buf + 0x1cu, 0x20u, 0x34u, 0x0299a560u, 0u, 0u);
    return 0u;
}

void updateCooldownTimerAction_025352c8(u8* self) {
    if (readF32(self + 0x6cu) > readGuestF32(0x100d81c0u)) {
        return;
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

    botw::GuestLocal<std::array<u8, 0x68c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x08u, 0x20u, 0x34u, 0x02535f70u);
    writeU32(buf + 0x688u, 0u);

    writeSafeString(buf + 0x00u, 0x100d8340u);
    callVoid(0x030ec7dcu, buf + 0x08u, self + 0x60u, buf + 0x00u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x100d8338u), buf + 0x08u);

    const f32 timerVal = ppcS32BiasToF32(readU32(readPtr(self + 0x3cu)), 0x100d81c8u);
    writeF32(self + 0x6cu, timerVal);
    writeF32(self + 0x70u, timerVal);
    writeU32(self + 0x74u, readGuestU32(0x100d81d0u));

    callVoid(0x0420cd64u, buf + 0x08u, 0x20u, 0x34u, 0x0253600cu, 0u, 0u);
}

} // namespace uking

BOTW_EXPORT(0x02454d0c, &uking::initActorStatic_02454d0c);
BOTW_EXPORT(0x029e526c, &uking::initActorStatic_029e526c);
BOTW_EXPORT(0x02a4b610, &uking::initActorStatic_02a4b610);
BOTW_EXPORT(0x02a63b8c, &uking::initActorStatic_02a63b8c);
BOTW_EXPORT(0x02a64e74, &uking::initActorStatic_02a64e74);
BOTW_EXPORT(0x02a65224, &uking::initActorStatic_02a65224);
BOTW_EXPORT(0x02a655b0, &uking::initActorStatic_02a655b0);
BOTW_EXPORT(0x02a8a814, &uking::initActorStatic_02a8a814);
BOTW_EXPORT(0x02a8c100, &uking::initActorStatic_02a8c100);
BOTW_EXPORT(0x02a8c448, &uking::initActorStatic_02a8c448);
BOTW_EXPORT(0x02a9197c, &uking::initActorStatic_02a9197c);
BOTW_EXPORT(0x02a99f44, &uking::initActorStatic_02a99f44);
BOTW_EXPORT(0x02735d88, &uking::applyRotatedActorDamage_02735d88);
BOTW_EXPORT(0x029ad94c, &uking::configureCollisionFilter_029ad94c);
BOTW_EXPORT(0x028b47a4, &uking::getIndexedOffsetVec_028b47a4);
BOTW_EXPORT(0x026eea2c, &uking::emitSoundEffectParamsA_026eea2c);
BOTW_EXPORT(0x027020f0, &uking::enterActorLinkCheck_027020f0);
BOTW_EXPORT(0x02714290, &uking::createTypedActor_02714290);
BOTW_EXPORT(0x027e8240, &uking::logMountInfoPrimary_027e8240);
BOTW_EXPORT(0x027e84ac, &uking::logMountInfoSecondary_027e84ac);
BOTW_EXPORT(0x027b37a0, &uking::enterNPCReaction_027b37a0);
BOTW_EXPORT(0x025c3c14, &uking::startActorTimedActionA_025c3c14);
BOTW_EXPORT(0x02724e08, &uking::emitActorCounterAction_02724e08);
BOTW_EXPORT(0x025caaf0, &uking::startActorTimedActionB_025caaf0);
BOTW_EXPORT(0x029968a0, &uking::handleActorMsgEvent_029968a0);
BOTW_EXPORT(0x025352c8, &uking::updateCooldownTimerAction_025352c8);
