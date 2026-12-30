#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_03898a5c {

constexpr u32 kFnGetShapeType = 0x0389bce0u;
constexpr u32 kFnFillSphereDesc = 0x0389c180u;
constexpr u32 kFnFillCapsuleDesc = 0x0389c1a8u;
constexpr u32 kFnFillCylinderDesc = 0x0389c1e8u;
constexpr u32 kFnFillBoxDesc = 0x0389c230u;
constexpr u32 kFnFillPolytopeDesc = 0x0389c288u;
constexpr u32 kFnFillCharacterPrismDesc = 0x0389c298u;

constexpr u32 kFnCreateSphereShape = 0x034b3510u;
constexpr u32 kFnCreateCapsuleShape = 0x034ac994u;
constexpr u32 kFnCreateBoxShape = 0x034ab08cu;
constexpr u32 kFnCreateCylinderShape = 0x034af3a8u;
constexpr u32 kFnCreatePolytopeShape = 0x034b25bcu;
constexpr u32 kFnCreateCharacterPrismShape = 0x038dae70u;
constexpr u32 kFnCreateListShape = 0x034ad324u;
constexpr u32 kFnAddListSphere = 0x034ad720u;
constexpr u32 kFnAddListCapsule = 0x034ad724u;
constexpr u32 kFnAddListCylinder = 0x034ad728u;
constexpr u32 kFnAddListBox = 0x034ad72cu;
constexpr u32 kFnAddListPolytope = 0x034ad730u;
constexpr u32 kFnAddListCharacterPrism = 0x034ad734u;
constexpr u32 kFnSetPolytopeVertex = 0x034b2654u;

constexpr u32 kFnGetInitLock = 0x030ac724u;
constexpr u32 kFnLockCriticalSection = 0x030bb668u;
constexpr u32 kFnUnlockCriticalSection = 0x030bb69cu;
constexpr u32 kFnInitBufferedSafeString = 0x030b0fbcu;
constexpr u32 kFnRegisterAtExit = 0x0420ce6cu;
constexpr u32 kFnSplitEnumTable = 0x030ac648u;
constexpr u32 kFnApplyRagdollEnum = 0x034729a0u;
constexpr u32 kFnAllocWithHeap = 0x0308e5a0u;
constexpr u32 kFnAllocGlobal = 0x0308e578u;
constexpr u32 kFnCtorRagdollController = 0x034662d8u;
constexpr u32 kFnInitRagdollController = 0x0346710cu;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;

constexpr u32 kFnCtorParamObjBase = 0x03ad4ed0u;
constexpr u32 kFnCtorParamBase = 0x03acfe58u;
constexpr u32 kFnInitParam = 0x03acfdfcu;

constexpr u32 kAddrZeroVec3 = 0x10549dd0u;
constexpr u32 kAddrUnitY = 0x10549de8u;
constexpr u32 kAddrUnitZ = 0x10549df4u;
constexpr u32 kAddrEmptySafeString = 0x10549fecu;
constexpr u32 kAddrNullCharByte = 0x10263a00u;
constexpr u32 kAddrSafeStringVtable = 0x10263910u;
constexpr u32 kAddrBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kAddrFixedString223VtableInit = 0x1032e3a0u;
constexpr u32 kAddrFixedString223VtableFinal = 0x1032e3d0u;
constexpr u32 kAddrFixedString32VtableInit = 0x1032ecb0u;
constexpr u32 kAddrFixedString32VtableFinal = 0x1032ece0u;
constexpr u32 kAddrParamString32Vtable = 0x1032ede0u;
constexpr u32 kAddrParamIntVtable = 0x1032ed50u;
constexpr u32 kAddrParamObjAVtable = 0x1032eeb8u;
constexpr u32 kAddrParamObjBVtable = 0x1032ef00u;

constexpr u32 kAddrStrEnumList = 0x1032e7e8u;
constexpr u32 kAddrEnumTableGuard = 0x10486310u;
constexpr u32 kAddrEnumStringGuard = 0x10486314u;
constexpr u32 kAddrEnumStringObj = 0x104966c0u;
constexpr u32 kAddrEnumTablePtr = 0x104967acu;
constexpr u32 kAddrEnumTableBuf = 0x104967b0u;
constexpr u32 kAddrEnumAtExitNode = 0x1047c8e4u;
constexpr u32 kAddrPhysicsSystemInstance = 0x1046fe50u;

constexpr u32 kAddrParamLabelString = 0x1032ecadu;
constexpr u32 kAddrParamLabelInt = 0x1032ecacu;
constexpr u32 kAddrParamNameObjA0 = 0x1032ef78u;
constexpr u32 kAddrParamNameObjA1 = 0x1032ef80u;
constexpr u32 kAddrParamNameObjA2 = 0x1032ef74u;
constexpr u32 kAddrParamNameObjB0 = 0x1032ef88u;
constexpr u32 kAddrParamNameObjB1 = 0x1032ef90u;

