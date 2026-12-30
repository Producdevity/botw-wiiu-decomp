#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_032ae714 {

constexpr u32 kOpNewAddr = 0x0308e578u;
constexpr u32 kIParamObjCtorAddr = 0x03ad4ed0u;
constexpr u32 kParamBaseCtorAddr = 0x03acfe58u;
constexpr u32 kParamInitListNodeAddr = 0x03acfdfcu;
constexpr u32 kAssureTermAddr = 0x030b0fbcu;
constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;

constexpr u32 kParamObjVtblAddr = 0x102a3c88u;
constexpr u32 kParamS32VtblAddr = 0x102a3a48u;
constexpr u32 kParamStrVtblAddr = 0x102a3b68u;
constexpr u32 kParamF32VtblAddr = 0x102a3ad8u;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kFixedSafeString64MidVtblAddr = 0x102a38a0u;
constexpr u32 kFixedSafeString64VtblAddr = 0x102a38d0u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kDefaultStrAddr = 0x102a3d28u;
constexpr u32 kParam0NameAddr = 0x102a3d5cu;
constexpr u32 kParam0LabelAddr = 0x102a3d68u;
constexpr u32 kParam0MetaAddr = 0x102a387cu;
constexpr u32 kParam1NameAddr = 0x102a3d90u;
constexpr u32 kParam1LabelAddr = 0x102a3da0u;
constexpr u32 kParam1MetaAddr = 0x102a387eu;
constexpr u32 kParam2NameAddr = 0x102a3db4u;
constexpr u32 kParam2LabelAddr = 0x102a3d74u;
constexpr u32 kParam2MetaAddr = 0x102a387eu;
constexpr u32 kParam3NameAddr = 0x102a3d2cu;
constexpr u32 kParam3LabelAddr = 0x102a3d3cu;
constexpr u32 kParam3MetaAddr = 0x102a387du;
constexpr u32 kParam4NameAddr = 0x102a3d34u;
constexpr u32 kParam4LabelAddr = 0x102a3d4cu;
constexpr u32 kParam4MetaAddr = 0x102a387du;
constexpr u32 kParam5NameAddr = 0x102a3d80u;
constexpr u32 kParam5LabelAddr = 0x102a3dc0u;
constexpr u32 kParam5MetaAddr = 0x102a387du;
constexpr u32 kDefaultF32AAddr = 0x102a3d20u;
constexpr u32 kDefaultF32BAddr = 0x102a3d24u;

constexpr u32 kRttiVtblAddr = 0x102a4090u;
constexpr u32 kSphereRttiFlagAddr = 0x1048659cu;
constexpr u32 kSphereRttiDescAddr = 0x10487208u;
constexpr u32 kBoxRttiFlagAddr = 0x10487348u;
constexpr u32 kBoxRttiDescAddr = 0x10487344u;
constexpr u32 kCapsuleRttiFlagAddr = 0x10486e54u;
constexpr u32 kCapsuleRttiDescAddr = 0x104893bcu;
constexpr u32 kCylinderRttiFlagAddr = 0x10486ce0u;
constexpr u32 kCylinderRttiDescAddr = 0x10486cdcu;

constexpr u32 kConstOneAddr = 0x102a40b4u;
constexpr u32 kConstParamB8Addr = 0x102a40b8u;
constexpr u32 kConstZeroAddr = 0x102a40bcu;
constexpr u32 kConstParamC0Addr = 0x102a40c0u;
constexpr u32 kConstParamC4Addr = 0x102a40c4u;
constexpr u32 kConstHalfAddr = 0x102a40c8u;
constexpr u32 kConstThreeAddr = 0x102a40ccu;
constexpr u32 kConstPosMaxAddr = 0x102a4140u;
constexpr u32 kConstNegMaxAddr = 0x102a4144u;

constexpr u32 kBodyParamBaseVtblAddr = 0x102a3fe0u;
constexpr u32 kShapeParamBaseVtblAddr = 0x102a3ff8u;
constexpr u32 kSphereShapeParamVtblAddr = 0x102a4010u;
constexpr u32 kCylinderShapeParamVtblAddr = 0x102a4038u;
constexpr u32 kCapsuleShapeParamVtblAddr = 0x102a4050u;
constexpr u32 kBoxShapeParamVtblAddr = 0x102a4068u;
constexpr u32 kFallbackBodyParamVtblAddr = 0x102a40d0u;
constexpr u32 kBoxBodyParamVtblAddr = 0x102a40e4u;
constexpr u32 kCylinderBodyParamVtblAddr = 0x102a40f8u;
constexpr u32 kSphereBodyParamVtblAddr = 0x102a4110u;
constexpr u32 kCapsuleBodyParamVtblAddr = 0x102a4128u;

constexpr u32 kDefaultVecZeroAddr = 0x10549dd0u;
constexpr u32 kDefaultVecAxisAddr = 0x10549de8u;
constexpr u32 kDefaultVecScaleAddr = 0x10549e00u;
constexpr u32 kDefaultEmptyStrAddr = 0x10549fecu;

