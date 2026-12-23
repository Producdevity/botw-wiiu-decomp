#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace {

struct GuestSafeString {
    be<u32> cstr;
    be<u32> vtbl;
};

template <size_t N> struct GuestFixedString {
    be<u32> cstr;
    be<u32> vtbl;
    be<u32> cap;
    std::array<u8, N> buf;
};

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
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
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

[[maybe_unused]] inline u32 readU32(const u8* p, size_t off = 0u) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(p + off));
}

[[maybe_unused]] inline s32 readS32(const u8* p, size_t off = 0u) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(p + off));
}

[[maybe_unused]] inline u16 readU16(const u8* p, size_t off = 0u) {
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(p + off));
}

[[maybe_unused]] inline f32 readF32(const u8* p, size_t off = 0u) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(p + off));
}

[[maybe_unused]] inline u8 readU8(const u8* p, size_t off = 0u) { return *(p + off); }

[[maybe_unused]] inline u8* readPtr(const u8* p, size_t off = 0u) {
    return *reinterpret_cast<const gptr<u8>*>(p + off);
}

[[maybe_unused]] inline void writeU32(u8* p, size_t off, u32 v) {
    *reinterpret_cast<be<u32>*>(p + off) = v;
}

[[maybe_unused]] inline void writeS32(u8* p, size_t off, s32 v) {
    *reinterpret_cast<be<s32>*>(p + off) = v;
}

[[maybe_unused]] inline void writeU64(u8* p, size_t off, u64 v) {
    *reinterpret_cast<be<u64>*>(p + off) = v;
}

[[maybe_unused]] inline void writeU16(u8* p, size_t off, u16 v) {
    *reinterpret_cast<be<u16>*>(p + off) = v;
}

[[maybe_unused]] inline void writeF32(u8* p, size_t off, f32 v) {
    *reinterpret_cast<be<f32>*>(p + off) = v;
}

[[maybe_unused]] inline void writeU8(u8* p, size_t off, u8 v) { *(p + off) = v; }

[[maybe_unused]] inline void writePtr(u8* p, size_t off, u8* v) {
    *reinterpret_cast<gptr<u8>*>(p + off) = v;
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { writeU32(p, 0u, v); }
[[maybe_unused]] inline void writeS32(u8* p, s32 v) { writeS32(p, 0u, v); }
[[maybe_unused]] inline void writeU16(u8* p, u16 v) { writeU16(p, 0u, v); }
[[maybe_unused]] inline void writeF32(u8* p, f32 v) { writeF32(p, 0u, v); }
[[maybe_unused]] inline void writeU8(u8* p, u8 v) { writeU8(p, 0u, v); }
[[maybe_unused]] inline void writePtr(u8* p, u8* v) { writePtr(p, 0u, v); }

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

[[maybe_unused]] inline f64 s32BitsToF64(u32 raw, u32 biasAddr) {
    const f64 biased =
        std::bit_cast<f64>(0x4330000000000000ull | static_cast<u64>(raw ^ 0x80000000u));
    return biased - readGuestF64(biasAddr);
}

template <size_t N>
[[maybe_unused]] inline void initFixedString(botw::GuestLocal<GuestFixedString<N>>& str) {
    str.ptr()->cstr = toGuestAddr(str.ptr()->buf.data());
    str.ptr()->vtbl = 0x10263950u;
    str.ptr()->cap = static_cast<u32>(N);
    callVoid(0x030b0fbcu, str.ptr());
    str.ptr()->buf[0] = readGuestU8(0x10263a00u);
}

[[maybe_unused]] inline u32 parseTypedParam(u8* reader, u8* outVal, u8* keyStr, u32 typeNameAddr,
                                            u32 typeNameLen, u32 parseFn) {
    if (callS32(0x03420900u, keyStr, guestPtr(typeNameAddr), typeNameLen) != 0) {
        callVoid(readGuestU32(readU32(keyStr, 4u) + 0x1cu), keyStr);
        return callU32(parseFn, reader, outVal, readPtr(keyStr));
    }

    botw::GuestLocal<std::array<u8, 8>> tempStr{};
    callVoid(0x0396bd98u, tempStr.ptr()->data());
    if (callS32(0x0396c904u, reader, tempStr.ptr()->data(), 0u) != 0) {
        callVoid(readGuestU32(readU32(keyStr, 4u) + 0x1cu), keyStr);
        if (callS32(parseFn, tempStr.ptr()->data(), outVal, readPtr(keyStr)) != 0) {
            return 1u;
        }
    }
    return 0u;
}

[[maybe_unused]] inline u32 submitJobRequest(u8* self, const u8* nameA, const u8* nameB, u32 val_4,
                                             u32 val_6, u32 val_7, u32 val_8, const u8* optData,
                                             u32 tagVal) {
    botw::GuestLocal<std::array<u8, 52>> jobDesc{};
    botw::GuestLocal<GuestSafeString> tmpStr{};
    botw::GuestLocal<std::array<be<u32>, 3>> outer{};

    u8* desc = jobDesc.ptr()->data();
    writeU32(desc, 0x00u, 0x1031b44cu);
    writeU32(desc, 0x04u, val_4);
    writeU32(desc, 0x08u, 0x10263a00u);
    writeU32(desc, 0x0cu, 0x10263910u);
    writeU32(desc, 0x10u, 0x10263a00u);
    writeU32(desc, 0x14u, 0x10263910u);
    writeU32(desc, 0x18u, 0u);
    writeU32(desc, 0x1cu, 0u);
    writeU32(desc, 0x20u, 0u);
    writeU32(desc, 0x24u, 0u);
    writeU32(desc, 0x28u, 0u);
    writeU32(desc, 0x2cu, 0u);
    writeU8(desc, 0x30u, 0u);

    tmpStr.ptr()->cstr = toGuestAddr(nameA);
    tmpStr.ptr()->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, desc + 0x08u, tmpStr.ptr());

    tmpStr.ptr()->cstr = toGuestAddr(nameB);
    tmpStr.ptr()->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, desc + 0x10u, tmpStr.ptr());

    writePtr(desc, 0x18u, self + 0x34u);
    writeU32(desc, 0x1cu, val_8);
    writeU32(desc, 0x20u, val_6);
    writeU32(desc, 0x24u, val_7);
    if (optData != nullptr) {
        writePtr(desc, 0x28u, const_cast<u8*>(optData + 4u));
        writeU32(desc, 0x2cu, readU32(optData));
    }

    (*outer)[0] = tagVal;
    (*outer)[1] = toGuestAddr(desc);
    (*outer)[2] = toGuestAddr(self + 0x44u);
    return callU32(0x0378f904u, readGuestPtr(0x1047c244u), outer.ptr()->data());
}

