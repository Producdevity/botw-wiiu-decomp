#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u16>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<f32>>(addr);
#else
    (void)addr;
    return 0.0f;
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

[[maybe_unused]] inline void writeGuestU16(u32 addr, u16 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u16>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<be<f32>*>(p) = v; }

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline f32 callF32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
#endif
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

[[maybe_unused]] inline void initShapeSubObjWithVtable(u8* ptr, u32 vtable) {
    if (ptr == nullptr) {
        ptr = callPtr(0x0308e578u, 0x1cu);
    }
    if (ptr != nullptr) {
        callVoid(0x03a4d9f4u, ptr);
        writeU32(ptr + 0x18u, vtable);
    }
}

[[maybe_unused]] inline u32 resolveBufferAddress(u8* bufObj) {
    const u32 ptrHolder = readU32(bufObj + 8u);
    if (ptrHolder != 0u) {
        const u32 baseOffset = readGuestU32(ptrHolder);
        return baseOffset + callU32(0x03a4d8f8u, bufObj);
    }
    return callU32(0x03a4d8f8u, bufObj);
}

[[maybe_unused]] inline void copyVerticesToBuffer(u8* bufObj, const u32* vertexWords,
                                                  u32 vertexCount) {
    for (u32 v = 0u; v < vertexCount; ++v) {
        const u32 byteOff = v * 32u;
        const u32* src = vertexWords + v * 8u;

        const u32 addr0 = resolveBufferAddress(bufObj) + byteOff;
        writeGuestU32(addr0 + 0u, src[0]);
        writeGuestU32(addr0 + 4u, src[1]);
        writeGuestU32(addr0 + 8u, src[2]);

        const u32 addr1 = resolveBufferAddress(bufObj) + byteOff;
        writeGuestU32(addr1 + 12u, src[3]);
        writeGuestU32(addr1 + 16u, src[4]);
        writeGuestU32(addr1 + 20u, src[5]);

        const u32 addr2 = resolveBufferAddress(bufObj) + byteOff;
        writeGuestU32(addr2 + 24u, src[6]);
        writeGuestU32(addr2 + 28u, src[7]);
    }
}

[[maybe_unused]] inline void copyIndicesU16ToBuffer(u8* bufObj, u32 rodataStartAddr,
                                                    u32 indexCount) {
    for (u32 i = 0u; i < indexCount; ++i) {
        const u16 val = static_cast<u16>(readGuestU16(rodataStartAddr + i * 2u));
        const u32 addr = resolveBufferAddress(bufObj) + i * 2u;
        writeGuestU16(addr, val);
    }
}

[[maybe_unused]] inline void initVec3IfValid(u8* ptr, f32 x, f32 y, f32 z) {
    if (ptr == nullptr) {
        ptr = callPtr(0x0308e578u, 0xcu);
    }
    if (ptr != nullptr) {
        writeF32(ptr + 4u, y);
        writeF32(ptr + 0u, x);
        writeF32(ptr + 8u, z);
    }
}

[[maybe_unused]] inline void initVec2IfValid(u8* ptr, f32 x, f32 y) {
    if (ptr == nullptr) {
        ptr = callPtr(0x0308e578u, 8u);
    }
    if (ptr != nullptr) {
        writeF32(ptr + 4u, y);
        writeF32(ptr + 0u, x);
    }
}

[[maybe_unused]] inline void initCameraSubObject(u8* ptr, f32 zero, f32 one, f32 zVal) {
    if (ptr == nullptr) {
        ptr = callPtr(0x0308e578u, 0x58u);
    }
    if (ptr == nullptr) {
        return;
    }
    writeU32(ptr + 0x30u, 0x1027b26cu);
    for (u32 i = 0u; i < 12u; ++i) {
        writeU32(ptr + i * 4u, readGuestU32(0x10549864u + i * 4u));
    }
    writeU32(ptr + 0x30u, 0x1027b294u);
    initVec3IfValid(ptr + 0x34u, zero, zero, zVal);
    initVec3IfValid(ptr + 0x40u, zero, zero, zero);
    initVec3IfValid(ptr + 0x4cu, zero, one, zero);
}

} // namespace