constexpr u32 kInitBodyParamAddr = 0x032abb1cu;
constexpr u32 kGetShapeCenterAddr = 0x032ad24cu;
constexpr u32 kGetShapeMtxInOutAddr = 0x03488a30u;
constexpr u32 kGetShapeMtxOutAddr = 0x03488a84u;
constexpr u32 kGetShapePositionAddr = 0x034898ecu;
constexpr u32 kGetShapeAabbAddr = 0x0348c6c4u;
constexpr u32 kCreateBoxBodyAddr = 0x03490d7cu;
constexpr u32 kSetBoxExtentsAddr = 0x03490d80u;
constexpr u32 kGetBoxExtentsAddr = 0x03490e00u;
constexpr u32 kGetBoxTranslateAddr = 0x03490e0cu;
constexpr u32 kCreateCylinderBodyAddr = 0x034913fcu;
constexpr u32 kSetCylinderRadiusAddr = 0x03491400u;
constexpr u32 kSetCylinderVerticesAddr = 0x03491440u;
constexpr u32 kGetCylinderRadiusAddr = 0x03491480u;
constexpr u32 kGetCylinderVerticesAddr = 0x03491488u;
constexpr u32 kCreateCapsuleBodyAddr = 0x03491a44u;
constexpr u32 kSetCapsuleRadiusAddr = 0x03491a48u;
constexpr u32 kSetCapsuleVerticesAddr = 0x03491a88u;
constexpr u32 kGetCapsuleRadiusAddr = 0x03491ac8u;
constexpr u32 kGetCapsuleVerticesAddr = 0x03491ad0u;
constexpr u32 kGetCapsuleWorldVerticesAddr = 0x03491ad8u;
constexpr u32 kCreateSphereBodyAddr = 0x034aa714u;
constexpr u32 kSetSphereRadiusAddr = 0x034aa718u;
constexpr u32 kGetSphereRadiusAddr = 0x034aa798u;
constexpr u32 kGetSphereTranslateAddr = 0x034aa7a4u;
constexpr u32 kVec3DistanceAddr = 0x03c6fd44u;
constexpr u32 kConstructArrayAddr = 0x0420cbd8u;
constexpr u32 kVec3CtorAddr = 0x032ae754u;

struct GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};
BOTW_CHECK_SIZE(GuestSafeString, 0x08);

struct GuestFixedSafeString64 {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
    botw::be<s32> bufferSize;
    std::array<u8, 64> buffer;
};
BOTW_CHECK_SIZE(GuestFixedSafeString64, 0x4c);

struct GuestVec3 {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};
BOTW_CHECK_SIZE(GuestVec3, 0x0c);

inline u8* offsetGuest(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline const u8* offsetGuest(const u8* base, s32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u32 readU32(const u8* base, s32 offset) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(offsetGuest(base, offset)));
}

inline s32 readS32(const u8* base, s32 offset) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(offsetGuest(base, offset)));
}

inline f32 readF32(const u8* base, s32 offset) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(offsetGuest(base, offset)));
}

inline void writeU32(u8* base, s32 offset, u32 value) {
    *reinterpret_cast<botw::be<u32>*>(offsetGuest(base, offset)) = value;
}

inline void writeS32(u8* base, s32 offset, s32 value) {
    *reinterpret_cast<botw::be<s32>*>(offsetGuest(base, offset)) = value;
}

inline void writeF32(u8* base, s32 offset, f32 value) {
    *reinterpret_cast<botw::be<f32>*>(offsetGuest(base, offset)) = value;
}

inline void writeU8(u8* base, s32 offset, u8 value) { *offsetGuest(base, offset) = value; }

inline u32 readGlobalU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline f32 readGlobalF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(addr));
}

inline void writeGlobalU32(u32 addr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(addr) = value;
}

inline f32 fsel(f32 cond, f32 ifGeZero, f32 ifLtOrNan) {
    return cond >= 0.0f ? ifGeZero : ifLtOrNan;
}

inline f32 invSqrt(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 cHalf = readGlobalF32(kConstHalfAddr);
    const f32 cThree = readGlobalF32(kConstThreeAddr);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(cHalf));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 refined = std::fmaf(-estSq, x, cThree);
    return refined * halfEst;
}

inline void ensureRttiInitialized(u32 flagAddr, u32 descAddr) {
    if (readGlobalU32(flagAddr) == 0u) {
        writeGlobalU32(descAddr, kRttiVtblAddr);
        writeGlobalU32(flagAddr, 1u);
    }
}

inline bool isShapeType(u8* shape, u32 flagAddr, u32 descAddr) {
    ensureRttiInitialized(flagAddr, descAddr);
    if (shape == nullptr)
        return false;
    const u32 vtblAddr = readU32(shape, 12);
    const u32 checkFnAddr = readGlobalU32(vtblAddr + 20u);
    const u32 matched = botw::abi::call<u32>(checkFnAddr, shape, descAddr);
    return matched != 0u;
}

inline void copySafeStringIntoBuffered(u8* dstBuffered, u8* srcSafeStr) {
    const u32 dstBufAddr = readU32(dstBuffered, 0);
    const u32 srcVtbl1 = readU32(srcSafeStr, 4);
    const u32 assureFn1 = readGlobalU32(srcVtbl1 + 0x1cu);
    botw::abi::call<void>(assureFn1, srcSafeStr);
    const u32 srcBufAddr = readU32(srcSafeStr, 0);
    if (dstBufAddr == srcBufAddr)
        return;

    const u32 srcVtbl2 = readU32(srcSafeStr, 4);
    const u32 assureFn2 = readGlobalU32(srcVtbl2 + 0x1cu);
    botw::abi::call<void>(assureFn2, srcSafeStr);

    const u8 nullChar = *botw::guest_to_host<const u8>(kNullCharAddr);
    const u32 scanBaseAddr = readU32(srcSafeStr, 0);
    s32 length = 0;
    while (true) {
        const u8 ch = *botw::guest_to_host<const u8>(scanBaseAddr + static_cast<u32>(length));
        if (ch == nullChar)
            break;
        ++length;
        if (length > 0x80000) {
            length = 0;
            break;
        }
    }
    const s32 maxSize = readS32(dstBuffered, 8);
    if (length >= maxSize)
        length = maxSize - 1;

    botw::abi::call<void>(kOSBlockMoveAddr, dstBufAddr, srcBufAddr, static_cast<u32>(length), 0u);
    *botw::guest_to_host<u8>(dstBufAddr + static_cast<u32>(length)) = nullChar;
}

