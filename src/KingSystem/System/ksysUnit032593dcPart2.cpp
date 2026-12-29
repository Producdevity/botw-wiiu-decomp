#include "KingSystem/Resource/resResourceGameData.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "codec/seadHashCRC32.h"
#include "prim/seadSafeString.h"

#if BOTW_GUEST_LAYOUT
#include <array>
#include <bit>
#include <utility>

namespace detail_032593dcp2 {

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kHeapMgrInstanceAddr = 0x1046c8b0u;
constexpr u32 kIntToFloatBiasAddr = 0x10298b68u;

constexpr u32 kOperatorNewHeapAddr = 0x0308e5a0u;
constexpr u32 kPtrArrayAllocBufferAddr = 0x0308eaccu;
constexpr u32 kFileDeviceCloseDirAddr = 0x03096bb4u;
constexpr u32 kFileDeviceTryOpenDirAddr = 0x0309728cu;
constexpr u32 kFileDeviceReadDirAddr = 0x03098318u;
constexpr u32 kGetCurrentHeapAddr = 0x030aa1acu;
constexpr u32 kSafeStringAssignAddr = 0x030b0cb8u;
constexpr u32 kDirectResourceCtorAddr = 0x030b70fcu;
constexpr u32 kLoadFlagHashAddr = 0x0323ef2cu;
constexpr u32 kFlagPropsCtorAddr = 0x0324d12cu;
constexpr u32 kDestroyFlagPropsAddr = 0x0324d168u;
constexpr u32 kGetDebugHeapAddr = 0x037d36acu;
constexpr u32 kDestroyLoadArgAddr = 0x037e5be8u;
constexpr u32 kLoadArgCtorAddr = 0x037e5bfcu;
constexpr u32 kResHandleLoadAddr = 0x037e6210u;
constexpr u32 kGameDataResInitAddr = 0x03892e20u;
constexpr u32 kGameDataResAddHashAddr = 0x03892e2cu;
constexpr u32 kGameDataResReserveSizeAddr = 0x03892eb4u;
constexpr u32 kGameDataResAddEntryAddr = 0x03892fd0u;
constexpr u32 kGameDataResFinalizeAddr = 0x038937e4u;
constexpr u32 kByamlIterCtorAddr = 0x0396bd98u;
constexpr u32 kByamlTryGetIterByKeyAddr = 0x0396c2bcu;
constexpr u32 kByamlTryGetIterByIndexAddr = 0x0396c904u;
constexpr u32 kByamlTryGetIntByIndexAddr = 0x0396cbccu;
constexpr u32 kByamlTryGetFloatByIndexAddr = 0x0396cd04u;
constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
constexpr u32 kGhsArrayConstructAddr = 0x0420cbd8u;
constexpr u32 kGhsArrayDestroyAddr = 0x0420cd64u;
constexpr u32 kGhsArrayPreInitAddr = 0x04211384u;

constexpr u32 kEntryNameElemCtorAddr = 0x0325a4f0u;
constexpr u32 kEntryNameElemDtorAddr = 0x0325a6b4u;

constexpr u32 kStr256VtblBaseAddr = 0x102983a8u;
constexpr u32 kStr256VtblDerivedAddr = 0x102983d8u;
constexpr u32 kDirEntryStrVtblDerivedAddr = 0x10298f40u;
constexpr u32 kDirHandleVtblBaseAddr = 0x10298fe0u;
constexpr u32 kDirHandleVtblDerivedAddr = 0x10299000u;
constexpr u32 kGameDataResVtblAddr = 0x1032dfa8u;

constexpr u32 kLoadArgTypeStrAddr = 0x10299448u;
constexpr u32 kDirPathStrAddr = 0x10299450u;
constexpr u32 kDefaultStrValueAddr = 0x10298bb4u;
constexpr u32 kInitValueKeyAddr = 0x10298bb8u;

constexpr u32 kArchiveTypeGuardAddr = 0x10490becu;
constexpr u32 kArchiveTypeInfoAddr = 0x10492658u;
constexpr u32 kArchiveTypeNameAddr = 0x102990c0u;
constexpr u32 kEntryTypeGuardAddr = 0x10485eecu;
constexpr u32 kEntryTypeInfoAddr = 0x104868ecu;
constexpr u32 kEntryTypeNameAddr = 0x10299010u;

constexpr s32 kMaxDirEntries = 32;
constexpr u32 kResHandleSize = 0x30u;
constexpr u32 kFixedStr256Size = 0x10cu;
constexpr s32 kFixedStr256BufSize = 0x100;

struct DirectoryEntry032593dcP2 {
    sead::FixedSafeString<kFixedStr256BufSize> name;
    u8 isDirectory;
    u8 padding[3];
};
BOTW_CHECK_SIZE(DirectoryEntry032593dcP2, 0x110);
BOTW_CHECK_OFFSET(DirectoryEntry032593dcP2, isDirectory, 0x10c);

struct VectorArrayConfig032593dcP2 {
    u32 dimension;
    u32 flagStride;
    u32 flagTypeId;
    u32 flagVtblAddr;
    u32 minKeyAddr;
    u32 maxKeyAddr;
    u32 initValueKeyAddr;
    u32 valuesKeyAddr;
};

constexpr VectorArrayConfig032593dcP2 kVector4fArrayCfg{
    4u, 0x50u, 17u, 0x102989d0u, 0x10298d68u, 0x10298d74u, 0x10298d5cu, 0x10298d54u,
};

constexpr VectorArrayConfig032593dcP2 kVector3fArrayCfg{
    3u, 0x40u, 16u, 0x10298918u, 0x10298d3cu, 0x10298d48u, 0x10298d30u, 0x10298d28u,
};

constexpr VectorArrayConfig032593dcP2 kVector2fArrayCfg{
    2u, 0x30u, 15u, 0x10298860u, 0x10298d10u, 0x10298d1cu, 0x10298d04u, 0x10298cfcu,
};

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline const char* guestCStr(u32 addr) {
    return addr != 0u ? botw::guest_to_host<const char>(addr) : nullptr;
}

inline u32 toGuestAddr(const void* ptr) { return ptr != nullptr ? botw::host_to_guest(ptr) : 0u; }

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline f64 readGuestF64(u32 addr) {
    const u64 raw = static_cast<u64>(*botw::guest_to_host<botw::be<u64>>(addr));
    return std::bit_cast<f64>(raw);
}

inline void writeGuestU32(u32 addr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(addr) = value;
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline void writePtr(u8* ptr, const void* target) { writeU32(ptr, toGuestAddr(target)); }

template <typename... Args> inline void callVoid(u32 fnAddr, Args&&... callArgs) {
    botw::abi::call<void>(fnAddr, std::forward<Args>(callArgs)...);
}

template <typename... Args> inline u32 callU32(u32 fnAddr, Args&&... callArgs) {
    return botw::abi::call<u32>(fnAddr, std::forward<Args>(callArgs)...);
}

template <typename... Args> inline s32 callS32(u32 fnAddr, Args&&... callArgs) {
    return botw::abi::call<s32>(fnAddr, std::forward<Args>(callArgs)...);
}

template <typename... Args> inline u8* callPtr(u32 fnAddr, Args&&... callArgs) {
    return botw::abi::call<u8*>(fnAddr, std::forward<Args>(callArgs)...);
}

inline u8* bufferElem(const u8* bufObj, u32 index, u32 stride) {
    const u32 count = readU32(bufObj);
    u8* const base = readPtr(bufObj + 0x04u);
    if (index < count) {
        return addGuestOffset(base, index * stride);
    }
    return base;
}

inline void assureTerminationVirtual(u8* strObj) {
    callVoid(readGuestU32(readU32(strObj + 0x04u) + 0x1cu), strObj);
}

void initFixedSafeString256(u8* strObj, u32 vtblBaseAddr, u32 vtblDerivedAddr, u8 nulChar) {
    writePtr(strObj + 0x00u, addGuestOffset(strObj, 0x0cu));
    writeU32(strObj + 0x04u, kSafeStringVtblAddr);
    writeU32(strObj + 0x04u, kBufferedSafeStringVtblAddr);
    writeU32(strObj + 0x08u, static_cast<u32>(kFixedStr256BufSize));
    reinterpret_cast<const sead::BufferedSafeString*>(strObj)->assureTerminationImpl_();
    writeU32(strObj + 0x04u, vtblBaseAddr);
    writeU8(readPtr(strObj + 0x00u), nulChar);
    writeU32(strObj + 0x04u, vtblDerivedAddr);
}

void copySafeString(u8* dstObj, u8* srcObj, u8 nulChar, bool firstAssureDirect) {
    if (firstAssureDirect) {
        reinterpret_cast<const sead::BufferedSafeString*>(srcObj)->assureTerminationImpl_();
    } else {
        assureTerminationVirtual(srcObj);
    }

    const u32 dstTopAddr = readU32(dstObj + 0x00u);
    const u32 srcTopAddr = readU32(srcObj + 0x00u);
    if (dstTopAddr == srcTopAddr) {
        return;
    }

    assureTerminationVirtual(srcObj);
    const u8* const srcBytes = guestPtr(srcTopAddr);
    s32 copyLen = 0;
    while (srcBytes[copyLen] != nulChar) {
        ++copyLen;
        if (copyLen > sead::SafeString::kMaxLength) {
            copyLen = 0;
            break;
        }
    }

    const s32 bufCap = readS32(dstObj + 0x08u);
    if (copyLen >= bufCap) {
        copyLen = bufCap - 1;
    }

    callVoid(kOSBlockMoveAddr, guestPtr(dstTopAddr), guestPtr(srcTopAddr), copyLen, 0);
    *botw::guest_to_host<u8>(dstTopAddr + static_cast<u32>(copyLen)) = nulChar;
}

void copyViaTempSafeString256(u8* dstObj, u8* srcObj, u32 vtblBaseAddr, u32 vtblDerivedAddr,
                              u8 nulChar) {
    botw::GuestLocal<sead::FixedSafeString<kFixedStr256BufSize>> tempStr(
        sead::SafeString::NoInitTag{});
    u8* const tempRaw = reinterpret_cast<u8*>(tempStr.ptr());
    writePtr(tempRaw + 0x00u, addGuestOffset(tempRaw, 0x0cu));
    writeU32(tempRaw + 0x04u, kBufferedSafeStringVtblAddr);
    writeU32(tempRaw + 0x08u, static_cast<u32>(kFixedStr256BufSize));
    reinterpret_cast<const sead::BufferedSafeString*>(tempRaw)->assureTerminationImpl_();
    writeU32(tempRaw + 0x04u, vtblBaseAddr);
    copySafeString(tempRaw, srcObj, nulChar, false);
    writeU32(tempRaw + 0x04u, vtblDerivedAddr);
    copySafeString(dstObj, tempRaw, nulChar, true);
}

void initLoadArg(u8* loadArgRaw) {
    callVoid(kLoadArgCtorAddr, loadArgRaw);
    botw::GuestLocal<sead::SafeString> typeStr(sead::SafeString::NoInitTag{});
    u8* const typeRaw = reinterpret_cast<u8*>(typeStr.ptr());
    writeU32(typeRaw + 0x00u, kLoadArgTypeStrAddr);
    writeU32(typeRaw + 0x04u, kSafeStringVtblAddr);
    callVoid(kSafeStringAssignAddr, addGuestOffset(loadArgRaw, 0x08u), typeRaw);
}

void readVectorComponents(u8* vecIter, u8* outFloatBytes, u32 dimension) {
    botw::GuestLocal<botw::be<u32>> intFallback;
    const f64 bias = readGuestF64(kIntToFloatBiasAddr);
    for (u32 axis = 0u; axis < dimension; ++axis) {
        u8* const dstComp = addGuestOffset(outFloatBytes, axis * 4u);
        if (callS32(kByamlTryGetFloatByIndexAddr, vecIter, dstComp, axis) == 0) {
            *intFallback = 0u;
            callS32(kByamlTryGetIntByIndexAddr, vecIter, intFallback.ptr(), axis);
            const u32 rawInt = static_cast<u32>(*intFallback);
            const u64 biasedBits = (0x43300000ull << 32) | static_cast<u64>(rawInt ^ 0x80000000u);
            const f32 converted = static_cast<f32>(std::bit_cast<f64>(biasedBits) - bias);
            writeU32(dstComp, std::bit_cast<u32>(converted));
        }
    }
}

s32 compareSafeStringNames(u8* lhsObj, u8* rhsObj, u8 nulChar) {
    assureTerminationVirtual(lhsObj);
    assureTerminationVirtual(lhsObj);
    const u32 lhsTopAddr = readU32(lhsObj + 0x00u);
    assureTerminationVirtual(rhsObj);
    const u32 rhsTopAddr = readU32(rhsObj + 0x00u);
    if (lhsTopAddr == rhsTopAddr) {
        return 0;
    }

    const u8* const lhsBytes = guestPtr(lhsTopAddr);
    const u8* const rhsBytes = guestPtr(rhsTopAddr);
    for (s32 idx = 0; idx < sead::SafeString::kMaxLength; ++idx) {
        const u8 lhsCh = lhsBytes[idx];
        const u8 rhsCh = rhsBytes[idx];
        const s32 diff = static_cast<s32>(lhsCh) - static_cast<s32>(rhsCh);
        if (diff != 0) {
            return diff;
        }
        if (lhsCh == nulChar) {
            return 0;
        }
    }
    return 0;
}

template <VectorArrayConfig032593dcP2 Cfg>
void loadVectorArrayFlags(u8* outArray, u8* rootIter, u8* heap) {
    botw::GuestLocal<al::ByamlIter> groupIter;
    callVoid(kByamlIterCtorAddr, groupIter.ptr());
    if (callS32(kByamlTryGetIterByIndexAddr, rootIter, groupIter.ptr(), 0) == 0) {
        return;
    }

    const s32 groupCount = groupIter->getSize();
    callVoid(kPtrArrayAllocBufferAddr, outArray, groupCount, heap, 4u);

    botw::GuestLocal<botw::be<u32>> hashLocal;
    *hashLocal = 0u;
    botw::GuestLocal<std::array<u8, 4>> flagPropsLocal;
    callVoid(kFlagPropsCtorAddr, flagPropsLocal.ptr()->data());

    for (s32 groupIdx = 0; groupIdx < groupCount; ++groupIdx) {
        botw::GuestLocal<al::ByamlIter> entryIter;
        callVoid(kByamlIterCtorAddr, entryIter.ptr());
        if (callS32(kByamlTryGetIterByIndexAddr, groupIter.ptr(), entryIter.ptr(), groupIdx) == 0) {
            continue;
        }

        u8* debugData = nullptr;
        if (callPtr(kGetDebugHeapAddr) != nullptr) {
            u8* const debugHeap = callPtr(kGetDebugHeapAddr);
            u8* const debugMem = callPtr(kOperatorNewHeapAddr, 0x0cu, debugHeap, 4u);
            if (debugMem != nullptr) {
                callVoid(kGhsArrayPreInitAddr, debugMem, 0x0cu);
                writeU32(debugMem + 0x00u, kNullCharAddr);
                writeU32(debugMem + 0x04u, kSafeStringVtblAddr);
            }
            debugData = debugMem;
        }

        ksys::res::GameData::loadDebugData(
            reinterpret_cast<ksys::res::GameData::DebugData*>(debugData), *entryIter);
        callVoid(kLoadFlagHashAddr, hashLocal.ptr(), entryIter.ptr());
        ksys::res::GameData::loadFlagProperties(
            reinterpret_cast<ksys::gdt::FlagProperties*>(flagPropsLocal.ptr()->data()), *entryIter);

        botw::GuestLocal<std::array<u8, Cfg.dimension * 4u>> minVec;
        botw::GuestLocal<std::array<u8, Cfg.dimension * 4u>> maxVec;
        botw::GuestLocal<al::ByamlIter> minListIter;
        callVoid(kByamlIterCtorAddr, minListIter.ptr());
        if (callS32(kByamlTryGetIterByKeyAddr, entryIter.ptr(), minListIter.ptr(),
                    guestPtr(Cfg.minKeyAddr)) != 0) {
            botw::GuestLocal<al::ByamlIter> minVecIter;
            callVoid(kByamlIterCtorAddr, minVecIter.ptr());
            if (callS32(kByamlTryGetIterByIndexAddr, minListIter.ptr(), minVecIter.ptr(), 0) != 0) {
                readVectorComponents(reinterpret_cast<u8*>(minVecIter.ptr()), minVec.ptr()->data(),
                                     Cfg.dimension);
            }
        }

        botw::GuestLocal<al::ByamlIter> maxListIter;
        callVoid(kByamlIterCtorAddr, maxListIter.ptr());
        if (callS32(kByamlTryGetIterByKeyAddr, entryIter.ptr(), maxListIter.ptr(),
                    guestPtr(Cfg.maxKeyAddr)) != 0) {
            botw::GuestLocal<al::ByamlIter> maxVecIter;
            callVoid(kByamlIterCtorAddr, maxVecIter.ptr());
            if (callS32(kByamlTryGetIterByIndexAddr, maxListIter.ptr(), maxVecIter.ptr(), 0) != 0) {
                readVectorComponents(reinterpret_cast<u8*>(maxVecIter.ptr()), maxVec.ptr()->data(),
                                     Cfg.dimension);
            }
        }

        botw::GuestLocal<al::ByamlIter> valuesIter;
        botw::GuestLocal<al::ByamlIter> initListIter;
        callVoid(kByamlIterCtorAddr, valuesIter.ptr());
        callVoid(kByamlIterCtorAddr, initListIter.ptr());
        if (callS32(kByamlTryGetIterByKeyAddr, entryIter.ptr(), initListIter.ptr(),
                    guestPtr(Cfg.initValueKeyAddr)) != 0) {
            botw::GuestLocal<al::ByamlIter> initElemIter;
            callVoid(kByamlIterCtorAddr, initElemIter.ptr());
            if (callS32(kByamlTryGetIterByIndexAddr, initListIter.ptr(), initElemIter.ptr(), 0) !=
                0) {
                callS32(kByamlTryGetIterByKeyAddr, initElemIter.ptr(), valuesIter.ptr(),
                        guestPtr(Cfg.valuesKeyAddr));
            }
        }

        const s32 valueCount = valuesIter->getSize();
        u8* const bufObj = callPtr(kOperatorNewHeapAddr, 8u, heap, 4u);
        if (bufObj != nullptr) {
            writeU32(bufObj + 0x00u, 0u);
            writeU32(bufObj + 0x04u, 0u);
        }

        const s32 allocCount = (valueCount < 1) ? 1 : valueCount;
        u8* allocHeap = heap;
        if (allocHeap == nullptr) {
            allocHeap = callPtr(kGetCurrentHeapAddr, readPtr(guestPtr(kHeapMgrInstanceAddr)));
        }

        const u32 allocFn = readGuestU32(readU32(allocHeap + 0x0cu) + 0x34u);
        u8* const elemStorage =
            callPtr(allocFn, allocHeap, static_cast<u32>(allocCount) * Cfg.flagStride, 4u);
        if (elemStorage != nullptr) {
            for (s32 elemIdx = 0; elemIdx < allocCount; ++elemIdx) {
                u8* const elem =
                    addGuestOffset(elemStorage, static_cast<u32>(elemIdx) * Cfg.flagStride);
                writeU32(elem + 0x00u, Cfg.flagVtblAddr);
                writeU8(elem + 0x04u, 0x12u);
                callVoid(kFlagPropsCtorAddr, addGuestOffset(elem, 0x05u));
                writeU32(addGuestOffset(elem, Cfg.flagStride - 0x08u), 0u);
                writeU32(addGuestOffset(elem, Cfg.flagStride - 0x04u), 0u);
            }
            if (bufObj != nullptr) {
                writeU32(bufObj + 0x00u, static_cast<u32>(allocCount));
                writePtr(bufObj + 0x04u, elemStorage);
            }
        }

        botw::GuestLocal<botw::be<u32>> flagTypeLocal;
        botw::GuestLocal<std::array<u8, Cfg.dimension * 4u>> initVec;
        botw::GuestLocal<std::array<u8, Cfg.dimension * 4u>> passVec;
        for (s32 valueIdx = 0; valueIdx < valueCount; ++valueIdx) {
            u8* const elemForDebug = bufferElem(bufObj, static_cast<u32>(valueIdx), Cfg.flagStride);
            writePtr(addGuestOffset(elemForDebug, Cfg.flagStride - 0x04u), debugData);

            u8* const elemForType = bufferElem(bufObj, static_cast<u32>(valueIdx), Cfg.flagStride);
            *flagTypeLocal = Cfg.flagTypeId;
            callVoid(readGuestU32(readU32(elemForType + 0x00u) + 0x2cu), elemForType,
                     flagTypeLocal.ptr());

            u8* const elemForHash = bufferElem(bufObj, static_cast<u32>(valueIdx), Cfg.flagStride);
            callVoid(readGuestU32(readU32(elemForHash + 0x00u) + 0x1cu), elemForHash,
                     static_cast<u32>(*hashLocal));

            botw::GuestLocal<al::ByamlIter> valueIter;
            callVoid(kByamlIterCtorAddr, valueIter.ptr());
            if (callS32(kByamlTryGetIterByIndexAddr, valuesIter.ptr(), valueIter.ptr(), valueIdx) !=
                0) {
                botw::GuestLocal<al::ByamlIter> vecIter;
                callVoid(kByamlIterCtorAddr, vecIter.ptr());
                if (callS32(kByamlTryGetIterByIndexAddr, valueIter.ptr(), vecIter.ptr(), 0) != 0) {
                    readVectorComponents(reinterpret_cast<u8*>(vecIter.ptr()),
                                         initVec.ptr()->data(), Cfg.dimension);
                    for (u32 axis = 0u; axis < Cfg.dimension; ++axis) {
                        const u32 offset = axis * 4u;
                        writeU32(addGuestOffset(passVec.ptr()->data(), offset),
                                 readU32(addGuestOffset(initVec.ptr()->data(), offset)));
                    }

                    u8* const elemForValue =
                        bufferElem(bufObj, static_cast<u32>(valueIdx), Cfg.flagStride);
                    callVoid(readGuestU32(readU32(elemForValue + 0x00u) + 0x84u), elemForValue,
                             passVec.ptr()->data());

                    u8* const elemForCommit =
                        bufferElem(bufObj, static_cast<u32>(valueIdx), Cfg.flagStride);
                    callVoid(readGuestU32(readU32(elemForCommit + 0x00u) + 0x44u), elemForCommit);
                }
            }

            u8* const elemForProps = bufferElem(bufObj, static_cast<u32>(valueIdx), Cfg.flagStride);
            callVoid(readGuestU32(readU32(elemForProps + 0x00u) + 0x3cu), elemForProps,
                     flagPropsLocal.ptr()->data());
        }

        const s32 ptrCount = readS32(outArray + 0x00u);
        const s32 ptrMax = readS32(outArray + 0x04u);
        if (ptrCount < ptrMax) {
            writePtr(addGuestOffset(readPtr(outArray + 0x08u), static_cast<u32>(ptrCount) * 4u),
                     bufObj);
            writeU32(outArray + 0x00u, static_cast<u32>(ptrCount + 1));
        }
    }

    callVoid(kDestroyFlagPropsAddr, flagPropsLocal.ptr()->data(), 2u);
}

} // namespace detail_032593dcp2
#endif

namespace ksys {

void loadGameDataArchive_03258520(u8* self, u8* archivePath, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_032593dcp2;

    botw::GuestLocal<std::array<u8, 0x50u>> loadArg;
    u8* const loadArgRaw = loadArg.ptr()->data();
    initLoadArg(loadArgRaw);
    writeU8(addGuestOffset(loadArgRaw, 0x1au), 0u);

    u8* const archiveRes =
        callPtr(kResHandleLoadAddr, addGuestOffset(self, 0x294u), archivePath, loadArgRaw, 0u);
    if (readGuestU32(kArchiveTypeGuardAddr) == 0u) {
        writeGuestU32(kArchiveTypeGuardAddr, 1u);
        writeGuestU32(kArchiveTypeInfoAddr, kArchiveTypeNameAddr);
    }

    if (archiveRes != nullptr && callS32(readGuestU32(readU32(archiveRes + 0x00u) + 0x0cu),
                                         archiveRes, guestPtr(kArchiveTypeInfoAddr)) != 0) {
        writePtr(addGuestOffset(self, 0x918u), archiveRes);

        botw::GuestLocal<std::array<u8, 0x2cu>> dirHandle;
        u8* const dirHandleRaw = dirHandle.ptr()->data();
        writeU32(dirHandleRaw + 0x00u, 0u);
        writeU32(dirHandleRaw + 0x04u, 0u);
        writeU32(dirHandleRaw + 0x28u, kDirHandleVtblBaseAddr);
        callVoid(kGhsArrayPreInitAddr, addGuestOffset(dirHandleRaw, 0x08u), 0x20u);
        writeU32(dirHandleRaw + 0x28u, kDirHandleVtblDerivedAddr);

        botw::GuestLocal<sead::SafeString> dirPathStr(sead::SafeString::NoInitTag{});
        u8* const dirPathRaw = reinterpret_cast<u8*>(dirPathStr.ptr());
        writeU32(dirPathRaw + 0x00u, kDirPathStrAddr);
        writeU32(dirPathRaw + 0x04u, kSafeStringVtblAddr);
        callVoid(kFileDeviceTryOpenDirAddr, addGuestOffset(self, 0x8c4u), dirHandleRaw, dirPathRaw);

        if (readU32(dirHandleRaw + 0x00u) != 0u) {
            const u8 nulChar = readGuestU8(kNullCharAddr);

            botw::GuestLocal<DirectoryEntry032593dcP2> dirEntry;
            u8* const entryNameRaw = reinterpret_cast<u8*>(&dirEntry->name);
            initFixedSafeString256(entryNameRaw, kSafeStringVtblAddr, kDirEntryStrVtblDerivedAddr,
                                   nulChar);
            dirEntry->isDirectory = 0u;

            botw::GuestLocal<std::array<u8, static_cast<size_t>(kMaxDirEntries) * kFixedStr256Size>>
                sortedNames;
            u8* const sortedNamesRaw = sortedNames.ptr()->data();
            callVoid(kGhsArrayConstructAddr, sortedNamesRaw, static_cast<u32>(kMaxDirEntries),
                     kFixedStr256Size, kEntryNameElemCtorAddr);

            std::array<u32, static_cast<size_t>(kMaxDirEntries)> sortedResAddrs{};
            s32 entryCount = 0;

            u32 readOk = callU32(kFileDeviceReadDirAddr, dirHandleRaw, dirEntry.ptr(), 1u);
            while (readOk != 0u && entryCount < kMaxDirEntries) {
                if (dirEntry->isDirectory == 0u) {
                    botw::GuestLocal<std::array<u8, 0x50u>> entryLoadArg;
                    u8* const entryLoadArgRaw = entryLoadArg.ptr()->data();
                    initLoadArg(entryLoadArgRaw);
                    writeU8(addGuestOffset(entryLoadArgRaw, 0x18u), 1u);
                    writeU8(addGuestOffset(entryLoadArgRaw, 0x1au), 0u);
                    writePtr(addGuestOffset(entryLoadArgRaw, 0x34u), addGuestOffset(self, 0x8c4u));

                    u8* const handleSlot = addGuestOffset(
                        self, 0x2c4u + static_cast<u32>(entryCount) * kResHandleSize);
                    u8* const entryRes =
                        callPtr(kResHandleLoadAddr, handleSlot, entryNameRaw, entryLoadArgRaw, 0u);

                    if (readGuestU32(kEntryTypeGuardAddr) == 0u) {
                        writeGuestU32(kEntryTypeGuardAddr, 1u);
                        writeGuestU32(kEntryTypeInfoAddr, kEntryTypeNameAddr);
                    }

                    u32 validResAddr = 0u;
                    if (entryRes != nullptr &&
                        callS32(readGuestU32(readU32(entryRes + 0x00u) + 0x0cu), entryRes,
                                guestPtr(kEntryTypeInfoAddr)) != 0) {
                        validResAddr = toGuestAddr(entryRes);
                        sortedResAddrs[static_cast<size_t>(entryCount)] = validResAddr;
                        copySafeString(addGuestOffset(sortedNamesRaw, static_cast<u32>(entryCount) *
                                                                          kFixedStr256Size),
                                       entryNameRaw, nulChar, false);
                    }

                    for (s32 insertIdx = 0; insertIdx < entryCount; ++insertIdx) {
                        u8* const curNameObj = addGuestOffset(
                            sortedNamesRaw, static_cast<u32>(insertIdx) * kFixedStr256Size);
                        if (compareSafeStringNames(curNameObj, entryNameRaw, nulChar) > 0) {
                            for (s32 dstIdx = entryCount; dstIdx > insertIdx; --dstIdx) {
                                sortedResAddrs[static_cast<size_t>(dstIdx)] =
                                    sortedResAddrs[static_cast<size_t>(dstIdx - 1)];
                                copySafeString(
                                    addGuestOffset(sortedNamesRaw,
                                                   static_cast<u32>(dstIdx) * kFixedStr256Size),
                                    addGuestOffset(sortedNamesRaw,
                                                   static_cast<u32>(dstIdx - 1) * kFixedStr256Size),
                                    nulChar, false);
                            }
                            sortedResAddrs[static_cast<size_t>(insertIdx)] = validResAddr;
                            copySafeString(curNameObj, entryNameRaw, nulChar, false);
                            break;
                        }
                    }

                    ++entryCount;
                    callVoid(kDestroyLoadArgAddr, entryLoadArgRaw, 0);
                }
                readOk = callU32(kFileDeviceReadDirAddr, dirHandleRaw, dirEntry.ptr(), 1u);
            }

            u8* const gameData = callPtr(kOperatorNewHeapAddr, 0x24u, heap, 4u);
            if (gameData == nullptr) {
                writeU32(addGuestOffset(self, 0x91cu), 0u);
            } else {
                callVoid(kDirectResourceCtorAddr, gameData);
                writeU32(addGuestOffset(gameData, 0x14u), 0u);
                writeU32(addGuestOffset(gameData, 0x00u), kGameDataResVtblAddr);
                writeU32(addGuestOffset(gameData, 0x18u), 0u);
                writeU32(addGuestOffset(gameData, 0x1cu), 0u);
                writeU32(addGuestOffset(gameData, 0x20u), 0u);
                writePtr(addGuestOffset(self, 0x91cu), gameData);

                std::array<u32, static_cast<size_t>(kMaxDirEntries)> fileHashes{};
                std::array<u32, static_cast<size_t>(kMaxDirEntries)> fileSizes{};
                s32 uniqueCount = 0;

                for (s32 idx = 0; idx < entryCount; ++idx) {
                    u8* const entryRes = guestPtr(sortedResAddrs[static_cast<size_t>(idx)]);
                    u8* fileInfo = nullptr;
                    if (readU32(addGuestOffset(entryRes, 0x18u)) != 0u) {
                        fileInfo = readPtr(readPtr(addGuestOffset(entryRes, 0x20u)));
                    }
                    u8* const nameStrObj = readPtr(addGuestOffset(fileInfo, 0x04u));
                    assureTerminationVirtual(nameStrObj);
                    const u32 nameHash =
                        sead::HashCRC32::calcStringHash(guestCStr(readU32(nameStrObj + 0x00u)));
                    const u32 dataSize = readU32(addGuestOffset(fileInfo, 0x14u));

                    for (s32 slot = 0; slot < kMaxDirEntries; ++slot) {
                        const size_t slotIdx = static_cast<size_t>(slot);
                        if (fileHashes[slotIdx] == 0u) {
                            ++uniqueCount;
                            fileHashes[slotIdx] = nameHash;
                            fileSizes[slotIdx] = dataSize;
                            break;
                        }
                        if (fileHashes[slotIdx] == nameHash) {
                            fileSizes[slotIdx] += dataSize;
                            break;
                        }
                    }
                }

                callVoid(kGameDataResInitAddr, readPtr(addGuestOffset(self, 0x91cu)), uniqueCount,
                         heap);
                for (s32 slot = 0; slot < uniqueCount; ++slot) {
                    const size_t slotIdx = static_cast<size_t>(slot);
                    callVoid(kGameDataResAddHashAddr, readPtr(addGuestOffset(self, 0x91cu)),
                             fileHashes[slotIdx], heap);
                    callVoid(kGameDataResReserveSizeAddr, readPtr(addGuestOffset(self, 0x91cu)),
                             fileHashes[slotIdx], fileSizes[slotIdx], heap);
                }
                for (s32 idx = 0; idx < entryCount; ++idx) {
                    callVoid(kGameDataResAddEntryAddr, readPtr(addGuestOffset(self, 0x91cu)),
                             guestPtr(sortedResAddrs[static_cast<size_t>(idx)]), heap);
                }
                callVoid(kGameDataResFinalizeAddr, readPtr(addGuestOffset(self, 0x91cu)));
            }

            callVoid(kGhsArrayDestroyAddr, sortedNamesRaw, static_cast<u32>(kMaxDirEntries),
                     kFixedStr256Size, kEntryNameElemDtorAddr, 0, 0);
        }

        writeU32(dirHandleRaw + 0x28u, kDirHandleVtblDerivedAddr);
        u8* const fileDevice = readPtr(dirHandleRaw + 0x04u);
        if (fileDevice != nullptr) {
            callVoid(kFileDeviceCloseDirAddr, fileDevice, dirHandleRaw);
        }
    }

    callVoid(kDestroyLoadArgAddr, loadArgRaw, 0);
#else
    (void)self;
    (void)archivePath;
    (void)heap;
#endif
}

void loadVector4fArrayFlags_03247bac(u8* outArray, u8* rootIter, u8* heap) {
#if BOTW_GUEST_LAYOUT
    detail_032593dcp2::loadVectorArrayFlags<detail_032593dcp2::kVector4fArrayCfg>(outArray,
                                                                                  rootIter, heap);
#else
    (void)outArray;
    (void)rootIter;
    (void)heap;
#endif
}

void loadVector3fArrayFlags_0324733c(u8* outArray, u8* rootIter, u8* heap) {
#if BOTW_GUEST_LAYOUT
    detail_032593dcp2::loadVectorArrayFlags<detail_032593dcp2::kVector3fArrayCfg>(outArray,
                                                                                  rootIter, heap);
#else
    (void)outArray;
    (void)rootIter;
    (void)heap;
#endif
}

void loadVector2fArrayFlags_03246c04(u8* outArray, u8* rootIter, u8* heap) {
#if BOTW_GUEST_LAYOUT
    detail_032593dcp2::loadVectorArrayFlags<detail_032593dcp2::kVector2fArrayCfg>(outArray,
                                                                                  rootIter, heap);
#else
    (void)outArray;
    (void)rootIter;
    (void)heap;
#endif
}

u32 loadString256FlagValue_03241444(u8* dstStrArray, u8* iter) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_032593dcp2;

