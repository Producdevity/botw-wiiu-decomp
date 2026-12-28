// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gsys {

namespace {

#if BOTW_GUEST_LAYOUT

constexpr u32 kHeapAllocAddr = 0x0308e5a0u;
constexpr u32 kHeapAllocArrayAddr = 0x0308e5b4u;
constexpr u32 kBlockMoveAddr = 0x04004fd0u;
constexpr u32 kBlockSetAddr = 0x04004fd8u;
constexpr u32 kArrayConstructAddr = 0x0420cbd8u;

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kAssureTerminationAddr = 0x030b0fbcu;

constexpr u32 kFallbackUniformMatrixAddr = 0x10595f8cu;

constexpr u32 kZeroFloatAddr = 0x10353370u;
constexpr u32 kOneFloatAddr = 0x10353374u;
constexpr u32 kDefaultParamFloatAddr = 0x103533a0u;
constexpr u32 kIdentityPairZeroAddr = 0x10352fe8u;
constexpr u32 kIdentityPairOneZeroAddr = 0x10352ff0u;
constexpr u32 kIdentityPairZeroOneAddr = 0x10352ff8u;
constexpr u32 kMatrixHomogeneousTailAddr = 0x10353000u;
constexpr u32 kIntToFloatBiasDoubleAddr = 0x103534b0u;
constexpr u32 kShadowTwoFloatsAddr = 0x103534b8u;

constexpr u32 kSceneResSlot6KeyPtrAddr = 0x10596264u;

constexpr u32 kLightKeyA0PtrAddr = 0x10597b0cu;
constexpr u32 kLightKeyA1PtrAddr = 0x10597b14u;
constexpr u32 kLightKeyA2PtrAddr = 0x10595fccu;
constexpr u32 kLightKeyA3PtrAddr = 0x10595fd4u;
constexpr u32 kLightKeyB0PtrAddr = 0x10597b10u;
constexpr u32 kLightKeyB1PtrAddr = 0x10597b18u;
constexpr u32 kLightKeyB2PtrAddr = 0x10595fd0u;
constexpr u32 kLightKeyB3PtrAddr = 0x10595fd8u;
constexpr u32 kLightResGroupAKeyPtrAddr = 0x10595fdcu;
constexpr u32 kLightResGroupBKeyPtrAddr = 0x10595fe0u;

constexpr u32 kMaxSafeStringScanLen = 0x80000u;
constexpr u32 kShadowCascadeStride = 0x122cu;
constexpr u32 kShadowSubEntryStride = 0x574u;
constexpr u32 kEnvEntryStride = 0x704u;
constexpr u32 kLightMapEntryStride = 0x4cu;

u32 readGuestU32(u32 addr) { return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr)); }

s32 readGuestS32(u32 addr) { return static_cast<s32>(readGuestU32(addr)); }

u16 readGuestU16(u32 addr) { return static_cast<u16>(*botw::guest_to_host<botw::be<u16>>(addr)); }

s16 readGuestS16(u32 addr) { return static_cast<s16>(readGuestU16(addr)); }

u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

s8 readGuestS8(u32 addr) { return static_cast<s8>(readGuestU8(addr)); }

f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

f64 readGuestF64(u32 addr) { return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr)); }

void writeGuestU32(u32 addr, u32 value) { *botw::guest_to_host<botw::be<u32>>(addr) = value; }

void writeGuestU8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }

void writeGuestF32(u32 addr, f32 value) { writeGuestU32(addr, std::bit_cast<u32>(value)); }

u32 toGuestAddr(const void* ptr) { return botw::host_to_guest(ptr); }

u8* toHostPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

u32 allocObject(u32 size, u32 heapAddr, u32 align, u32 ctorAddr) {
    const u32 block = botw::abi::call<u32>(kHeapAllocAddr, size, toHostPtr(heapAddr), align);
    if (block == 0u) {
        return 0u;
    }
    return botw::abi::call<u32>(ctorAddr, toHostPtr(block));
}

u32 getResourceEntryCount(u32 resAddr, s32 index) {
    const u32 tableCount = readGuestU32(resAddr + 0x08u);
    const u32 tablePtr = readGuestU32(resAddr + 0x0cu);
    const u32 entryOffset =
        (static_cast<u32>(index) < tableCount) ? (static_cast<u32>(index) * 4u) : 0u;
    return static_cast<u32>(readGuestU16(tablePtr + entryOffset + 2u));
}

u32 getResourceEntryItem(u32 resAddr, s32 index, s32 subIndex) {
    if (subIndex < 0) {
        return 0u;
    }
    const u32 tableCount = readGuestU32(resAddr + 0x08u);
    const u32 tablePtr = readGuestU32(resAddr + 0x0cu);
    const u32 entryOffset =
        (static_cast<u32>(index) < tableCount) ? (static_cast<u32>(index) * 4u) : 0u;
    const u32 count = static_cast<u32>(readGuestU16(tablePtr + entryOffset + 2u));
    if (subIndex >= static_cast<s32>(count)) {
        return 0u;
    }
    const u32 baseIndex = static_cast<u32>(readGuestU16(tablePtr + entryOffset));
    const u32 itemIndex = baseIndex + static_cast<u32>(subIndex);
    if (itemIndex >= readGuestU32(resAddr + 0x10u)) {
        return 0u;
    }
    return readGuestU32(readGuestU32(resAddr + 0x14u) + itemIndex * 4u);
}