inline void initFixedSafeString64Param(u8* ownerObj, s32 memberOffset, u32 nameAddr, u32 labelAddr,
                                       u32 metaAddr) {
    botw::GuestLocal<GuestSafeString> defaultSrc;
    defaultSrc.ptr()->cstr = kDefaultStrAddr;
    defaultSrc.ptr()->vtbl = kSafeStringVtblAddr;

    botw::GuestLocal<GuestFixedSafeString64> tempStr;
    u8* tempRaw = reinterpret_cast<u8*>(tempStr.ptr());
    writeU32(tempRaw, 0, botw::host_to_guest(tempStr.ptr()->buffer.data()));
    writeU32(tempRaw, 4, kBufferedSafeStringVtblAddr);
    writeS32(tempRaw, 8, 64);
    botw::abi::call<void>(kAssureTermAddr, tempRaw);
    writeU32(tempRaw, 4, kFixedSafeString64MidVtblAddr);
    copySafeStringIntoBuffered(tempRaw, reinterpret_cast<u8*>(defaultSrc.ptr()));
    writeU32(tempRaw, 4, kFixedSafeString64VtblAddr);

    botw::GuestLocal<GuestSafeString> nameStr;
    nameStr.ptr()->cstr = nameAddr;
    nameStr.ptr()->vtbl = kSafeStringVtblAddr;
    botw::GuestLocal<GuestSafeString> labelStr;
    labelStr.ptr()->cstr = labelAddr;
    labelStr.ptr()->vtbl = kSafeStringVtblAddr;
    botw::GuestLocal<GuestSafeString> metaStr;
    metaStr.ptr()->cstr = metaAddr;
    metaStr.ptr()->vtbl = kSafeStringVtblAddr;

    u8* param = offsetGuest(ownerObj, memberOffset);
    if (param == nullptr)
        param = botw::abi::call<u8*>(kOpNewAddr, 0x58u);
    if (param == nullptr)
        return;

    botw::abi::call<void>(kParamBaseCtorAddr, param);
    writeU32(param, 8, kParamStrVtblAddr);

    u8* strField = offsetGuest(param, 12);
    if (strField == nullptr)
        strField = botw::abi::call<u8*>(kOpNewAddr, 0x4cu);
    if (strField != nullptr) {
        writeU32(strField, 0, botw::host_to_guest(offsetGuest(strField, 12)));
        writeU32(strField, 4, kBufferedSafeStringVtblAddr);
        writeS32(strField, 8, 64);
        botw::abi::call<void>(kAssureTermAddr, strField);
        writeU32(strField, 4, kFixedSafeString64MidVtblAddr);
        const u32 bufAddr = readU32(strField, 0);
        *botw::guest_to_host<u8>(bufAddr) = *botw::guest_to_host<const u8>(kNullCharAddr);
    }

    writeU32(param, 16, kFixedSafeString64VtblAddr);
    botw::abi::call<void>(kParamInitListNodeAddr, param, nameStr.ptr(), labelStr.ptr(),
                          metaStr.ptr(), ownerObj);
    copySafeStringIntoBuffered(offsetGuest(param, 12), tempRaw);
}

inline void initScalarF32Param(u8* ownerObj, s32 memberOffset, u32 nameAddr, u32 labelAddr,
                               u32 metaAddr, u32 defaultBits) {
    botw::GuestLocal<GuestSafeString> nameStr;
    nameStr.ptr()->cstr = nameAddr;
    nameStr.ptr()->vtbl = kSafeStringVtblAddr;
    botw::GuestLocal<GuestSafeString> labelStr;
    labelStr.ptr()->cstr = labelAddr;
    labelStr.ptr()->vtbl = kSafeStringVtblAddr;
    botw::GuestLocal<GuestSafeString> metaStr;
    metaStr.ptr()->cstr = metaAddr;
    metaStr.ptr()->vtbl = kSafeStringVtblAddr;

    u8* param = offsetGuest(ownerObj, memberOffset);
    if (param == nullptr)
        param = botw::abi::call<u8*>(kOpNewAddr, 0x10u);
    if (param == nullptr)
        return;

    botw::abi::call<void>(kParamBaseCtorAddr, param);
    writeU32(param, 8, kParamF32VtblAddr);
    botw::abi::call<void>(kParamInitListNodeAddr, param, nameStr.ptr(), labelStr.ptr(),
                          metaStr.ptr(), ownerObj);
    writeU32(param, 12, defaultBits);
}