constexpr u32 kSafeStringMaxLen = 0x80000u;

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* addGuestOffset(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(const u8* base, s32 offset) {
    return *addGuestOffset(const_cast<u8*>(base), offset);
}

inline u32 readU32(const u8* base, s32 offset) {
    const u8* ptr = addGuestOffset(const_cast<u8*>(base), offset);
    return (static_cast<u32>(ptr[0]) << 24) | (static_cast<u32>(ptr[1]) << 16) |
           (static_cast<u32>(ptr[2]) << 8) | static_cast<u32>(ptr[3]);
}

inline s32 readS32(const u8* base, s32 offset) { return static_cast<s32>(readU32(base, offset)); }

inline f32 readF32(const u8* base, s32 offset) { return std::bit_cast<f32>(readU32(base, offset)); }

inline u8* readPtr(const u8* base, s32 offset) { return guestPtr(readU32(base, offset)); }

inline void writeU8(u8* base, s32 offset, u8 value) { *addGuestOffset(base, offset) = value; }

inline void writeU16(u8* base, s32 offset, u16 value) {
    u8* ptr = addGuestOffset(base, offset);
    ptr[0] = static_cast<u8>(value >> 8);
    ptr[1] = static_cast<u8>(value);
}

inline void writeU32(u8* base, s32 offset, u32 value) {
    u8* ptr = addGuestOffset(base, offset);
    ptr[0] = static_cast<u8>(value >> 24);
    ptr[1] = static_cast<u8>(value >> 16);
    ptr[2] = static_cast<u8>(value >> 8);
    ptr[3] = static_cast<u8>(value);
}

inline void writeF32(u8* base, s32 offset, f32 value) {
    writeU32(base, offset, std::bit_cast<u32>(value));
}

inline void callVtableVoid(u8* obj, s32 vtableFieldOff, s32 slotOff) {
    const u32 vtableAddr = readU32(obj, vtableFieldOff);
    const u32 fnAddr = readU32(guestPtr(vtableAddr), slotOff);
    botw::abi::call<void>(fnAddr, obj);
}

inline void callVtableVoidU32(u8* obj, s32 vtableFieldOff, s32 slotOff, u32 arg) {
    const u32 vtableAddr = readU32(obj, vtableFieldOff);
    const u32 fnAddr = readU32(guestPtr(vtableAddr), slotOff);
    botw::abi::call<void>(fnAddr, obj, arg);
}

inline u32 fetchEmptySafeStringCstr() {
    u8* emptyStr = guestPtr(kAddrEmptySafeString);
    callVtableVoid(emptyStr, 0x04, 0x1c);
    return readU32(emptyStr, 0x00);
}

inline f32 negateF32Bits(u32 bits) { return std::bit_cast<f32>(bits ^ 0x80000000u); }

inline void initSphereDesc(u8* desc) {
    const u8* zeroVec = guestPtr(kAddrZeroVec3);
    writeU32(desc, 0x00, readU32(zeroVec, 0x00));
    writeU32(desc, 0x04, readU32(zeroVec, 0x04));
    writeU32(desc, 0x08, readU32(zeroVec, 0x08));
    writeF32(desc, 0x0c, 1.0f);
    writeU32(desc, 0x10, 0u);
    const u32 emptyCstr = fetchEmptySafeStringCstr();
    writeU32(desc, 0x14, emptyCstr);
    writeU32(desc, 0x18, 0u);
    writeU32(desc, 0x1c, 0u);
    writeU8(desc, 0x20, 0u);
}

inline void initCapsuleDesc(u8* desc) {
    const u8* unitY = guestPtr(kAddrUnitY);
    const u32 uxBits = readU32(unitY, 0x00);
    const u32 uyBits = readU32(unitY, 0x04);
    const u32 uzBits = readU32(unitY, 0x08);
    const f32 ux = std::bit_cast<f32>(uxBits);
    const f32 uy = std::bit_cast<f32>(uyBits);
    const f32 negX = negateF32Bits(uxBits);
    const f32 negY = negateF32Bits(uyBits);
    const f32 negZ = negateF32Bits(uzBits);

    writeF32(desc, 0x00, static_cast<f32>(negX * 1.0f));
    writeF32(desc, 0x04, static_cast<f32>(negY * 1.0f));
    writeF32(desc, 0x08, negZ);
    writeF32(desc, 0x0c, static_cast<f32>(ux * 1.0f));
    writeF32(desc, 0x10, static_cast<f32>(uy * 1.0f));
    writeU32(desc, 0x14, uzBits);
    writeF32(desc, 0x18, 1.0f);
    writeU32(desc, 0x1c, 0u);
    const u32 emptyCstr = fetchEmptySafeStringCstr();
    writeU32(desc, 0x20, emptyCstr);
    writeU32(desc, 0x24, 0u);
    writeU32(desc, 0x28, 0u);
    writeU8(desc, 0x2c, 0u);
}

inline void initBoxDesc(u8* desc) {
    const u8* zeroVec = guestPtr(kAddrZeroVec3);
    const u32 zx = readU32(zeroVec, 0x00);
    const u32 zy = readU32(zeroVec, 0x04);
    const u32 zz = readU32(zeroVec, 0x08);

    writeF32(desc, 0x00, 0.5f);
    writeF32(desc, 0x04, 0.5f);
    writeF32(desc, 0x08, 0.5f);
    writeU32(desc, 0x0c, zx);
    writeU32(desc, 0x10, zy);
    writeU32(desc, 0x14, zz);
    writeU32(desc, 0x18, zx);
    writeU32(desc, 0x1c, zy);
    writeU32(desc, 0x20, zz);
    writeF32(desc, 0x24, 0.05f);
    writeU32(desc, 0x28, 0u);
    const u32 emptyCstr = fetchEmptySafeStringCstr();
    writeU32(desc, 0x2c, emptyCstr);
    writeU32(desc, 0x30, 0u);
    writeU32(desc, 0x34, 0u);
    writeU8(desc, 0x38, 0u);
}

inline void initCylinderDesc(u8* desc) {
    const u8* unitY = guestPtr(kAddrUnitY);
    const u32 uxBits = readU32(unitY, 0x00);
    const u32 uyBits = readU32(unitY, 0x04);
    const u32 uzBits = readU32(unitY, 0x08);
    const f32 ux = std::bit_cast<f32>(uxBits);
    const f32 uy = std::bit_cast<f32>(uyBits);
    const f32 negX = negateF32Bits(uxBits);
    const f32 negY = negateF32Bits(uyBits);
    const f32 negZ = negateF32Bits(uzBits);

    writeF32(desc, 0x00, static_cast<f32>(negX * 1.0f));
    writeF32(desc, 0x04, static_cast<f32>(negY * 1.0f));
    writeF32(desc, 0x08, negZ);
    writeF32(desc, 0x0c, 1.0f);
    writeF32(desc, 0x10, static_cast<f32>(ux * 1.0f));
    writeF32(desc, 0x14, static_cast<f32>(uy * 1.0f));
    writeU32(desc, 0x18, uzBits);
    writeF32(desc, 0x1c, 0.05f);
    writeU32(desc, 0x20, 0u);
    const u32 emptyCstr = fetchEmptySafeStringCstr();
    writeU32(desc, 0x24, emptyCstr);
    writeU32(desc, 0x28, 0u);
    writeU32(desc, 0x2c, 0u);
    writeU8(desc, 0x30, 0u);
}

inline void initPolytopeDesc(u8* desc) {
    writeU16(desc, 0x00, 32u);
    writeU32(desc, 0x04, 0u);
    const u32 emptyCstr = fetchEmptySafeStringCstr();
    writeU32(desc, 0x08, emptyCstr);
    writeU32(desc, 0x0c, 0u);
    writeU32(desc, 0x10, 0u);
    writeU8(desc, 0x14, 0u);
}

inline void initCharacterPrismDesc(u8* desc) {
    const u8* zeroVec = guestPtr(kAddrZeroVec3);
    writeF32(desc, 0x00, 0.35f);
    writeF32(desc, 0x04, 0.5f);
    writeF32(desc, 0x08, 1.5f);
    writeF32(desc, 0x0c, 1.8f);
    writeU32(desc, 0x10, readU32(zeroVec, 0x00));
    writeU32(desc, 0x14, readU32(zeroVec, 0x04));
    writeU32(desc, 0x18, readU32(zeroVec, 0x08));
    writeU32(desc, 0x1c, 0u);
    const u32 emptyCstr = fetchEmptySafeStringCstr();
    writeU32(desc, 0x20, emptyCstr);
    writeU32(desc, 0x24, 0u);
    writeU32(desc, 0x28, 0u);
    writeU8(desc, 0x2c, 0u);
}

inline u8* getShapeParamEntry(u8* self, u32 index, u32 byteOffset) {
    const u32 count = readU32(self, 0x88);
    u8* arrayBase = readPtr(self, 0x8c);
    if (index < count)
        return addGuestOffset(arrayBase, static_cast<s32>(byteOffset));
    return arrayBase;
}

inline bool safeStringEqualsLiteral(u8* lhsSafeStr, u32 rhsLiteralAddr) {
    botw::GuestLocal<std::array<u8, 8>> rhsBuf;
    u8* rhsStr = rhsBuf.ptr()->data();
    writeU32(rhsStr, 0x00, rhsLiteralAddr);
    writeU32(rhsStr, 0x04, kAddrSafeStringVtable);

    callVtableVoid(lhsSafeStr, 0x04, 0x1c);
    callVtableVoid(lhsSafeStr, 0x04, 0x1c);
    const u32 lhsCstrAddr = readU32(lhsSafeStr, 0x00);
    callVtableVoid(rhsStr, 0x04, 0x1c);
    const u32 rhsCstrAddr = readU32(rhsStr, 0x00);
    if (lhsCstrAddr == rhsCstrAddr)
        return true;

    const u8 nullChar = readU8(guestPtr(kAddrNullCharByte), 0);
    u32 pLhs = readU32(lhsSafeStr, 0x00);
    u32 pRhs = readU32(rhsStr, 0x00);
    for (u32 i = 0; i <= kSafeStringMaxLen; ++i) {
        const u8 cLhs = *guestPtr(pLhs + i);
        const u8 cRhs = *guestPtr(pRhs + i);
        if (cLhs != cRhs)
            return false;
        if (cLhs == nullChar)
            return true;
    }
    return false;
}

inline s32 scanSafeStringLen(u32 strAddr, u8 nullChar) {
    u32 cur = strAddr;
    if (*guestPtr(cur) == nullChar)
        return 0;
    s32 len = 0;
    while (true) {
        ++len;
        ++cur;
        if (len > static_cast<s32>(kSafeStringMaxLen))
            return 0;
        if (*guestPtr(cur) == nullChar)
            return len;
    }
}

inline void copyBufferedStringBytes(u32 dstAddr, s32 dstCap, u32 srcAddr, u8 nullChar, s32 len) {
    if (len >= dstCap)
        len = dstCap - 1;
    botw::abi::call<void>(kFnOSBlockMove, guestPtr(dstAddr), guestPtr(srcAddr),
                          static_cast<u32>(len), 0u);
    *guestPtr(dstAddr + static_cast<u32>(len)) = nullChar;
}

inline void initTempFixedString32FromEmpty(u8* tmpStr, u32& cachedEmptyVtable, u32& cachedEmptyCstr,
                                           bool firstUse) {
    const u32 bufAddr = botw::host_to_guest(tmpStr) + 12u;
    writeU32(tmpStr, 0x00, bufAddr);
    writeU32(tmpStr, 0x04, kAddrBufferedSafeStringVtable);
    writeU32(tmpStr, 0x08, 32u);
    botw::abi::call<void>(kFnInitBufferedSafeString, tmpStr);
    writeU32(tmpStr, 0x04, kAddrFixedString32VtableInit);

    u8* emptyStr = guestPtr(kAddrEmptySafeString);
    const u32 dstAddr = readU32(tmpStr, 0x00);
    if (firstUse) {
        cachedEmptyVtable = readU32(emptyStr, 0x04);
        const u32 fnAddr = readU32(guestPtr(cachedEmptyVtable), 0x1c);
        botw::abi::call<void>(fnAddr, emptyStr);
        cachedEmptyCstr = readU32(emptyStr, 0x00);
    } else {
        const u32 fnAddr = readU32(guestPtr(cachedEmptyVtable), 0x1c);
        botw::abi::call<void>(fnAddr, emptyStr);
    }

    if (dstAddr != cachedEmptyCstr) {
        const u32 fnAddr = readU32(guestPtr(cachedEmptyVtable), 0x1c);
        botw::abi::call<void>(fnAddr, emptyStr);
        const u8 nullChar = readU8(guestPtr(kAddrNullCharByte), 0);
        const s32 len = scanSafeStringLen(cachedEmptyCstr, nullChar);
        const s32 cap = readS32(tmpStr, 0x08);
        copyBufferedStringBytes(dstAddr, cap, cachedEmptyCstr, nullChar, len);
    }
    writeU32(tmpStr, 0x04, kAddrFixedString32VtableFinal);
}

inline void initString32Param(u8* owner, s32 memberOffset, u32 nameAddr, u8* defaultStrObj) {
    botw::GuestLocal<std::array<u8, 8>> nameBuf;
    botw::GuestLocal<std::array<u8, 8>> labelBuf;
    u8* nameStr = nameBuf.ptr()->data();
    u8* labelStr = labelBuf.ptr()->data();
    writeU32(nameStr, 0x00, nameAddr);
    writeU32(nameStr, 0x04, kAddrSafeStringVtable);

    u8* param = addGuestOffset(owner, memberOffset);
    if (param == nullptr) {
        param = botw::abi::call<u8*>(kFnAllocGlobal, 56u);
        if (param == nullptr)
            return;
    }

    botw::abi::call<void>(kFnCtorParamBase, param);
    writeU32(param, 0x08, kAddrParamString32Vtable);

    u8* strMember = addGuestOffset(param, 0x0c);
    if (strMember == nullptr)
        strMember = botw::abi::call<u8*>(kFnAllocGlobal, 44u);

    if (strMember != nullptr) {
        writeU32(strMember, 0x04, kAddrSafeStringVtable);
        writeU32(strMember, 0x00, botw::host_to_guest(strMember) + 12u);
        writeU32(strMember, 0x04, kAddrBufferedSafeStringVtable);
        writeU32(strMember, 0x08, 32u);
        botw::abi::call<void>(kFnInitBufferedSafeString, strMember);
        writeU32(strMember, 0x04, kAddrFixedString32VtableInit);
        const u8 nullChar = readU8(guestPtr(kAddrNullCharByte), 0);
        *readPtr(strMember, 0x00) = nullChar;
    }

    writeU32(param, 0x10, kAddrFixedString32VtableFinal);
    writeU32(labelStr, 0x00, kAddrParamLabelString);
    writeU32(labelStr, 0x04, kAddrSafeStringVtable);
    botw::abi::call<void>(kFnInitParam, param, nameStr, nameStr, labelStr, owner);

    const u32 dstAddr = readU32(param, 0x0c);
    callVtableVoid(defaultStrObj, 0x04, 0x1c);
    const u32 srcAddr = readU32(defaultStrObj, 0x00);
    if (dstAddr != srcAddr) {
        callVtableVoid(defaultStrObj, 0x04, 0x1c);
        const u32 scanAddr = readU32(defaultStrObj, 0x00);
        const u8 nullChar = readU8(guestPtr(kAddrNullCharByte), 0);
        const s32 len = scanSafeStringLen(scanAddr, nullChar);
        const s32 cap = readS32(param, 0x14);
        copyBufferedStringBytes(dstAddr, cap, srcAddr, nullChar, len);
    }
}

} // namespace detail_03898a5c
#endif

