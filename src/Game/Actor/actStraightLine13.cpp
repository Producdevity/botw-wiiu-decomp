#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <tuple>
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

[[maybe_unused]] inline void copyActorPos(u8* dst, const u8* actor) {
    writeU32(dst + 0x00u, readU32(actor + 0x204u));
    writeU32(dst + 0x04u, readU32(actor + 0x214u));
    writeU32(dst + 0x08u, readU32(actor + 0x224u));
}

[[maybe_unused]] inline f32 ppcS32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline f32 ppcU32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | rawVal;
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

[[maybe_unused]] inline u32 pickRandomInRangeInclusive(u32 minVal, u32 maxVal) {
    const u32 randVal = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const u32 range = (maxVal + 1u) - minVal;
    return static_cast<u32>((static_cast<u64>(randVal) * static_cast<u64>(range)) >> 32) + minVal;
}

[[maybe_unused]] inline u32 pickRandomInRangeUnchecked(u32 minVal, u32 maxVal) {
    const u32 randVal = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const u32 range = maxVal - minVal;
    return static_cast<u32>((static_cast<u64>(randVal) * static_cast<u64>(range)) >> 32) + minVal;
}

[[maybe_unused]] inline f32 pickBiasedRandomScaledF32(u32 minVal, u32 maxVal, u32 biasDoubleAddr,
                                                      u32 scaleFloatAddr) {
    const f32 minF = ppcS32BiasToF32(minVal, biasDoubleAddr);
    const f32 maxF = ppcS32BiasToF32(maxVal, biasDoubleAddr);
    const f32 scale = readGuestF32(scaleFloatAddr);
    const s32 base = static_cast<s32>(std::fmaf(-maxF, scale, minF));
    const u32 randVal = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const u32 offset =
        static_cast<u32>((static_cast<u64>(randVal) * static_cast<u64>(maxVal)) >> 32);
    return ppcS32BiasToF32(static_cast<u32>(base) + offset, biasDoubleAddr);
}

[[maybe_unused]] inline void emitRandomTimerAction(u8* self, u32 vtblSlotOffset, u32 paramKeyAddr,
                                                   u32 actionKeyAddr) {
    callVoid(readU32(readPtr(self + 0x0cu) + vtblSlotOffset), self);

    const u32 minVal = readU32(self + 0x6cu);
    const u32 maxVal = readU32(self + 0x70u);

    botw::GuestLocal<std::array<u8, 0x690>> localBuf;
    u8* buf = localBuf.ptr()->data();

    if (minVal == maxVal) {
        writeF32(self + 0x68u, ppcS32BiasToF32(minVal, 0x100efd60u));
        callVoid(0x0420cbd8u, buf + 0x08u, 0x20u, 0x34u, 0x025db4dcu);
    } else {
        const u32 chosen = pickRandomInRangeUnchecked(minVal, maxVal);
        writeF32(self + 0x68u, ppcS32BiasToF32(chosen, 0x100efd60u));
        callVoid(0x0420cbd8u, buf + 0x08u, 0x20u, 0x34u, 0x025db4dcu);
    }

    writeU32(buf + 0x688u, 0u);
    writeSafeString(buf + 0x00u, paramKeyAddr);
    u8* pos = callPtr(0x0294e940u, readPtr(self));
    callVoid(0x030ec7dcu, buf + 0x08u, pos, buf + 0x00u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(actionKeyAddr), buf + 0x08u);
    callVoid(0x0420cd64u, buf + 0x08u, 0x20u, 0x34u, 0x025db578u, 0u, 0u);
}

[[maybe_unused]] inline void lookupAngleSinCos(u32 angle, u32 biasDoubleAddr, u32 scaleFloatAddr,
                                               f32& outSin, f32& outCos) {
    const u32 entryAddr = 0x10261368u + ((angle >> 20) & 0xff0u);
    const f32 frac =
        ppcU32BiasToF32(angle & 0x00ffffffu, biasDoubleAddr) * readGuestF32(scaleFloatAddr);
    outSin = std::fmaf(readGuestF32(entryAddr + 0x04u), frac, readGuestF32(entryAddr + 0x00u));
    outCos = std::fmaf(readGuestF32(entryAddr + 0x0cu), frac, readGuestF32(entryAddr + 0x08u));
}

} // namespace

