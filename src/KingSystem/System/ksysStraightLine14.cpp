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

template <std::size_t N> struct GuestFixedSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
    botw::be<u32> capacity;
    std::array<u8, N> buffer;
};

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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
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

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<botw::gptr<u8>*>(p) = v; }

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

[[maybe_unused]] inline u32 resolveSubSystemTag(u32 strAddr, u32 lookupFnAddr) {
    botw::GuestLocal<GuestSafeString> strTmp;
    strTmp->cstr = strAddr;
    strTmp->vtbl = 0x10263910u;
    callVoid(readGuestU32(0x10263910u + 0x1cu), strTmp.ptr());
    const u32 hash = callU32(0x030c5d30u, guestPtr(static_cast<u32>(strTmp->cstr)));
    u8* mgr = readGuestPtr(0x1046d5b0u);
    u8* table = readPtr(readPtr(mgr + 0x70cu));
    const u32 id = callU32(lookupFnAddr, table, hash);
    return (readU32(mgr + 0x740u) << 24) | id;
}

[[maybe_unused]] inline f32 rsqrtFast(f32 x, u32 threeAddr, u32 halfAddr) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 halfEst = est * readGuestF32(halfAddr);
    const f32 sq = est * est;
    const f32 nr = std::fmaf(-sq, x, readGuestF32(threeAddr));
    return nr * halfEst;
}

[[maybe_unused]] inline f64 u32ToF64Sub(u32 val, u32 biasAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | static_cast<u64>(val);
    return std::bit_cast<f64>(bits) - readGuestF64(biasAddr);
}

[[maybe_unused]] inline f64 s32ToF64Sub(u32 val, u32 biasAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | static_cast<u64>(val ^ 0x80000000u);
    return std::bit_cast<f64>(bits) - readGuestF64(biasAddr);
}

[[maybe_unused]] inline void initRigidBodyCommonDefaults(u8* buf, u32 shapeType) {
    const u32 zeroF32 = readGuestU32(0x102ca360u);
    const u32 oneF32 = readGuestU32(0x102ca364u);
    const u32 halfF32 = readGuestU32(0x102ca368u);
    const u32 initF32 = readGuestU32(0x102ca35cu);
    const u32 negOneF32 = readGuestU32(0x102ca36cu);

    writeU32(buf + 0x00u, 0x102ca25cu);
    writeU32(buf + 0x04u, shapeType);
    writeU32(buf + 0x08u, 0u);
    writeU32(buf + 0x0cu, zeroF32);
    writeU32(buf + 0x10u, readGuestU32(0x10549e00u));
    writeU32(buf + 0x14u, readGuestU32(0x10549e04u));
    writeU32(buf + 0x18u, readGuestU32(0x10549e08u));
    writeU32(buf + 0x1cu, readGuestU32(0x10549dd0u));
    writeU32(buf + 0x20u, readGuestU32(0x10549dd4u));
    writeU32(buf + 0x24u, readGuestU32(0x10549dd8u));
    writeU32(buf + 0x28u, initF32);
    writeU32(buf + 0x2cu, oneF32);
    writeU32(buf + 0x30u, zeroF32);
    writeU32(buf + 0x34u, zeroF32);
    writeU32(buf + 0x38u, halfF32);
    writeU32(buf + 0x3cu, halfF32);
    writeU32(buf + 0x40u, negOneF32);
    writeU32(buf + 0x44u, zeroF32);
    writeU32(buf + 0x48u, zeroF32);
    writeU32(buf + 0x4cu, zeroF32);
    writeU32(buf + 0x50u, zeroF32);
    writeU32(buf + 0x54u, zeroF32);
    writeU32(buf + 0x58u, zeroF32);
    writeU8(buf + 0x5cu, 1u);
    writeU8(buf + 0x5du, 0u);
    writeU8(buf + 0x5eu, 0u);
    writeU32(buf + 0x60u, 0u);
    writeU32(buf + 0x64u, 0u);
    writeU32(buf + 0x68u, 0x0fu);
    writeU32(buf + 0x6cu, 0u);
    writeU32(buf + 0x70u, 0u);
    writeU32(buf + 0x74u, 0x80000000u);
    writeU8(buf + 0x78u, 0u);
    writeU8(buf + 0x79u, 0u);
    writeU8(buf + 0x7au, 0u);
    writeU8(buf + 0x7bu, 0u);
    writeU8(buf + 0x7cu, 0u);
}