u8* createRigidBodyShapeFromParam(u8* self, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03898a5c;

    if (readU32(self, 0x4c) == 1u) {
        const u32 shapeType = botw::abi::call<u32>(kFnGetShapeType, readPtr(self, 0x8c));
        switch (shapeType) {
        case 0u: {
            botw::GuestLocal<std::array<u8, 0x24>> descBuf;
            u8* desc = descBuf.ptr()->data();
            initSphereDesc(desc);
            botw::abi::call<void>(kFnFillSphereDesc, readPtr(self, 0x8c), desc);
            return botw::abi::call<u8*>(kFnCreateSphereShape, desc, heap);
        }
        case 1u: {
            botw::GuestLocal<std::array<u8, 0x30>> descBuf;
            u8* desc = descBuf.ptr()->data();
            initCapsuleDesc(desc);
            botw::abi::call<void>(kFnFillCapsuleDesc, readPtr(self, 0x8c), desc);
            return botw::abi::call<u8*>(kFnCreateCapsuleShape, desc, heap);
        }
        case 2u: {
            botw::GuestLocal<std::array<u8, 0x3c>> descBuf;
            u8* desc = descBuf.ptr()->data();
            initBoxDesc(desc);
            botw::abi::call<void>(kFnFillBoxDesc, readPtr(self, 0x8c), desc);
            return botw::abi::call<u8*>(kFnCreateBoxShape, desc, heap);
        }
        case 3u: {
            botw::GuestLocal<std::array<u8, 0x34>> descBuf;
            u8* desc = descBuf.ptr()->data();
            initCylinderDesc(desc);
            botw::abi::call<void>(kFnFillCylinderDesc, readPtr(self, 0x8c), desc);
            return botw::abi::call<u8*>(kFnCreateCylinderShape, desc, heap);
        }
        case 4u: {
            botw::GuestLocal<std::array<u8, 0x18>> descBuf;
            u8* desc = descBuf.ptr()->data();
            initPolytopeDesc(desc);
            botw::abi::call<void>(kFnFillPolytopeDesc, readPtr(self, 0x8c), desc);
            u8* poly = botw::abi::call<u8*>(kFnCreatePolytopeShape, desc, heap);

            u8* entry = readPtr(self, 0x8c);
            s32 remaining = readS32(entry, 0xc8);
            u32 vertIdx = 0u;
            if (remaining > 0) {
                while (true) {
                    const u32 vertCap = readU32(entry, 0xcc);
                    u8* vertBase = readPtr(entry, 0xd0);
                    if (vertIdx < vertCap)
                        vertBase = addGuestOffset(vertBase, static_cast<s32>(vertIdx * 24u));
                    botw::abi::call<void>(kFnSetPolytopeVertex, poly, vertIdx,
                                          addGuestOffset(vertBase, 12));
                    --remaining;
                    ++vertIdx;
                    if (remaining == 0)
                        break;
                    entry = readPtr(self, 0x8c);
                }
            }
            callVtableVoid(poly, 0x00, 0x44);
            return poly;
        }
        case 6u: {
            botw::GuestLocal<std::array<u8, 0x30>> descBuf;
            u8* desc = descBuf.ptr()->data();
            initCharacterPrismDesc(desc);
            botw::abi::call<void>(kFnFillCharacterPrismDesc, readPtr(self, 0x8c), desc);
            return botw::abi::call<u8*>(kFnCreateCharacterPrismShape, desc, heap);
        }
        default:
            return nullptr;
        }
    }

    botw::GuestLocal<std::array<u8, 4>> listDescBuf;
    u8* listDesc = listDescBuf.ptr()->data();
    writeU8(listDesc, 0, static_cast<u8>(readU32(self, 0x4c)));
    u8* listShape = botw::abi::call<u8*>(kFnCreateListShape, listDesc, heap);

    u32 byteOffset = 0u;
    for (s32 i = 0; i < static_cast<s32>(readU8(listDesc, 0)); ++i, byteOffset += 452u) {
        const u32 idx = static_cast<u32>(i);
        u8* entry = getShapeParamEntry(self, idx, byteOffset);
        const u32 shapeType = botw::abi::call<u32>(kFnGetShapeType, entry);

        switch (shapeType) {
        case 0u: {
            botw::GuestLocal<std::array<u8, 0x24>> descBuf;
            u8* desc = descBuf.ptr()->data();
            initSphereDesc(desc);
            botw::abi::call<void>(kFnFillSphereDesc, getShapeParamEntry(self, idx, byteOffset),
                                  desc);
            botw::abi::call<void>(kFnAddListSphere, listShape, idx, desc, heap);
            break;
        }
        case 1u: {
            botw::GuestLocal<std::array<u8, 0x30>> descBuf;
            u8* desc = descBuf.ptr()->data();
            initCapsuleDesc(desc);
            botw::abi::call<void>(kFnFillCapsuleDesc, getShapeParamEntry(self, idx, byteOffset),
                                  desc);
            botw::abi::call<void>(kFnAddListCapsule, listShape, idx, desc, heap);
            break;
        }
        case 2u: {
            botw::GuestLocal<std::array<u8, 0x3c>> descBuf;
            u8* desc = descBuf.ptr()->data();
            initBoxDesc(desc);
            botw::abi::call<void>(kFnFillBoxDesc, getShapeParamEntry(self, idx, byteOffset), desc);
            botw::abi::call<void>(kFnAddListBox, listShape, idx, desc, heap);
            break;
        }
        case 3u: {
            botw::GuestLocal<std::array<u8, 0x34>> descBuf;
            u8* desc = descBuf.ptr()->data();
            initCylinderDesc(desc);
            botw::abi::call<void>(kFnFillCylinderDesc, getShapeParamEntry(self, idx, byteOffset),
                                  desc);
            botw::abi::call<void>(kFnAddListCylinder, listShape, idx, desc, heap);
            break;
        }
        case 4u: {
            botw::GuestLocal<std::array<u8, 0x18>> descBuf;
            u8* desc = descBuf.ptr()->data();
            initPolytopeDesc(desc);
            botw::abi::call<void>(kFnFillPolytopeDesc, getShapeParamEntry(self, idx, byteOffset),
                                  desc);
            u8* poly = botw::abi::call<u8*>(kFnAddListPolytope, listShape, idx, desc, heap);

            u8* polyEntry = getShapeParamEntry(self, idx, byteOffset);
            s32 remaining = readS32(polyEntry, 0xc8);
            u32 vertIdx = 0u;
            if (remaining > 0) {
                while (true) {
                    const u32 vertCap = readU32(polyEntry, 0xcc);
                    u8* vertBase = readPtr(polyEntry, 0xd0);
                    if (vertIdx < vertCap)
                        vertBase = addGuestOffset(vertBase, static_cast<s32>(vertIdx * 24u));
                    botw::abi::call<void>(kFnSetPolytopeVertex, poly, vertIdx,
                                          addGuestOffset(vertBase, 12));
                    --remaining;
                    ++vertIdx;
                    if (remaining == 0)
                        break;
                    polyEntry = getShapeParamEntry(self, idx, byteOffset);
                }
            }
            callVtableVoid(poly, 0x00, 0x44);
            break;
        }
        case 6u: {
            botw::GuestLocal<std::array<u8, 0x30>> descBuf;
            u8* desc = descBuf.ptr()->data();
            initCharacterPrismDesc(desc);
            botw::abi::call<void>(kFnFillCharacterPrismDesc,
                                  getShapeParamEntry(self, idx, byteOffset), desc);
            botw::abi::call<void>(kFnAddListCharacterPrism, listShape, idx, desc, heap);
            break;
        }
        default:
            if (listShape != nullptr)
                callVtableVoidU32(listShape, 0x00, 0x2c, 3u);
            return nullptr;
        }
    }

    callVtableVoid(listShape, 0x00, 0x44);
    return listShape;
#else
    (void)self;
    (void)heap;
    return nullptr;
#endif
}