namespace uking {

void emitRandomWaitTimeAndPos_025d4b90(u8* self) {
    const u32 minVal = readU32(readPtr(self + 0x20u));
    const u32 maxVal = readU32(readPtr(self + 0x24u));
    const f32 waitTime = pickBiasedRandomScaledF32(minVal, maxVal, 0x100ef600u, 0x100ef5f4u);
    writeF32(self + 0x30u, waitTime);
    writeF32(self + 0x34u, waitTime);
    writeU32(self + 0x38u, readGuestU32(0x100ef5ccu));

    botw::GuestLocal<std::array<u8, 0x68c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x08u, 0x20u, 0x34u, 0x025d531cu);
    writeU32(buf + 0x688u, 0u);
    writeSafeString(buf + 0x00u, 0x100ef618u);
    u8* pos = callPtr(0x0294e940u, readPtr(self));
    callVoid(0x030ec7dcu, buf + 0x08u, pos, buf + 0x00u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x100ef608u), buf + 0x08u);
    callVoid(0x0420cd64u, buf + 0x08u, 0x20u, 0x34u, 0x025d53b8u, 0u, 0u);
}

void emitRandomGuardTimeAndPos_025d5b68(u8* self) {
    const u32 minVal = readU32(readPtr(self + 0x4cu));
    const u32 maxVal = readU32(readPtr(self + 0x50u));
    const f32 guardTime = pickBiasedRandomScaledF32(minVal, maxVal, 0x100ef838u, 0x100ef830u);
    writeF32(self + 0x58u, guardTime);
    writeF32(self + 0x5cu, guardTime);
    writeU32(self + 0x60u, readGuestU32(0x100ef824u));

    botw::GuestLocal<std::array<u8, 0x68c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x08u, 0x20u, 0x34u, 0x025d61d4u);
    writeU32(buf + 0x688u, 0u);
    writeSafeString(buf + 0x00u, 0x100ef850u);
    u8* pos = callPtr(0x0294e940u, readPtr(self));
    callVoid(0x030ec7dcu, buf + 0x08u, pos, buf + 0x00u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x100ef840u), buf + 0x08u);
    callVoid(0x0420cd64u, buf + 0x08u, 0x20u, 0x34u, 0x025d6270u, 0u, 0u);
}

void loadActorAIParams_029dc4fc(u8* self) {
    botw::GuestLocal<std::array<u8, 0x08>> keyBuf;
    u8* key = keyBuf.ptr()->data();

    const std::array<std::tuple<u32, u32, u32>, 10> entries = {{
        {0x030ff774u, 0x14u, 0x10182a40u},
        {0x030ff774u, 0x18u, 0x10182a30u},
        {0x030ff774u, 0x1cu, 0x10182a38u},
        {0x030ff774u, 0x20u, 0x10182a98u},
        {0x030ff740u, 0x24u, 0x10182a4cu},
        {0x030ff740u, 0x2cu, 0x10182a58u},
        {0x030ff8e4u, 0x38u, 0x10182a64u},
        {0x030ff8e4u, 0x34u, 0x10182a80u},
        {0x030ff92cu, 0x3cu, 0x10182aa4u},
        {0x030ff92cu, 0x40u, 0x10182ab8u},
    }};

    for (const auto& [loaderAddr, fieldOffset, strAddr] : entries) {
        writeSafeString(key, strAddr);
        callVoid(loaderAddr, self, self + fieldOffset, key);
    }
}