[[maybe_unused]] inline u8* createRigidBodyBase(u8* nameStr, u8* owner, u8* shapeDesc, u8* world,
                                                u32 userData, u32 guardAddr, u32 rttiCacheAddr,
                                                u32 shapeKind, u32 tailVtblAddr, u32 createFnAddr,
                                                bool withTrailingString, u16 extraHalf) {
    const u32 ownerVal = readU32(owner);
    u8* shapeObj = callPtr(0x03492898u, shapeDesc);
    if (readU32(guestPtr(guardAddr)) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(rttiCacheAddr, 0x102ca34cu);
    }
    if (shapeObj == nullptr ||
        callS32(readGuestU32(readU32(shapeObj) + 0x0cu), shapeObj, guestPtr(rttiCacheAddr)) == 0) {
        shapeObj = nullptr;
    }

    botw::GuestLocal<std::array<u8, 192>> bodyInfo{};
    botw::GuestLocal<std::array<be<u32>, 3>> vecBuf{};
    u8* info = bodyInfo.ptr()->data();

    writeU32(info, 0x00u, 0x102ca25cu);
    writeU32(info, 0x04u, shapeKind);
    writeU32(info, 0x08u, 0u);
    writeU32(info, 0x0cu, readGuestU32(0x102ca360u));
    writeU32(info, 0x10u, readGuestU32(0x10549e00u));
    writeU32(info, 0x14u, readGuestU32(0x10549e04u));
    writeU32(info, 0x18u, readGuestU32(0x10549e08u));
    writeU32(info, 0x1cu, readGuestU32(0x10549dd0u));
    writeU32(info, 0x20u, readGuestU32(0x10549dd4u));
    writeU32(info, 0x24u, readGuestU32(0x10549dd8u));
    writeU32(info, 0x28u, readGuestU32(0x102ca35cu));
    writeU32(info, 0x2cu, readGuestU32(0x102ca364u));
    writeU32(info, 0x30u, readGuestU32(0x102ca360u));
    writeU32(info, 0x34u, readGuestU32(0x102ca360u));
    writeU32(info, 0x38u, readGuestU32(0x102ca368u));
    writeU32(info, 0x3cu, readGuestU32(0x102ca368u));
    writeU32(info, 0x40u, readGuestU32(0x102ca36cu));
    for (size_t off = 0x44u; off <= 0x58u; off += 4u) {
        writeU32(info, off, readGuestU32(0x102ca360u));
    }
    writeU8(info, 0x5cu, 1u);
    writeU8(info, 0x5du, 0u);
    writeU8(info, 0x5eu, 0u);
    writeU32(info, 0x60u, 0u);
    writeU32(info, 0x64u, 0u);
    writeU32(info, 0x68u, 0xfu);
    writeU32(info, 0x6cu, 0u);
    writeU32(info, 0x70u, 0u);
    writeU32(info, 0x74u, 0x80000000u);
    writeU32(info, 0x78u, 0u);
    writeU8(info, 0x7cu, 0u);
    writeU32(info, 0x80u, 0x102ca284u);

    if (withTrailingString) {
        if (shapeKind == 2u && tailVtblAddr == 0x102ca2f4u) {
            writeU32(info, 0x84u, readGuestU32(0x102ca370u));
            writeU32(info, 0x88u, readGuestU32(0x102ca370u));
            writeU32(info, 0x8cu, readGuestU32(0x102ca370u));
            writeU32(info, 0x90u, readGuestU32(0x10549dd0u));
            writeU32(info, 0x94u, readGuestU32(0x10549dd4u));
            writeU32(info, 0x98u, readGuestU32(0x10549dd8u));
            writeU32(info, 0x9cu, readGuestU32(0x10549dd0u));
            writeU32(info, 0xa0u, readGuestU32(0x10549dd4u));
            writeU32(info, 0xa4u, readGuestU32(0x10549dd8u));
            writeU32(info, 0xa8u, readGuestU32(0x102ca364u));
            writeU32(info, 0xacu, 0u);
            callVoid(readGuestU32(readGuestU32(0x10549ff0u) + 0x1cu), guestPtr(0x10549fecu));
            writeU32(info, 0xb0u, readGuestU32(0x10549fecu));
            writeU32(info, 0xb4u, 0u);
            writeU32(info, 0xb8u, 0u);
            writeU8(info, 0xbcu, 0u);
        } else if (shapeKind == 2u) {
            writeU32(info, 0x84u, readGuestU32(0x10549dd0u));
            writeU32(info, 0x88u, readGuestU32(0x10549dd4u));
            writeU32(info, 0x8cu, readGuestU32(0x10549dd8u));
            writeU32(info, 0x90u, readGuestU32(0x102ca360u));
            writeU32(info, 0x94u, 0u);
            callVoid(readGuestU32(readGuestU32(0x10549ff0u) + 0x1cu), guestPtr(0x10549fecu));
            writeU32(info, 0x98u, readGuestU32(0x10549fecu));
            writeU32(info, 0x9cu, 0u);
            writeU32(info, 0xa0u, 0u);
            writeU8(info, 0xa4u, 0u);
        } else {
            writeU16(info, 0x84u, extraHalf);
            writeU32(info, 0x88u, 0u);
            callVoid(readGuestU32(readGuestU32(0x10549ff0u) + 0x1cu), guestPtr(0x10549fecu));
            writeU32(info, 0x8cu, readGuestU32(0x10549fecu));
            writeU32(info, 0x90u, 0u);
            writeU32(info, 0x94u, 0u);
            writeU8(info, 0x98u, 0u);
        }
        writeU32(info, 0x80u, tailVtblAddr);
    } else {
        writeU32(info, 0x80u, tailVtblAddr);
        writeU8(info, 0x84u, 4u);
    }

    callVoid(readGuestU32(readU32(nameStr, 4u) + 0x1cu), nameStr);
    writeU32(info, 0x00u, readU32(nameStr));

    const s32 mode = callS32(0x0348609cu, shapeDesc);
    writeU32(info, 0x08u, mode == 1 ? 1u : 2u);

    writeF32(info, 0x0cu, callF32(0x0348cd20u, shapeDesc));

    callVoid(0x0348ce18u, vecBuf.ptr()->data(), shapeDesc);
    writeU32(info, 0x10u, static_cast<u32>((*vecBuf)[0]));
    writeU32(info, 0x14u, static_cast<u32>((*vecBuf)[1]));
    writeU32(info, 0x18u, static_cast<u32>((*vecBuf)[2]));

    callVoid(0x03488cbcu, vecBuf.ptr()->data(), shapeDesc);
    writeU32(info, 0x1cu, static_cast<u32>((*vecBuf)[0]));
    writeU32(info, 0x20u, static_cast<u32>((*vecBuf)[1]));
    writeU32(info, 0x24u, static_cast<u32>((*vecBuf)[2]));

    writeF32(info, 0x28u, callF32(0x0348cebcu, shapeDesc));
    writeF32(info, 0x2cu, callF32(0x0348cf5cu, shapeDesc));
    writeF32(info, 0x30u, callF32(0x0348d008u, shapeDesc));
    writeF32(info, 0x34u, callF32(0x0348846cu, shapeDesc));
    writeF32(info, 0x38u, callF32(0x03488c2cu, shapeDesc));
    writeF32(info, 0x3cu, callF32(0x03488c5cu, shapeDesc));

    writeU8(info, 0x5cu, 1u);
    writeU8(info, 0x5du, (readU32(shapeDesc, 0x50u) & 0x80u) != 0u ? 1u : 0u);
    writeU32(info, 0x64u, ownerVal);
    writeU32(info, 0x68u, callU32(0x03487488u, shapeDesc));
    writeU32(info, 0x60u, userData);

    u8* body = callPtr(createFnAddr, shapeObj, 0u, info, world);
    callVoid(0x0348d500u, body, shapeDesc);
    return body;
}

} // namespace