u32 castResourceItem(u32 itemAddr, u32 initFlagAddr, u32 typeSlotAddr, u32 typeNameAddr) {
    if (readGuestU32(initFlagAddr) == 0u) {
        writeGuestU32(typeSlotAddr, typeNameAddr);
        writeGuestU32(initFlagAddr, 1u);
    }
    if (itemAddr == 0u) {
        return 0u;
    }
    const u32 vtable = readGuestU32(itemAddr + 0x18u);
    const u32 castFn = readGuestU32(vtable + 0x4cu);
    if (botw::abi::call<u32>(castFn, toHostPtr(itemAddr), toHostPtr(typeSlotAddr)) == 0u) {
        return 0u;
    }
    return itemAddr;
}

u32 lookupLightSlotCount(u32 lightMgrAddr, s32 key) {
    const s32 entryCount = readGuestS32(lightMgrAddr + 0x2b0u);
    if (entryCount > 0) {
        for (u32 idx = 0u; idx < static_cast<u32>(entryCount); ++idx) {
            const u32 keyOffset = (idx < 128u) ? (idx * 4u) : 0u;
            if (readGuestU32(lightMgrAddr + 0x2bcu + keyOffset) == static_cast<u32>(key)) {
                return readGuestU32(lightMgrAddr + 0x6bcu + keyOffset);
            }
        }
    }
    return readGuestU32(lightMgrAddr + 0x6bcu);
}

u32 scanStringLengthBounded(u32 strAddr, u8 nulByte) {
    if (readGuestU8(strAddr) == nulByte) {
        return 0u;
    }
    u32 len = 0u;
    u32 cursor = strAddr;
    while (true) {
        ++len;
        if (static_cast<s32>(len) > static_cast<s32>(kMaxSafeStringScanLen)) {
            return 0u;
        }
        ++cursor;
        if (readGuestU8(cursor) == nulByte) {
            return len;
        }
    }
}

void assignSafeString(u32 dstCStr, s32 dstBufSize, u32 srcSafeStrAddr) {
    const u32 srcVtable = readGuestU32(srcSafeStrAddr + 4u);
    const u32 assureFn = readGuestU32(srcVtable + 0x1cu);
    botw::abi::call<void>(assureFn, toHostPtr(srcSafeStrAddr));
    const u32 srcCStr = readGuestU32(srcSafeStrAddr);
    if (dstCStr == srcCStr) {
        return;
    }
    botw::abi::call<void>(assureFn, toHostPtr(srcSafeStrAddr));
    const u8 nulByte = readGuestU8(kNullCharAddr);
    s32 copyLen = static_cast<s32>(scanStringLengthBounded(readGuestU32(srcSafeStrAddr), nulByte));
    if (copyLen >= dstBufSize) {
        copyLen = dstBufSize - 1;
    }
    botw::abi::call<void>(kBlockMoveAddr, toHostPtr(dstCStr), toHostPtr(srcCStr),
                          static_cast<u32>(copyLen), 0u);
    writeGuestU8(dstCStr + static_cast<u32>(copyLen), nulByte);
}

void writeSafeStringRef(u32 strObjAddr, u32 cstrAddr) {
    writeGuestU32(strObjAddr + 0x00u, cstrAddr);
    writeGuestU32(strObjAddr + 0x04u, kSafeStringVtable);
}

void copyWords(u32 dstAddr, u32 srcAddr, u32 wordCount) {
    for (u32 idx = 0u; idx < wordCount; ++idx) {
        writeGuestU32(dstAddr + idx * 4u, readGuestU32(srcAddr + idx * 4u));
    }
}

f32 signedIntToFloatViaBias(u32 rawValue) {
    const u64 biasedBits = (0x43300000ull << 32) | static_cast<u64>(rawValue ^ 0x80000000u);
    const f64 diff = std::bit_cast<f64>(biasedBits) - readGuestF64(kIntToFloatBiasDoubleAddr);
    return static_cast<f32>(diff);
}

void mulMtx34RowWithMtx44Row(u32 outRowAddr, u32 mtx34Addr, u32 mtx44RowAddr) {
    const f32 a00 = readGuestF32(mtx34Addr + 0x00u);
    const f32 a01 = readGuestF32(mtx34Addr + 0x04u);
    const f32 a02 = readGuestF32(mtx34Addr + 0x08u);
    const f32 a03 = readGuestF32(mtx34Addr + 0x0cu);
    const f32 a10 = readGuestF32(mtx34Addr + 0x10u);
    const f32 a11 = readGuestF32(mtx34Addr + 0x14u);
    const f32 a12 = readGuestF32(mtx34Addr + 0x18u);
    const f32 a13 = readGuestF32(mtx34Addr + 0x1cu);
    const f32 a20 = readGuestF32(mtx34Addr + 0x20u);
    const f32 a21 = readGuestF32(mtx34Addr + 0x24u);
    const f32 a22 = readGuestF32(mtx34Addr + 0x28u);
    const f32 a23 = readGuestF32(mtx34Addr + 0x2cu);
    const f32 tail0 = readGuestF32(kMatrixHomogeneousTailAddr + 0x00u);
    const f32 tail1 = readGuestF32(kMatrixHomogeneousTailAddr + 0x04u);

    const f32 b0 = readGuestF32(mtx44RowAddr + 0x00u);
    const f32 b1 = readGuestF32(mtx44RowAddr + 0x04u);
    const f32 b2 = readGuestF32(mtx44RowAddr + 0x08u);
    const f32 b3 = readGuestF32(mtx44RowAddr + 0x0cu);

    const f32 res0 = std::fmaf(a20, b2, std::fmaf(a10, b1, a00 * b0));
    const f32 res1 = std::fmaf(a21, b2, std::fmaf(a11, b1, a01 * b0));
    const f32 res2 = std::fmaf(tail0, b3, std::fmaf(a22, b2, std::fmaf(a12, b1, a02 * b0)));
    const f32 res3 = std::fmaf(tail1, b3, std::fmaf(a23, b2, std::fmaf(a13, b1, a03 * b0)));

    writeGuestF32(outRowAddr + 0x00u, res0);
    writeGuestF32(outRowAddr + 0x04u, res1);
    writeGuestF32(outRowAddr + 0x08u, res2);
    writeGuestF32(outRowAddr + 0x0cu, res3);
}