[[maybe_unused]] inline void populateRigidBodyCommonFields(u8* body, u8* buf, u8* heap) {
    botw::GuestLocal<GuestSafeString> nameTmp;
    callVoid(0x03485b3cu, body, nameTmp.ptr());
    callVoid(readGuestU32(static_cast<u32>(nameTmp->vtbl) + 0x1cu), nameTmp.ptr());
    writeU32(buf + 0x00u, static_cast<u32>(nameTmp->cstr));
    writeU32(buf + 0x08u, callU32(0x0348609cu, body));
    writeF32(buf + 0x0cu, callF32(0x0348cd20u, body));

    botw::GuestLocal<std::array<botw::be<u32>, 3>> vecTmp;
    callVoid(0x0348ce18u, vecTmp.ptr()->data(), body);
    writeU32(buf + 0x10u, static_cast<u32>((*vecTmp)[0]));
    writeU32(buf + 0x14u, static_cast<u32>((*vecTmp)[1]));
    writeU32(buf + 0x18u, static_cast<u32>((*vecTmp)[2]));

    callVoid(0x03488cbcu, vecTmp.ptr()->data(), body);
    writeU32(buf + 0x1cu, static_cast<u32>((*vecTmp)[0]));
    writeU32(buf + 0x20u, static_cast<u32>((*vecTmp)[1]));
    writeU32(buf + 0x24u, static_cast<u32>((*vecTmp)[2]));

    writeF32(buf + 0x28u, callF32(0x0348cebcu, body));
    writeF32(buf + 0x2cu, callF32(0x0348cf5cu, body));
    writeF32(buf + 0x30u, callF32(0x0348d008u, body));
    writeF32(buf + 0x34u, callF32(0x0348846cu, body));
    writeF32(buf + 0x38u, callF32(0x03488c2cu, body));
    writeF32(buf + 0x3cu, callF32(0x03488c5cu, body));
    writeF32(buf + 0x58u, callF32(0x0348f098u, body));

    const u32 flags = readU32(body + 0x50u);
    writeU8(buf + 0x5cu, (flags & 0x02000000u) == 0u ? 1u : 0u);
    writeU8(buf + 0x5du, (flags & 0x80u) != 0u ? 1u : 0u);
    writePtr(buf + 0x60u, heap);
    writeU32(buf + 0x64u, callU32(0x03487148u, body));
    writeU32(buf + 0x68u, callU32(0x03487488u, body));
    writeU32(buf + 0x70u, readU32(body + 0x58u));

    if ((flags & 1u) == 0u) {
        writeF32(buf + 0x40u, callF32(0x0348d0b0u, body));
        writeF32(buf + 0x44u, callF32(0x0348e684u, body));
        writeF32(buf + 0x50u, callF32(0x0348db58u, body));
        writeF32(buf + 0x54u, callF32(0x0348dbfcu, body));
        writeF32(buf + 0x54u, callF32(0x0348dbfcu, body));
        writeF32(buf + 0x48u, callF32(0x0348e4e4u, body));
        writeF32(buf + 0x4cu, callF32(0x0348e5c8u, body));
    }
}