BOTW_EXPORT(0x038953ec, &createRigidBodyShapeFromParam);

u8* createRagdollControllerFromParam(u8* self, u8* owner, u8* heap, f32 scale) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03898a5c;

    if (readU8(self, 0x1f0) == 0u)
        return nullptr;

    botw::GuestLocal<std::array<u8, 0x5c>> descBuf;
    u8* desc = descBuf.ptr()->data();

    const u8* zeroVec = guestPtr(kAddrZeroVec3);
    writeU32(desc, 0x00, readU32(zeroVec, 0x00));
    writeU32(desc, 0x04, readU32(zeroVec, 0x04));
    writeU32(desc, 0x08, readU32(zeroVec, 0x08));

    const u8* unitZ = guestPtr(kAddrUnitZ);
    writeU32(desc, 0x0c, readU32(unitZ, 0x00));
    writeU32(desc, 0x10, readU32(unitZ, 0x04));
    writeU32(desc, 0x14, readU32(unitZ, 0x08));

    writeF32(desc, 0x24, 3.0f);
    writeF32(desc, 0x30, 1000000.0f);
    writeF32(desc, 0x38, 1.0f);
    writeF32(desc, 0x3c, 1.0f);
    writeF32(desc, 0x40, 100.0f);
    writeF32(desc, 0x44, 1.0f);
    writeF32(desc, 0x48, 0.01f);
    writeU32(desc, 0x4c, 0u);
    writeU32(desc, 0x50, 4u);
    writeU32(desc, 0x54, 0u);
    writeU8(desc, 0x58, 0u);
    writeU8(desc, 0x59, 0u);

    const f32 width = readF32(self, 0x200);
    if (!(width > 0.0f))
        return nullptr;
    writeF32(desc, 0x18, static_cast<f32>(width * scale));

    const f32 height = readF32(self, 0x210);
    if (!(height > 0.0f))
        return nullptr;
    writeF32(desc, 0x1c, static_cast<f32>(height * scale));

    const u32 count = readU32(self, 0x220);
    writeU32(desc, 0x20, count != 0u ? count : 16u);

    const f32 damping = readF32(self, 0x230);
    writeF32(desc, 0x28, (damping > 0.0f) ? damping : 3.0f);

    const f32 maxForce = readF32(self, 0x240);
    writeF32(desc, 0x2c, (maxForce > 0.0f) ? maxForce : 1000000.0f);

    const f32 maxTorque = readF32(self, 0x250);
    writeF32(desc, 0x34, (maxTorque > 0.0f) ? maxTorque : 1000000.0f);

    const u8 nullChar = readU8(guestPtr(kAddrNullCharByte), 0);
    const u32 safeStrEnsureFn = readU32(guestPtr(kAddrSafeStringVtable), 0x1c);

    for (u32 enumIdx = 0u; enumIdx < 21u; ++enumIdx) {
        if (readU32(guestPtr(kAddrEnumTableGuard), 0) == 0u) {
            writeU32(guestPtr(kAddrEnumTablePtr), 0, 0u);
            writeU32(guestPtr(kAddrEnumTableGuard), 0, 1u);
        }

        u32 tableAddr = readU32(guestPtr(kAddrEnumTablePtr), 0);
        if (tableAddr == 0u) {
            u8* lock = botw::abi::call<u8*>(kFnGetInitLock);
            botw::abi::call<void>(kFnLockCriticalSection, lock);

            if (readU32(guestPtr(kAddrEnumTablePtr), 0) == 0u) {
                u8* enumStr = guestPtr(kAddrEnumStringObj);
                if (readU32(guestPtr(kAddrEnumStringGuard), 0) == 0u) {
                    writeU32(guestPtr(kAddrEnumStringGuard), 0, 1u);
                    writeU32(enumStr, 0x00, kAddrEnumStringObj + 12u);
                    writeU32(enumStr, 0x04, kAddrBufferedSafeStringVtable);
                    writeU32(enumStr, 0x08, 223u);
                    botw::abi::call<void>(kFnInitBufferedSafeString, enumStr);
                    writeU32(enumStr, 0x04, kAddrFixedString223VtableInit);

                    botw::GuestLocal<std::array<u8, 8>> srcStrBuf;
                    u8* srcStr = srcStrBuf.ptr()->data();
                    writeU32(srcStr, 0x00, kAddrStrEnumList);
                    writeU32(srcStr, 0x04, kAddrSafeStringVtable);

                    const u32 dstBufAddr = readU32(enumStr, 0x00);
                    callVtableVoid(srcStr, 0x04, 0x1c);
                    const u32 srcBufAddr = readU32(srcStr, 0x00);
                    if (dstBufAddr != srcBufAddr) {
                        callVtableVoid(srcStr, 0x04, 0x1c);
                        const u32 scanAddr = readU32(srcStr, 0x00);
                        const s32 len = scanSafeStringLen(scanAddr, nullChar);
                        const s32 cap = readS32(enumStr, 0x08);
                        copyBufferedStringBytes(dstBufAddr, cap, srcBufAddr, nullChar, len);
                    }
                    writeU32(enumStr, 0x04, kAddrFixedString223VtableFinal);
                    botw::abi::call<void>(kFnRegisterAtExit, guestPtr(kAddrEnumAtExitNode));
                }

                callVtableVoid(enumStr, 0x04, 0x1c);
                const u32 curAddr = readU32(enumStr, 0x00);
                s32 measuredLen = 0;
                bool overflowed = false;
                if (*guestPtr(curAddr) != nullChar) {
                    u32 scan = curAddr;
                    while (true) {
                        ++measuredLen;
                        ++scan;
                        if (measuredLen > static_cast<s32>(kSafeStringMaxLen)) {
                            overflowed = true;
                            break;
                        }
                        if (*guestPtr(scan) == nullChar)
                            break;
                    }
                }
                if (!overflowed && measuredLen == 222) {
                    callVtableVoid(enumStr, 0x04, 0x1c);
                    botw::abi::call<void>(kFnSplitEnumTable, guestPtr(kAddrEnumTableBuf),
                                          readPtr(enumStr, 0x00), 21u);
                }
                writeU32(guestPtr(kAddrEnumTablePtr), 0, kAddrEnumTableBuf);
            }

            botw::abi::call<void>(kFnUnlockCriticalSection, lock);
            tableAddr = readU32(guestPtr(kAddrEnumTablePtr), 0);
        }

        const u32 entryCstrAddr = readU32(guestPtr(tableAddr), static_cast<s32>(enumIdx * 4u));
        botw::GuestLocal<std::array<u8, 8>> entryStrBuf;
        u8* entryStr = entryStrBuf.ptr()->data();
        writeU32(entryStr, 0x00, entryCstrAddr);
        writeU32(entryStr, 0x04, kAddrSafeStringVtable);

        botw::abi::call<void>(safeStrEnsureFn, entryStr);
        callVtableVoid(entryStr, 0x04, 0x1c);
        const u32 lhsAddr = readU32(entryStr, 0x00);
        u8* targetStr = addGuestOffset(self, 0x260);
        callVtableVoid(targetStr, 0x04, 0x1c);
        const u32 rhsAddr = readU32(targetStr, 0x00);

        bool matched = (lhsAddr == rhsAddr);
        if (!matched) {
            const u32 pLhs = readU32(entryStr, 0x00);
            const u32 pRhs = readU32(targetStr, 0x00);
            for (u32 j = 0u; j <= kSafeStringMaxLen; ++j) {
                const u8 cLhs = *guestPtr(pLhs + j);
                const u8 cRhs = *guestPtr(pRhs + j);
                if (cLhs != cRhs)
                    break;
                if (cLhs == nullChar) {
                    matched = true;
                    break;
                }
            }
        }

        if (matched) {
            writeU32(desc, 0x50, enumIdx);
            botw::GuestLocal<std::array<u8, 4>> idxBuf;
            u8* idxPtr = idxBuf.ptr()->data();
            writeU32(idxPtr, 0, enumIdx);
            botw::abi::call<void>(kFnApplyRagdollEnum, desc, idxPtr);

            u8* obj = botw::abi::call<u8*>(kFnAllocWithHeap, 664u, heap, 4u);
            if (obj != nullptr)
                obj = botw::abi::call<u8*>(kFnCtorRagdollController, obj, owner, 0u);
            botw::abi::call<void>(kFnInitRagdollController, obj, desc, heap,
                                  readPtr(guestPtr(kAddrPhysicsSystemInstance), 0));
            return obj;
        }
    }

    return nullptr;