    botw::GuestLocal<botw::be<u32>> valueStrAddr;
    *valueStrAddr = kDefaultStrValueAddr;
    const bool found = reinterpret_cast<const al::ByamlIter*>(iter)->tryGetStringByKey(
        reinterpret_cast<const char**>(valueStrAddr.ptr()), guestCStr(kInitValueKeyAddr));

    const u8 nulChar = readGuestU8(kNullCharAddr);
    u8* const debugHeap = callPtr(kGetDebugHeapAddr);
    const u8* const rawValueBytes = guestPtr(static_cast<u32>(*valueStrAddr));
    if (debugHeap != nullptr && rawValueBytes != nullptr && readU8(rawValueBytes) != nulChar) {
        u8* const copiedStrObj = callPtr(kOperatorNewHeapAddr, kFixedStr256Size, debugHeap, 4u);
        if (copiedStrObj != nullptr) {
            initFixedSafeString256(copiedStrObj, kStr256VtblBaseAddr, kStr256VtblDerivedAddr,
                                   nulChar);
            botw::GuestLocal<sead::SafeString> srcValueStr(sead::SafeString::NoInitTag{});
            u8* const srcValueRaw = reinterpret_cast<u8*>(srcValueStr.ptr());
            writeU32(srcValueRaw + 0x00u, static_cast<u32>(*valueStrAddr));
            writeU32(srcValueRaw + 0x04u, kSafeStringVtblAddr);
            copySafeString(copiedStrObj, srcValueRaw, nulChar, false);
            assureTerminationVirtual(copiedStrObj);
            *valueStrAddr = readU32(copiedStrObj + 0x00u);
        }
    }