[[maybe_unused]] inline void buildRigidBodyParamAB(u8* body, u8* outBuf, u8* heap, u32 finalFn) {
    botw::GuestLocal<std::array<u8, 0xc0>> params;
    u8* buf = params.ptr()->data();

    initRigidBodyCommonDefaults(buf, 2u);
    const u32 extraF32 = readGuestU32(0x102ca370u);
    writeU32(buf + 0x80u, 0x102ca284u);
    writeU32(buf + 0x84u, extraF32);
    writeU32(buf + 0x88u, extraF32);
    writeU32(buf + 0x8cu, extraF32);
    writeU32(buf + 0x90u, readGuestU32(0x10549dd0u));
    writeU32(buf + 0x94u, readGuestU32(0x10549dd4u));
    writeU32(buf + 0x98u, readGuestU32(0x10549dd8u));
    writeU32(buf + 0x9cu, readGuestU32(0x10549dd0u));
    writeU32(buf + 0xa0u, readGuestU32(0x10549dd4u));
    writeU32(buf + 0xa4u, readGuestU32(0x10549dd8u));
    writeU32(buf + 0xa8u, readGuestU32(0x102ca364u));
    writeU32(buf + 0xacu, 0u);
    callVoid(readGuestU32(readGuestU32(0x10549ff0u) + 0x1cu), guestPtr(0x10549fecu));
    writeU32(buf + 0xb0u, readGuestU32(0x10549fecu));
    writeU32(buf + 0xb4u, 0u);
    writeU32(buf + 0xb8u, 0u);
    writeU8(buf + 0xbcu, 0u);
    writeU32(buf + 0x80u, 0x102ca2f4u);

    populateRigidBodyCommonFields(body, buf, heap);
    u8* owner = callPtr(0x03492898u, body);
    callVoid(finalFn, owner, buf, outBuf, heap);
}

[[maybe_unused]] inline void initCreateBodyDefaults(u8* buf, u32 vtblBase, u32 vtblSub, u32 fZero,
                                                    u32 fSubA, u32 fSubB, u32 fSubC, u32 fSubD) {
    writeU32(buf + 0x00u, vtblBase);
    writeU32(buf + 0x04u, 0u);
    writeU32(buf + 0x08u, 0u);
    writeU32(buf + 0x0cu, fZero);
    writeU32(buf + 0x10u, readGuestU32(0x10549e00u));
    writeU32(buf + 0x14u, readGuestU32(0x10549e04u));
    writeU32(buf + 0x18u, readGuestU32(0x10549e08u));
    writeU32(buf + 0x1cu, readGuestU32(0x10549dd0u));
    writeU32(buf + 0x20u, readGuestU32(0x10549dd4u));
    writeU32(buf + 0x24u, readGuestU32(0x10549dd8u));
    writeU32(buf + 0x28u, fSubA);
    writeU32(buf + 0x2cu, fSubB);
    writeU32(buf + 0x30u, fZero);
    writeU32(buf + 0x34u, fZero);
    writeU32(buf + 0x38u, fSubC);
    writeU32(buf + 0x3cu, fSubC);
    writeU32(buf + 0x40u, fSubD);
    writeU32(buf + 0x44u, fZero);
    writeU32(buf + 0x48u, fZero);
    writeU32(buf + 0x4cu, fZero);
    writeU32(buf + 0x50u, fZero);
    writeU32(buf + 0x54u, fZero);
    writeU32(buf + 0x58u, fZero);
    writeU8(buf + 0x5cu, 1u);
    writeU8(buf + 0x5du, 0u);
    writeU8(buf + 0x5eu, 0u);
    writeU32(buf + 0x60u, 0u);
    writeU32(buf + 0x64u, 0u);
    writeU32(buf + 0x68u, 0x0fu);
    writeU32(buf + 0x6cu, 0u);
    writeU32(buf + 0x70u, 0u);
    writeU32(buf + 0x74u, 0x80000000u);
    writeU8(buf + 0x78u, 0u);
    writeU8(buf + 0x79u, 0u);
    writeU8(buf + 0x7au, 0u);
    writeU8(buf + 0x7bu, 0u);
    writeU8(buf + 0x7cu, 0u);
    writeU32(buf + 0x80u, vtblSub);
    writeU32(buf + 0x84u, readGuestU32(0x10549dd0u));
    writeU32(buf + 0x88u, readGuestU32(0x10549dd4u));
    writeU32(buf + 0x8cu, readGuestU32(0x10549dd8u));
    writeU32(buf + 0x90u, fZero);
    writeU32(buf + 0x94u, 0u);
    callVoid(readGuestU32(readGuestU32(0x10549ff0u) + 0x1cu), guestPtr(0x10549fecu));
    writeU32(buf + 0x98u, readGuestU32(0x10549fecu));
    writeU32(buf + 0x9cu, 0u);
    writeU32(buf + 0xa0u, 0u);
    writeU8(buf + 0xa4u, 0u);
}