#else
    (void)self;
    (void)owner;
    (void)heap;
    (void)scale;
    return nullptr;
#endif
}

BOTW_EXPORT(0x038982c0, &createRagdollControllerFromParam);

u8* ctorPhysicsParamObjA(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03898a5c;

    if (self == nullptr) {
        self = botw::abi::call<u8*>(kFnAllocGlobal, 156u);
        if (self == nullptr)
            return nullptr;
    }

    botw::abi::call<void>(kFnCtorParamObjBase, self);
    writeU32(self, 0x18, kAddrParamObjAVtable);

    u32 cachedEmptyVtable = 0u;
    u32 cachedEmptyCstr = 0u;

    botw::GuestLocal<std::array<u8, 44>> tmpStr0Buf;
    u8* tmpStr0 = tmpStr0Buf.ptr()->data();
    initTempFixedString32FromEmpty(tmpStr0, cachedEmptyVtable, cachedEmptyCstr, true);
    initString32Param(self, 0x1c, kAddrParamNameObjA0, tmpStr0);

    botw::GuestLocal<std::array<u8, 44>> tmpStr1Buf;
    u8* tmpStr1 = tmpStr1Buf.ptr()->data();
    initTempFixedString32FromEmpty(tmpStr1, cachedEmptyVtable, cachedEmptyCstr, false);
    initString32Param(self, 0x54, kAddrParamNameObjA1, tmpStr1);

    botw::GuestLocal<std::array<u8, 8>> nameBuf;
    botw::GuestLocal<std::array<u8, 8>> labelBuf;
    u8* nameStr = nameBuf.ptr()->data();
    u8* labelStr = labelBuf.ptr()->data();
    writeU32(nameStr, 0x00, kAddrParamNameObjA2);
    writeU32(nameStr, 0x04, kAddrSafeStringVtable);

    u8* intParam = addGuestOffset(self, 0x8c);
    if (intParam == nullptr) {
        intParam = botw::abi::call<u8*>(kFnAllocGlobal, 16u);
        if (intParam == nullptr)
            return self;
    }

    botw::abi::call<void>(kFnCtorParamBase, intParam);
    writeU32(intParam, 0x08, kAddrParamIntVtable);
    writeU32(labelStr, 0x00, kAddrParamLabelInt);
    writeU32(labelStr, 0x04, kAddrSafeStringVtable);
    botw::abi::call<void>(kFnInitParam, intParam, nameStr, nameStr, labelStr, self);
    writeU32(intParam, 0x0c, 128u);

    return self;
#else
    return self;
#endif
}