inline void expandSegmentEndpoints(u8* pointA, u8* pointB, f32 margin) {
    const f32 ax = readF32(pointA, 0);
    const f32 ay = readF32(pointA, 4);
    const f32 az = readF32(pointA, 8);
    const f32 bx = readF32(pointB, 0);
    const f32 by = readF32(pointB, 4);
    const f32 bz = readF32(pointB, 8);

    f32 dx = ax - bx;
    f32 dy = ay - by;
    f32 dz = az - bz;

    const f32 lenSq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    if (lenSq > readGlobalF32(kConstZeroAddr)) {
        const f32 inv = invSqrt(lenSq);
        dx *= inv;
        dy *= inv;
        dz *= inv;
    }

    const f32 ox = dx * margin;
    const f32 oy = dy * margin;
    const f32 oz = dz * margin;

    writeF32(pointA, 0, ax + ox);
    writeF32(pointA, 4, ay + oy);
    writeF32(pointA, 8, az + oz);
    writeF32(pointB, 0, bx - ox);
    writeF32(pointB, 4, by - oy);
    writeF32(pointB, 8, bz - oz);
}

inline void initCommonBodyParamHeader(u8* param, u32 shapeType) {
    const f32 cOne = readGlobalF32(kConstOneAddr);
    const f32 cB8 = readGlobalF32(kConstParamB8Addr);
    const f32 cZero = readGlobalF32(kConstZeroAddr);
    const f32 cC0 = readGlobalF32(kConstParamC0Addr);
    const f32 cC4 = readGlobalF32(kConstParamC4Addr);

    writeU32(param, 0, kBodyParamBaseVtblAddr);
    writeU32(param, 4, shapeType);
    writeU32(param, 8, 0u);
    writeF32(param, 12, cOne);
    writeU32(param, 16, readGlobalU32(kDefaultVecScaleAddr + 0u));
    writeU32(param, 20, readGlobalU32(kDefaultVecScaleAddr + 4u));
    writeU32(param, 24, readGlobalU32(kDefaultVecScaleAddr + 8u));
    writeU32(param, 28, readGlobalU32(kDefaultVecZeroAddr + 0u));
    writeU32(param, 32, readGlobalU32(kDefaultVecZeroAddr + 4u));
    writeU32(param, 36, readGlobalU32(kDefaultVecZeroAddr + 8u));
    writeF32(param, 40, cZero);
    writeF32(param, 44, cC0);
    writeF32(param, 48, cOne);
    writeF32(param, 52, cOne);
    writeF32(param, 56, cB8);
    writeF32(param, 60, cB8);
    writeF32(param, 64, cC4);
    writeF32(param, 68, cOne);
    writeF32(param, 72, cOne);
    writeF32(param, 76, cOne);
    writeF32(param, 80, cOne);
    writeF32(param, 84, cOne);
    writeF32(param, 88, cOne);
    writeU8(param, 92, 1u);
    writeU8(param, 93, 0u);
    writeU8(param, 94, 0u);
    writeU32(param, 96, 0u);
    writeU32(param, 100, 0u);
    writeU32(param, 104, 15u);
    writeU32(param, 108, 0u);
    writeU32(param, 112, 0u);
    writeU32(param, 116, 0x80000000u);
    writeU8(param, 120, 0u);
    writeU8(param, 121, 0u);
    writeU8(param, 122, 0u);
    writeU8(param, 123, 0u);
    writeU8(param, 124, 0u);
    writeU32(param, 128, kShapeParamBaseVtblAddr);
}

inline u8* finalizeDefaultStringTail(u8* param, s32 strPtrOffset, u32 shapeParamVtbl) {
    const u32 strVtbl = readGlobalU32(kDefaultEmptyStrAddr + 4u);
    const u32 assureFn = readGlobalU32(strVtbl + 28u);
    botw::abi::call<void>(assureFn, kDefaultEmptyStrAddr);
    writeU32(param, strPtrOffset, readGlobalU32(kDefaultEmptyStrAddr));
    writeU32(param, strPtrOffset + 4, 0u);
    writeU32(param, strPtrOffset + 8, 0u);
    writeU8(param, strPtrOffset + 12, 0u);
    writeU32(param, 128, shapeParamVtbl);
    return botw::abi::call<u8*>(kInitBodyParamAddr, param);
}

} // namespace detail_032ae714
#endif

u8* constructUnit032ae714ParamObj(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_032ae714;
    if (self == nullptr) {
        self = botw::abi::call<u8*>(kOpNewAddr, 0x10cu);
        if (self == nullptr)
            return nullptr;
    }

    botw::abi::call<void>(kIParamObjCtorAddr, self);
    writeU32(self, 0x18, kParamObjVtblAddr);

    {
        botw::GuestLocal<GuestSafeString> nameStr;
        nameStr.ptr()->cstr = kParam0NameAddr;
        nameStr.ptr()->vtbl = kSafeStringVtblAddr;
        botw::GuestLocal<GuestSafeString> labelStr;
        labelStr.ptr()->cstr = kParam0LabelAddr;
        labelStr.ptr()->vtbl = kSafeStringVtblAddr;
        botw::GuestLocal<GuestSafeString> metaStr;
        metaStr.ptr()->cstr = kParam0MetaAddr;
        metaStr.ptr()->vtbl = kSafeStringVtblAddr;

        u8* param = offsetGuest(self, 0x1c);
        if (param == nullptr)
            param = botw::abi::call<u8*>(kOpNewAddr, 0x10u);
        if (param != nullptr) {
            botw::abi::call<void>(kParamBaseCtorAddr, param);
            writeU32(param, 8, kParamS32VtblAddr);
            botw::abi::call<void>(kParamInitListNodeAddr, param, nameStr.ptr(), labelStr.ptr(),
                                  metaStr.ptr(), self);
            writeU32(param, 12, 0u);
        }
    }

    initFixedSafeString64Param(self, 0x2c, kParam1NameAddr, kParam1LabelAddr, kParam1MetaAddr);
    initFixedSafeString64Param(self, 0x84, kParam2NameAddr, kParam2LabelAddr, kParam2MetaAddr);

    const u32 defaultF32A = readGlobalU32(kDefaultF32AAddr);
    initScalarF32Param(self, 0xdc, kParam3NameAddr, kParam3LabelAddr, kParam3MetaAddr, defaultF32A);
    initScalarF32Param(self, 0xec, kParam4NameAddr, kParam4LabelAddr, kParam4MetaAddr, defaultF32A);
    initScalarF32Param(self, 0xfc, kParam5NameAddr, kParam5LabelAddr, kParam5MetaAddr,
                       readGlobalU32(kDefaultF32BAddr));

    return self;
#else
    return self;
#endif
}