bool isEnvShadowMapReady(u32 selfAddr) {
    if ((readGuestU16(selfAddr + 0x390u) & 1u) == 0u) {
        return false;
    }
    const u32 configAddr = readGuestU32(selfAddr + 0x04u);
    if (readGuestU8(configAddr + 0x4b0u) == 0u) {
        return false;
    }
    if (readGuestF32(selfAddr + 0x11e4u) > readGuestF32(selfAddr + 0x11f0u)) {
        return false;
    }
    if (readGuestF32(selfAddr + 0x11e8u) > readGuestF32(selfAddr + 0x11f4u)) {
        return false;
    }
    if (readGuestF32(selfAddr + 0x11ecu) > readGuestF32(selfAddr + 0x11f8u)) {
        return false;
    }
    return true;
}

#endif // BOTW_GUEST_LAYOUT

} // namespace

void initLightAndEnvSystems_039cfeac(u8* self, const u32* initArgs, u8* resObj, u8* heap,
                                     u32 logFlag) {
#if BOTW_GUEST_LAYOUT
    const u32 selfAddr = toGuestAddr(self);
    const u32 initArgsAddr = toGuestAddr(initArgs);
    const u32 resAddr = toGuestAddr(resObj);
    const u32 heapAddr = toGuestAddr(heap);

    writeGuestU32(selfAddr + 0x20cu, resAddr);
    u32 configAddr = readGuestU32(selfAddr + 0x04u);
    if (readGuestU8(configAddr + 0x950u) != 0u) {
        botw::GuestLocal<std::array<u8, 0x930>> lightCfgLocal{};
        const u32 lightCfgAddr = toGuestAddr(lightCfgLocal.ptr()->data());
        writeGuestU32(lightCfgAddr + 0x00u, 1u);
        writeGuestU32(lightCfgAddr + 0x04u, 10u);
        writeGuestU32(lightCfgAddr + 0x08u, 20u);

        const u32 nameStrAddr = lightCfgAddr + 0x0cu;
        const u32 nameBufAddr = lightCfgAddr + 0x18u;
        writeGuestU32(nameStrAddr + 0x00u, nameBufAddr);
        writeGuestU32(nameStrAddr + 0x04u, kBufferedSafeStringVtable);
        writeGuestU32(nameStrAddr + 0x08u, 256u);
        botw::abi::call<void>(kAssureTerminationAddr, toHostPtr(nameStrAddr));
        writeGuestU32(nameStrAddr + 0x04u, 0x10352964u);

        botw::GuestLocal<std::array<u8, 8>> nameSrcLocal{};
        const u32 nameSrcAddr = toGuestAddr(nameSrcLocal.ptr()->data());
        writeSafeStringRef(nameSrcAddr, 0x10352950u);
        assignSafeString(readGuestU32(nameStrAddr + 0x00u), readGuestS32(nameStrAddr + 0x08u),
                         nameSrcAddr);
        writeGuestU32(nameStrAddr + 0x04u, 0x10352994u);

        writeGuestU32(lightCfgAddr + 0x00u, readGuestU32(initArgsAddr));
        writeGuestU32(lightCfgAddr + 0x04u, 10u);
        writeGuestU32(lightCfgAddr + 0x08u, 20u);
        writeGuestU32(lightCfgAddr + 0x118u, 0u);
        writeGuestU32(lightCfgAddr + 0x11cu, resAddr);
        writeGuestU32(lightCfgAddr + 0x120u, 4u);

        const std::array<u32, 4> keyAAddrs = {kLightKeyA0PtrAddr, kLightKeyA1PtrAddr,
                                              kLightKeyA2PtrAddr, kLightKeyA3PtrAddr};
        const std::array<u32, 4> keyBAddrs = {kLightKeyB0PtrAddr, kLightKeyB1PtrAddr,
                                              kLightKeyB2PtrAddr, kLightKeyB3PtrAddr};
        u32 sumA = 0u;
        u32 sumB = 0u;
        for (u32 slot = 0u; slot < 4u; ++slot) {
            const s32 keyA = readGuestS16(readGuestU32(keyAAddrs[slot]));
            const s32 keyB = readGuestS16(readGuestU32(keyBAddrs[slot]));
            const u32 countA = getResourceEntryCount(resAddr, keyA);
            const u32 countB = getResourceEntryCount(resAddr, keyB);
            writeGuestU32(lightCfgAddr + 0x12cu + slot * 4u, static_cast<u32>(keyA));
            writeGuestU32(lightCfgAddr + 0x32cu + slot * 4u, static_cast<u32>(keyB));
            writeGuestU32(lightCfgAddr + 0x52cu + slot * 4u, countA);
            writeGuestU32(lightCfgAddr + 0x72cu + slot * 4u, countB);
            sumA += countA;
            sumB += countB;
        }
        writeGuestU32(lightCfgAddr + 0x124u, sumA);
        writeGuestU32(lightCfgAddr + 0x128u, sumB);

        const u32 lightMgrAddr = allocObject(0x2698u, heapAddr, 4u, 0x03b317bcu);
        writeGuestU32(selfAddr + 0x210u, lightMgrAddr);
        botw::abi::call<void>(0x03b33818u, toHostPtr(lightMgrAddr), toHostPtr(lightCfgAddr),
                              toHostPtr(heapAddr));

        const s32 groupAKey = readGuestS16(readGuestU32(kLightKeyA2PtrAddr));
        if (static_cast<s32>(lookupLightSlotCount(lightMgrAddr, groupAKey)) > 0) {
            const u32 listObjAddr = allocObject(0x44u, heapAddr, 4u, 0x039d23ccu);
            writeGuestU32(selfAddr + 0x244u, listObjAddr);
            const u32 curLightMgrAddr = readGuestU32(selfAddr + 0x210u);
            botw::abi::call<void>(0x039d24c4u, toHostPtr(listObjAddr),
                                  lookupLightSlotCount(curLightMgrAddr, groupAKey), 0x80u,
                                  toHostPtr(resAddr), toHostPtr(curLightMgrAddr),
                                  toHostPtr(heapAddr));

            const s32 resGroupAKey = readGuestS16(readGuestU32(kLightResGroupAKeyPtrAddr));
            u32 curResAddr = readGuestU32(selfAddr + 0x20cu);
            const u32 resCountA = getResourceEntryCount(curResAddr, resGroupAKey);
            for (s32 idx = 0; idx < static_cast<s32>(resCountA); ++idx) {
                const u32 itemAddr =
                    castResourceItem(getResourceEntryItem(curResAddr, resGroupAKey, idx),
                                     0x10490bccu, 0x104974c4u, 0x103529ccu);
                if (itemAddr != 0u) {
                    writeGuestU32(itemAddr + 0x204u, readGuestU32(selfAddr + 0x210u));
                }
                curResAddr = readGuestU32(selfAddr + 0x20cu);
            }
        }

        const s32 groupBKey = readGuestS16(readGuestU32(kLightKeyA3PtrAddr));
        if (lookupLightSlotCount(readGuestU32(selfAddr + 0x210u), groupBKey) != 0u) {
            const u32 listObjAddr = allocObject(0x44u, heapAddr, 4u, 0x039d2928u);
            writeGuestU32(selfAddr + 0x248u, listObjAddr);
            const u32 curLightMgrAddr = readGuestU32(selfAddr + 0x210u);
            botw::abi::call<void>(0x039d2a20u, toHostPtr(listObjAddr),
                                  lookupLightSlotCount(curLightMgrAddr, groupBKey), 0x80u,
                                  toHostPtr(resAddr), toHostPtr(curLightMgrAddr),
                                  toHostPtr(heapAddr));

            const s32 resGroupBKey = readGuestS16(readGuestU32(kLightResGroupBKeyPtrAddr));
            u32 curResAddr = readGuestU32(selfAddr + 0x20cu);
            const u32 resCountB = getResourceEntryCount(curResAddr, resGroupBKey);
            for (s32 idx = 0; idx < static_cast<s32>(resCountB); ++idx) {
                const u32 itemAddr =
                    castResourceItem(getResourceEntryItem(curResAddr, resGroupBKey, idx),
                                     0x10490bd0u, 0x104974c8u, 0x103529ccu);
                if (itemAddr != 0u) {
                    writeGuestU32(itemAddr + 0x204u, readGuestU32(selfAddr + 0x210u));
                }
                curResAddr = readGuestU32(selfAddr + 0x20cu);
            }
        }

        configAddr = readGuestU32(selfAddr + 0x04u);
    }

    if (readGuestU8(configAddr + 0x8f0u) != 0u) {
        const u32 objAddr = allocObject(0x4e8u, heapAddr, 4u, 0x03b3a604u);
        writeGuestU32(selfAddr + 0x214u, objAddr);
        botw::abi::call<void>(0x03b3b4a0u, toHostPtr(objAddr), readGuestU32(initArgsAddr), 4u,
                              toHostPtr(heapAddr));
        configAddr = readGuestU32(selfAddr + 0x04u);
    }

    if (readGuestU8(configAddr + 0x7c0u) != 0u) {
        const u32 objAddr = allocObject(0x3c4u, heapAddr, 4u, 0x03b27228u);
        writeGuestU32(selfAddr + 0x218u, objAddr);
        botw::abi::call<void>(0x03b27460u, toHostPtr(objAddr), readGuestU32(initArgsAddr),
                              toHostPtr(heapAddr));
        configAddr = readGuestU32(selfAddr + 0x04u);
    }

    if (readGuestU8(configAddr + 0x7c0u) != 0u) {
        const u32 objAddr = allocObject(0xa44u, heapAddr, 4u, 0x03b28234u);
        writeGuestU32(selfAddr + 0x21cu, objAddr);
        botw::abi::call<void>(0x03b2841cu, toHostPtr(objAddr), readGuestU32(initArgsAddr), 0u,
                              toHostPtr(heapAddr));
        configAddr = readGuestU32(selfAddr + 0x04u);
    }

    if (readGuestU8(configAddr + 0x7c0u) != 0u && readGuestU8(configAddr + 0xd54u) != 0u) {
        const u32 objAddr = allocObject(0x1ecu, heapAddr, 4u, 0x03a5da6cu);
        writeGuestU32(selfAddr + 0x220u, objAddr);
        botw::abi::call<void>(0x03a5dcbcu, toHostPtr(objAddr), readGuestU32(initArgsAddr), 0x80u,
                              toHostPtr(heapAddr));
        configAddr = readGuestU32(selfAddr + 0x04u);
    }

    if (readGuestU8(configAddr + 0x7c0u) != 0u && readGuestU8(configAddr + 0xce4u) != 0u) {
        const u32 pipeAddr = allocObject(0x1268u, heapAddr, 4u, 0x03a5c690u);
        writeGuestU32(selfAddr + 0x224u, pipeAddr);
        configAddr = readGuestU32(selfAddr + 0x04u);
        botw::abi::call<void>(0x03a5c8acu, toHostPtr(pipeAddr), readGuestU32(initArgsAddr),
                              readGuestU32(configAddr + 0xcf4u), readGuestU32(configAddr + 0xd04u),
                              toHostPtr(heapAddr));

        configAddr = readGuestU32(selfAddr + 0x04u);
        const u32 mode = readGuestU32(configAddr + 0xd34u);
        const u32 stageFlag = (mode == 1u) ? 1u : ((mode == 2u) ? 10u : 29u);
        botw::abi::call<void>(0x03a5c958u, toHostPtr(readGuestU32(selfAddr + 0x224u)),
                              toHostPtr(heapAddr), readGuestU32(configAddr + 0xd14u),
                              readGuestU32(configAddr + 0xd24u), stageFlag);

        configAddr = readGuestU32(selfAddr + 0x04u);
        const u32 bufferCount = readGuestU32(configAddr + 0xd04u);
        const u32 ptrArrayAddr =
            botw::abi::call<u32>(kHeapAllocArrayAddr, bufferCount << 2, toHostPtr(heapAddr), 4u);
        writeGuestU32(selfAddr + 0x228u, ptrArrayAddr);

        configAddr = readGuestU32(selfAddr + 0x04u);
        for (s32 idx = 0; idx < readGuestS32(configAddr + 0xd04u); ++idx) {
            const u32 blockAddr = allocObject(0x200u, heapAddr, 4u, 0x0399b9ecu);
            writeGuestU32(readGuestU32(selfAddr + 0x228u) + static_cast<u32>(idx) * 4u, blockAddr);

            botw::GuestLocal<std::array<u8, 24>> blockCfgLocal{};
            const u32 blockCfgAddr = toGuestAddr(blockCfgLocal.ptr()->data());
            botw::abi::call<void>(0x0399c2f0u, toHostPtr(blockCfgAddr));
            writeGuestU32(blockCfgAddr + 0x00u, 1u);
            botw::abi::call<void>(0x0399bbbcu, toHostPtr(blockAddr), toHostPtr(blockCfgAddr),
                                  toHostPtr(heapAddr));
            configAddr = readGuestU32(selfAddr + 0x04u);
        }
    }

    if (readGuestU8(configAddr + 0x7d0u) != 0u) {
        const u32 objAddr = allocObject(0x3c4u, heapAddr, 4u, 0x03a5e7c4u);
        writeGuestU32(selfAddr + 0x22cu, objAddr);
        botw::abi::call<void>(0x03a5ea0cu, toHostPtr(objAddr), readGuestU32(initArgsAddr),
                              toHostPtr(heapAddr));
        configAddr = readGuestU32(selfAddr + 0x04u);
    }

    if (readGuestU8(configAddr + 0x870u) != 0u) {
        const u32 objAddr = allocObject(0x4cd0u, heapAddr, 4u, 0x03a57340u);
        writeGuestU32(selfAddr + 0x230u, objAddr);
        botw::abi::call<void>(0x03a58cb8u, toHostPtr(objAddr), readGuestU32(initArgsAddr) + 1u,
                              toHostPtr(heapAddr));
        configAddr = readGuestU32(selfAddr + 0x04u);
    }

    if (readGuestU8(configAddr + 0x880u) != 0u) {
        botw::GuestLocal<std::array<botw::be<u32>, 2>> bloomCfgLocal{};
        (*bloomCfgLocal.ptr())[0] = readGuestU32(initArgsAddr);
        (*bloomCfgLocal.ptr())[1] = 2u;
        const u32 objAddr = allocObject(0x428u, heapAddr, 4u, 0x03a5f984u);
        writeGuestU32(selfAddr + 0x234u, objAddr);
        botw::abi::call<void>(0x03a60200u, toHostPtr(objAddr), bloomCfgLocal.ptr(),
                              toHostPtr(heapAddr));
    }

    const u32 finalObjAddr = allocObject(0x90u, heapAddr, 4u, 0x03a00b10u);
    writeGuestU32(selfAddr + 0x23cu, finalObjAddr);
    botw::abi::call<void>(0x03a00c94u, toHostPtr(finalObjAddr), 0x40u, 0x100u,
                          readGuestU32(initArgsAddr), toHostPtr(heapAddr));
    botw::abi::call<void>(0x03a1bbd4u, toHostPtr(selfAddr), 7u, logFlag);
#else
    (void)self;
    (void)initArgs;
    (void)resObj;
    (void)heap;
    (void)logFlag;
#endif
}

