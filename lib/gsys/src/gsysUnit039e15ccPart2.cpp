// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cstdint>

namespace gsys {

namespace detail_gsysUnit039e15ccPart2 {

#if BOTW_GUEST_LAYOUT

constexpr u32 kOperatorNewAddr = 0x0308e578u;
constexpr u32 kAssureTerminationAddr = 0x030b0fbcu;
constexpr u32 kMutexLockAddr = 0x030bb668u;
constexpr u32 kMutexUnlockAddr = 0x030bb69cu;
constexpr u32 kBlockMoveAddr = 0x04004fd0u;

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kEmptySafeStringAddr = 0x10549fecu;

constexpr u32 kParameterBaseCtorAddr = 0x03acfe58u;
constexpr u32 kParameterBaseInitNodeAddr = 0x03acfdfcu;
constexpr u32 kParameterIOAddObjAddr = 0x03ad425cu;

constexpr u32 kMaxSafeStringScanLen = 0x80000u;

u32 readGuestU32(u32 addr) { return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr)); }

s32 readGuestS32(u32 addr) { return static_cast<s32>(readGuestU32(addr)); }

u16 readGuestU16(u32 addr) { return static_cast<u16>(*botw::guest_to_host<botw::be<u16>>(addr)); }

s16 readGuestS16(u32 addr) { return static_cast<s16>(readGuestU16(addr)); }

u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

void writeGuestU32(u32 addr, u32 value) { *botw::guest_to_host<botw::be<u32>>(addr) = value; }

void writeGuestU16(u32 addr, u16 value) { *botw::guest_to_host<botw::be<u16>>(addr) = value; }

void writeGuestU8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }

u32 toGuestAddr(const void* ptr) { return botw::host_to_guest(ptr); }

u8* toHostPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

u32 ensureSubobject(u32 addr, u32 allocSize) {
    if (addr != 0u) {
        return addr;
    }
    return botw::abi::call<u32>(kOperatorNewAddr, allocSize);
}