u8* createExpandedRigidBody(u8* heapOrMgr, u8* srcShape, f32 margin, f32 fallbackRadius) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_032ae714;
    botw::GuestLocal<std::array<u8, 192>> paramStorage;
    u8* param = paramStorage.ptr()->data();

    if (isShapeType(srcShape, kSphereRttiFlagAddr, kSphereRttiDescAddr)) {
        initCommonBodyParamHeader(param, 0u);
        writeU32(param, 132, readGlobalU32(kDefaultVecZeroAddr + 0u));
        writeU32(param, 136, readGlobalU32(kDefaultVecZeroAddr + 4u));
        writeU32(param, 140, readGlobalU32(kDefaultVecZeroAddr + 8u));
        writeF32(param, 144, readGlobalF32(kConstOneAddr));
        writeU32(param, 148, 0u);
        finalizeDefaultStringTail(param, 152, kSphereShapeParamVtblAddr);

        writeU32(param, 0, kSphereBodyParamVtblAddr);
        u8* centerPtr = botw::abi::call<u8*>(kGetSphereTranslateAddr, srcShape);
        writeF32(param, 132, readF32(centerPtr, 0));
        writeF32(param, 136, readF32(centerPtr, 4));
        writeF32(param, 140, readF32(centerPtr, 8));
        const f32 radius = botw::abi::call<f32>(kGetSphereRadiusAddr, srcShape);
        writeF32(param, 144, radius + margin);
        return botw::abi::call<u8*>(kCreateSphereBodyAddr, param, heapOrMgr);
    }

    if (isShapeType(srcShape, kBoxRttiFlagAddr, kBoxRttiDescAddr)) {
        initCommonBodyParamHeader(param, 2u);
        const f32 cHalf = readGlobalF32(kConstHalfAddr);
        writeF32(param, 132, cHalf);
        writeF32(param, 136, cHalf);
        writeF32(param, 140, cHalf);
        writeU32(param, 144, readGlobalU32(kDefaultVecZeroAddr + 0u));
        writeU32(param, 148, readGlobalU32(kDefaultVecZeroAddr + 4u));
        writeU32(param, 152, readGlobalU32(kDefaultVecZeroAddr + 8u));
        writeU32(param, 156, readGlobalU32(kDefaultVecZeroAddr + 0u));
        writeU32(param, 160, readGlobalU32(kDefaultVecZeroAddr + 4u));
        writeU32(param, 164, readGlobalU32(kDefaultVecZeroAddr + 8u));
        writeF32(param, 168, readGlobalF32(kConstParamC0Addr));
        writeU32(param, 172, 0u);
        finalizeDefaultStringTail(param, 176, kBoxShapeParamVtblAddr);

        writeU32(param, 0, kBoxBodyParamVtblAddr);
        u8* translatePtr = botw::abi::call<u8*>(kGetBoxTranslateAddr, srcShape);
        writeF32(param, 144, readF32(translatePtr, 0));
        writeF32(param, 148, readF32(translatePtr, 4));
        writeF32(param, 152, readF32(translatePtr, 8));
        const f32 twoMargin = margin + margin;
        u8* extentsPtr = botw::abi::call<u8*>(kGetBoxExtentsAddr, srcShape);
        writeF32(param, 132, readF32(extentsPtr, 0) + twoMargin);
        writeF32(param, 136, readF32(extentsPtr, 4) + twoMargin);
        writeF32(param, 140, readF32(extentsPtr, 8) + twoMargin);
        return botw::abi::call<u8*>(kCreateBoxBodyAddr, param, heapOrMgr);
    }

    if (isShapeType(srcShape, kCapsuleRttiFlagAddr, kCapsuleRttiDescAddr)) {
        initCommonBodyParamHeader(param, 3u);
        const f32 cOne = readGlobalF32(kConstOneAddr);
        const f32 vx = readGlobalF32(kDefaultVecAxisAddr + 0u);
        const f32 vy = readGlobalF32(kDefaultVecAxisAddr + 4u);
        const f32 vz = readGlobalF32(kDefaultVecAxisAddr + 8u);
        writeF32(param, 132, (-vx) * cOne);
        writeF32(param, 136, (-vy) * cOne);
        writeF32(param, 140, -vz);
        writeF32(param, 144, cOne);
        writeF32(param, 148, vx * cOne);
        writeF32(param, 152, vy * cOne);
        writeF32(param, 156, vz);
        writeF32(param, 160, readGlobalF32(kConstParamC0Addr));
        writeU32(param, 164, 0u);
        finalizeDefaultStringTail(param, 168, kCapsuleShapeParamVtblAddr);

        writeU32(param, 0, kCapsuleBodyParamVtblAddr);
        const f32 radius = botw::abi::call<f32>(kGetCapsuleRadiusAddr, srcShape);
        writeF32(param, 144, radius + margin);
        botw::abi::call<void>(kGetCapsuleVerticesAddr, srcShape, offsetGuest(param, 132),
                              offsetGuest(param, 148));
        expandSegmentEndpoints(offsetGuest(param, 132), offsetGuest(param, 148), margin);
        return botw::abi::call<u8*>(kCreateCapsuleBodyAddr, param, heapOrMgr);
    }

    if (isShapeType(srcShape, kCylinderRttiFlagAddr, kCylinderRttiDescAddr)) {
        initCommonBodyParamHeader(param, 1u);
        const f32 cOne = readGlobalF32(kConstOneAddr);
        const f32 vx = readGlobalF32(kDefaultVecAxisAddr + 0u);
        const f32 vy = readGlobalF32(kDefaultVecAxisAddr + 4u);
        const f32 vz = readGlobalF32(kDefaultVecAxisAddr + 8u);
        writeF32(param, 132, (-vx) * cOne);
        writeF32(param, 136, (-vy) * cOne);
        writeF32(param, 140, -vz);
        writeF32(param, 144, vx * cOne);
        writeF32(param, 148, vy * cOne);
        writeF32(param, 152, vz);
        writeF32(param, 156, cOne);
        writeU32(param, 160, 0u);
        finalizeDefaultStringTail(param, 164, kCylinderShapeParamVtblAddr);

        writeU32(param, 0, kCylinderBodyParamVtblAddr);
        const f32 radius = botw::abi::call<f32>(kGetCylinderRadiusAddr, srcShape);
        writeF32(param, 156, radius);
        botw::abi::call<void>(kGetCylinderVerticesAddr, srcShape, offsetGuest(param, 132),
                              offsetGuest(param, 144));
        expandSegmentEndpoints(offsetGuest(param, 132), offsetGuest(param, 144), margin);
        return botw::abi::call<u8*>(kCreateCylinderBodyAddr, param, heapOrMgr);
    }

    initCommonBodyParamHeader(param, 0u);
    writeU32(param, 132, readGlobalU32(kDefaultVecZeroAddr + 0u));
    writeU32(param, 136, readGlobalU32(kDefaultVecZeroAddr + 4u));
    writeU32(param, 140, readGlobalU32(kDefaultVecZeroAddr + 8u));
    writeF32(param, 144, readGlobalF32(kConstOneAddr));
    writeU32(param, 148, 0u);
    u8* fallbackParam = finalizeDefaultStringTail(param, 152, kSphereShapeParamVtblAddr);

    writeU32(param, 0, kFallbackBodyParamVtblAddr);
    writeF32(param, 144, fallbackRadius + margin);
    return botw::abi::call<u8*>(kCreateSphereBodyAddr, fallbackParam, heapOrMgr);