BOTW_EXPORT(0x03899890, &ctorPhysicsParamObjA);

u8* ctorPhysicsParamObjB(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03898a5c;

    if (self == nullptr) {
        self = botw::abi::call<u8*>(kFnAllocGlobal, 140u);
        if (self == nullptr)
            return nullptr;
    }

    botw::abi::call<void>(kFnCtorParamObjBase, self);
    writeU32(self, 0x18, kAddrParamObjBVtable);

    u32 cachedEmptyVtable = 0u;
    u32 cachedEmptyCstr = 0u;

    botw::GuestLocal<std::array<u8, 44>> tmpStr0Buf;
    u8* tmpStr0 = tmpStr0Buf.ptr()->data();
    initTempFixedString32FromEmpty(tmpStr0, cachedEmptyVtable, cachedEmptyCstr, true);
    initString32Param(self, 0x1c, kAddrParamNameObjB0, tmpStr0);

    botw::GuestLocal<std::array<u8, 44>> tmpStr1Buf;
    u8* tmpStr1 = tmpStr1Buf.ptr()->data();
    initTempFixedString32FromEmpty(tmpStr1, cachedEmptyVtable, cachedEmptyCstr, false);
    initString32Param(self, 0x54, kAddrParamNameObjB1, tmpStr1);

    return self;
#else
    return self;
#endif
}

BOTW_EXPORT(0x03899de8, &ctorPhysicsParamObjB);

} // namespace ksys