namespace ksys {

u8* initAnimRecord_0331a470(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x30u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    u8* emptyStr = guestPtr(0x10549fecu);
    const u32 vtbl = readGuestU32(0x10549ff0u);
    for (size_t i = 0; i < 6; ++i) {
        callVoid(readGuestU32(vtbl + 0x1cu), emptyStr);
        writeU32(self, i * 4u, readGuestU32(0x10549fecu));
    }

    writeU8(self, 0x2cu, 0u);
    writeU32(self, 0x18u, readGuestU32(0x102ae4f4u));
    writeU32(self, 0x28u, 0xffffffffu);
    writeU32(self, 0x20u, 0xffffffffu);
    writeU32(self, 0x24u, 0u);
    writeU32(self, 0x1cu, 0xffffffffu);
    return self;
}

void updateSliderRange_037ff7f8(f64 maxVal, f64 spanVal, u8* self) {
    u8* slider = readPtr(self, 0x114u);
    if (slider != nullptr) {
        writeF32(slider, 0x08u, static_cast<f32>(maxVal - spanVal));
        writeF32(slider, 0x14u, static_cast<f32>(maxVal));
        callVoid(0x034b57d8u, slider);
        callVoid(0x034b5754u, slider);
    }
}

u32 parseParamS32_03420b1c(u8* reader, u8* outVal, u8* keyStr) {
    return parseTypedParam(reader, outVal, keyStr, 0x10553b18u, 2u, 0x0396c450u);
}

u32 parseParamF32_03420c1c(u8* reader, u8* outVal, u8* keyStr) {
    return parseTypedParam(reader, outVal, keyStr, 0x10553b20u, 2u, 0x0396c540u);
}

u32 parseParamVec3_03420d1c(u8* reader, u8* outVal, u8* keyStr) {
    return parseTypedParam(reader, outVal, keyStr, 0x10553b30u, 4u, 0x0396c600u);
}

u32 parseParamVec2_03420e1c(u8* reader, u8* outVal, u8* keyStr) {
    return parseTypedParam(reader, outVal, keyStr, 0x10553b28u, 2u, 0x0396c6c8u);
}

u32 parseParamString_03420f1c(u8* reader, u8* outVal, u8* keyStr) {
    return parseTypedParam(reader, outVal, keyStr, 0x10553b40u, 6u, 0x0396c384u);
}

u32 parseParamSafeString_03421020(u8* reader, u8* outVal, u8* keyStr) {
    return parseTypedParam(reader, outVal, keyStr, 0x10553b58u, 10u, 0x0396c2bcu);
}

void dispatchSoundFlag_0379ac04(u8* self, u8* arg) {
    botw::GuestLocal<be<u32>> msgId{};
    *msgId.ptr() = 0x03000013u;

    if (callS32(0x037d5468u, readGuestPtr(0x1047c350u)) == 0) {
        u8* mgr = callPtr(0x0314ffbcu, readGuestPtr(0x1046cd00u));
        const u32 vtbl = readU32(mgr, 0x08u);
        const u32 val = callU32(0x030e08e8u, arg);
        callVoid(readGuestU32(vtbl + 0x14u), mgr, readU32(self, 0x3d8u), msgId.ptr(), val, 1u);
        return;
    }

    u8* mgr = callPtr(0x0314ffbcu, readGuestPtr(0x1046cd00u));
    const u32 vtbl = readU32(mgr, 0x08u);
    const u32 val = callU32(0x030e08e8u, arg);
    callVoid(readGuestU32(vtbl + 0x1cu), mgr, readU32(self, 0x3d8u), msgId.ptr(), val, 1u);
}

void setWeatherParams_038a54d8(u8* self, u8 mode) {
    u8* sys = readPtr(readPtr(self, 0x04u), 0x15f8u);
    writeU32(self, 0x7cu, 3u);

    u8* arr = readPtr(sys, 0x270u);
    const u32 count = readU32(sys, 0x26cu);
    writeU32(arr, 0x3cu, 1u);
    writeU32(arr + (count > 1u ? 0x574u : 0u), 0x3cu, 0u);
    writeU32(arr + (count > 2u ? 0xae8u : 0u), 0x3cu, 0u);

    writeU8(self, 0x08u, mode);
    const f32 p9c = readGuestF32(0x1033009cu);
    const f32 pac = readGuestF32(0x103300acu);
    const f32 pb0 = readGuestF32(0x103300b0u);
    const f32 p78 = readGuestF32(0x10330078u);
    const f32 pb4 = readGuestF32(0x103300b4u);

    callVoid(0x038a5440u, self + 0x0cu, pac, p9c);
    callVoid(0x038a5440u, self + 0x1cu, pb0, p9c);
    callVoid(0x038a5440u, self + 0x2cu, pb4, p78);

    u8* vec = readPtr(sys, 0x260u);
    writeU32(vec, 0x00u, readGuestU32(0x10330088u));
    writeF32(vec, 0x04u, p78);
    writeF32(vec, 0x08u, pb0);

    const u32 v3c = readGuestU32(0x103300bcu);
    const u32 v6c = readGuestU32(0x1033006cu);
    const u32 v68 = readGuestU32(0x10330068u);
    const f32 v80 = readGuestF32(0x10330080u);
    const u8 curMode = readU8(self, 0x08u);

    u32 outMode = 2u;
    u8 flag = 1u;
    if (curMode == 0u) {
        writeU32(self, 0x48u, readGuestU32(0x103300b8u));
        writeU32(self, 0x4cu, v6c);
    } else if (curMode == 1u) {
        writeF32(self, 0x4cu, v80);
        writeU32(self, 0x48u, v68);
    } else if (curMode < 3u) {
        writeF32(self, 0x4cu, v80);
        writeU32(self, 0x7cu, 1u);
        writeU32(self, 0x48u, readGuestU32(0x103300c0u));
        outMode = 1u;
        flag = 0u;
    } else if (curMode == 3u) {
        writeF32(self, 0x4cu, v80);
        writeU32(self, 0x48u, v3c);
    }

    callVoid(0x038a544cu, self);
    writeU8(sys, 0x360u, flag);
    writeU32(sys, 0x1f8u, outMode);
    writeF32(self, 0x78u, v80);
    writeU32(self, 0x50u, readU32(self, 0x48u));
    writeU32(self, 0x74u, 0u);
}

} // namespace ksys

BOTW_EXPORT(0x0331a470, &ksys::initAnimRecord_0331a470);
BOTW_EXPORT(0x037ff7f8, &ksys::updateSliderRange_037ff7f8);
BOTW_EXPORT(0x03420b1c, &ksys::parseParamS32_03420b1c);
BOTW_EXPORT(0x03420c1c, &ksys::parseParamF32_03420c1c);
BOTW_EXPORT(0x03420d1c, &ksys::parseParamVec3_03420d1c);
BOTW_EXPORT(0x03420e1c, &ksys::parseParamVec2_03420e1c);
BOTW_EXPORT(0x03420f1c, &ksys::parseParamString_03420f1c);
BOTW_EXPORT(0x03421020, &ksys::parseParamSafeString_03421020);
BOTW_EXPORT(0x0379ac04, &ksys::dispatchSoundFlag_0379ac04);
BOTW_EXPORT(0x038a54d8, &ksys::setWeatherParams_038a54d8);