#else
    (void)heapOrMgr;
    (void)srcShape;
    (void)margin;
    (void)fallbackRadius;
    return nullptr;
#endif
}

void copyShapeWithMargin(u8* dstShape, u8* srcShape, f32 margin, f32 fallbackRadius) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_032ae714;
    if (isShapeType(srcShape, kSphereRttiFlagAddr, kSphereRttiDescAddr)) {
        if (isShapeType(dstShape, kSphereRttiFlagAddr, kSphereRttiDescAddr)) {
            const f32 radius = botw::abi::call<f32>(kGetSphereRadiusAddr, srcShape);
            botw::abi::call<void>(kSetSphereRadiusAddr, dstShape, radius + margin);
        }
        return;
    }

    if (isShapeType(srcShape, kBoxRttiFlagAddr, kBoxRttiDescAddr)) {
        if (isShapeType(dstShape, kBoxRttiFlagAddr, kBoxRttiDescAddr)) {
            const f32 twoMargin = margin + margin;
            u8* extentsPtr = botw::abi::call<u8*>(kGetBoxExtentsAddr, srcShape);
            botw::GuestLocal<GuestVec3> newExtents;
            newExtents.ptr()->x = readF32(extentsPtr, 0) + twoMargin;
            newExtents.ptr()->y = readF32(extentsPtr, 4) + twoMargin;
            newExtents.ptr()->z = readF32(extentsPtr, 8) + twoMargin;
            botw::abi::call<void>(kSetBoxExtentsAddr, dstShape, newExtents.ptr());
        }
        return;
    }

    if (isShapeType(srcShape, kCapsuleRttiFlagAddr, kCapsuleRttiDescAddr)) {
        if (isShapeType(dstShape, kCapsuleRttiFlagAddr, kCapsuleRttiDescAddr)) {
            botw::GuestLocal<GuestVec3> pointA;
            botw::GuestLocal<GuestVec3> pointB;
            botw::abi::call<void>(kGetCapsuleVerticesAddr, srcShape, pointA.ptr(), pointB.ptr());
            expandSegmentEndpoints(reinterpret_cast<u8*>(pointA.ptr()),
                                   reinterpret_cast<u8*>(pointB.ptr()), margin);
            const f32 radius = botw::abi::call<f32>(kGetCapsuleRadiusAddr, srcShape);
            botw::abi::call<void>(kSetCapsuleVerticesAddr, dstShape, pointA.ptr(), pointB.ptr());
            botw::abi::call<void>(kSetCapsuleRadiusAddr, dstShape, radius + margin);
        }
        return;
    }

    if (isShapeType(srcShape, kCylinderRttiFlagAddr, kCylinderRttiDescAddr)) {
        if (isShapeType(dstShape, kCylinderRttiFlagAddr, kCylinderRttiDescAddr)) {
            botw::GuestLocal<GuestVec3> pointA;
            botw::GuestLocal<GuestVec3> pointB;
            botw::abi::call<void>(kGetCylinderVerticesAddr, srcShape, pointA.ptr(), pointB.ptr());
            expandSegmentEndpoints(reinterpret_cast<u8*>(pointA.ptr()),
                                   reinterpret_cast<u8*>(pointB.ptr()), margin);
            const f32 radius = botw::abi::call<f32>(kGetCylinderRadiusAddr, srcShape);
            botw::abi::call<void>(kSetCylinderVerticesAddr, dstShape, pointA.ptr(), pointB.ptr());
            botw::abi::call<void>(kSetCylinderRadiusAddr, dstShape, radius + margin);
        }
        return;
    }

    if (isShapeType(dstShape, kSphereRttiFlagAddr, kSphereRttiDescAddr))
        botw::abi::call<void>(kSetSphereRadiusAddr, dstShape, fallbackRadius + margin);