namespace agl {

u8* constructPrimitiveShapeSet(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1e10u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self, 0x1036cd3cu);

    for (u32 i = 0u; i < 4u; ++i) {
        u8* base = self + 0x14u + i * 0x1f0u;
        initShapeSubObjWithVtable(base + 0x00u, 0x1036cb98u);
        initShapeSubObjWithVtable(base + 0x1cu, 0x1036cba8u);
        initShapeSubObjWithVtable(base + 0x38u, 0x1036cba8u);
        callVoid(0x03a84854u, base + 0x54u);
        callVoid(0x03a756f4u, base + 0x1b0u);
        callVoid(0x03a756f4u, base + 0x1d0u);
    }

    for (u32 i = 0u; i < 3u; ++i) {
        u8* base = self + 0x7d4u + i * 0x394u;
        initShapeSubObjWithVtable(base + 0x00u, 0x1036cb98u);
        callVoid(0x0420cbd8u, base + 0x1cu, 3u, 0x54u, 0x03adb970u);
        callVoid(0x03a84854u, base + 0x118u);
        callVoid(0x0420cbd8u, base + 0x274u, 3u, 0x60u, 0x03adb9c8u);
    }

    for (u32 i = 0u; i < 4u; ++i) {
        u8* base = self + 0x1290u + i * 0x2e0u;
        initShapeSubObjWithVtable(base + 0x00u, 0x1036cb98u);
        callVoid(0x0420cbd8u, base + 0x1cu, 3u, 0x1cu, 0x03adb91cu);
        callVoid(0x0420cbd8u, base + 0x70u, 3u, 0x1cu, 0x03adb91cu);
        callVoid(0x03a84854u, base + 0xc4u);
        callVoid(0x0420cbd8u, base + 0x220u, 3u, 0x20u, 0x03a756f4u);
        callVoid(0x0420cbd8u, base + 0x280u, 3u, 0x20u, 0x03a756f4u);
    }

    return self;
}