void initWeaponParamDefaultsA_02a16f0c(u8* self) {
    botw::GuestLocal<std::array<u8, 0x20>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeSafeString(buf + 0x10u, 0x10263a00u);
    writeU32(buf + 0x18u, 0u);
    writeSafeString(buf + 0x00u, 0x10187560u);
    callVoid(0x030b0cb8u, buf + 0x10u, buf + 0x00u);

    writeU32(self + 0x2e38u, 3u);
    writeSafeString(buf + 0x08u, 0x10187548u);
    callVoid(0x030b0cb8u, self + 0x2e3cu, buf + 0x08u);
    writeU32(self + 0x2e48u, 0u);

    const u32 c0 = readGuestU32(0x10187500u);
    const u32 c1 = readGuestU32(0x10187504u);
    const u32 c2 = readGuestU32(0x10187524u);
    const u32 c3 = readGuestU32(0x10187528u);
    const u32 c4 = readGuestU32(0x1018752cu);
    const u32 c5 = readGuestU32(0x10187530u);
    const u32 c6 = readGuestU32(0x10187534u);
    const u32 c7 = readGuestU32(0x10187538u);
    const u32 c8 = readGuestU32(0x1018753cu);
    const u32 c9 = readGuestU32(0x10187540u);
    const u32 c10 = readGuestU32(0x10187544u);

    writeU32(self + 0x2e4cu, c0);
    writeU32(self + 0x2e6cu, c4);
    writeU32(self + 0x2e50u, c0);
    writeU32(self + 0x2ea0u, c1);
    writeU32(self + 0x2e78u, c6);
    writeU32(self + 0x2e84u, c7);
    writeU32(self + 0x2e80u, c7);
    writeU32(self + 0x2e90u, c1);
    writeU32(self + 0x2e60u, c3);
    writeU32(self + 0x2e88u, c8);
    writeU32(self + 0x2ea4u, c9);
    writeU32(self + 0x2e68u, c0);
    writeU32(self + 0x2e54u, c0);
    writeU32(self + 0x2e7cu, c1);
    writeU32(self + 0x2e44u, c2);
    writeU32(self + 0x2e58u, c0);
    writeU32(self + 0x2ea8u, c10);
    writeU32(self + 0x2e64u, c3);
    writeU32(self + 0x2e8cu, c1);
    writeU32(self + 0x2e94u, c1);
    writeU32(self + 0x2e9cu, c1);
    writeU32(self + 0x2e5cu, c3);
    writeU32(self + 0x2e70u, c1);
    writeU32(self + 0x2e98u, c1);
    writeU32(self + 0x2ebcu, c0);
    writeU32(self + 0x2eb4u, c1);
    writeU32(self + 0x2eb0u, c1);
    writeU32(self + 0x2eb8u, c1);
    writeU32(self + 0x2eacu, c1);
    writeU32(self + 0x2e74u, c5);
}

void beltConveyorEnter_0211688c(u8* self) {
    u8* actor = readPtr(self);
    writeU32(self + 0x34u, readGuestU32(0x100257acu));

    u8* modelObj = readPtr(actor + 0xf4u);
    if (modelObj != nullptr) {
        botw::GuestLocal<std::array<u8, 0x18>> bboxBuf;
        u8* bbox = bboxBuf.ptr()->data();

        const u32 minInit = readGuestU32(0x100257d0u);
        const u32 maxInit = readGuestU32(0x100257d4u);
        writeU32(bbox + 0x00u, minInit);
        writeU32(bbox + 0x04u, minInit);
        writeU32(bbox + 0x08u, minInit);
        writeU32(bbox + 0x0cu, maxInit);
        writeU32(bbox + 0x10u, maxInit);
        writeU32(bbox + 0x14u, maxInit);
        callVoid(0x0348c6c4u, modelObj, bbox);

        const f32 half = readGuestF32(0x100257b0u);
        const f32 minY = readF32(bbox + 0x04u);
        const f32 maxY = readF32(bbox + 0x10u);
        const f32 centerY = (minY + maxY) * half;
        const f32 halfH = (maxY - minY) * half;
        writeF32(self + 0x34u, centerY + halfH);
    }

    callVoid(0x021161c8u, self);
    callVoid(0x02116390u, self, guestPtr(0x02116440u));
    callVoid(readU32(readPtr(self + 0x44u) + 0x1cu), self + 0x40u);
    callVoid(0x037946f0u, self, readPtr(self + 0x40u), 0u, 0u, 0u, readGuestF32(0x100257d8u));

    botw::GuestLocal<std::array<u8, 0x08>> strBuf;
    u8* str = strBuf.ptr()->data();
    writeU32(str + 0x00u, readGuestU32(0x10025578u));
    writeU32(str + 0x04u, readGuestU32(0x1002557cu));

    const f32 rate = readF32(readPtr(self + 0x48u)) * readF32(readPtr(self + 0x38u));
    callVoid(0x0370e720u, readPtr(readPtr(self) + 0x394u), 0u, 0u, str, rate);
}

