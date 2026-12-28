#include "KingSystem/Resource/resResourceGameData.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "prim/seadSafeString.h"

#include <array>
#include <utility>

namespace ksys {

namespace {

#if BOTW_GUEST_LAYOUT

constexpr u32 kUnit032593dcSafeStringVtblAddr = 0x10263910u;
constexpr u32 kUnit032593dcBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kUnit032593dcNullCharAddr = 0x10263a00u;
constexpr u32 kUnit032593dcByteSwapFnPtrAddr = 0x102630ecu;
constexpr u32 kUnit032593dcHeapMgrInstanceAddr = 0x1046c8b0u;
constexpr u32 kUnit032593dcGdtMgrInstanceAddr = 0x1046d5b0u;

constexpr u32 kUnit032593dcOperatorNewAddr = 0x0308e578u;
constexpr u32 kUnit032593dcOperatorNewHeapAddr = 0x0308e5a0u;
constexpr u32 kUnit032593dcPtrArrayAllocBufferAddr = 0x0308eaccu;
constexpr u32 kUnit032593dcDisposerCtorAddr = 0x030a594cu;
constexpr u32 kUnit032593dcGetCurrentHeapAddr = 0x030aa1acu;
constexpr u32 kUnit032593dcLoadFlagHashAddr = 0x0323ef2cu;
constexpr u32 kUnit032593dcFlagPropsCtorAddr = 0x0324d12cu;
constexpr u32 kUnit032593dcDestroyTrivialAddr = 0x0324d168u;
constexpr u32 kUnit032593dcGetDebugHeapAddr = 0x037d36acu;
constexpr u32 kUnit032593dcResHandleCtorAddr = 0x037e5ec0u;
constexpr u32 kUnit032593dcByamlIterCtorAddr = 0x0396bd98u;
constexpr u32 kUnit032593dcByamlTryGetIterByKeyAddr = 0x0396c2bcu;
constexpr u32 kUnit032593dcByamlTryGetIterByIndexAddr = 0x0396c904u;
constexpr u32 kUnit032593dcByamlTryGetStringByIndexAddr = 0x0396cb30u;
constexpr u32 kUnit032593dcOSBlockMoveAddr = 0x04004fd0u;
constexpr u32 kUnit032593dcGhsArrayConstructAddr = 0x0420cbd8u;
constexpr u32 kUnit032593dcGhsArrayPreInitAddr = 0x04211384u;

constexpr u32 kUnit032593dcFindScalarFlagAddr = 0x03208cd4u;
constexpr u32 kUnit032593dcFindArrayFlagAddr = 0x03208de4u;

constexpr u32 kUnit032593dcSaveMgrVtblAddr = 0x102994e8u;
constexpr u32 kUnit032593dcStr32VtblBaseAddr = 0x10298f78u;
constexpr u32 kUnit032593dcStr32VtblDerivedAddr = 0x10298fa8u;
constexpr u32 kUnit032593dcStr256VtblBaseAddr = 0x10298f10u;
constexpr u32 kUnit032593dcStr256VtblDerivedAddr = 0x10298f40u;
constexpr u32 kUnit032593dcSubObjVtblBaseAddr = 0x10298fe0u;
constexpr u32 kUnit032593dcSubObjVtblDerivedAddr = 0x10298ff0u;
constexpr u32 kUnit032593dcNodeInitVtblAAddr = 0x1025fa20u;
constexpr u32 kUnit032593dcNodeInitVtblBAddr = 0x1025f928u;
constexpr u32 kUnit032593dcNodeFinalVtblAAddr = 0x1025f814u;
constexpr u32 kUnit032593dcNodeFinalVtblBAddr = 0x1025f6fcu;
constexpr u32 kUnit032593dcNodeNameAddr = 0x10298efcu;
constexpr u32 kUnit032593dcListVtbl0Addr = 0x10299138u;
constexpr u32 kUnit032593dcListVtbl1Addr = 0x10299148u;
constexpr u32 kUnit032593dcListVtbl2Addr = 0x10299158u;
constexpr u32 kUnit032593dcListVtbl3Addr = 0x10299168u;

struct Unit032593dcStringArrayConfig {
    s32 bufSize;
    u32 fixedStrSize;
    u32 flagStride;
    u32 flagTypeId;
    u32 flagVtblAddr;
    u32 fixedStrVtblBaseAddr;
    u32 fixedStrVtblDerivedAddr;
    u32 defaultNameAddr;
    u32 initValueKeyAddr;
    u32 valuesKeyAddr;
};

constexpr Unit032593dcStringArrayConfig kUnit032593dcStr256ArrayCfg{
    0x100,       0x10cu,      0x440u,      14u,         0x102987a8u,
    0x102983a8u, 0x102983d8u, 0x10298ce4u, 0x10298cf0u, 0x10298ce8u,
};

constexpr Unit032593dcStringArrayConfig kUnit032593dcStr64ArrayCfg{
    0x40,        0x4cu,       0x140u,      13u,         0x102986f0u,
    0x10298340u, 0x10298370u, 0x10298cccu, 0x10298cd8u, 0x10298cd0u,
};

constexpr Unit032593dcStringArrayConfig kUnit032593dcStr32ArrayCfg{
    0x20,        0x2cu,       0xc0u,       12u,         0x10298638u,
    0x102982d8u, 0x10298308u, 0x10298cb4u, 0x10298cc0u, 0x10298cb8u,
};

struct Unit032593dcScalarFlagTable {
    u32 tableOff;
    u32 handlerAddr;
    u32 valueSize;
    bool hasSizeArg;
};

struct Unit032593dcArrayFlagTable {
    u32 tableOff;
    u32 getSizeAddr;
    u32 handlerAddr;
    u32 valueSize;
    bool hasSizeArg;
};

constexpr std::array<Unit032593dcScalarFlagTable, 9> kUnit032593dcScalarFlagTables{{
    {0x04u, 0x03253718u, 0u, false},
    {0x10u, 0x0325bf08u, 4u, true},
    {0x1cu, 0x0325c234u, 4u, true},
    {0x28u, 0x0325c448u, 0x20u, true},
    {0x34u, 0x0325c700u, 0x40u, true},
    {0x40u, 0x0325c9b8u, 0x100u, true},
    {0x4cu, 0x0325cc70u, 8u, true},
    {0x58u, 0x0325cfb0u, 0x0cu, true},
    {0x64u, 0x0325d318u, 0x10u, true},
}};

constexpr std::array<Unit032593dcArrayFlagTable, 9> kUnit032593dcArrayFlagTables{{
    {0x70u, 0x032100a8u, 0x03253718u, 0u, false},
    {0x7cu, 0x032100ecu, 0x0325bf08u, 4u, true},
    {0x88u, 0x03210130u, 0x0325c234u, 4u, true},
    {0x94u, 0x03210174u, 0x0325c448u, 0x20u, true},
    {0xa0u, 0x032101b8u, 0x0325c700u, 0x40u, true},
    {0xacu, 0x032101fcu, 0x0325c9b8u, 0x100u, true},
    {0xb8u, 0x03210240u, 0x0325cc70u, 8u, true},
    {0xc4u, 0x03210284u, 0x0325cfb0u, 0x0cu, true},
    {0xd0u, 0x032102c8u, 0x0325d318u, 0x10u, true},
}};

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline u32 toGuestAddr(const u8* ptr) { return ptr != nullptr ? botw::host_to_guest(ptr) : 0u; }

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline void writeU16(u8* ptr, u16 value) { *reinterpret_cast<botw::be<u16>*>(ptr) = value; }

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline void writePtr(u8* ptr, const u8* target) { writeU32(ptr, toGuestAddr(target)); }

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

void initUnit032593dcFixedSafeString(u8* strObj, s32 bufSize, u32 vtblBaseAddr, u32 vtblDerivedAddr,
                                     u8 nulChar) {
    writePtr(strObj + 0x00u, strObj + 0x0cu);
    writeU32(strObj + 0x04u, kUnit032593dcSafeStringVtblAddr);
    writeU32(strObj + 0x04u, kUnit032593dcBufferedSafeStringVtblAddr);
    writeU32(strObj + 0x08u, static_cast<u32>(bufSize));
    reinterpret_cast<const sead::BufferedSafeString*>(strObj)->assureTerminationImpl_();
    writeU32(strObj + 0x04u, vtblBaseAddr);
    writeU8(readPtr(strObj + 0x00u), nulChar);
    writeU32(strObj + 0x04u, vtblDerivedAddr);
}

void copyUnit032593dcSafeString(u8* dstObj, u8* srcObj, u8 nulChar, bool firstAssureDirect) {
    if (firstAssureDirect) {
        reinterpret_cast<const sead::BufferedSafeString*>(srcObj)->assureTerminationImpl_();
    } else {
        callVoid(readGuestU32(readU32(srcObj + 0x04u) + 0x1cu), srcObj);
    }

    const u32 dstTopAddr = readU32(dstObj + 0x00u);
    const u32 srcTopAddr = readU32(srcObj + 0x00u);
    if (dstTopAddr == srcTopAddr) {
        return;
    }

    callVoid(readGuestU32(readU32(srcObj + 0x04u) + 0x1cu), srcObj);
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

    callVoid(kUnit032593dcOSBlockMoveAddr, guestPtr(dstTopAddr), guestPtr(srcTopAddr), copyLen, 0);
    *botw::guest_to_host<u8>(dstTopAddr + static_cast<u32>(copyLen)) = nulChar;
}

template <s32 BufSize>
void copyUnit032593dcViaTempString(u8* dstObj, u8* srcObj, u32 vtblBaseAddr, u32 vtblDerivedAddr,
                                   u8 nulChar) {
    botw::GuestLocal<sead::FixedSafeString<BufSize>> tempStr(sead::SafeString::NoInitTag{});
    u8* const tempRaw = reinterpret_cast<u8*>(tempStr.ptr());
    writePtr(tempRaw + 0x00u, tempRaw + 0x0cu);
    writeU32(tempRaw + 0x04u, kUnit032593dcBufferedSafeStringVtblAddr);
    writeU32(tempRaw + 0x08u, static_cast<u32>(BufSize));
    reinterpret_cast<const sead::BufferedSafeString*>(tempRaw)->assureTerminationImpl_();
    writeU32(tempRaw + 0x04u, vtblBaseAddr);
    copyUnit032593dcSafeString(tempRaw, srcObj, nulChar, false);
    writeU32(tempRaw + 0x04u, vtblDerivedAddr);
    copyUnit032593dcSafeString(dstObj, tempRaw, nulChar, true);
}

inline u8* unit032593dcBufferElem(const u8* bufObj, s32 index, u32 stride) {
    const u32 count = readU32(bufObj + 0x00u);
    u8* const base = readPtr(bufObj + 0x04u);
    if (static_cast<u32>(index) < count) {
        return base + static_cast<u32>(index) * stride;
    }
    return base;
}

inline u8* unit032593dcPtrArrayElem(const u8* arrayObj, u32 index) {
    if (index < readU32(arrayObj + 0x00u)) {
        return readPtr(readPtr(arrayObj + 0x08u) + index * 4u);
    }
    return nullptr;
}

template <Unit032593dcStringArrayConfig Cfg>
void loadUnit032593dcStringArrayFlags(u8* outArray, u8* rootIter, u8* heap) {
    botw::GuestLocal<al::ByamlIter> groupIter;
    callVoid(kUnit032593dcByamlIterCtorAddr, groupIter.ptr());
    if (callS32(kUnit032593dcByamlTryGetIterByIndexAddr, rootIter, groupIter.ptr(), 0) == 0) {
        return;
    }

    const s32 groupCount = groupIter->getSize();
    callVoid(kUnit032593dcPtrArrayAllocBufferAddr, outArray, groupCount, heap, 4u);

    botw::GuestLocal<botw::be<u32>> hashLocal;
    *hashLocal = 0u;
    botw::GuestLocal<std::array<u8, 4>> flagPropsLocal;
    callVoid(kUnit032593dcFlagPropsCtorAddr, flagPropsLocal.ptr());

    const u8 nulChar = readGuestU8(kUnit032593dcNullCharAddr);

    botw::GuestLocal<sead::FixedSafeString<Cfg.bufSize>> curValueStr(sead::SafeString::NoInitTag{});
    botw::GuestLocal<sead::FixedSafeString<Cfg.bufSize>> scratchStrA(sead::SafeString::NoInitTag{});
    botw::GuestLocal<sead::FixedSafeString<Cfg.bufSize>> scratchStrB(sead::SafeString::NoInitTag{});
    u8* const curValueRaw = reinterpret_cast<u8*>(curValueStr.ptr());
    u8* const scratchARaw = reinterpret_cast<u8*>(scratchStrA.ptr());
    u8* const scratchBRaw = reinterpret_cast<u8*>(scratchStrB.ptr());
    initUnit032593dcFixedSafeString(curValueRaw, Cfg.bufSize, Cfg.fixedStrVtblBaseAddr,
                                    Cfg.fixedStrVtblDerivedAddr, nulChar);
    initUnit032593dcFixedSafeString(scratchARaw, Cfg.bufSize, Cfg.fixedStrVtblBaseAddr,
                                    Cfg.fixedStrVtblDerivedAddr, nulChar);
    initUnit032593dcFixedSafeString(scratchBRaw, Cfg.bufSize, Cfg.fixedStrVtblBaseAddr,
                                    Cfg.fixedStrVtblDerivedAddr, nulChar);

    for (s32 groupIdx = 0; groupIdx < groupCount; ++groupIdx) {
        botw::GuestLocal<al::ByamlIter> entryIter;
        callVoid(kUnit032593dcByamlIterCtorAddr, entryIter.ptr());
        if (callS32(kUnit032593dcByamlTryGetIterByIndexAddr, groupIter.ptr(), entryIter.ptr(),
                    groupIdx) == 0) {
            continue;
        }

        u8* debugData = nullptr;
        if (callPtr(kUnit032593dcGetDebugHeapAddr) != nullptr) {
            u8* const debugHeap = callPtr(kUnit032593dcGetDebugHeapAddr);
            u8* const debugMem = callPtr(kUnit032593dcOperatorNewHeapAddr, 0x0cu, debugHeap, 4u);
            if (debugMem != nullptr) {
                callVoid(kUnit032593dcGhsArrayPreInitAddr, debugMem, 0x0cu);
                writeU32(debugMem + 0x00u, kUnit032593dcNullCharAddr);
                writeU32(debugMem + 0x04u, kUnit032593dcSafeStringVtblAddr);
            }
            debugData = debugMem;
        }

        res::GameData::loadDebugData(reinterpret_cast<res::GameData::DebugData*>(debugData),
                                     *entryIter);
        callVoid(kUnit032593dcLoadFlagHashAddr, hashLocal.ptr(), entryIter.ptr());
        res::GameData::loadFlagProperties(
            reinterpret_cast<gdt::FlagProperties*>(flagPropsLocal.ptr()), *entryIter);

        botw::GuestLocal<sead::SafeString> defaultNameStr(sead::SafeString::NoInitTag{});
        u8* const defaultNameRaw = reinterpret_cast<u8*>(defaultNameStr.ptr());
        writeU32(defaultNameRaw + 0x00u, Cfg.defaultNameAddr);
        writeU32(defaultNameRaw + 0x04u, kUnit032593dcSafeStringVtblAddr);
        copyUnit032593dcViaTempString<Cfg.bufSize>(scratchARaw, defaultNameRaw,
                                                   Cfg.fixedStrVtblBaseAddr,
                                                   Cfg.fixedStrVtblDerivedAddr, nulChar);

        writeU32(defaultNameRaw + 0x00u, Cfg.defaultNameAddr);
        writeU32(defaultNameRaw + 0x04u, kUnit032593dcSafeStringVtblAddr);
        copyUnit032593dcViaTempString<Cfg.bufSize>(scratchBRaw, defaultNameRaw,
                                                   Cfg.fixedStrVtblBaseAddr,
                                                   Cfg.fixedStrVtblDerivedAddr, nulChar);

        botw::GuestLocal<al::ByamlIter> valuesIter;
        botw::GuestLocal<al::ByamlIter> initListIter;
        callVoid(kUnit032593dcByamlIterCtorAddr, valuesIter.ptr());
        callVoid(kUnit032593dcByamlIterCtorAddr, initListIter.ptr());
        if (callS32(kUnit032593dcByamlTryGetIterByKeyAddr, entryIter.ptr(), initListIter.ptr(),
                    guestPtr(Cfg.initValueKeyAddr)) != 0) {
            botw::GuestLocal<al::ByamlIter> initElemIter;
            callVoid(kUnit032593dcByamlIterCtorAddr, initElemIter.ptr());
            if (callS32(kUnit032593dcByamlTryGetIterByIndexAddr, initListIter.ptr(),
                        initElemIter.ptr(), 0) != 0) {
                callS32(kUnit032593dcByamlTryGetIterByKeyAddr, initElemIter.ptr(), valuesIter.ptr(),
                        guestPtr(Cfg.valuesKeyAddr));
            }
        }

        const s32 valueCount = valuesIter->getSize();
        u8* const bufObj = callPtr(kUnit032593dcOperatorNewHeapAddr, 8u, heap, 4u);
        if (bufObj != nullptr) {
            writeU32(bufObj + 0x00u, 0u);
            writeU32(bufObj + 0x04u, 0u);
        }

        const s32 allocCount = (valueCount < 1) ? 1 : valueCount;
        u8* allocHeap = heap;
        if (allocHeap == nullptr) {
            allocHeap = callPtr(kUnit032593dcGetCurrentHeapAddr,
                                readGuestPtr(kUnit032593dcHeapMgrInstanceAddr));
        }

        const u32 allocFn = readGuestU32(readU32(allocHeap + 0x0cu) + 0x34u);
        u8* const elemStorage =
            callPtr(allocFn, allocHeap, static_cast<u32>(allocCount) * Cfg.flagStride, 4u);
        if (elemStorage != nullptr) {
            for (s32 elemIdx = 0; elemIdx < allocCount; ++elemIdx) {
                u8* const elem = elemStorage + static_cast<u32>(elemIdx) * Cfg.flagStride;
                writeU32(elem + 0x00u, Cfg.flagVtblAddr);
                writeU8(elem + 0x04u, 0x12u);
                callVoid(kUnit032593dcFlagPropsCtorAddr, elem + 0x05u);
                for (u32 strSlot = 0u; strSlot < 4u; ++strSlot) {
                    initUnit032593dcFixedSafeString(elem + 0x08u + strSlot * Cfg.fixedStrSize,
                                                    Cfg.bufSize, Cfg.fixedStrVtblBaseAddr,
                                                    Cfg.fixedStrVtblDerivedAddr, nulChar);
                }
                writeU32(elem + Cfg.flagStride - 0x08u, 0u);
                writeU32(elem + Cfg.flagStride - 0x04u, 0u);
            }
            if (bufObj != nullptr) {
                writeU32(bufObj + 0x00u, static_cast<u32>(allocCount));
                writePtr(bufObj + 0x04u, elemStorage);
            }
        }

        botw::GuestLocal<botw::be<u32>> valueStrPtrLocal;
        botw::GuestLocal<botw::be<u32>> flagTypeLocal;
        for (s32 valueIdx = 0; valueIdx < valueCount; ++valueIdx) {
            u8* const elemForDebug = unit032593dcBufferElem(bufObj, valueIdx, Cfg.flagStride);
            writePtr(elemForDebug + Cfg.flagStride - 0x04u, debugData);

            u8* const elemForType = unit032593dcBufferElem(bufObj, valueIdx, Cfg.flagStride);
            *flagTypeLocal = Cfg.flagTypeId;
            callVoid(readGuestU32(readU32(elemForType + 0x00u) + 0x2cu), elemForType,
                     flagTypeLocal.ptr());

            u8* const elemForHash = unit032593dcBufferElem(bufObj, valueIdx, Cfg.flagStride);
            callVoid(readGuestU32(readU32(elemForHash + 0x00u) + 0x1cu), elemForHash,
                     static_cast<u32>(*hashLocal));

            callVoid(kUnit032593dcByamlTryGetStringByIndexAddr, valuesIter.ptr(),
                     valueStrPtrLocal.ptr(), valueIdx);

            const u8* const rawValueStr = guestPtr(static_cast<u32>(*valueStrPtrLocal));
            if (readU8(rawValueStr) != nulChar) {
                u8* const copiedStrObj =
                    callPtr(kUnit032593dcOperatorNewHeapAddr, Cfg.fixedStrSize, heap, 4u);
                if (copiedStrObj != nullptr) {
                    initUnit032593dcFixedSafeString(copiedStrObj, Cfg.bufSize,
                                                    Cfg.fixedStrVtblBaseAddr,
                                                    Cfg.fixedStrVtblDerivedAddr, nulChar);
                    botw::GuestLocal<sead::SafeString> srcValueStr(sead::SafeString::NoInitTag{});
                    u8* const srcValueRaw = reinterpret_cast<u8*>(srcValueStr.ptr());
                    writeU32(srcValueRaw + 0x00u, static_cast<u32>(*valueStrPtrLocal));
                    writeU32(srcValueRaw + 0x04u, kUnit032593dcSafeStringVtblAddr);
                    copyUnit032593dcSafeString(copiedStrObj, srcValueRaw, nulChar, false);
                    callVoid(readGuestU32(readU32(copiedStrObj + 0x04u) + 0x1cu), copiedStrObj);
                    *valueStrPtrLocal = readU32(copiedStrObj + 0x00u);
                }
            }

            botw::GuestLocal<sead::SafeString> finalSrcStr(sead::SafeString::NoInitTag{});
            u8* const finalSrcRaw = reinterpret_cast<u8*>(finalSrcStr.ptr());
            writeU32(finalSrcRaw + 0x00u, static_cast<u32>(*valueStrPtrLocal));
            writeU32(finalSrcRaw + 0x04u, kUnit032593dcSafeStringVtblAddr);
            copyUnit032593dcViaTempString<Cfg.bufSize>(curValueRaw, finalSrcRaw,
                                                       Cfg.fixedStrVtblBaseAddr,
                                                       Cfg.fixedStrVtblDerivedAddr, nulChar);

            u8* const elemForValue = unit032593dcBufferElem(bufObj, valueIdx, Cfg.flagStride);
            callVoid(readGuestU32(readU32(elemForValue + 0x00u) + 0x84u), elemForValue,
                     curValueRaw);

            u8* const elemForCommit = unit032593dcBufferElem(bufObj, valueIdx, Cfg.flagStride);
            callVoid(readGuestU32(readU32(elemForCommit + 0x00u) + 0x44u), elemForCommit);

            u8* const elemForProps = unit032593dcBufferElem(bufObj, valueIdx, Cfg.flagStride);
            callVoid(readGuestU32(readU32(elemForProps + 0x00u) + 0x3cu), elemForProps,
                     flagPropsLocal.ptr());
        }

        const s32 ptrCount = readS32(outArray + 0x00u);
        const s32 ptrMax = readS32(outArray + 0x04u);
        if (ptrCount < ptrMax) {
            writePtr(readPtr(outArray + 0x08u) + static_cast<u32>(ptrCount) * 4u, bufObj);
            writeU32(outArray + 0x00u, static_cast<u32>(ptrCount + 1));
        }
    }

    callVoid(kUnit032593dcDestroyTrivialAddr, flagPropsLocal.ptr(), 2u);
}

void initUnit032593dcListHeader(u8* listObj, u32 tagAddr) {
    writeU32(listObj + 0x0cu, tagAddr);
    writePtr(listObj + 0x00u, listObj);
    writePtr(listObj + 0x04u, listObj);
    writeU32(listObj + 0x08u, 0u);
}

#endif

} // namespace

void loadString256ArrayFlags_03245ef8(u8* outArray, u8* rootIter, u8* heap) {
#if BOTW_GUEST_LAYOUT
    loadUnit032593dcStringArrayFlags<kUnit032593dcStr256ArrayCfg>(outArray, rootIter, heap);
#else
    (void)outArray;
    (void)rootIter;
    (void)heap;
#endif
}

void loadString64ArrayFlags_032451ec(u8* outArray, u8* rootIter, u8* heap) {
#if BOTW_GUEST_LAYOUT
    loadUnit032593dcStringArrayFlags<kUnit032593dcStr64ArrayCfg>(outArray, rootIter, heap);
#else
    (void)outArray;
    (void)rootIter;
    (void)heap;
#endif
}

void loadString32ArrayFlags_032444e0(u8* outArray, u8* rootIter, u8* heap) {
#if BOTW_GUEST_LAYOUT
    loadUnit032593dcStringArrayFlags<kUnit032593dcStr32ArrayCfg>(outArray, rootIter, heap);
#else
    (void)outArray;
    (void)rootIter;
    (void)heap;
#endif
}

u32 loadSaveFlags_0325378c(u8* self, u8* saveFile) {
#if BOTW_GUEST_LAYOUT
    writeU32(self + 0x24u, 0u);
    u32 succeeded = 1u;
    const u32 minRemaining = (readU8(readPtr(saveFile + 0x04u) + 0x2eu) != 0u) ? 4u : 0u;
    if (readGuestPtr(kUnit032593dcGdtMgrInstanceAddr) == nullptr) {
        return succeeded;
    }

    u8* const triggerParam = readPtr(self + 0xa84u);
    if (triggerParam == nullptr) {
        return 0u;
    }

    u32 totalEntries = 0u;
    u32 unknownEntries = 0u;
    botw::GuestLocal<botw::be<u32>> hashLocal;
    botw::GuestLocal<botw::be<s32>> arrayCountLocal;

    while (readU32(self + 0x92cu) > minRemaining &&
           readU32(self + 0x92cu) < readU32(self + 0x924u)) {
        *hashLocal = 0u;
        ++totalEntries;
        callVoid(kUnit032593dcOSBlockMoveAddr, hashLocal.ptr(),
                 readU32(self + 0x920u) + readU32(self + 0x928u), 4u, 0u);
        u32 hash = static_cast<u32>(*hashLocal);
        if ((readU8(self + 0xaecu) & 2u) != 0u) {
            hash = callU32(readGuestU32(kUnit032593dcByteSwapFnPtrAddr), hash);
            *hashLocal = hash;
        }

        bool handled = false;
        for (const Unit032593dcScalarFlagTable& table : kUnit032593dcScalarFlagTables) {
            const s32 flagIdx =
                callS32(kUnit032593dcFindScalarFlagAddr, triggerParam + table.tableOff, hash);
            if (flagIdx == -1) {
                continue;
            }
            u8* const flag =
                unit032593dcPtrArrayElem(triggerParam + table.tableOff, static_cast<u32>(flagIdx));
            const u32 ok = table.hasSizeArg
                               ? callU32(table.handlerAddr, self, flag, table.valueSize)
                               : callU32(table.handlerAddr, self, flag);
            if (ok == 0u) {
                succeeded = 0u;
            }
            handled = true;
            break;
        }

        if (handled) {
            continue;
        }

        for (const Unit032593dcArrayFlagTable& table : kUnit032593dcArrayFlagTables) {
            const s32 flagIdx =
                callS32(kUnit032593dcFindArrayFlagAddr, triggerParam + table.tableOff, hash);
            if (flagIdx == -1) {
                continue;
            }
            *arrayCountLocal = 0;
            if (callS32(table.getSizeAddr, triggerParam, arrayCountLocal.ptr(), flagIdx) == 0) {
                continue;
            }
            for (s32 elemIdx = 0; elemIdx < static_cast<s32>(*arrayCountLocal); ++elemIdx) {
                u8* const arrObj = unit032593dcPtrArrayElem(triggerParam + table.tableOff,
                                                            static_cast<u32>(flagIdx));
                u8* const elem = unit032593dcPtrArrayElem(arrObj, static_cast<u32>(elemIdx));
                const u32 ok = table.hasSizeArg
                                   ? callU32(table.handlerAddr, self, elem, table.valueSize)
                                   : callU32(table.handlerAddr, self, elem);
                if (ok == 0u) {
                    succeeded = 0u;
                }
            }
            handled = true;
            break;
        }

        if (!handled) {
            writeU32(self + 0x928u, readU32(self + 0x928u) + 8u);
            writeU32(self + 0x92cu, readU32(self + 0x92cu) - 8u);
            ++unknownEntries;
        }
    }

    if (((readU8(self + 0x80u) >> 2u) & 1u) != 0u) {
        writeU32(self + 0xae4u, readU32(self + 0xae4u) + (totalEntries - unknownEntries));
        writeU32(self + 0xae8u, readU32(self + 0xae8u) + unknownEntries);
    }

    return succeeded;
#else
    (void)self;
    (void)saveFile;
    return 0u;
#endif
}

u8* constructGameDataSaveMgr_0324dc84(u8* self) {
#if BOTW_GUEST_LAYOUT
    if (self == nullptr) {
        self = callPtr(kUnit032593dcOperatorNewAddr, 0x1440u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    const u8 nulChar = readGuestU8(kUnit032593dcNullCharAddr);

    writeU32(self + 0x00u, kUnit032593dcSaveMgrVtblAddr);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x1cu, 3u);
    writeU32(self + 0x20u, 4u);
    writeU32(self + 0x24u, 4u);

    initUnit032593dcFixedSafeString(self + 0x28u, 0x20, kUnit032593dcStr32VtblBaseAddr,
                                    kUnit032593dcStr32VtblDerivedAddr, nulChar);
    initUnit032593dcFixedSafeString(self + 0x54u, 0x20, kUnit032593dcStr32VtblBaseAddr,
                                    kUnit032593dcStr32VtblDerivedAddr, nulChar);
    writeU8(self + 0x80u, 0u);

    writeU32(self + 0x84u, 0u);
    writeU32(self + 0x88u, 0u);
    writeU32(self + 0x8cu, 0u);
    botw::abi::call<void>(0x0308ea24u, self + 0x84u, 2, self + 0x90u);

    writeU8(self + 0x98u, 1u);
    writeU32(self + 0x9cu, 0u);
    initUnit032593dcFixedSafeString(self + 0xa0u, 0x20, kUnit032593dcStr32VtblBaseAddr,
                                    kUnit032593dcStr32VtblDerivedAddr, nulChar);
    writeU16(self + 0xccu, 0u);
    writeU16(self + 0xceu, 0u);
    writeU32(self + 0xd0u, 0x1eu);
    writeU32(self + 0xd4u, 0u);
    callVoid(kUnit032593dcGhsArrayPreInitAddr, self + 0xd8u, 0x80u);

    initUnit032593dcFixedSafeString(self + 0x158u, 0x100, kUnit032593dcStr256VtblBaseAddr,
                                    kUnit032593dcStr256VtblDerivedAddr, nulChar);

    writeU32(self + 0x264u, 0u);
    writeU32(self + 0x268u, 0u);
    callVoid(kUnit032593dcGhsArrayPreInitAddr, self + 0x26cu, 0x20u);
    writeU32(self + 0x28cu, kUnit032593dcSubObjVtblBaseAddr);
    writeU32(self + 0x28cu, kUnit032593dcSubObjVtblDerivedAddr);
    writeU32(self + 0x290u, 0u);

    callVoid(kUnit032593dcResHandleCtorAddr, self + 0x294u);
    callVoid(kUnit032593dcGhsArrayConstructAddr, self + 0x2c4u, 0x20u, 0x30u,
             kUnit032593dcResHandleCtorAddr);

    u8* const node = self + 0x8c4u;
    writeU32(node + 0x00u, 0u);
    writeU32(node + 0x04u, 0u);
    writePtr(node + 0x08u, node);
    writeU32(node + 0x0cu, 0u);
    callVoid(kUnit032593dcDisposerCtorAddr, node + 0x10u);
    writeU32(node + 0x1cu, kUnit032593dcNodeInitVtblAAddr);
    writeU32(node + 0x50u, kUnit032593dcNodeInitVtblBAddr);
    initUnit032593dcFixedSafeString(node + 0x20u, 0x20, kUnit032593dcStr32VtblBaseAddr,
                                    kUnit032593dcStr32VtblDerivedAddr, nulChar);
    writeU8(node + 0x4cu, 1u);
    botw::GuestLocal<sead::SafeString> nodeNameStr(sead::SafeString::NoInitTag{});
    u8* const nodeNameRaw = reinterpret_cast<u8*>(nodeNameStr.ptr());
    writeU32(nodeNameRaw + 0x00u, kUnit032593dcNodeNameAddr);
    writeU32(nodeNameRaw + 0x04u, kUnit032593dcSafeStringVtblAddr);
    copyUnit032593dcSafeString(node + 0x20u, nodeNameRaw, nulChar, false);
    writeU32(node + 0x1cu, kUnit032593dcNodeFinalVtblAAddr);
    writeU32(node + 0x50u, kUnit032593dcNodeFinalVtblBAddr);
    writeU32(node + 0x54u, 0u);

    writeU32(self + 0x91cu, 0u);
    writeU32(self + 0x920u, 0u);
    writeU32(self + 0x924u, 0u);
    writeU32(self + 0x928u, 0u);
    writeU32(self + 0x92cu, 0u);
    writeU32(self + 0x930u, 0u);
    writeU32(self + 0x934u, 0u);
    writeU8(self + 0x938u, 0u);
    writeU32(self + 0x93cu, 0u);
    writeU32(self + 0x940u, 0u);
    writeU32(self + 0x944u, 0u);
    writeU32(self + 0x948u, 0u);
    writeU32(self + 0x94cu, 0u);
    writeU32(self + 0x950u, 0u);
    writeU8(self + 0x954u, 0u);
    writeU32(self + 0x958u, 0u);
    writeU32(self + 0x95cu, 0u);

    initUnit032593dcFixedSafeString(self + 0x960u, 0x100, kUnit032593dcStr256VtblBaseAddr,
                                    kUnit032593dcStr256VtblDerivedAddr, nulChar);

    writeU32(self + 0xa6cu, 4u);
    writeU32(self + 0xa70u, 0u);
    writeU32(self + 0xa74u, 0xffffffffu);
    writeU8(self + 0xa78u, 0u);
    writeU32(self + 0xa7cu, 0u);
    writeU32(self + 0xa80u, 0u);
    writeU32(self + 0xa84u, 0u);

    initUnit032593dcListHeader(self + 0xa88u, kUnit032593dcListVtbl0Addr);
    initUnit032593dcListHeader(self + 0xa98u, kUnit032593dcListVtbl1Addr);
    initUnit032593dcListHeader(self + 0xaa8u, kUnit032593dcListVtbl2Addr);
    initUnit032593dcListHeader(self + 0xab8u, kUnit032593dcListVtbl3Addr);

    writeU32(self + 0xac8u, 0u);
    writeU32(self + 0xaccu, 0u);
    writeU32(self + 0xad0u, 0u);
    writeU32(self + 0xad4u, 0u);
    writeU32(self + 0xad8u, 0xffffffffu);
    writeU32(self + 0xadcu, kUnit032593dcNullCharAddr);
    writeU32(self + 0xae0u, kUnit032593dcSafeStringVtblAddr);
    writeU32(self + 0xae4u, 0u);
    writeU32(self + 0xae8u, 0u);
    writeU8(self + 0xaecu, 0u);
    writeU8(self + 0xaedu, 0xffu);
    writeU8(self + 0xaeeu, 0u);
    writeU8(self + 0xaefu, 0u);

    callVoid(kUnit032593dcResHandleCtorAddr, self + 0xaf0u);
    initUnit032593dcFixedSafeString(self + 0xb20u, 0x100, kUnit032593dcStr256VtblBaseAddr,
                                    kUnit032593dcStr256VtblDerivedAddr, nulChar);

    u8* const pool = self + 0xc2cu;
    writeU32(pool + 0x00u, 0u);
    writeU32(pool + 0x04u, 0u);
    writeU32(pool + 0x08u, 0u);
    u8* const poolNodes = pool + 0x14u;
    writePtr(pool + 0x0cu, poolNodes);
    writePtr(pool + 0x10u, poolNodes);
    for (u32 nodeIdx = 0u; nodeIdx < 127u; ++nodeIdx) {
        writePtr(poolNodes + nodeIdx * 12u, poolNodes + (nodeIdx + 1u) * 12u);
    }
    writeU32(poolNodes + 0x5f4u, 0u);
    botw::abi::call<void>(0x0308ea24u, pool, 0x80, poolNodes + 0x600u);

    return self;
#else
    (void)self;
    return nullptr;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x03245ef8, &ksys::loadString256ArrayFlags_03245ef8);
BOTW_EXPORT(0x032451ec, &ksys::loadString64ArrayFlags_032451ec);
BOTW_EXPORT(0x032444e0, &ksys::loadString32ArrayFlags_032444e0);
BOTW_EXPORT(0x0325378c, &ksys::loadSaveFlags_0325378c);
BOTW_EXPORT(0x0324dc84, &ksys::constructGameDataSaveMgr_0324dc84);