void buildCubeShape(u8* shapeSet, u8* heap) {
    callVoid(0x03a4db98u, shapeSet + 0x3f4u, 0x300u, heap, 4u, 0u);
    botw::GuestLocal<std::array<be<u32>, 3>> unusedRange;
    callVoid(0x03a4d844u, unusedRange.ptr()->data(), shapeSet + 0x3f4u, 0u);

    const u32 z = readGuestU32(0x1036cbc8u);
    const u32 p = readGuestU32(0x1036cbccu);
    const u32 o = readGuestU32(0x1036cbb8u);
    const u32 n = readGuestU32(0x1036cbdcu);
    const u32 m = readGuestU32(0x1036cbe4u);

    const std::array<u32, 192> cubeVertices = {
        n, p, p, m, z, z, z, z, n, p, n, m, z, z, o, z, n, n, p, m, z, z, z, o, n, n, n, m,
        z, z, o, o, p, p, n, o, z, z, z, z, p, p, p, o, z, z, o, z, p, n, n, o, z, z, z, o,
        p, n, p, o, z, z, o, o, p, n, p, z, m, z, z, z, n, n, p, z, m, z, o, z, p, n, n, z,
        m, z, z, o, n, n, n, z, m, z, o, o, p, p, p, z, o, z, z, z, p, p, n, z, o, z, o, z,
        n, p, p, z, o, z, z, o, n, p, n, z, o, z, o, o, n, p, n, z, z, m, z, z, p, p, n, z,
        z, m, o, z, n, n, n, z, z, m, z, o, p, n, n, z, z, m, o, o, p, p, p, z, z, o, z, z,
        n, p, p, z, z, o, o, z, p, n, p, z, z, o, z, o, n, n, p, z, z, o, o, o,
    };

    copyVerticesToBuffer(shapeSet + 0x3f4u, cubeVertices.data(), 24u);

    botw::GuestLocal<std::array<be<u32>, 3>> vtxRange;
    callVoid(0x03a4d844u, vtxRange.ptr()->data(), shapeSet + 0x3f4u, 0u);
    callVoid(0x03a84a34u, shapeSet + 0x448u, vtxRange.ptr()->data(), 0x20u, 0x300u);
    callVoid(0x03ad5dd8u, shapeSet + 0x448u);

    callVoid(0x03a4db98u, shapeSet + 0x410u, 0x48u, heap, 0x20u, 0u);
    botw::GuestLocal<std::array<be<u32>, 3>> scratchRange;
    callVoid(0x03a4d844u, scratchRange.ptr()->data(), shapeSet + 0x410u, 0u);
    copyIndicesU16ToBuffer(shapeSet + 0x410u, 0x1036cc0cu, 0x24u);

    botw::GuestLocal<std::array<be<u32>, 6>> idxRangePair;
    callVoid(0x03a4d844u, idxRangePair.ptr()->data(), shapeSet + 0x410u, 0u);
    idxRangePair->at(3) = idxRangePair->at(0);
    idxRangePair->at(4) = idxRangePair->at(1);
    idxRangePair->at(5) = idxRangePair->at(2);

    callVoid(0x03a7588cu, shapeSet + 0x5a4u, idxRangePair.ptr()->data() + 3, 4u, 0x24u);
    callVoid(0x03adba20u, shapeSet + 0x42cu, idxRangePair.ptr()->data() + 3, 0x30u, heap, 0x20u,
             0u);

    for (u32 i = 0u; i < 0x30u; ++i) {
        const u16 val = static_cast<u16>(readGuestU16(0x1036cc54u + i * 2u));
        const u32 dstPtr = callU32(0x03adba90u, shapeSet + 0x42cu, i);
        writeGuestU16(dstPtr, val);
    }

    const u32 lineIdxRange =
        callU32(0x03adb844u, scratchRange.ptr()->data(), shapeSet + 0x42cu, 0u);
    callVoid(0x03adb8acu, lineIdxRange, idxRangePair.ptr()->data());
    botw::GuestLocal<std::array<be<u32>, 3>> finalRange;
    const u32 finalIdxPtr =
        callU32(0x03adb7b8u, finalRange.ptr()->data(), idxRangePair.ptr()->data(), 0u);
    callVoid(0x03a7588cu, shapeSet + 0x5c4u, finalIdxPtr, 4u, 0x30u);
    writeU32(shapeSet + 0x5c8u, 2u);
}