[[maybe_unused]] inline u8* lookupMaterialNameImpl(u8* self, const u8* pos, u32 queryFn,
                                                   bool hasExtraZeroArg) {
    botw::GuestLocal<botw::be<s32>> outIndex;
    botw::GuestLocal<botw::be<u32>> outMask;
    botw::GuestLocal<std::array<botw::be<u32>, 2>> xz;
    *outIndex.ptr() = 0;
    *outMask.ptr() = 0u;
    (*xz)[0] = readU32(pos + 0x00u);
    (*xz)[1] = readU32(pos + 0x08u);

    const s32 hit = hasExtraZeroArg ? callS32(queryFn, outIndex.ptr(), outMask.ptr(),
                                              xz.ptr()->data(), readPtr(self + 0x80u), 0u)
                                    : callS32(queryFn, outIndex.ptr(), outMask.ptr(),
                                              xz.ptr()->data(), readPtr(self + 0x80u));

    botw::GuestLocal<std::array<botw::be<u32>, 4>> matMask;
    botw::GuestLocal<botw::be<s32>> argIdx;
    botw::GuestLocal<botw::be<u32>> argB;
    botw::GuestLocal<botw::be<u32>> argC;
    *argB.ptr() = 0u;
    *argC.ptr() = 0u;

    if (hit != 0) {
        *argIdx.ptr() = static_cast<s32>(*outIndex.ptr());
        callVoid(0x0333bbd8u, matMask.ptr()->data(), argIdx.ptr(), static_cast<u32>(*outMask.ptr()),
                 argB.ptr(), argC.ptr(), 1u);
    } else if (static_cast<s32>(*outIndex.ptr()) == -1) {
        *argIdx.ptr() = 0;
        callVoid(0x0333bbd8u, matMask.ptr()->data(), argIdx.ptr(), 0u, argB.ptr(), argC.ptr(), 1u);
    } else {
        *argIdx.ptr() = 0;
        callVoid(0x0333bbd8u, matMask.ptr()->data(), argIdx.ptr(), static_cast<u32>(*outMask.ptr()),
                 argB.ptr(), argC.ptr(), 1u);
    }

    u8* namePtr = readPtr(reinterpret_cast<const u8*>(matMask.ptr()->data()));
    callVoid(0x0333bcecu, matMask.ptr()->data(), 2u);
    return namePtr;
}

} // namespace