    botw::GuestLocal<sead::SafeString> firstSrcStr(sead::SafeString::NoInitTag{});
    u8* const firstSrcRaw = reinterpret_cast<u8*>(firstSrcStr.ptr());
    writeU32(firstSrcRaw + 0x00u, static_cast<u32>(*valueStrAddr));
    writeU32(firstSrcRaw + 0x04u, kSafeStringVtblAddr);
    copyViaTempSafeString256(dstStrArray, firstSrcRaw, kStr256VtblBaseAddr, kStr256VtblDerivedAddr,
                             nulChar);

    botw::GuestLocal<sead::SafeString> defaultSrcStr(sead::SafeString::NoInitTag{});
    u8* const defaultSrcRaw = reinterpret_cast<u8*>(defaultSrcStr.ptr());
    writeU32(defaultSrcRaw + 0x00u, kDefaultStrValueAddr);
    writeU32(defaultSrcRaw + 0x04u, kSafeStringVtblAddr);
    copyViaTempSafeString256(addGuestOffset(dstStrArray, kFixedStr256Size), defaultSrcRaw,
                             kStr256VtblBaseAddr, kStr256VtblDerivedAddr, nulChar);

    writeU32(defaultSrcRaw + 0x00u, kDefaultStrValueAddr);
    writeU32(defaultSrcRaw + 0x04u, kSafeStringVtblAddr);
    copyViaTempSafeString256(addGuestOffset(dstStrArray, kFixedStr256Size * 2u), defaultSrcRaw,
                             kStr256VtblBaseAddr, kStr256VtblDerivedAddr, nulChar);

    return found ? 1u : 0u;
#else
    (void)dstStrArray;
    (void)iter;
    return 0u;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x03258520, &ksys::loadGameDataArchive_03258520);
BOTW_EXPORT(0x03247bac, &ksys::loadVector4fArrayFlags_03247bac);
BOTW_EXPORT(0x0324733c, &ksys::loadVector3fArrayFlags_0324733c);
BOTW_EXPORT(0x03246c04, &ksys::loadVector2fArrayFlags_03246c04);
BOTW_EXPORT(0x03241444, &ksys::loadString256FlagValue_03241444);