#else
    (void)dstShape;
    (void)srcShape;
    (void)margin;
    (void)fallbackRadius;
#endif
}

f32 calcShapeFalloff(u8* shape, const u8* point, f32 innerDist, f32 fallbackWidth) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_032ae714;
    botw::GuestLocal<GuestVec3> center;
    botw::abi::call<void>(kGetShapeCenterAddr, center.ptr(), shape);

    const f32 cOne = readGlobalF32(kConstOneAddr);
    const f32 cZero = readGlobalF32(kConstZeroAddr);

    if (isShapeType(shape, kSphereRttiFlagAddr, kSphereRttiDescAddr)) {
        const f32 radius = botw::abi::call<f32>(kGetSphereRadiusAddr, shape);
        const f32 dist = botw::abi::call<f32>(kVec3DistanceAddr, center.ptr(), point);
        f32 t = (dist - innerDist) / radius;
        if (t < cZero)
            return cOne - cZero;
        if (t > cOne)
            t = cOne;
        return cOne - t;
    }

    if (isShapeType(shape, kBoxRttiFlagAddr, kBoxRttiDescAddr)) {
        botw::GuestLocal<std::array<botw::be<f32>, 12>> mtx;
        botw::abi::call<void>(kGetShapeMtxOutAddr, mtx.ptr(), shape);

        const f32 dx = readF32(point, 0) - static_cast<f32>(center.ptr()->x);
        const f32 dy = readF32(point, 4) - static_cast<f32>(center.ptr()->y);
        const f32 dz = readF32(point, 8) - static_cast<f32>(center.ptr()->z);

        const auto& m = *mtx.ptr();
        const f32 localX = std::fmaf(dz, static_cast<f32>(m[8]),
                                     (dx * static_cast<f32>(m[0])) + (dy * static_cast<f32>(m[4])));
        const f32 localY = std::fmaf(dz, static_cast<f32>(m[9]),
                                     (dx * static_cast<f32>(m[1])) + (dy * static_cast<f32>(m[5])));
        const f32 localZ = std::fmaf(dz, static_cast<f32>(m[10]),
                                     (dx * static_cast<f32>(m[2])) + (dy * static_cast<f32>(m[6])));

        botw::GuestLocal<std::array<botw::be<f32>, 6>> aabb;
        const f32 cPosMax = readGlobalF32(kConstPosMaxAddr);
        const f32 cNegMax = readGlobalF32(kConstNegMaxAddr);
        (*aabb.ptr())[0] = cPosMax;
        (*aabb.ptr())[1] = cPosMax;
        (*aabb.ptr())[2] = cPosMax;
        (*aabb.ptr())[3] = cNegMax;
        (*aabb.ptr())[4] = cNegMax;
        (*aabb.ptr())[5] = cNegMax;
        botw::abi::call<void>(kGetShapeAabbAddr, shape, aabb.ptr());

        const f32 cHalf = readGlobalF32(kConstHalfAddr);
        const f32 hx =
            (static_cast<f32>((*aabb.ptr())[3]) - static_cast<f32>((*aabb.ptr())[0])) * cHalf;
        const f32 hy =
            (static_cast<f32>((*aabb.ptr())[4]) - static_cast<f32>((*aabb.ptr())[1])) * cHalf;
        f32 minHalf = hx;
        if (minHalf > hy)
            minHalf = hy;
        const f32 hz =
            (static_cast<f32>((*aabb.ptr())[5]) - static_cast<f32>((*aabb.ptr())[2])) * cHalf;
        if (minHalf > hz)
            minHalf = hz;

        const f32 d0 = std::fabs(localX) - (hx - minHalf);
        const f32 d1 = std::fabs(localY) - (hy - minHalf);
        f32 maxDist = fsel(d0, d0, cZero);
        const f32 d2 = std::fabs(localZ) - (hz - minHalf);
        maxDist = fsel(d1 - maxDist, d1, maxDist);
        maxDist = fsel(d2 - maxDist, d2, maxDist);

        f32 t = (maxDist - innerDist) / minHalf;
        if (t < cZero)
            return cOne - cZero;
        if (t > cOne)
            t = cOne;
        return cOne - t;
    }

    botw::abi::call<void>(kGetShapePositionAddr, shape, center.ptr());
    const f32 dist = botw::abi::call<f32>(kVec3DistanceAddr, center.ptr(), point);
    f32 t = (dist - innerDist) / fallbackWidth;
    if (t < cZero)
        t = cZero;
    else if (t > cOne)
        t = cOne;
    return cOne - t;