namespace ksys {

void updateWheelParticle_0387afd4(u8* param) {
    u8* actor = readPtr(param + 0x08u);
    if (actor == nullptr) {
        return;
    }
    if (readU32(actor + 0x40u) == 0u && readU32(actor + 0x44u) == 0u) {
        return;
    }
    u8* outMask = readPtr(param + 0x00u);
    if (outMask == nullptr) {
        return;
    }

    writeU32(outMask, readU32(outMask) | 1u);

    const u32 slotIdx = readU32(param + 0x14u);
    u8* posEntry = readPtr(actor + 0x144u) + slotIdx * 0x30u;
    botw::GuestLocal<std::array<botw::be<u32>, 3>> posVec;
    (*posVec)[0] = readU32(posEntry + 0x00u);
    (*posVec)[1] = readU32(posEntry + 0x04u);
    (*posVec)[2] = readU32(posEntry + 0x08u);

    botw::GuestLocal<std::array<u8, 52>> mat;
    callVoid(0x03c6fe5cu, actor + 0x22cu, mat.ptr()->data());
    callVoid(0x03c6fdb4u, mat.ptr()->data(), posVec.ptr()->data(), posVec.ptr()->data());

    u8* actorCur = readPtr(param + 0x08u);
    u8* boneEntry = readPtr(actorCur + 0x15cu) + readU32(param + 0x14u) * 0xb0u;
    u8* model = readPtr(actorCur + 0x74u);

    botw::GuestLocal<std::array<botw::be<f32>, 3>> velVec;
    callVoid(0x03b5de40u, readF32(param + 0x10u), readF32(param + 0x0cu), velVec.ptr()->data(),
             readPtr(actorCur + 0x188u), boneEntry, boneEntry + 0x10u);

    const f32 vx = (*velVec)[0] * readF32(model + 0xf4u);
    const f32 vy = (*velVec)[1] * readF32(model + 0xf8u);
    const f32 vz = (*velVec)[2] * readF32(model + 0xfcu);

    u8* actorLatest = readPtr(param + 0x08u);
    u8* latestBone = readPtr(actorLatest + 0x15cu) + readU32(param + 0x14u) * 0xb0u;
    botw::GuestLocal<std::array<botw::be<f32>, 4>> quatVec;
    callVoid(0x03b5e234u, readF32(actorLatest + 0x4b4u), readF32(param + 0x10u),
             readF32(param + 0x0cu), quatVec.ptr()->data(), readPtr(actorLatest + 0x188u),
             latestBone + 0x10u, actorLatest + 0x42cu, actorLatest + 0x484u);

    const f32 q0 = static_cast<f32>((*quatVec)[0]);
    const f32 q3 = static_cast<f32>((*quatVec)[3]);
    (void)vx;
    (void)vz;

    const f32 argF1 = vy * readGuestF32(0x1032b0c4u);
    const f32 argF2 =
        q0 * ((q3 * readF32(actor + 0x6cu)) * readF32(readPtr(actor + 0x74u) + 0xccu));
    callVoid(0x0362d86cu, argF1, argF2, outMask, posVec.ptr()->data());
}

void queryActorMaterialEffect_0336dc78(u8* unusedSelf, u8* actor) {
    (void)unusedSelf;
    botw::GuestLocal<botw::be<u32>> maskFlag;
    *maskFlag.ptr() = 0x0fu;

    botw::GuestLocal<std::array<u8, 92>> rayQuery;
    callVoid(0x034cc1f8u, rayQuery.ptr()->data(), 0u, maskFlag.ptr());

    botw::GuestLocal<std::array<botw::be<f32>, 3>> startPos;
    botw::GuestLocal<std::array<botw::be<f32>, 3>> endPos;
    const f32 posX = readF32(actor + 0x204u);
    const f32 posY = readF32(actor + 0x214u) + readGuestF32(0x102b5fd0u);
    const f32 posZ = readF32(actor + 0x224u);
    (*startPos)[0] = posX;
    (*startPos)[1] = posY;
    (*startPos)[2] = posZ;
    (*endPos)[0] = posX;
    (*endPos)[1] = posY - readGuestF32(0x102b5fccu);
    (*endPos)[2] = posZ;

    callVoid(0x034c9dbcu, rayQuery.ptr()->data(), startPos.ptr()->data());
    callVoid(0x034c9dd8u, rayQuery.ptr()->data(), endPos.ptr()->data());

    botw::GuestLocal<std::array<botw::be<u32>, 4>> layerArgs;
    (*layerArgs)[0] = 8u;
    callVoid(0x034c9b4cu, rayQuery.ptr()->data(), &(*layerArgs)[0]);
    (*layerArgs)[1] = 6u;
    callVoid(0x034c9b4cu, rayQuery.ptr()->data(), &(*layerArgs)[1]);
    (*layerArgs)[2] = 10u;
    callVoid(0x034c9b4cu, rayQuery.ptr()->data(), &(*layerArgs)[2]);
    (*layerArgs)[3] = 2u;
    callVoid(0x034c9b4cu, rayQuery.ptr()->data(), &(*layerArgs)[3]);

    if (callS32(0x034cc2ccu, rayQuery.ptr()->data(), 0u) != 0) {
        botw::GuestLocal<std::array<u8, 12>> hitInfo;
        callVoid(0x034c9f68u, rayQuery.ptr()->data(), hitInfo.ptr()->data());
        const u32 matBits = readU32(rayQuery.ptr()->data() + 0x58u);
        const u32 matId = matBits & 0x3fu;
        const u32 subId = (matBits >> 6) & 0x0fu;
        const u32 mapped = callU32(0x0383a3a0u, readGuestPtr(0x1047c6e0u), matId, subId);

        u8* xlink = readPtr(actor + 0x398u);
        u8* instA = readPtr(xlink + 0x40u);
        if (instA != nullptr) {
            callVoid(0x03b9fc80u, instA, 0u, matId);
            callVoid(0x03b9fc80u, instA, 1u, mapped);
            xlink = readPtr(actor + 0x398u);
        }
        u8* instB = readPtr(xlink + 0x44u);
        if (instB != nullptr) {
            callVoid(0x03b9fc80u, instB, 0u, matId);
            callVoid(0x03b9fc80u, instB, 1u, mapped);
        }
    }

    callVoid(0x034cc278u, rayQuery.ptr()->data(), 2u);
}

s32 enqueueResourceLoadTask_034f5e88(u8* self, u8* req) {
    u8* entry = readPtr(req + 0x04u);
    const u32 ctxArg = readU32(entry + 0x14u);
    u8* token = callPtr(0x034fbfbcu, entry);
    callVoid(0x034fc10cu, entry);

    botw::GuestLocal<std::array<u8, 12>> taskWrapper;
    botw::GuestLocal<std::array<u8, 104>> taskParams;
    u8* wp = taskWrapper.ptr()->data();
    u8* tp = taskParams.ptr()->data();

    writeU8(tp + 0x28u, 1u);
    writeU8(tp + 0x2bu, 1u);
    writeU32(tp + 0x30u, 0u);
    writeU32(tp + 0x64u, 0x10263910u);
    writeU32(tp + 0x40u, 0x10263910u);
    writeU32(tp + 0x60u, 0x10263a00u);
    writeU32(tp + 0x24u, 0x102d03a8u);

    const bool noFlag1 = readU8(req + 0x01u) == 0u;
    writeU32(tp + 0x50u, 0u);
    writeU8(tp + 0x29u, 0u);
    writeU32(tp + 0x58u, 0u);
    writeU32(tp + 0x34u, 0u);
    writeU32(tp + 0x5cu, 0u);
    writeU32(tp + 0x08u, 0u);
    writeU8(tp + 0x2au, 0u);
    writeU32(tp + 0x18u, 0u);
    writeU32(tp + 0x20u, 0x10263910u);
    writeU32(tp + 0x14u, 0u);
    writeU32(tp + 0x44u, 0u);
    writeU8(tp + 0x2cu, 0u);
    writeU32(tp + 0x4cu, 0x10263910u);
    writeU32(tp + 0x3cu, 0x10263a00u);
    writeU32(tp + 0x1cu, 0x10263a00u);
    writeU32(tp + 0x10u, 0u);
    writeU32(tp + 0x38u, 0u);
    writeU32(tp + 0x48u, 0x10263a00u);
    writeU32(tp + 0x04u, readU32(self + 0x28u));
    writePtr(tp + 0x0cu, self + 0xf4u);
    writeU8(tp + 0x02u, 5u);
    writeU8(tp + 0x01u, noFlag1 ? 0u : 1u);
    writeU8(tp + 0x00u, noFlag1 ? 0u : 1u);
    writeU32(tp + 0x54u, ctxArg);

    botw::GuestLocal<GuestSafeString> taskName;
    taskName->cstr = 0x102d06e8u;
    taskName->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, tp + 0x1cu, taskName.ptr());