void triggerNamedAttack_0243fa5c(u8* self, u8* targetName) {
    u8* actor = readPtr(self);
    u8* atkTag = callPtr(0x02c1960cu);
    callVoid(readU32(readPtr(atkTag + 0x04u) + 0x1cu));
    u8* atkCtrl = callPtr(0x037a7f44u, actor, readPtr(atkTag), readPtr(self + 0x14u));
    if (atkCtrl == nullptr) {
        return;
    }

    callVoid(0x02c19d74u, atkCtrl, readPtr(self), 0u);

    botw::GuestLocal<std::array<u8, 0x4c>> strBuf;
    u8* buf = strBuf.ptr()->data();
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, 0x10263950u);
    writeU32(buf + 0x08u, 0x40u);
    callVoid(0x030b0fbcu, buf);
    *(readPtr(buf + 0x00u)) = readGuestU8(0x10263a00u);
    writeU32(buf + 0x04u, 0x100b5bc8u);
    callVoid(0x0294ccf8u, buf, targetName);

    u8* atkMgr = callPtr(0x02c199c0u, readPtr(self));
    u8* vtbl = readPtr(self + 0x0cu);
    u8* holder = readPtr(readPtr(readPtr(self) + 0x39cu) + 0x78u);
    u8* entries = readPtr(holder + 0x244u);
    if (readU32(holder + 0x240u) > 8u) {
        entries += 8u * 4u;
    }
    u8* entry = readPtr(entries);

    const u32 atkType = callU32(readU32(vtbl + 0x104u), self);
    const s32 atkPower = static_cast<s32>(callF32(readU32(vtbl + 0x10cu), self));
    const u32 atkBodyId = callU32(0x02c1aa44u, buf);
    callVoid(0x02c14f90u, atkMgr, 0x2000u, atkType, static_cast<u32>(atkPower),
             readU32(entry + 0x3cu), 0u, 1u, atkBodyId, readGuestF32(0x100b5c00u));
}

void emitRandomChaseTimeAndVec_025d3f30(u8* self) {
    const u32 minVal = readU32(readPtr(self + 0xb8u));
    const u32 maxVal = readU32(readPtr(self + 0xbcu));
    const f32 duration = pickBiasedRandomScaledF32(minVal, maxVal, 0x100ef3e0u, 0x100ef3e8u);
    writeF32(self + 0xc8u, duration);
    writeF32(self + 0xccu, duration);
    writeU32(self + 0xd0u, readGuestU32(0x100ef3d4u));

    botw::GuestLocal<std::array<u8, 0x68c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x08u, 0x20u, 0x34u, 0x025d4378u);
    writeU32(buf + 0x688u, 0u);
    writeSafeString(buf + 0x00u, 0x100ef3ecu);
    callVoid(0x030ec7dcu, buf + 0x08u, self + 0xacu, buf + 0x00u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x100ef3f8u), buf + 0x08u);
    callVoid(0x0420cd64u, buf + 0x08u, 0x20u, 0x34u, 0x025d4414u, 0u, 0u);
}

void emitRandomTimerActionA_025d91a0(u8* self) {
    emitRandomTimerAction(self, 0x134u, 0x100efdb0u, 0x100efdbcu);
}

void emitRandomTimerActionB_025d9b74(u8* self) {
    emitRandomTimerAction(self, 0x13cu, 0x100efe0cu, 0x100efe18u);
}

void initWeaponParamDefaultsB_02a1506c(u8* self) {
    botw::GuestLocal<std::array<u8, 0x20>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeSafeString(buf + 0x10u, 0x10263a00u);
    writeU32(buf + 0x18u, 0u);
    writeSafeString(buf + 0x00u, 0x10187390u);
    callVoid(0x030b0cb8u, buf + 0x10u, buf + 0x00u);

    writeU32(self + 0x27cu, 3u);
    writeSafeString(buf + 0x08u, 0x10187378u);
    callVoid(0x030b0cb8u, self + 0x280u, buf + 0x08u);
    writeU32(self + 0x28cu, 0u);

    const u32 c0 = readGuestU32(0x10187330u);
    const u32 c1 = readGuestU32(0x10187334u);
    const u32 c2 = readGuestU32(0x10187354u);
    const u32 c3 = readGuestU32(0x10187358u);
    const u32 c4 = readGuestU32(0x1018735cu);
    const u32 c5 = readGuestU32(0x10187360u);
    const u32 c6 = readGuestU32(0x10187364u);
    const u32 c7 = readGuestU32(0x10187368u);
    const u32 c8 = readGuestU32(0x1018736cu);
    const u32 c9 = readGuestU32(0x10187370u);
    const u32 c10 = readGuestU32(0x10187374u);

    writeU32(self + 0x2a8u, c3);
    writeU32(self + 0x2b0u, c4);
    writeU32(self + 0x2c8u, c7);
    writeU32(self + 0x2c4u, c7);
    writeU32(self + 0x2b4u, c1);
    writeU32(self + 0x298u, c0);
    writeU32(self + 0x2a4u, c3);
    writeU32(self + 0x2a0u, c3);
    writeU32(self + 0x2dcu, c1);
    writeU32(self + 0x288u, c2);
    writeU32(self + 0x290u, c0);
    writeU32(self + 0x2c0u, c1);
    writeU32(self + 0x2ccu, c8);
    writeU32(self + 0x2d4u, c1);
    writeU32(self + 0x2e4u, c1);
    writeU32(self + 0x2e0u, c1);
    writeU32(self + 0x2d0u, c1);
    writeU32(self + 0x2e8u, c9);
    writeU32(self + 0x2bcu, c6);
    writeU32(self + 0x2acu, c0);
    writeU32(self + 0x2ecu, c10);
    writeU32(self + 0x2f8u, c1);
    writeU32(self + 0x2f4u, c1);
    writeU32(self + 0x294u, c0);
    writeU32(self + 0x2f0u, c1);
    writeU32(self + 0x2d8u, c1);
    writeU32(self + 0x2fcu, c1);
    writeU32(self + 0x300u, c0);
    writeU32(self + 0x29cu, c0);
    writeU32(self + 0x2b8u, c5);
}