void buildPyramidShape(u8* shapeSet, u8* heap) {
    callVoid(0x03a4db98u, shapeSet + 0x5e4u, 0x200u, heap, 4u, 0u);
    botw::GuestLocal<std::array<be<u32>, 3>> unusedRange;
    callVoid(0x03a4d844u, unusedRange.ptr()->data(), shapeSet + 0x5e4u, 0u);

    const u32 z = readGuestU32(0x1036cbc8u);
    const u32 p = readGuestU32(0x1036cbccu);
    const u32 o = readGuestU32(0x1036cbb8u);
    const u32 n = readGuestU32(0x1036cbdcu);
    const u32 m = readGuestU32(0x1036cbe4u);
    const u32 a = readGuestU32(0x1036ccb4u);
    const u32 b = readGuestU32(0x1036ccb8u);
    const u32 c = readGuestU32(0x1036ccbcu);

    const std::array<u32, 128> pyramidVertices = {
        z, a, n, z, m, z, p, o, p, a, z, z, m, z, o, p, n, a, z, z, m, z, z, p, z, a,
        p, z, m, z, p, z, z, a, n, b, c, b, z, o, n, a, z, b, c, b, o, o, z, p, z, b,
        c, b, p, z, n, a, z, b, c, c, z, o, z, a, p, b, c, c, o, o, z, p, z, b, c, c,
        p, z, z, a, p, c, c, c, z, o, p, a, z, c, c, c, o, o, z, p, z, c, c, c, p, z,
        p, a, z, c, c, b, z, o, z, a, n, c, c, b, o, o, z, p, z, c, c, b, p, z,
    };

    copyVerticesToBuffer(shapeSet + 0x5e4u, pyramidVertices.data(), 16u);

    botw::GuestLocal<std::array<be<u32>, 3>> vtxRange;
    callVoid(0x03a4d844u, vtxRange.ptr()->data(), shapeSet + 0x5e4u, 0u);
    callVoid(0x03a84a34u, shapeSet + 0x638u, vtxRange.ptr()->data(), 0x20u, 0x200u);
    callVoid(0x03ad5dd8u, shapeSet + 0x638u);

    botw::GuestLocal<std::array<be<u32>, 3>> scratchRange;
    botw::GuestLocal<std::array<be<u32>, 6>> idxRangePair;

    callVoid(0x03a4db98u, shapeSet + 0x600u, 0x24u, heap, 0x20u, 0u);
    callVoid(0x03a4d844u, scratchRange.ptr()->data(), shapeSet + 0x600u, 0u);
    copyIndicesU16ToBuffer(shapeSet + 0x600u, 0x1036cd00u, 0x12u);
    callVoid(0x03a4d844u, idxRangePair.ptr()->data(), shapeSet + 0x600u, 0u);
    idxRangePair->at(3) = idxRangePair->at(0);
    idxRangePair->at(4) = idxRangePair->at(1);
    idxRangePair->at(5) = idxRangePair->at(2);
    callVoid(0x03a7588cu, shapeSet + 0x794u, idxRangePair.ptr()->data() + 3, 4u, 0x12u);

    callVoid(0x03a4db98u, shapeSet + 0x61cu, 0x40u, heap, 0x20u, 0u);
    callVoid(0x03a4d844u, scratchRange.ptr()->data(), shapeSet + 0x61cu, 0u);
    copyIndicesU16ToBuffer(shapeSet + 0x61cu, 0x1036ccc0u, 0x20u);
    callVoid(0x03a4d844u, idxRangePair.ptr()->data(), shapeSet + 0x61cu, 0u);
    idxRangePair->at(3) = idxRangePair->at(0);
    idxRangePair->at(4) = idxRangePair->at(1);
    idxRangePair->at(5) = idxRangePair->at(2);
    callVoid(0x03a7588cu, shapeSet + 0x7b4u, idxRangePair.ptr()->data() + 3, 4u, 0x20u);
    writeU32(shapeSet + 0x7b8u, 2u);
}