    writeU32(wp + 0x00u, 0u);
    writePtr(wp + 0x04u, tp);
    writeU32(wp + 0x08u, 0u);

    s32 result = 1;
    if (readU8(req + 0x00u) == 0u) {
        result = callS32(0x037d93b8u, readPtr(self + 0x24u), wp);
        if (result == 0) {
            botw::GuestLocal<botw::gptr<u8>> tokenLocal;
            *tokenLocal.ptr() = token;
            callVoid(0x034fc180u, entry, ctxArg, tokenLocal.ptr());
        }
    } else {
        callVoid(0x037d9294u, readPtr(self + 0x24u), wp);
    }
    return result;
}

void logActorDebugMetric_03434380(u8* param1, u8* param2, u8* param3, u8* actor, u8* valPtr) {
    botw::GuestLocal<GuestFixedSafeString<64>> actorName;
    actorName->cstr = toGuestAddr(actorName->buffer.data());
    actorName->vtbl = 0x10263950u;
    actorName->capacity = 0x40u;
    callVoid(0x030b0fbcu, actorName.ptr());
    actorName->buffer[0] = readGuestU8(0x10263a00u);

    botw::GuestLocal<botw::be<u32>> zeroArg;
    *zeroArg.ptr() = 0u;
    actorName->vtbl = 0x102c5a84u;
    callVoid(0x034456b8u, actorName.ptr(), zeroArg.ptr(), actor);
    callVoid(readGuestU32(static_cast<u32>(actorName->vtbl) + 0x1cu), actorName.ptr());

    botw::GuestLocal<std::array<u8, 76>> labelA;
    callVoid(0x0343f684u, labelA.ptr()->data(), guestPtr(0x102c5f48u),
             static_cast<u32>(actorName->cstr));
    botw::GuestLocal<botw::be<u32>> handleA;
    *handleA.ptr() = callU32(0x0398a7bcu, param3, 1u, labelA.ptr()->data());
    const f32 valA = static_cast<f32>(s32ToF64Sub(readU32(actor + 0x908u), 0x102c5d08u));
    callVoid(0x034332b0u, valA, param1, param2, param3, readU32(valPtr), handleA.ptr());

    callVoid(readGuestU32(static_cast<u32>(actorName->vtbl) + 0x1cu), actorName.ptr());
    botw::GuestLocal<std::array<u8, 80>> labelB;
    callVoid(0x0343f684u, labelB.ptr()->data(), guestPtr(0x102c5f58u),
             static_cast<u32>(actorName->cstr));
    botw::GuestLocal<botw::be<u32>> handleB;
    *handleB.ptr() = callU32(0x0398a7bcu, param3, 1u, labelB.ptr()->data());
    u32 rawB = readU32(actor + 0x918u);
    if (rawB == 0xffffffffu) {
        rawB = readU32(actor + 0x908u);
    }
    const f32 valB = static_cast<f32>(s32ToF64Sub(rawB, 0x102c5d08u));
    callVoid(0x034332b0u, valB, param1, param2, param3, readU32(valPtr), handleB.ptr());
}