void emitRandomRangeAndPos_025a0bdc(u8* self) {
    const u32 minVal = readU32(readPtr(self + 0x20u));
    const u32 maxVal = readU32(readPtr(self + 0x24u));
    writeU32(self + 0x30u, pickRandomInRangeInclusive(minVal, maxVal));

    u8* actor = readPtr(self);
    writeU32(actor + 0x364u, readU32(actor + 0x364u) & 0xefffffffu);

    botw::GuestLocal<std::array<u8, 0x694>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x10u, 0x20u, 0x34u, 0x025a24b4u);
    writeU32(buf + 0x690u, 0u);

    if (callU32(0x0294e318u, readPtr(self)) == 0u) {
        writeSafeString(buf + 0x08u, 0x100e984cu);
        callVoid(0x030ec7dcu, buf + 0x10u, guestPtr(0x10549dd0u), buf + 0x08u, 0xffffffffu);
        callVoid(0x037b8284u, self, guestPtr(0x100e9858u), buf + 0x10u);
        callVoid(0x0420cd64u, buf + 0x10u, 0x20u, 0x34u, 0x025a2550u, 0u, 0u);
    } else {
        writeSafeString(buf + 0x00u, 0x100e984cu);
        u8* pos = callPtr(0x0294e940u, readPtr(self));
        callVoid(0x030ec7dcu, buf + 0x10u, pos, buf + 0x00u, 0xffffffffu);
        callVoid(0x037b8284u, self, guestPtr(0x100e9858u), buf + 0x10u);
        callVoid(0x0420cd64u, buf + 0x10u, 0x20u, 0x34u, 0x025a2550u, 0u, 0u);
    }
}

void emitTargetActorParamOrCancel_02648ca4(u8* self) {
    botw::GuestLocal<std::array<u8, 0x694>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x10u, 0x20u, 0x34u, 0x026492c4u);
    writeU32(buf + 0x690u, 0u);

    writeSafeString(buf + 0x00u, 0x100ff234u);
    callVoid(0x030ec7dcu, buf + 0x10u, readPtr(self + 0x4cu), buf + 0x00u, 0xffffffffu);

    u8* target = callPtr(0x0294e3b8u, readPtr(self));
    if (target == nullptr) {
        callVoid(0x030ea2e0u, self);
        callVoid(0x0420cd64u, buf + 0x10u, 0x20u, 0x34u, 0x02649360u, 0u, 0u);
        return;
    }

    writeSafeString(buf + 0x00u, 0x100ff228u);
    callVoid(0x030ec8d0u, buf + 0x10u, target, buf + 0x00u, 0xffffffffu);

    callVoid(readU32(readPtr(self + 0x48u) + 0x1cu), self + 0x44u);
    writeSafeString(buf + 0x00u, readU32(self + 0x44u));
    writeSafeString(buf + 0x08u, 0x100ff24cu);
    callVoid(readGuestU32(0x1026392cu), buf + 0x00u);
    callVoid(0x030ec604u, buf + 0x10u, readPtr(buf + 0x00u), buf + 0x08u, 0u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x100ff240u), buf + 0x10u);
    callVoid(0x0420cd64u, buf + 0x10u, 0x20u, 0x34u, 0x02649360u, 0u, 0u);
}