#else
    (void)shape;
    (void)point;
    (void)innerDist;
    (void)fallbackWidth;
    return 0.0f;
#endif
}

f32 calcCapsuleOverlap(u8* capsuleShape, u8* otherShape) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_032ae714;
    const f32 cNegMax = readGlobalF32(kConstNegMaxAddr);
    f32 best = cNegMax;

    if (!isShapeType(capsuleShape, kCapsuleRttiFlagAddr, kCapsuleRttiDescAddr))
        return best;

    botw::GuestLocal<GuestVec3> otherCenter;
    botw::abi::call<void>(kGetShapeCenterAddr, otherCenter.ptr(), otherShape);

    botw::GuestLocal<std::array<botw::be<f32>, 12>> otherMtx;
    botw::abi::call<void>(kGetShapeMtxInOutAddr, otherShape, otherMtx.ptr());

    const f32 cPosMax = readGlobalF32(kConstPosMaxAddr);
    botw::GuestLocal<std::array<botw::be<f32>, 6>> aabb;
    (*aabb.ptr())[0] = cPosMax;
    (*aabb.ptr())[1] = cPosMax;
    (*aabb.ptr())[2] = cPosMax;
    (*aabb.ptr())[3] = cNegMax;
    (*aabb.ptr())[4] = cNegMax;
    (*aabb.ptr())[5] = cNegMax;
    botw::abi::call<void>(kGetShapeAabbAddr, otherShape, aabb.ptr());

    const f32 cHalf = readGlobalF32(kConstHalfAddr);
    const std::array<f32, 3> halfExtents = {
        (static_cast<f32>((*aabb.ptr())[3]) - static_cast<f32>((*aabb.ptr())[0])) * cHalf,
        (static_cast<f32>((*aabb.ptr())[4]) - static_cast<f32>((*aabb.ptr())[1])) * cHalf,
        (static_cast<f32>((*aabb.ptr())[5]) - static_cast<f32>((*aabb.ptr())[2])) * cHalf,
    };

    const f32 capsuleRadius = botw::abi::call<f32>(kGetCapsuleRadiusAddr, capsuleShape);
    botw::GuestLocal<std::array<GuestVec3, 2>> endpoints;
    botw::abi::call<void>(kConstructArrayAddr, endpoints.ptr(), 2u, 12u, kVec3CtorAddr);
    botw::abi::call<void>(kGetCapsuleWorldVerticesAddr, capsuleShape, &(*endpoints.ptr())[0],
                          &(*endpoints.ptr())[1]);

    const f32 cZero = readGlobalF32(kConstZeroAddr);
    const f32 cOne = readGlobalF32(kConstOneAddr);
    const auto& m = *otherMtx.ptr();

    for (std::size_t i = 0; i < 2; ++i) {
        const auto& ep = (*endpoints.ptr())[i];
        f32 dx = static_cast<f32>(ep.x) - static_cast<f32>(otherCenter.ptr()->x);
        f32 dy = static_cast<f32>(ep.y) - static_cast<f32>(otherCenter.ptr()->y);
        f32 dz = static_cast<f32>(ep.z) - static_cast<f32>(otherCenter.ptr()->z);

        f32 dist = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        if (dist > cZero) {
            const f32 inv = invSqrt(dist);
            dx *= inv;
            dy *= inv;
            dz *= inv;
            dist *= inv;
        }

        if (isShapeType(otherShape, kSphereRttiFlagAddr, kSphereRttiDescAddr)) {
            const f32 otherRadius = botw::abi::call<f32>(kGetSphereRadiusAddr, otherShape);
            const f32 overlap = otherRadius - dist;
            best = fsel(overlap - best, overlap, best);
        } else {
            f32 minAxisOverlap = cPosMax;
            for (std::size_t axis = 0; axis < 3; ++axis) {
                const f32 colX = static_cast<f32>(m[axis]);
                const f32 colY = static_cast<f32>(m[4 + axis]);
                const f32 colZ = static_cast<f32>(m[8 + axis]);
                const f32 dot = std::fmaf(colZ, dz, (colX * dx) + (colY * dy));
                f32 absDot = std::fabs(dot);
                if (absDot < cZero)
                    absDot = cZero;
                else if (absDot > cOne)
                    absDot = cOne;
                const f32 val = -std::fmaf(dist, absDot, -halfExtents[axis]);
                minAxisOverlap = fsel(val - minAxisOverlap, minAxisOverlap, val);
            }
            best = fsel(minAxisOverlap - best, minAxisOverlap, best);
        }
    }

    return best + capsuleRadius;
#else
    (void)capsuleShape;
    (void)otherShape;
    return 0.0f;
#endif
}

BOTW_EXPORT(0x032aa448, &constructUnit032ae714ParamObj);
BOTW_EXPORT(0x032abb44, &createExpandedRigidBody);
BOTW_EXPORT(0x032aca14, &copyShapeWithMargin);
BOTW_EXPORT(0x032ad768, &calcShapeFalloff);
BOTW_EXPORT(0x032adde4, &calcCapsuleOverlap);

} // namespace ksys