void initAocPathTable_03168874() {
    static constexpr std::array<u32, 16> kPathAddrs = {
        0x10289800u, 0x102898f4u, 0x10289818u, 0x10289830u, 0x10289918u, 0x1028993cu,
        0x10289960u, 0x10289860u, 0x10289984u, 0x102899a8u, 0x10289888u, 0x102898acu,
        0x102898d0u, 0x102899ccu, 0x102899f0u, 0x10289848u,
    };

    writeGuestU32(0x1054b648u, 0u);
    writeGuestU32(0x1054b64cu, readGuestU32(0x102897f8u));
    writeGuestU32(0x1054b650u, readGuestU32(0x102897fcu));
    writeGuestU32(0x1054b654u, 0x008004efu);

    for (u32 i = 0; i < 16u; ++i) {
        const u32 entryAddr = 0x1046cd68u + i * 0x0cu;
        writeGuestU32(entryAddr + 0x04u, kPathAddrs[i]);
        writeGuestU32(entryAddr + 0x08u, 0x10263910u);
    }

    callVoid(0x0420ce6cu, guestPtr(0x1046cd54u));
    writeGuestU32(0x1054b640u, 0x10u);
    writeGuestU32(0x1054b644u, 0x1046cd68u);
}

void buildQuadtreeTiles_036f178c(u8* self, u8* vtxBase, u8* idxBase) {
    const u32 width = readU32(self + 0x24u);
    const u32 halfW = width >> 1;
    const u32 height = readU32(self + 0x28u);
    const u32 halfH = height >> 1;

    u8* outIdx = idxBase + readS32(self + 0x14u) * 2;
    u8* outVtx = vtxBase + readS32(self + 0x0cu) * 8;
    writeU32(self + 0x1cu, readU32(self + 0x1cu) | 0x80000000u);

    const s32 q0 = readS32(self + 0x2cu);
    const s32 q1 = readS32(self + 0x34u);
    const s32 q2 = readS32(self + 0x3cu);
    const s32 q3 = readS32(self + 0x44u);

    callVoid(0x03928448u, self, outVtx + q0 * 8, 0u, halfW, 0u, halfH);
    callVoid(0x03928448u, self, outVtx + q1 * 8, halfW, width, 0u, halfH);
    callVoid(0x03928448u, self, outVtx + q2 * 8, 0u, halfW, halfH, height);
    callVoid(0x03928448u, self, outVtx + q3 * 8, halfW, width, halfH, height);

    callVoid(0x03928508u, self, outIdx + readS32(self + 0x4cu) * 2, 0u, halfW, 0u, halfH,
             readU32(self + 0x2cu));
    callVoid(0x03928508u, self, outIdx + readS32(self + 0x54u) * 2, halfW, width, 0u, halfH,
             readU32(self + 0x34u));
    callVoid(0x03928508u, self, outIdx + readS32(self + 0x5cu) * 2, 0u, halfW, halfH, height,
             readU32(self + 0x3cu));
    callVoid(0x03928508u, self, outIdx + readS32(self + 0x64u) * 2, halfW, width, halfH, height,
             readU32(self + 0x44u));
}