u8* constructDebugRenderer(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x4a0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self, 0u);
    const f32 zVal = readGuestF32(0x1036dd3cu);
    const f32 oneVal = readGuestF32(0x1036dc58u);
    const f32 zeroVal = readGuestF32(0x1036d974u);

    initCameraSubObject(self + 0x04u, zeroVal, oneVal, zVal);
    initCameraSubObject(self + 0x5cu, zeroVal, oneVal, zVal);

    writeF32(self + 0xb4u, callF32(0x03abdd50u, oneVal));
    writeF32(self + 0xb8u, zeroVal);
    initVec3IfValid(self + 0xbcu, zeroVal, zeroVal, zeroVal);

    if (toGuestAddr(self) + 0xc8u == 0u) {
        callPtr(0x0308e578u, 0xcu);
    }

    writeF32(self + 0xd4u, callF32(0x03abdd50u, readGuestF32(0x1036dd40u)));
    writeF32(self + 0xd8u, callF32(0x03abdd50u, readGuestF32(0x1036dd44u)));
    writeU32(self + 0xdcu, readGuestU32(0x1036dd48u));

    initVec2IfValid(self + 0xe0u, zeroVal, zeroVal);

    writeU32(self + 0xecu, toGuestAddr(self + 0xf0u));
    writeU32(self + 0xe8u, readGuestU32(0x1036dd4cu));

    callVoid(0x030c174cu, self + 0xf0u);
    callVoid(0x030c236cu, self + 0x1a8u);
    callVoid(0x030c1b28u, self + 0x298u);

    initVec2IfValid(self + 0x344u, zeroVal, zeroVal);
    initVec2IfValid(self + 0x34cu, oneVal, oneVal);

    const f32 distVal = readGuestF32(0x1036dd50u);
    writeF32(self + 0x354u, callF32(0x03abdd50u, distVal));
    writeF32(self + 0x358u, distVal);
    initVec3IfValid(self + 0x35cu, zeroVal, zeroVal, zeroVal);

    writeF32(self + 0x368u, callF32(0x03abdd50u, zVal));
    writeF32(self + 0x36cu, zeroVal);
    writeF32(self + 0x370u, zeroVal);

    {
        u8* vecPtr = self + 0x374u;
        if (toGuestAddr(self) + 0x374u == 0u) {
            vecPtr = callPtr(0x0308e578u, 8u);
        }
        if (vecPtr != nullptr) {
            writeU32(vecPtr + 4u, 0u);
            writeU32(vecPtr + 0u, 0u);
        }
    }

    writeU32(self + 0x37cu, 0u);
    writeF32(self + 0x38cu, callF32(0x03abdd50u, zVal));

    {
        u8* flagPtr = self + 0x390u;
        if (toGuestAddr(self) + 0x390u == 0u) {
            flagPtr = callPtr(0x0308e578u, 4u);
        }
        if (flagPtr != nullptr) {
            writeU32(flagPtr, 0u);
        }
    }

    {
        u8* strObj = self + 0x394u;
        if (toGuestAddr(self) + 0x394u == 0u) {
            strObj = callPtr(0x0308e578u, 0x10cu);
        }
        if (strObj != nullptr) {
            writeU32(strObj, toGuestAddr(strObj + 12u));
            writeU32(strObj + 4u, 0x10263950u);
            writeU32(strObj + 8u, 0x100u);
            callVoid(0x030b0fbcu, strObj);
            writeU32(strObj + 4u, 0x1036d9c8u);
            writeGuestU8(readU32(strObj), static_cast<u8>(readGuestU8(0x10263a00u)));
            writeU32(strObj + 4u, 0x1036d9f8u);
        }
    }

    callVoid(0x04004fd8u, self + 0x380u, 0u, 0xcu);

    writeU32(self + 0x38u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x3cu, readGuestU32(0x10549dd4u));
    writeU32(self + 0x40u, readGuestU32(0x10549dd8u));
    writeF32(self + 0x44u, -readGuestF32(0x10549df4u));
    writeF32(self + 0x48u, -readGuestF32(0x10549df8u));
    writeF32(self + 0x4cu, -readGuestF32(0x10549dfcu));

    {
        const u32 camVtbl = readU32(self + 0x34u);
        callVoid(readGuestU32(camVtbl + 0x24u), self + 4u, self + 4u);
    }
    callVoid(0x03c6fe5cu, self + 4u, self + 0x5cu);

    for (u32 i = 0u; i < 9u; ++i) {
        writeU32(self + 0x90u + i * 4u, readU32(self + 0x38u + i * 4u));
    }

    return self;
}

BOTW_EXPORT(0x03ad5754, &constructPrimitiveShapeSet);
BOTW_EXPORT(0x03ad92f8, &buildCubeShape);
BOTW_EXPORT(0x03ad99a0, &buildPyramidShape);
BOTW_EXPORT(0x03ae58f4, &constructDebugRenderer);

} // namespace agl