void emitMessageDialogParams_028bcde8(u8* self) {
    botw::GuestLocal<std::array<u8, 0x694>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x10u, 0x20u, 0x34u, 0x028bdf64u);
    writeU32(buf + 0x690u, 0u);

    writeSafeString(buf + 0x00u, 0x10156e50u);
    callVoid(0x030ec604u, buf + 0x10u, nullptr, buf + 0x00u, 10u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10156e98u);
    callVoid(0x030ec860u, buf + 0x10u, 0u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10156e68u);
    callVoid(0x030ec7dcu, buf + 0x10u, readPtr(self + 0x20u), buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10156e5cu);
    callVoid(0x030ec8d0u, buf + 0x10u, readPtr(self + 0x28u), buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10156e74u);
    writeSafeString(buf + 0x08u, 0x10156e8cu);
    callVoid(readGuestU32(0x1026392cu), buf + 0x00u);
    callVoid(0x030ec604u, buf + 0x10u, readPtr(buf + 0x00u), buf + 0x08u, 0u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x10156e48u), buf + 0x10u);
    callVoid(0x0420cd64u, buf + 0x10u, 0x20u, 0x34u, 0x028be000u, 0u, 0u);
}

void emitNamedTargetParamOrCancel_028b7968(u8* self, u8* paramVec) {
    botw::GuestLocal<std::array<u8, 0x694>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x10u, 0x20u, 0x34u, 0x028b8680u);
    writeU32(buf + 0x690u, 0u);

    writeSafeString(buf + 0x00u, 0x1015632cu);
    writeSafeString(buf + 0x08u, 0x1015630cu);
    callVoid(readGuestU32(0x1026392cu), buf + 0x08u);
    callVoid(0x030ec604u, buf + 0x10u, readPtr(buf + 0x08u), buf + 0x00u, 0u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10156320u);
    callVoid(0x030ec7dcu, buf + 0x10u, paramVec, buf + 0x00u, 0xffffffffu);

    u8* target = callPtr(0x0294e3b8u, readPtr(self));
    if (target == nullptr) {
        callVoid(0x030ea2e0u, self);
        callVoid(0x0420cd64u, buf + 0x10u, 0x20u, 0x34u, 0x028b871cu, 0u, 0u);
        return;
    }

    writeSafeString(buf + 0x00u, 0x10156300u);
    callVoid(0x030ec8d0u, buf + 0x10u, target, buf + 0x00u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x1015633cu), buf + 0x10u);
    callVoid(0x0420cd64u, buf + 0x10u, 0x20u, 0x34u, 0x028b871cu, 0u, 0u);
}

void initAndEmitActorStepParam_027a4d88(u8* self) {
    botw::GuestLocal<std::array<u8, 0x69c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* targetComp = readPtr(readPtr(self) + 0x404u);
    if (targetComp != nullptr) {
        writeSafeString(buf + 0x08u, 0x1012f2ecu);
        callVoid(0x030b0cb8u, targetComp + 0x60u, buf + 0x08u);
    }

    writeU32(self + 0xb4u, 1u);
    callVoid(0x027a4aa8u, self);
    callVoid(0x027a4c18u, self);
    callVoid(0x0420cbd8u, buf + 0x18u, 0x20u, 0x34u, 0x027a5d20u);
    writeU32(buf + 0x698u, 0u);

    const f32 stepVal = ppcS32BiasToF32(readU32(self + 0xb4u), 0x1012f2d0u);
    writeSafeString(buf + 0x00u, 0x1012f2f8u);
    callVoid(0x030ec75cu, buf + 0x18u, buf + 0x00u, 0xffffffffu, static_cast<f64>(stepVal));
    callVoid(0x037b8284u, self, guestPtr(0x1012f2f0u), buf + 0x18u);
    callVoid(0x0420cd64u, buf + 0x18u, 0x20u, 0x34u, 0x027a5dbcu, 0u, 0u);
}