void updateLodSliceRanges_036c5258(u8* self, s32 level, u8* lodTable) {
    if (level == 0) {
        const f32 countF = static_cast<f32>(u32ToF64Sub(readU32(self), 0x10306220u));
        const f32 num = readGuestF32(0x10305d90u);
        const f32 inv = num / countF;
        const f32 nearVal = num - inv;
        const f32 farVal = inv * readGuestF32(0x10306218u);
        writeF32(self + 0x24u, nearVal);
        writeF32(self + 0x28u, nearVal);
        writeF32(self + 0x2cu, farVal);
        writeF32(self + 0x30u, farVal);
        callVoid(0x036c50acu, self, 0, lodTable);
        return;
    }

    const f32 initA = readGuestF32(0x10305d84u);
    const f32 initB = readGuestF32(0x10305d88u);

    botw::GuestLocal<botw::be<u8>> flagOut;
    botw::GuestLocal<std::array<botw::be<f32>, 4>> rangeOut;
    botw::GuestLocal<std::array<botw::be<f32>, 4>> spanOut;

    *flagOut.ptr() = 0u;
    (*rangeOut)[0] = initA;
    (*rangeOut)[1] = initA;
    (*rangeOut)[2] = initB;
    (*rangeOut)[3] = initB;
    (*spanOut)[0] = initA;
    (*spanOut)[1] = initA;
    (*spanOut)[2] = initB;
    (*spanOut)[3] = initB;

    u8* entry = readPtr(lodTable) + level * 0x1c;
    u8* updated =
        callPtr(0x036c4f9cu, readF32(entry - 0x04), readF32(entry + 0x18), self,
                spanOut.ptr()->data(), rangeOut.ptr()->data(), flagOut.ptr(), entry - 0x1c);

    u8* slot = updated + level * 0x10;
    const f32 r0 = (*rangeOut)[0];
    const f32 r1 = (*rangeOut)[1];
    writeF32(slot + 0x24u, static_cast<f32>((*rangeOut)[2]) - r0);
    writeF32(slot + 0x28u, static_cast<f32>((*rangeOut)[3]) - r1);
    writeF32(slot + 0x2cu, r0);
    writeF32(slot + 0x30u, r1);
    callVoid(0x036c50acu, updated, level, lodTable);
}

} // namespace ksys

BOTW_EXPORT(0x0387afd4, &ksys::updateWheelParticle_0387afd4);
BOTW_EXPORT(0x0336dc78, &ksys::queryActorMaterialEffect_0336dc78);
BOTW_EXPORT(0x034f5e88, &ksys::enqueueResourceLoadTask_034f5e88);
BOTW_EXPORT(0x03434380, &ksys::logActorDebugMetric_03434380);
BOTW_EXPORT(0x03168874, &ksys::initAocPathTable_03168874);
BOTW_EXPORT(0x036f178c, &ksys::buildQuadtreeTiles_036f178c);
BOTW_EXPORT(0x036c5258, &ksys::updateLodSliceRanges_036c5258);