void updateEnvShadowUniforms_039dee9c(u8* self, const u8* drawInfo) {
#if BOTW_GUEST_LAYOUT
    const u32 selfAddr = toGuestAddr(self);
    const u32 drawInfoAddr = toGuestAddr(drawInfo);
    const u32 viewIndex = static_cast<u32>(readGuestU8(drawInfoAddr + 0x00u));
    const u32 uniformTarget = readGuestU32(drawInfoAddr + 0x1a8u);

    const u32 envMapAddr =
        isEnvShadowMapReady(selfAddr) ? (selfAddr + 0xf64u) : kFallbackUniformMatrixAddr;
    botw::abi::call<void>(0x03a0aabcu, toHostPtr(uniformTarget), toHostPtr(envMapAddr));

    const u32 lightEntryCount = readGuestU32(selfAddr + 0x1444u);
    if (static_cast<s32>(lightEntryCount) > 0) {
        const u32 viewMask = (viewIndex < 32u) ? (1u << viewIndex) : 0u;
        const s32 targetKey = readGuestS16(readGuestU32(kSceneResSlot6KeyPtrAddr));
        for (u32 idx = 0u; idx < lightEntryCount; ++idx) {
            const u32 curCount = readGuestU32(selfAddr + 0x1444u);
            u32 entryAddr = readGuestU32(selfAddr + 0x1448u);
            if (idx < curCount) {
                entryAddr += idx * kLightMapEntryStride;
            }
            const u32 lightObjAddr = readGuestU32(entryAddr + 0x18u);
            if (lightObjAddr == 0u) {
                continue;
            }
            const u32 activeMask = readGuestU32(lightObjAddr + 0xf4u) & viewMask;
            if (static_cast<s32>(activeMask) <= 0) {
                continue;
            }
            const u32 typeFn = readGuestU32(readGuestU32(lightObjAddr + 0x18u) + 0xb4u);
            const u32 lightType = botw::abi::call<u32>(typeFn, toHostPtr(lightObjAddr));
            if (lightType != static_cast<u32>(targetKey)) {
                continue;
            }
            const u32 slotIndex = static_cast<u32>(readGuestU16(lightObjAddr + 0x6cu));
            if (slotIndex >= 14u) {
                continue;
            }
            const u32 viewCap = readGuestU32(entryAddr + 0x00u);
            u32 viewStateAddr = readGuestU32(entryAddr + 0x04u);
            if (viewIndex < viewCap) {
                viewStateAddr += viewIndex * kShadowCascadeStride;
            }
            const u32 mtxOwnerAddr = readGuestU32(viewStateAddr + 0x270u);
            botw::abi::call<void>(0x03a0aadcu, toHostPtr(uniformTarget), slotIndex,
                                  toHostPtr(mtxOwnerAddr + 0x284u));
        }
    }

    botw::GuestLocal<std::array<u8, 0x1d0>> workLocal{};
    const u32 workAddr = toGuestAddr(workLocal.ptr()->data());
    const u32 invScaleAddr = workAddr + 0x00u;
    const u32 twoFloatsAddr = workAddr + 0x10u;
    const u32 cascadeSplits4Addr = workAddr + 0x18u;
    const u32 projMtxArrAddr = workAddr + 0x28u;
    const u32 mtx3ArrAddr = workAddr + 0x88u;
    const u32 splits3Addr = workAddr + 0x148u;
    const u32 mtxBufAddr = workAddr + 0x158u;

    const u32 defaultFloatBits = readGuestU32(kDefaultParamFloatAddr);
    const u32 oneFloatBits = readGuestU32(kOneFloatAddr);
    writeGuestU32(invScaleAddr + 0x00u, defaultFloatBits);
    writeGuestU32(invScaleAddr + 0x04u, defaultFloatBits);
    writeGuestU32(cascadeSplits4Addr + 0x00u, 0u);
    writeGuestU32(cascadeSplits4Addr + 0x04u, oneFloatBits);
    writeGuestU32(cascadeSplits4Addr + 0x08u, oneFloatBits);
    writeGuestU32(cascadeSplits4Addr + 0x0cu, oneFloatBits);

    const u32 viewBit = (viewIndex < 32u) ? (1u << viewIndex) : 0u;
    const bool hasShadowCascade = (botw::abi::call<u32>(0x039ddfc4u, toHostPtr(selfAddr)) != 0u) &&
                                  ((readGuestU32(selfAddr + 0x448u) & viewBit) != 0u) &&
                                  (readGuestU8(readGuestU32(selfAddr + 0x04u) + 0xde4u) == 0u);

    if (!hasShadowCascade) {
        for (u32 idx = 0u; idx < 4u; ++idx) {
            botw::abi::call<void>(0x03a0aa90u, toHostPtr(uniformTarget), idx,
                                  toHostPtr(kFallbackUniformMatrixAddr));
        }
    } else {
        const u32 cascadeCap = readGuestU32(selfAddr + 0x3b4u);
        u32 cascadeAddr = readGuestU32(selfAddr + 0x3b8u);
        if (viewIndex < cascadeCap) {
            cascadeAddr += viewIndex * kShadowCascadeStride;
        }
        const f32 scaleFactor = readGuestF32(readGuestU32(selfAddr + 0x04u) + 0xe84u);
        writeGuestF32(invScaleAddr + 0x00u,
                      scaleFactor / signedIntToFloatViaBias(readGuestU32(cascadeAddr + 0x2b0u)));
        writeGuestF32(invScaleAddr + 0x04u,
                      scaleFactor / signedIntToFloatViaBias(readGuestU32(cascadeAddr + 0x2c0u)));

        const u32 viewMatrixAddr = readGuestU32(drawInfoAddr + 0x0cu) + 0x30u;
        const s32 activeCascades = readGuestS32(cascadeAddr + 0x1c8u);
        for (u32 idx = 0u; idx < 4u; ++idx) {
            if (static_cast<s32>(idx) >= activeCascades) {
                botw::abi::call<void>(0x03a0aa90u, toHostPtr(uniformTarget), idx,
                                      toHostPtr(kFallbackUniformMatrixAddr));
                continue;
            }
            const u32 subCap = readGuestU32(cascadeAddr + 0x26cu);
            u32 subAddr = readGuestU32(cascadeAddr + 0x270u);
            if (idx < subCap) {
                subAddr += idx * kShadowSubEntryStride;
            }
            if (readGuestU8(readGuestU32(selfAddr + 0x04u) + 0xed4u) != 0u) {
                for (u32 row = 0u; row < 4u; ++row) {
                    mulMtx34RowWithMtx44Row(mtxBufAddr + row * 0x10u, viewMatrixAddr,
                                            subAddr + 0x284u + row * 0x10u);
                }
            } else {
                botw::abi::call<void>(0x03c6fa4cu, toHostPtr(subAddr + 0x284u),
                                      toHostPtr(mtxBufAddr));
            }
            writeGuestU32(cascadeSplits4Addr + idx * 4u,
                          readGuestU32(readGuestU32(cascadeAddr + 0x238u) + idx * 4u + 4u));
            botw::abi::call<void>(0x03a0aa90u, toHostPtr(uniformTarget), idx,
                                  toHostPtr(mtxBufAddr));
        }
    }

    botw::abi::call<void>(
        0x03a0a9f0u, toHostPtr(uniformTarget), toHostPtr(invScaleAddr),
        readGuestF32(cascadeSplits4Addr + 0x00u), readGuestF32(cascadeSplits4Addr + 0x04u),
        readGuestF32(cascadeSplits4Addr + 0x08u), readGuestF32(cascadeSplits4Addr + 0x0cu));

    writeGuestU32(twoFloatsAddr + 0x00u, readGuestU32(kShadowTwoFloatsAddr + 0x00u));
    writeGuestU32(twoFloatsAddr + 0x04u, readGuestU32(kShadowTwoFloatsAddr + 0x04u));
    botw::abi::call<void>(kArrayConstructAddr, toHostPtr(projMtxArrAddr), 2u, 0x30u, 0x039e16fcu);

    const u32 envBase = readGuestU32(selfAddr + 0x1440u);
    const u32 envEnd = envBase + readGuestU32(selfAddr + 0x143cu) * kEnvEntryStride;
    u32 envCursor = envBase;
    u32 outFloatCursor = twoFloatsAddr;
    u32 outMtxCursor = projMtxArrAddr;
    while (envCursor != envEnd) {
        if (readGuestU8(envCursor + 0x518u) == 0u) {
            copyWords(outMtxCursor + 0x00u, kIdentityPairOneZeroAddr, 2u);
            copyWords(outMtxCursor + 0x08u, kIdentityPairZeroAddr, 2u);
            copyWords(outMtxCursor + 0x10u, kIdentityPairZeroOneAddr, 2u);
            copyWords(outMtxCursor + 0x18u, kIdentityPairZeroAddr, 2u);
            copyWords(outMtxCursor + 0x20u, kIdentityPairZeroAddr, 2u);
            copyWords(outMtxCursor + 0x28u, kIdentityPairOneZeroAddr, 2u);
        } else {
            const u32 envParamObjAddr = readGuestU32(drawInfoAddr + 0x208u);
            s32 paramIndex = static_cast<s32>(readGuestS8(envParamObjAddr + 0x59u));
            if (paramIndex == -1) {
                paramIndex = static_cast<s32>(readGuestS8(envParamObjAddr + 0x58u));
            }
            const f32 weight = botw::abi::call<f32>(0x039dede8u, toHostPtr(envCursor), paramIndex);
            writeGuestF32(outFloatCursor, weight);

            const u32 matSelect = static_cast<u32>(readGuestU8(drawInfoAddr + 0x207u));
            const u32 envViewMtxAddr =
                readGuestU32(drawInfoAddr + 0x0cu) + matSelect * 0x31cu + 0x30u;
            if (readGuestU8(readGuestU32(selfAddr + 0x04u) + 0x10c4u) != 0u) {
                mulMtx34RowWithMtx44Row(mtxBufAddr + 0x00u, envViewMtxAddr, envCursor + 0x4c0u);
                mulMtx34RowWithMtx44Row(mtxBufAddr + 0x10u, envViewMtxAddr, envCursor + 0x4d0u);
                mulMtx34RowWithMtx44Row(mtxBufAddr + 0x30u, envViewMtxAddr, envCursor + 0x4f0u);
                copyWords(outMtxCursor + 0x00u, mtxBufAddr + 0x00u, 4u);
                copyWords(outMtxCursor + 0x10u, mtxBufAddr + 0x10u, 4u);
                copyWords(outMtxCursor + 0x20u, mtxBufAddr + 0x30u, 4u);
            } else {
                copyWords(outMtxCursor + 0x00u, envCursor + 0x4c0u, 4u);
                copyWords(outMtxCursor + 0x10u, envCursor + 0x4d0u, 4u);
                copyWords(outMtxCursor + 0x20u, envCursor + 0x4f0u, 4u);
            }
        }
        outFloatCursor += 4u;
        outMtxCursor += 0x30u;
        envCursor += kEnvEntryStride;
    }

    botw::abi::call<void>(0x03a0ab00u, toHostPtr(uniformTarget), toHostPtr(projMtxArrAddr),
                          toHostPtr(projMtxArrAddr + 0x30u), readGuestF32(twoFloatsAddr + 0x00u),
                          readGuestF32(twoFloatsAddr + 0x04u));

    if (botw::abi::call<u32>(0x039ddb60u, toHostPtr(selfAddr)) == 0u) {
        return;
    }

    const u32 cascadeCap = readGuestU32(selfAddr + 0x3b4u);
    u32 cascadeAddr = readGuestU32(selfAddr + 0x3b8u);
    if (viewIndex < cascadeCap) {
        cascadeAddr += viewIndex * kShadowCascadeStride;
    }
    botw::abi::call<void>(kArrayConstructAddr, toHostPtr(mtx3ArrAddr), 3u, 0x40u, 0x039e1728u);

    if (cascadeAddr != 0u) {
        for (u32 idx = 0u; idx < 3u; ++idx) {
            const u32 dstMtxAddr = mtx3ArrAddr + idx * 0x40u;
            if (static_cast<s32>(idx) < readGuestS32(cascadeAddr + 0x1c8u)) {
                const u32 subCap = readGuestU32(cascadeAddr + 0x26cu);
                u32 subAddr = readGuestU32(cascadeAddr + 0x270u);
                if (idx < subCap) {
                    subAddr += idx * kShadowSubEntryStride;
                }
                botw::abi::call<void>(kBlockMoveAddr, toHostPtr(dstMtxAddr),
                                      toHostPtr(subAddr + 0x284u), 0x40u, 0u);
                writeGuestU32(splits3Addr + idx * 4u,
                              readGuestU32(readGuestU32(cascadeAddr + 0x238u) + idx * 4u + 4u));
            } else {
                botw::abi::call<void>(kBlockSetAddr, toHostPtr(dstMtxAddr), 0u, 0x40u);
                writeGuestU32(splits3Addr + idx * 4u, defaultFloatBits);
            }
        }
    }

    const u32 viewParam =
        botw::abi::call<u32>(0x03ae4aa0u, toHostPtr(readGuestU32(drawInfoAddr + 0x208u)));
    const u32 cameraDataAddr = readGuestU32(drawInfoAddr + 0x0cu);
    const u32 postObjAddr = readGuestU32(selfAddr + 0x388u);
    botw::abi::call<void>(
        0x03b1bfd4u, toHostPtr(postObjAddr), viewIndex, toHostPtr(viewParam),
        toHostPtr(cameraDataAddr + 0xc0u), toHostPtr(mtx3ArrAddr), toHostPtr(splits3Addr),
        toHostPtr(cameraDataAddr + 0x60u), readGuestF32(cameraDataAddr + 0x140u),
        readGuestF32(cameraDataAddr + 0x144u), readGuestF32(cameraDataAddr + 0x154u),
        readGuestF32(cameraDataAddr + 0x14cu));

    const u32 zeroFloatBits = readGuestU32(kZeroFloatAddr);
    const u32 updatedPostObjAddr = readGuestU32(selfAddr + 0x388u);
    writeGuestU32(updatedPostObjAddr + 0x564u, zeroFloatBits);
    writeGuestU32(updatedPostObjAddr + 0x568u, zeroFloatBits);
    writeGuestU32(updatedPostObjAddr + 0x56cu, defaultFloatBits);
    writeGuestU32(updatedPostObjAddr + 0x570u, zeroFloatBits);

    const u32 finalPostObjAddr = readGuestU32(selfAddr + 0x388u);
    if (readGuestU8(finalPostObjAddr + 0x40cu) != 0u) {
        const u32 postEnvMapAddr =
            isEnvShadowMapReady(selfAddr) ? (selfAddr + 0xf64u) : kFallbackUniformMatrixAddr;
        botw::abi::call<void>(0x03b1c600u, toHostPtr(finalPostObjAddr), viewIndex,
                              toHostPtr(postEnvMapAddr), toHostPtr(viewParam));
    }
#else
    (void)self;
    (void)drawInfo;
#endif
}

} // namespace gsys

BOTW_EXPORT(0x039cfeac, &gsys::initLightAndEnvSystems_039cfeac);
BOTW_EXPORT(0x039dee9c, &gsys::updateEnvShadowUniforms_039dee9c);