void makeRotationMatrix34_0205497c(u8* outMtx, u32 angleX, u32 angleY, u32 angleZ) {
    f32 sinX = 0.0f;
    f32 cosX = 0.0f;
    f32 sinY = 0.0f;
    f32 cosY = 0.0f;
    f32 sinZ = 0.0f;
    f32 cosZ = 0.0f;
    lookupAngleSinCos(angleX, 0x10009220u, 0x1000921cu, sinX, cosX);
    lookupAngleSinCos(angleY, 0x10009220u, 0x1000921cu, sinY, cosY);
    lookupAngleSinCos(angleZ, 0x10009220u, 0x1000921cu, sinZ, cosZ);

    const f32 sinXsinY = sinX * sinY;
    const f32 sinXsinZ = sinX * sinZ;
    const f32 cosXsinZ = cosX * sinZ;
    const f32 cosXcosZ = cosX * cosZ;
    const f32 sinXcosZ = sinX * cosZ;
    const f32 zero = readGuestF32(0x10009208u);

    writeF32(outMtx + 0x00u, cosY * cosZ);
    writeF32(outMtx + 0x04u, std::fmaf(sinXsinY, cosZ, -cosXsinZ));
    writeF32(outMtx + 0x08u, std::fmaf(cosXcosZ, sinY, sinXsinZ));
    writeF32(outMtx + 0x0cu, zero);

    writeF32(outMtx + 0x10u, cosY * sinZ);
    writeF32(outMtx + 0x14u, std::fmaf(sinXsinY, sinZ, cosXcosZ));
    writeF32(outMtx + 0x18u, std::fmaf(cosXsinZ, sinY, -sinXcosZ));
    writeF32(outMtx + 0x1cu, zero);

    writeF32(outMtx + 0x20u, -sinY);
    writeF32(outMtx + 0x24u, sinX * cosY);
    writeF32(outMtx + 0x28u, cosX * cosY);
    writeF32(outMtx + 0x2cu, zero);
}

u32 lookupActorDataEntry_0249d3b4(u8* outInfo, u8* actorNameStr) {
    u8* mgr = readGuestPtr(0x1046ca84u);
    if (mgr == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> entryBuf;
    u8* entry = entryBuf.ptr()->data();

    callVoid(0x0396bd98u, entry);
    callVoid(readU32(readPtr(actorNameStr + 0x04u) + 0x1cu), actorNameStr);
    if (callU32(0x0310e564u, mgr, entry, readPtr(actorNameStr), 1u) == 0u) {
        return 0u;
    }

    *(outInfo + 0x31u) = 1u;
    writeU32(outInfo + 0x00u, callU32(0x0310d5bcu, entry));
    writeU32(outInfo + 0x04u, callU32(0x0310d5d0u, entry));
    writeU32(outInfo + 0x08u, callU32(0x0310d5e4u, entry));
    writeU32(outInfo + 0x0cu, callU32(0x0310d5f8u, entry));
    writeU32(outInfo + 0x14u, callU32(0x0310d60cu, entry));
    writeU32(outInfo + 0x18u, callU32(0x0310d620u, entry));
    writeF32(outInfo + 0x1cu, callF32(0x0310d634u, entry));
    writeF32(outInfo + 0x20u, callF32(0x0310d64cu, entry));
    *(outInfo + 0x24u) = static_cast<u8>(callU32(0x0310d664u, entry));
    *(outInfo + 0x25u) = static_cast<u8>(callU32(0x0310d678u, entry));
    writeF32(outInfo + 0x28u, callF32(0x0310d68cu, entry));
    writeF32(outInfo + 0x2cu, callF32(0x0310d6a4u, entry));
    *(outInfo + 0x30u) = static_cast<u8>(callU32(0x0310d6bcu, entry));
    return 1u;
}

u32 loadIndexedActorActionParams_02959614(u8* outEntry, u8* paramPack, s32 index) {
    botw::GuestLocal<std::array<u8, 0x5c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* keyView = buf + 0x00u;
    u8* fmtStr = buf + 0x08u;
    u8* fmtBody = buf + 0x14u;

    writePtr(fmtStr + 0x00u, fmtBody);
    writeU32(fmtStr + 0x04u, 0u);
    writeU32(fmtStr + 0x08u, 0x40u);
    *fmtBody = readGuestU8(0x10263a00u);

    const std::array<std::pair<u32, u32>, 4> fields = {{
        {0x1016d794u, 0x10u},
        {0x1016d7a8u, 0x00u},
        {0x1016d784u, 0x08u},
        {0x1016d7b4u, 0x18u},
    }};

    for (const auto& [fmtAddr, outOffset] : fields) {
        callVoid(0x030b1cd4u, fmtStr, guestPtr(fmtAddr), index + 1);
        writeSafeString(keyView, readU32(fmtStr));
        callVoid(0x030e9aa8u, paramPack, outEntry + outOffset, keyView);
    }

    return 0u;
}

void updatePhysicsVerticalAccel_0240f4b0(u8* self) {
    u8* actor = readPtr(self);
    u8* phys = callPtr(0x037966a8u, actor);
    if (phys == nullptr) {
        return;
    }

    callVoid(0x02b16ef0u, phys);
    actor = readPtr(self);

    botw::GuestLocal<std::array<u8, 0x10>> localBuf;
    u8* buf = localBuf.ptr()->data();

    const f32 curVelY = readF32(actor + 0x260u);
    const f32 targetY = (*(actor + 0x437u) == 0u)
                            ? readGuestF32(0x100acf48u)
                            : (readF32(actor + 0x474u) - readF32(actor + 0x214u));
    const f32 p3 = readF32(readPtr(self + 0x104u));
    const f32 p4 = readF32(readPtr(self + 0x100u));
    const f32 p5 = readF32(readPtr(self + 0x108u));
    const f32 p6 = readF32(readPtr(self + 0x10cu));
    const f32 p7 = readF32(readPtr(self + 0x110u));

    callVoid(0x029564b0u, buf + 0x00u, curVelY, targetY, p3, p4, p5, p6, p7);

    actor = readPtr(self);
    writeU32(buf + 0x04u, readU32(actor + 0x25cu));
    writeU32(buf + 0x08u, readU32(buf + 0x00u));
    writeU32(buf + 0x0cu, readU32(actor + 0x264u));
    callVoid(0x02b738c8u, phys, buf + 0x04u);
}

bool initActorEffectHandle_020346e4(u8* self, u8* actor, u8* param) {
    if (readPtr(self + 0x20u) != nullptr) {
        return true;
    }

    u8* effectRes = callPtr(0x03464be4u, param, actor);
    writePtr(self + 0x20u, effectRes);
    if (effectRes == nullptr) {
        return false;
    }

    botw::GuestLocal<std::array<u8, 0x2c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writePtr(buf + 0x00u, effectRes);
    writeU32(buf + 0x04u, readU32(param + 0x58u));
    writeU32(buf + 0x08u, readU32(param + 0x5cu));
    writeU32(buf + 0x0cu, readU32(param + 0x60u));
    writeU32(buf + 0x10u, readU32(param + 0x4cu));
    writeU32(buf + 0x14u, readU32(param + 0x50u));
    writeU32(buf + 0x18u, readU32(param + 0x54u));
    const u32 defaultVal = readGuestU32(0x10006b00u);
    writeU32(buf + 0x1cu, defaultVal);
    writeU32(buf + 0x20u, defaultVal);
    writeU32(buf + 0x24u, readU32(param + 0x68u));
    writeU32(buf + 0x28u, readU32(param + 0x64u));

    u8* handle = callPtr(0x0346312cu, buf, actor);
    writePtr(self + 0x24u, handle);
    return handle != nullptr;
}

} // namespace uking