void writeSafeStringRef(u32 strObjAddr, u32 cstrAddr) {
    writeGuestU32(strObjAddr + 0x00u, cstrAddr);
    writeGuestU32(strObjAddr + 0x04u, kSafeStringVtable);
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

void initFixedSafeString32(u32 strObjAddr) {
    writeGuestU32(strObjAddr + 0x00u, strObjAddr + 0x0cu);
    writeGuestU32(strObjAddr + 0x04u, kBufferedSafeStringVtable);
    writeGuestU32(strObjAddr + 0x08u, 32u);
    botw::abi::call<void>(kAssureTerminationAddr, toHostPtr(strObjAddr));
}

u32 getResourceEntryCount(u32 resAddr, s32 key) {
    const u32 tableCount = readGuestU32(resAddr + 0x08u);
    const u32 tablePtr = readGuestU32(resAddr + 0x0cu);
    const u32 entryOffset =
        (static_cast<u32>(key) < tableCount) ? (static_cast<u32>(key) * 4u) : 0u;
    return static_cast<u32>(readGuestU16(tablePtr + entryOffset + 2u));
}

u32 getResourceEntryItemRaw(u32 resAddr, s32 key, s32 subIndex) {
    if (subIndex < 0) {
        return 0u;
    }
    const u32 tableCount = readGuestU32(resAddr + 0x08u);
    const u32 tablePtr = readGuestU32(resAddr + 0x0cu);
    const u32 entryOffset =
        (static_cast<u32>(key) < tableCount) ? (static_cast<u32>(key) * 4u) : 0u;
    const u32 count = static_cast<u32>(readGuestU16(tablePtr + entryOffset + 2u));
    if (subIndex >= static_cast<s32>(count)) {
        return 0u;
    }
    const u32 baseIndex = static_cast<u32>(readGuestU16(tablePtr + entryOffset));
    const u32 itemIndex = baseIndex + static_cast<u32>(subIndex);
    const u32 elemAddr = (itemIndex < readGuestU32(resAddr + 0x10u))
                             ? (readGuestU32(resAddr + 0x14u) + itemIndex * 4u)
                             : 0u;
    return readGuestU32(elemAddr);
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

#endif // BOTW_GUEST_LAYOUT

} // namespace detail_gsysUnit039e15ccPart2

u8* constructLightSystem_039d3dd0(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_gsysUnit039e15ccPart2;

    u32 selfAddr = toGuestAddr(self);
    if (selfAddr == 0u) {
        selfAddr = botw::abi::call<u32>(kOperatorNewAddr, 0x4f0u);
        if (selfAddr == 0u) {
            return nullptr;
        }
    }

    botw::abi::call<void>(0x039b329cu, toHostPtr(selfAddr));

    botw::GuestLocal<std::array<u8, 0x100>> localBuf{};
    const u32 localBase = toGuestAddr(localBuf.ptr()->data());
    const u32 ref0Addr = localBase + 0x00u;
    const u32 ref1Addr = localBase + 0x08u;
    const u32 ref2Addr = localBase + 0x10u;
    const u32 str1Addr = localBase + 0x20u;
    const u32 str2Addr = localBase + 0x50u;

    writeSafeStringRef(ref0Addr, 0x10352cf4u);
    botw::abi::call<void>(0x03ad3140u, toHostPtr(selfAddr + 0x1f0u), toHostPtr(ref0Addr), 0u);

    writeGuestU32(selfAddr + 0x380u, 0u);
    writeGuestU32(selfAddr + 0x38cu, 0u);
    writeGuestU32(selfAddr + 0x388u, 0u);
    writeGuestU32(selfAddr + 0x210u, 0x10352ea8u);
    writeGuestU32(selfAddr + 0x000u, 0x10352e58u);
    writeGuestU32(selfAddr + 0x384u, 0u);
    writeGuestU32(selfAddr + 0x37cu, 0u);

    if (const u32 flagAddr = ensureSubobject(selfAddr + 0x390u, 2u); flagAddr != 0u) {
        writeGuestU16(flagAddr, 2u);
    }
    if (const u32 byteAddr = ensureSubobject(selfAddr + 0x392u, 1u); byteAddr != 0u) {
        writeGuestU8(byteAddr, 0x40u);
    }

    writeGuestU32(selfAddr + 0x3a0u, 0u);
    writeGuestU8(selfAddr + 0x393u, 0u);
    writeGuestU32(selfAddr + 0x394u, 0u);
    writeGuestU32(selfAddr + 0x3a4u, 0u);
    writeGuestU32(selfAddr + 0x3acu, 0u);
    writeGuestU32(selfAddr + 0x39cu, 0u);
    writeGuestU32(selfAddr + 0x398u, 0u);
    writeGuestU32(selfAddr + 0x3b0u, 0u);
    writeGuestU32(selfAddr + 0x3a8u, 0u);

    botw::abi::call<void>(0x03ad4ed0u, toHostPtr(selfAddr + 0x3b4u));

    for (const u32 paramOffset : {0x3d0u, 0x3e0u, 0x3f0u}) {
        if (const u32 paramAddr = ensureSubobject(selfAddr + paramOffset, 0x10u); paramAddr != 0u) {
            botw::abi::call<void>(kParameterBaseCtorAddr, toHostPtr(paramAddr));
            writeGuestU32(paramAddr + 0x08u, 0x10352c60u);
        }
    }

    initFixedSafeString32(str1Addr);
    writeGuestU32(str1Addr + 0x04u, 0x10352b38u);
    const u32 emptyStrVtable = readGuestU32(kEmptySafeStringAddr + 4u);
    const u32 emptyStrVtableSlotAddr = emptyStrVtable + 0x1cu;
    const u32 dstCStr1 = readGuestU32(str1Addr);
    botw::abi::call<void>(readGuestU32(emptyStrVtableSlotAddr), toHostPtr(kEmptySafeStringAddr));
    const u32 emptyCStr = readGuestU32(kEmptySafeStringAddr);
    if (dstCStr1 != emptyCStr) {
        botw::abi::call<void>(readGuestU32(emptyStrVtableSlotAddr),
                              toHostPtr(kEmptySafeStringAddr));
        const u8 nulByte = readGuestU8(kNullCharAddr);
        s32 copyLen = static_cast<s32>(scanStringLengthBounded(emptyCStr, nulByte));
        const s32 bufSize = readGuestS32(str1Addr + 0x08u);
        if (copyLen >= bufSize) {
            copyLen = bufSize - 1;
        }
        botw::abi::call<void>(kBlockMoveAddr, toHostPtr(dstCStr1), toHostPtr(emptyCStr),
                              static_cast<u32>(copyLen), 0u);
        writeGuestU8(dstCStr1 + static_cast<u32>(copyLen), nulByte);
    }

    writeGuestU32(str1Addr + 0x04u, 0x10352b68u);
    writeSafeStringRef(ref0Addr, 0x10352cfcu);
    writeSafeStringRef(ref1Addr, 0x10352d10u);
    if (const u32 paramAddr = ensureSubobject(selfAddr + 0x400u, 0x50u); paramAddr != 0u) {
        botw::abi::call<void>(0x03acd9f0u, toHostPtr(paramAddr), toHostPtr(str1Addr),
                              toHostPtr(ref0Addr), toHostPtr(ref1Addr),
                              toHostPtr(selfAddr + 0x3b4u));
        writeGuestU32(paramAddr + 0x4cu, 0u);
        writeGuestU32(paramAddr + 0x08u, 0x10363f6cu);
    }

    initFixedSafeString32(str2Addr);
    writeGuestU32(str2Addr + 0x04u, 0x10352b38u);
    const u32 dstCStr2 = readGuestU32(str2Addr);
    botw::abi::call<void>(readGuestU32(emptyStrVtableSlotAddr), toHostPtr(kEmptySafeStringAddr));
    if (dstCStr2 != emptyCStr) {
        botw::abi::call<void>(readGuestU32(emptyStrVtableSlotAddr),
                              toHostPtr(kEmptySafeStringAddr));
        const u8 nulByte = readGuestU8(kNullCharAddr);
        s32 copyLen = static_cast<s32>(scanStringLengthBounded(emptyCStr, nulByte));
        const s32 bufSize = readGuestS32(str2Addr + 0x08u);
        if (copyLen >= bufSize) {
            copyLen = bufSize - 1;
        }
        botw::abi::call<void>(kBlockMoveAddr, toHostPtr(dstCStr2), toHostPtr(emptyCStr),
                              static_cast<u32>(copyLen), 0u);
        writeGuestU8(dstCStr2 + static_cast<u32>(copyLen), nulByte);
    }

    writeGuestU32(str2Addr + 0x04u, 0x10352b68u);
    writeSafeStringRef(ref0Addr, 0x10352d8cu);
    writeSafeStringRef(ref1Addr, 0x10352da4u);
    if (const u32 paramAddr = ensureSubobject(selfAddr + 0x450u, 0x50u); paramAddr != 0u) {
        botw::abi::call<void>(0x03acd9f0u, toHostPtr(paramAddr), toHostPtr(str2Addr),
                              toHostPtr(ref0Addr), toHostPtr(ref1Addr),
                              toHostPtr(selfAddr + 0x3b4u));
        writeGuestU32(paramAddr + 0x4cu, 0u);
        writeGuestU32(paramAddr + 0x08u, 0x10363f6cu);
    }

    const u32 defaultFloatBits = readGuestU32(0x10352cf0u);

    writeSafeStringRef(ref0Addr, 0x10352dd0u);
    writeSafeStringRef(ref1Addr, 0x10352d2cu);
    writeSafeStringRef(ref2Addr, 0x10352d44u);
    if (const u32 paramAddr = ensureSubobject(selfAddr + 0x4a0u, 0x10u); paramAddr != 0u) {
        botw::abi::call<void>(kParameterBaseCtorAddr, toHostPtr(paramAddr));
        writeGuestU32(paramAddr + 0x08u, 0x10352c60u);
        botw::abi::call<void>(kParameterBaseInitNodeAddr, toHostPtr(paramAddr), toHostPtr(ref0Addr),
                              toHostPtr(ref1Addr), toHostPtr(ref2Addr),
                              toHostPtr(selfAddr + 0x3b4u));
        writeGuestU32(paramAddr + 0x0cu, defaultFloatBits);
    }

    writeSafeStringRef(ref0Addr, 0x10352d54u);
    writeSafeStringRef(ref1Addr, 0x10352d2cu);
    writeSafeStringRef(ref2Addr, 0x10352d44u);
    if (const u32 paramAddr = ensureSubobject(selfAddr + 0x4b0u, 0x10u); paramAddr != 0u) {
        botw::abi::call<void>(kParameterBaseCtorAddr, toHostPtr(paramAddr));
        writeGuestU32(paramAddr + 0x08u, 0x10352c60u);
        botw::abi::call<void>(kParameterBaseInitNodeAddr, toHostPtr(paramAddr), toHostPtr(ref0Addr),
                              toHostPtr(ref1Addr), toHostPtr(ref2Addr),
                              toHostPtr(selfAddr + 0x3b4u));
        writeGuestU32(paramAddr + 0x0cu, defaultFloatBits);
    }

    for (const u32 vecOffset : {0x4c0u, 0x4ccu}) {
        if (const u32 vecAddr = ensureSubobject(selfAddr + vecOffset, 0x0cu); vecAddr != 0u) {
            writeGuestU32(vecAddr + 0x00u, 0u);
            writeGuestU32(vecAddr + 0x08u, 0u);
            writeGuestU32(vecAddr + 0x04u, 0u);
        }
    }

    if (const u32 bufAddr = ensureSubobject(selfAddr + 0x4d8u, 0x08u); bufAddr != 0u) {
        writeGuestU32(bufAddr + 0x04u, 0u);
        writeGuestU32(bufAddr + 0x00u, 0u);
    }

    if (const u32 delegateAddr = ensureSubobject(selfAddr + 0x4e0u, 0x10u); delegateAddr != 0u) {
        writeGuestU32(delegateAddr + 0x04u, 1u);
        writeGuestU32(delegateAddr + 0x00u, 0x10352be8u);
    }

    const u32 keyPtr = readGuestU32(0x10597814u);
    writeGuestU32(selfAddr + 0x44cu, static_cast<u32>(static_cast<s32>(readGuestS16(keyPtr))));
    writeGuestU32(selfAddr + 0x49cu, static_cast<u32>(static_cast<s32>(readGuestS16(keyPtr))));

    writeSafeStringRef(ref0Addr, 0x10352d78u);
    botw::abi::call<void>(kParameterIOAddObjAddr, toHostPtr(selfAddr + 0x1f0u),
                          toHostPtr(selfAddr + 0x3b4u), toHostPtr(ref0Addr));

    return toHostPtr(selfAddr);
#else
    return self;
#endif
}

void updateLightSystem_039d5564(u8* self, u8* drawInfo) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_gsysUnit039e15ccPart2;

    const u32 selfAddr = toGuestAddr(self);
    const u32 drawInfoAddr = toGuestAddr(drawInfo);

    if (botw::abi::call<u32>(0x039d3bbcu, toHostPtr(selfAddr)) == 0u) {
        return;
    }

    const f32 fadeRate = readGuestF32(selfAddr + 0x4bcu);
    const f32 deltaTime = readGuestF32(selfAddr + 0x4acu);

    botw::GuestLocal<std::array<botw::be<u32>, 6>> localCounts{};
    const u32 countsBase = toGuestAddr(localCounts.ptr()->data());
    const u32 pointCountAddr = countsBase + 0x00u;
    const u32 dirCountAddr = countsBase + 0x04u;
    const u32 spotCountAddr = countsBase + 0x08u;
    const u32 ptrBundleAddr = countsBase + 0x0cu;
    writeGuestU32(pointCountAddr, 0u);
    writeGuestU32(dirCountAddr, 0u);
    writeGuestU32(spotCountAddr, 0u);

    {
        const u32 mutexAddr = readGuestU32(selfAddr + 0x3a8u) + 0x18u;
        botw::abi::call<void>(kMutexLockAddr, toHostPtr(mutexAddr));
        const u32 listObj = readGuestU32(selfAddr + 0x3a8u);
        const u32 beginAddr = readGuestU32(listObj + 0x14u);
        const u32 endAddr = beginAddr + (readGuestU32(listObj + 0x0cu) << 2);
        for (u32 cur = beginAddr; cur != endAddr; cur += 4u) {
            const u32 item = readGuestU32(cur);
            writeGuestU16(item + 0x1e2u, readGuestU16(item + 0x1e0u));
            if (readGuestU32(item + 0x1d0u) != 0u) {
                writeGuestU16(item + 0x1e0u, 0u);
            }
            if (readGuestU8(item + 0x30u) != 0u && readGuestU16(item + 0x1e2u) != 0u) {
                const u32 updateFn = readGuestU32(readGuestU32(item + 0x18u) + 0xbcu);
                botw::abi::call<void>(updateFn, toHostPtr(item),
                                      toHostPtr(readGuestU32(selfAddr + 0x394u)),
                                      readGuestU32(dirCountAddr), deltaTime, fadeRate);
                const u32 target = readGuestU32(readGuestU32(selfAddr + 0x394u) + 0x18u);
                const u32 setFlagFn = readGuestU32(readGuestU32(target) + 0xb4u);
                botw::abi::call<void>(setFlagFn, toHostPtr(target), readGuestU32(dirCountAddr),
                                      static_cast<u32>(readGuestU16(item + 0x1e2u)));
                writeGuestU32(dirCountAddr, readGuestU32(dirCountAddr) + 1u);
            }
        }
        botw::abi::call<void>(kMutexUnlockAddr, toHostPtr(mutexAddr));
    }

    {
        const u32 mutexAddr = readGuestU32(selfAddr + 0x3acu) + 0x18u;
        botw::abi::call<void>(kMutexLockAddr, toHostPtr(mutexAddr));
        const u32 listObj = readGuestU32(selfAddr + 0x3acu);
        const u32 beginAddr = readGuestU32(listObj + 0x14u);
        const u32 endAddr = beginAddr + (readGuestU32(listObj + 0x0cu) << 2);
        for (u32 cur = beginAddr; cur != endAddr; cur += 4u) {
            const u32 item = readGuestU32(cur);
            writeGuestU16(item + 0x1fau, readGuestU16(item + 0x1f8u));
            if (readGuestU32(item + 0x1e8u) != 0u) {
                writeGuestU16(item + 0x1f8u, 0u);
            }
            if (readGuestU8(item + 0x30u) != 0u && readGuestU16(item + 0x1fau) != 0u) {
                const u32 updateFn = readGuestU32(readGuestU32(item + 0x18u) + 0xbcu);
                botw::abi::call<void>(updateFn, toHostPtr(item),
                                      toHostPtr(readGuestU32(selfAddr + 0x394u)),
                                      readGuestU32(pointCountAddr), deltaTime, fadeRate);
                const u32 target = readGuestU32(readGuestU32(selfAddr + 0x394u) + 0x1cu);
                const u32 setFlagFn = readGuestU32(readGuestU32(target) + 0xb4u);
                botw::abi::call<void>(setFlagFn, toHostPtr(target), readGuestU32(pointCountAddr),
                                      static_cast<u32>(readGuestU16(item + 0x1fau)));
                writeGuestU32(pointCountAddr, readGuestU32(pointCountAddr) + 1u);
            }
        }
        botw::abi::call<void>(kMutexUnlockAddr, toHostPtr(mutexAddr));
    }

    {
        const u32 mutexAddr = readGuestU32(selfAddr + 0x3b0u) + 0x18u;
        botw::abi::call<void>(kMutexLockAddr, toHostPtr(mutexAddr));
        const u32 listObj = readGuestU32(selfAddr + 0x3b0u);
        const u32 beginAddr = readGuestU32(listObj + 0x14u);
        const u32 endAddr = beginAddr + (readGuestU32(listObj + 0x0cu) << 2);
        for (u32 cur = beginAddr; cur != endAddr; cur += 4u) {
            const u32 item = readGuestU32(cur);
            writeGuestU16(item + 0x292u, readGuestU16(item + 0x290u));
            if (readGuestU32(item + 0x280u) != 0u) {
                writeGuestU16(item + 0x290u, 0u);
            }
            if (readGuestU8(item + 0x30u) != 0u && readGuestU16(item + 0x292u) != 0u) {
                botw::abi::call<void>(0x03a20facu, toHostPtr(item), readGuestU32(pointCountAddr),
                                      deltaTime, fadeRate);
                const u32 target = readGuestU32(readGuestU32(selfAddr + 0x394u) + 0x1cu);
                const u32 setFlagFn = readGuestU32(readGuestU32(target) + 0xb4u);
                botw::abi::call<void>(setFlagFn, toHostPtr(target), readGuestU32(pointCountAddr),
                                      static_cast<u32>(readGuestU16(item + 0x292u)));
                writeGuestU32(pointCountAddr, readGuestU32(pointCountAddr) + 1u);
                botw::abi::call<void>(0x03a21288u, toHostPtr(item), 1u);
            } else {
                botw::abi::call<void>(0x03a21288u, toHostPtr(item), 0u);
            }
        }
        botw::abi::call<void>(kMutexUnlockAddr, toHostPtr(mutexAddr));
    }

    const u32 keyPointAddr = readGuestU32(0x10596264u);
    {
        const u32 count =
            getResourceEntryCount(readGuestU32(selfAddr + 0x3a0u), readGuestS16(keyPointAddr));
        for (u32 idx = 0u; idx < count; ++idx) {
            const s32 key = readGuestS16(readGuestU32(0x10596264u));
            const u32 item =
                castResourceItem(getResourceEntryItemRaw(readGuestU32(selfAddr + 0x3a0u), key,
                                                         static_cast<s32>(idx)),
                                 0x1049668cu, 0x104973d8u, 0x10352bc0u);
            if (readGuestU8(item + 0x30u) != 0u) {
                botw::abi::call<void>(0x03a20facu, toHostPtr(item), readGuestU32(pointCountAddr),
                                      deltaTime, fadeRate);
                writeGuestU32(pointCountAddr, readGuestU32(pointCountAddr) + 1u);
                botw::abi::call<void>(0x03a21288u, toHostPtr(item), 1u);
            } else {
                botw::abi::call<void>(0x03a21288u, toHostPtr(item), 0u);
            }
        }
    }

    {
        const u32 keySpotAddr = readGuestU32(0x10596268u);
        const u32 count =
            getResourceEntryCount(readGuestU32(selfAddr + 0x3a0u), readGuestS16(keySpotAddr));
        for (u32 idx = 0u; idx < count; ++idx) {
            const s32 key = readGuestS16(readGuestU32(0x10596268u));
            const u32 item =
                castResourceItem(getResourceEntryItemRaw(readGuestU32(selfAddr + 0x3a0u), key,
                                                         static_cast<s32>(idx)),
                                 0x10496690u, 0x104973dcu, 0x10352bc0u);
            if (readGuestU8(item + 0x30u) != 0u) {
                botw::abi::call<void>(0x03a20facu, toHostPtr(item), readGuestU32(spotCountAddr),
                                      deltaTime, fadeRate);
                writeGuestU32(spotCountAddr, readGuestU32(spotCountAddr) + 1u);
            }
            botw::abi::call<void>(0x03a21288u, toHostPtr(item), 1u);
        }
    }

    const u32 resAddr = readGuestU32(selfAddr + 0x3a0u);
    const s32 lastKey = readGuestS16(keyPointAddr);
    const s32 lastIdx = static_cast<s32>(getResourceEntryCount(resAddr, lastKey)) - 1;
    const u32 lastItem = castResourceItem(getResourceEntryItemRaw(resAddr, lastKey, lastIdx),
                                          0x1049668cu, 0x104973d8u, 0x10352bc0u);

    botw::abi::call<void>(0x039f7cacu, toHostPtr(readGuestU32(drawInfoAddr + 0x2ecu)),
                          toHostPtr(dirCountAddr), toHostPtr(pointCountAddr),
                          toHostPtr(readGuestU32(selfAddr + 0x394u)), toHostPtr(lastItem));

    if (readGuestU32(selfAddr + 0x4e4u) != 1u) {
        writeGuestU32(ptrBundleAddr + 0x00u, dirCountAddr);
        writeGuestU32(ptrBundleAddr + 0x04u, pointCountAddr);
        writeGuestU32(ptrBundleAddr + 0x08u, spotCountAddr);
        const u32 callbackFn = readGuestU32(readGuestU32(selfAddr + 0x4e0u) + 0x0cu);
        botw::abi::call<void>(callbackFn, toHostPtr(selfAddr + 0x4e0u), toHostPtr(ptrBundleAddr));
    }

    {
        const u32 target = readGuestU32(readGuestU32(selfAddr + 0x394u) + 0x18u);
        const u32 fn = readGuestU32(readGuestU32(target) + 0x7cu);
        botw::abi::call<void>(fn, toHostPtr(target), readGuestU32(dirCountAddr));
    }
    {
        const u32 target = readGuestU32(readGuestU32(selfAddr + 0x394u) + 0x1cu);
        const u32 fn = readGuestU32(readGuestU32(target) + 0x7cu);
        botw::abi::call<void>(fn, toHostPtr(target), readGuestU32(pointCountAddr));
    }
    {
        const u32 target = readGuestU32(readGuestU32(selfAddr + 0x394u) + 0x20u);
        const u32 fn = readGuestU32(readGuestU32(target) + 0x7cu);
        botw::abi::call<void>(fn, toHostPtr(target), readGuestU32(spotCountAddr));
    }

    const u32 mgrAddr = readGuestU32(selfAddr + 0x394u);
    u32 mgrFlags = readGuestU32(mgrAddr + 0x04u);
    if (readGuestU8(readGuestU32(selfAddr + 0x04u) + 0x6d0u) != 0u) {
        mgrFlags |= 0x100u;
    } else {
        mgrFlags &= ~0x100u;
    }
    writeGuestU32(mgrAddr + 0x04u, mgrFlags);
    botw::abi::call<void>(0x03af3610u, toHostPtr(readGuestU32(selfAddr + 0x394u)));
#else
    (void)self;
    (void)drawInfo;
#endif
}

} // namespace gsys

BOTW_EXPORT(0x039d3dd0, &gsys::constructLightSystem_039d3dd0);
BOTW_EXPORT(0x039d5564, &gsys::updateLightSystem_039d5564);