BOTW_EXPORT(0x025d4b90, &uking::emitRandomWaitTimeAndPos_025d4b90);
BOTW_EXPORT(0x025d5b68, &uking::emitRandomGuardTimeAndPos_025d5b68);
BOTW_EXPORT(0x029dc4fc, &uking::loadActorAIParams_029dc4fc);
BOTW_EXPORT(0x02a16f0c, &uking::initWeaponParamDefaultsA_02a16f0c);
BOTW_EXPORT(0x0211688c, &uking::beltConveyorEnter_0211688c);
BOTW_EXPORT(0x0243fa5c, &uking::triggerNamedAttack_0243fa5c);
BOTW_EXPORT(0x025d3f30, &uking::emitRandomChaseTimeAndVec_025d3f30);
BOTW_EXPORT(0x025d91a0, &uking::emitRandomTimerActionA_025d91a0);
BOTW_EXPORT(0x025d9b74, &uking::emitRandomTimerActionB_025d9b74);
BOTW_EXPORT(0x02a1506c, &uking::initWeaponParamDefaultsB_02a1506c);
BOTW_EXPORT(0x025a0bdc, &uking::emitRandomRangeAndPos_025a0bdc);
BOTW_EXPORT(0x02648ca4, &uking::emitTargetActorParamOrCancel_02648ca4);
BOTW_EXPORT(0x028bcde8, &uking::emitMessageDialogParams_028bcde8);
BOTW_EXPORT(0x028b7968, &uking::emitNamedTargetParamOrCancel_028b7968);
BOTW_EXPORT(0x027a4d88, &uking::initAndEmitActorStepParam_027a4d88);
BOTW_EXPORT(0x0205497c, &uking::makeRotationMatrix34_0205497c);
BOTW_EXPORT(0x0249d3b4, &uking::lookupActorDataEntry_0249d3b4);
BOTW_EXPORT(0x02959614, &uking::loadIndexedActorActionParams_02959614);
BOTW_EXPORT(0x0240f4b0, &uking::updatePhysicsVerticalAccel_0240f4b0);
BOTW_EXPORT(0x020346e4, &uking::initActorEffectHandle_020346e4);
