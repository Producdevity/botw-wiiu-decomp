#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <bit>
#include <cstring>
#include <utility>

namespace ksys {

#if BOTW_GUEST_LAYOUT

namespace detail_03838348 {

constexpr u32 kFnAllocHeap = 0x0308e5a0u;
constexpr u32 kFnAllocArrayHeap = 0x0308e5b4u;
constexpr u32 kFnSplitEnumString = 0x030ac648u;
constexpr u32 kFnGetEnumInitMutex = 0x030ac724u;
constexpr u32 kFnAssureTermination = 0x030b0fbcu;
constexpr u32 kFnLockMutex = 0x030bb668u;
constexpr u32 kFnUnlockMutex = 0x030bb69cu;
constexpr u32 kFnRegisterMaterialCategory = 0x03834f14u;
constexpr u32 kFnConstructFloatProp = 0x03838cd4u;
constexpr u32 kFnGetEnum4Text = 0x03838ee8u;
constexpr u32 kFnGetEnum2Text = 0x03839194u;
constexpr u32 kFnGetMaterialName = 0x0383a3b4u;
constexpr u32 kFnGetMaterialCount = 0x0383a3fcu;
constexpr u32 kFnConstructEnumProp = 0x03b94a5cu;
constexpr u32 kFnSetEnumPropEntry = 0x03b94d60u;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;
constexpr u32 kFnRegisterAtExit = 0x0420ce6cu;

constexpr u32 kVtblSafeString = 0x10263910u;
constexpr u32 kVtblBufferedSafeString = 0x10263950u;
constexpr u32 kAddrNullChar = 0x10263a00u;

constexpr u32 kVtblPropBase = 0x103248b0u;
constexpr u32 kVtblFixedStr64Base = 0x103248c0u;
constexpr u32 kVtblFixedStr64Derived = 0x103248f0u;
constexpr u32 kVtblFloatProp = 0x10324928u;

constexpr u32 kAddrMaterialMgrGlobal = 0x1047c6e0u;
constexpr u32 kAddrMaterialRegisteredFlag = 0x10580b64u;

constexpr u32 kAddrFloatProp32Min = 0x10324c6cu;
constexpr u32 kAddrFloatProp32Max = 0x10324c70u;
constexpr u32 kAddrFloatSharedMin = 0x10324c74u;
constexpr u32 kAddrFloatProp33Max = 0x10324c78u;
constexpr u32 kAddrFloatSharedMaxA = 0x10324c7cu;
constexpr u32 kAddrFloatSharedMaxB = 0x10324c80u;
constexpr u32 kAddrFloatSharedMaxC = 0x10324c84u;
constexpr u32 kAddrFloatProp52Max = 0x10324c88u;
constexpr u32 kAddrFloatProp53Max = 0x10324c8cu;
constexpr u32 kAddrFloatProp55Max = 0x10324c90u;
constexpr u32 kAddrFloatProp56Min = 0x10324c94u;
constexpr u32 kAddrFloatProp56Max = 0x10324c98u;

constexpr s32 kMaxSafeStringLen = 0x80000;

struct SafeStringRaw {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);
BOTW_CHECK_OFFSET(SafeStringRaw, cstr, 0x00);
BOTW_CHECK_OFFSET(SafeStringRaw, vtbl, 0x04);

struct LazyEnumSpec {
    u32 tableGuardAddr;
    u32 tablePtrAddr;
    u32 tableBufAddr;
    u32 strGuardAddr;
    u32 strObjAddr;
    s32 strBufSize;
    s32 expectedLen;
    u32 rawLiteralAddr;
    u32 baseStrVtblAddr;
    u32 finalStrVtblAddr;
    u32 atExitObjAddr;
    u32 count;
};

constexpr LazyEnumSpec kEnum3Spec = {
    0x10486dd8u, 0x104965f8u, 0x104965ecu, 0x10486ddcu, 0x10496554u, 24,
    23,          0x103249a0u, 0x103247e0u, 0x10324810u, 0x1047c698u, 3u,
};

constexpr LazyEnumSpec kEnum36Spec = {
    0x10485e34u, 0x10493104u, 0x10493108u, 0x10485e38u, 0x10492e50u, 259,
    258,         0x10324a08u, 0x10324938u, 0x10324968u, 0x1047c6a4u, 36u,
};

constexpr LazyEnumSpec kEnum2Spec = {
    0x10486dc8u, 0x104965fcu, 0x10496600u, 0x10486dccu, 0x10496578u, 17,
    16,          0x103249e0u, 0x10324848u, 0x10324878u, 0x1047c6b0u, 2u,
};

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline void writeGuestU8(u32 addr, u8 val) { *botw::guest_to_host<u8>(addr) = val; }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline s32 readGuestS32(u32 addr) {
    return static_cast<s32>(*botw::guest_to_host<const botw::be<s32>>(addr));
}

inline f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

inline void writeGuestU32(u32 addr, u32 val) { *botw::guest_to_host<botw::be<u32>>(addr) = val; }

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val;
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline u8* readPtr(const u8* ptr) {
    const u32 addr = readU32(ptr);
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32(u8* ptr, u32 val) {
    botw::be<u32> beVal = val;
    std::memcpy(ptr, &beVal, sizeof(beVal));
}

inline void writePtr(u8* ptr, const void* target) { writeU32(ptr, botw::host_to_guest(target)); }

template <typename... Args> inline void callVoid(u32 addr, Args&&... args) {
    botw::abi::call<void>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 addr, Args&&... args) {
    return botw::abi::call<u32>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 addr, Args&&... args) {
    return botw::abi::call<s32>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 addr, Args&&... args) {
    return botw::abi::call<u8*>(addr, std::forward<Args>(args)...);
}

inline void callSafeStrVtbl28(SafeStringRaw* strObj) {
    const u32 vtbl = static_cast<u32>(strObj->vtbl);
    callVoid(readGuestU32(vtbl + 28u), strObj);
}

inline void callSafeStrVtbl28Addr(u32 strObjAddr) {
    const u32 vtbl = readGuestU32(strObjAddr + 4u);
    callVoid(readGuestU32(vtbl + 28u), strObjAddr);
}

inline void storePropSlot(u8* self, u32 slotIndex, const u8* prop) {
    u8* const arrayBase = readPtr(self);
    writePtr(arrayBase + slotIndex * 4u, prop);
}

inline void copyLiteralToFixedStr(u32 dstObjAddr, u32 literalAddr, u8& nullChar,
                                  bool refreshNullChar) {
    botw::GuestLocal<SafeStringRaw> src;
    src->cstr = literalAddr;
    src->vtbl = kVtblSafeString;

    const u32 dstBuf = readGuestU32(dstObjAddr);
    callSafeStrVtbl28(src.ptr());
    const u32 srcCStr = static_cast<u32>(src->cstr);
    if (dstBuf == srcCStr) {
        if (refreshNullChar)
            nullChar = readGuestU8(kAddrNullChar);
        return;
    }

    callSafeStrVtbl28(src.ptr());
    const u32 scanCStr = static_cast<u32>(src->cstr);
    if (refreshNullChar)
        nullChar = readGuestU8(kAddrNullChar);

    s32 len = 0;
    if (readGuestU8(scanCStr) != nullChar) {
        for (;;) {
            ++len;
            if (len > kMaxSafeStringLen) {
                len = 0;
                break;
            }
            if (readGuestU8(scanCStr + static_cast<u32>(len)) == nullChar)
                break;
        }
    }

    const s32 bufSize = readGuestS32(dstObjAddr + 8u);
    if (len >= bufSize)
        len = bufSize - 1;
    callVoid(kFnOSBlockMove, dstBuf, srcCStr, static_cast<u32>(len), 0u);
    writeGuestU8(dstBuf + static_cast<u32>(len), nullChar);
}

inline void initInlineFloatPropertyBase(u8* obj, u32 nameLitAddr, u8& nullChar,
                                        bool refreshNullChar) {
    const u32 objAddr = botw::host_to_guest(obj);
    writeU32(obj + 84u, kVtblPropBase);
    writeU32(obj + 0u, objAddr + 12u);
    writeU32(obj + 4u, kVtblSafeString);
    writeU32(obj + 4u, kVtblBufferedSafeString);
    writeU32(obj + 8u, 64u);
    callVoid(kFnAssureTermination, obj);
    writeU32(obj + 4u, kVtblFixedStr64Base);
    copyLiteralToFixedStr(objAddr, nameLitAddr, nullChar, refreshNullChar);
    writeU32(obj + 4u, kVtblFixedStr64Derived);
    writeU8(obj + 80u, 0u);
    writeU32(obj + 76u, 2u);
}

inline void finishInlineFloatProperty(u8* obj, u32 minBits, u32 maxBits) {
    writeU32(obj + 84u, kVtblFloatProp);
    writeU32(obj + 88u, minBits);
    writeU32(obj + 92u, maxBits);
}

inline u32 getLazyEnumText(const LazyEnumSpec& spec, u32 index, u8 nullChar) {
    if (readGuestU32(spec.tableGuardAddr) == 0u) {
        writeGuestU32(spec.tablePtrAddr, 0u);
        writeGuestU32(spec.tableGuardAddr, 1u);
    }
    if (index >= spec.count)
        return 0u;

    if (readGuestU32(spec.tablePtrAddr) == 0u) {
        u8* const mutex = callPtr(kFnGetEnumInitMutex);
        callVoid(kFnLockMutex, mutex);
        if (readGuestU32(spec.tablePtrAddr) == 0u) {
            if (readGuestU32(spec.strGuardAddr) == 0u) {
                writeGuestU32(spec.strGuardAddr, 1u);
                writeGuestU32(spec.strObjAddr + 0u, spec.strObjAddr + 12u);
                writeGuestU32(spec.strObjAddr + 4u, kVtblBufferedSafeString);
                writeGuestU32(spec.strObjAddr + 8u, static_cast<u32>(spec.strBufSize));
                callVoid(kFnAssureTermination, spec.strObjAddr);
                writeGuestU32(spec.strObjAddr + 4u, spec.baseStrVtblAddr);
                u8 localNull = nullChar;
                copyLiteralToFixedStr(spec.strObjAddr, spec.rawLiteralAddr, localNull, false);
                writeGuestU32(spec.strObjAddr + 4u, spec.finalStrVtblAddr);
                callVoid(kFnRegisterAtExit, spec.atExitObjAddr);
            }

            callSafeStrVtbl28Addr(spec.strObjAddr);
            const u32 curCStr = readGuestU32(spec.strObjAddr);
            s32 len = 0;
            bool overflowed = false;
            if (readGuestU8(curCStr) != nullChar) {
                for (;;) {
                    ++len;
                    if (len > kMaxSafeStringLen) {
                        overflowed = true;
                        break;
                    }
                    if (readGuestU8(curCStr + static_cast<u32>(len)) == nullChar)
                        break;
                }
            }
            if (!overflowed && len == spec.expectedLen) {
                callSafeStrVtbl28Addr(spec.strObjAddr);
                callVoid(kFnSplitEnumString, spec.tableBufAddr, readGuestU32(spec.strObjAddr),
                         spec.count);
            }
            writeGuestU32(spec.tablePtrAddr, spec.tableBufAddr);
        }
        callVoid(kFnUnlockMutex, mutex);
    }

    const u32 tablePtr = readGuestU32(spec.tablePtrAddr);
    return readGuestU32(tablePtr + (index << 2));
}

inline u8* allocAndConstructEnumProp(u8* heap, u32 nameLitAddr, u32 count) {
    u8* prop = callPtr(kFnAllocHeap, 100u, heap, 4u);
    if (prop != nullptr)
        prop = callPtr(kFnConstructEnumProp, prop, nameLitAddr, count, heap, 0u);
    return prop;
}

inline void populateLazyEnumProp(u8* self, u8* heap, u32 slotIndex, u32 nameLitAddr,
                                 const LazyEnumSpec& spec, u8 nullChar) {
    u8* const prop = allocAndConstructEnumProp(heap, nameLitAddr, spec.count);
    for (u32 i = 0u; i < spec.count; ++i) {
        const u32 entryText = getLazyEnumText(spec, i, nullChar);
        callVoid(kFnSetEnumPropEntry, prop, i, entryText);
    }
    storePropSlot(self, slotIndex, prop);
}

inline void populateFloatProp(u8* self, u8* heap, u32 slotIndex, u32 nameLitAddr, f32 minVal,
                              f32 maxVal) {
    u8* prop = callPtr(kFnAllocHeap, 96u, heap, 4u);
    if (prop != nullptr)
        prop = callPtr(kFnConstructFloatProp, prop, nameLitAddr, 0u, minVal, maxVal);
    storePropSlot(self, slotIndex, prop);
}

inline void populateEnumPropWithGetter(u8* self, u8* heap, u32 slotIndex, u32 nameLitAddr,
                                       u32 count, u32 getterFnAddr) {
    u8* const prop = allocAndConstructEnumProp(heap, nameLitAddr, count);
    for (u32 i = 0u; i < count; ++i) {
        const u32 entryText = callU32(getterFnAddr, i);
        callVoid(kFnSetEnumPropEntry, prop, i, entryText);
    }
    storePropSlot(self, slotIndex, prop);
}

} // namespace detail_03838348

void initPropertyDefinitions_03836618(u8* self, u8* heap) {
    using namespace detail_03838348;

    const u32 totalCount = callU32(readGuestU32(readU32(self + 8u) + 36u), self);
    u8* const propArray = callPtr(kFnAllocArrayHeap, totalCount << 2, heap, 4u);
    writePtr(self, propArray);

    s32 copyIdx = 0;
    for (;;) {
        u8* const parent = readPtr(self + 4u);
        const s32 parentCount = callS32(readGuestU32(readU32(parent + 8u) + 36u), parent);
        if (copyIdx >= parentCount)
            break;
        u8* const parentForGet = readPtr(self + 4u);
        u8* const dstArray = readPtr(self);
        u8* const srcArray = callPtr(readGuestU32(readU32(parentForGet + 8u) + 28u), parentForGet);
        const u32 byteOff = static_cast<u32>(copyIdx) * 4u;
        writeU32(dstArray + byteOff, readU32(srcArray + byteOff));
        ++copyIdx;
    }

    u8 nullChar = 0u;

    {
        u8* const prop32 = callPtr(kFnAllocHeap, 96u, heap, 4u);
        if (prop32 != nullptr) {
            initInlineFloatPropertyBase(prop32, 0x10324d8cu, nullChar, true);
            const u32 maxBits = readGuestU32(kAddrFloatProp32Max);
            const u32 minBits = readGuestU32(kAddrFloatProp32Min);
            finishInlineFloatProperty(prop32, minBits, maxBits);
        } else {
            nullChar = readGuestU8(kAddrNullChar);
        }
        storePropSlot(self, 32u, prop32);
    }

    u8* const prop33 = callPtr(kFnAllocHeap, 96u, heap, 4u);
    const u32 sharedMinBits = readGuestU32(kAddrFloatSharedMin);
    const f32 sharedMinVal = std::bit_cast<f32>(sharedMinBits);
    if (prop33 != nullptr) {
        initInlineFloatPropertyBase(prop33, 0x10324cf0u, nullChar, false);
        finishInlineFloatProperty(prop33, sharedMinBits, readGuestU32(kAddrFloatProp33Max));
    }
    storePropSlot(self, 33u, prop33);

    {
        u8* const prop34 = callPtr(kFnAllocHeap, 96u, heap, 4u);
        if (prop34 != nullptr) {
            initInlineFloatPropertyBase(prop34, 0x10324d08u, nullChar, false);
            finishInlineFloatProperty(prop34, sharedMinBits, readGuestU32(kAddrFloatProp33Max));
        }
        storePropSlot(self, 34u, prop34);
    }

    populateLazyEnumProp(self, heap, 35u, 0x10324d9cu, kEnum3Spec, nullChar);
    populateLazyEnumProp(self, heap, 36u, 0x10324db0u, kEnum36Spec, nullChar);
    populateLazyEnumProp(self, heap, 37u, 0x10324dd0u, kEnum36Spec, nullChar);

    {
        const u32 materialMgr = readGuestU32(kAddrMaterialMgrGlobal);
        const s32 materialCount = callS32(kFnGetMaterialCount, materialMgr);
        u8* const prop38 =
            allocAndConstructEnumProp(heap, 0x10324df0u, static_cast<u32>(materialCount));
        u8* const prop39 =
            allocAndConstructEnumProp(heap, 0x10324e18u, static_cast<u32>(materialCount));
        if (materialCount > 0) {
            for (s32 i = 0; i < materialCount; ++i) {
                const u32 idx = static_cast<u32>(i);
                const u32 nameA = callU32(kFnGetMaterialName, materialMgr, idx);
                callVoid(kFnSetEnumPropEntry, prop38, idx, nameA);
                const u32 nameB = callU32(kFnGetMaterialName, materialMgr, idx);
                callVoid(kFnSetEnumPropEntry, prop39, idx, nameB);
                if (readGuestU8(kAddrMaterialRegisteredFlag) == 0u)
                    callVoid(kFnRegisterMaterialCategory, self, idx);
            }
        }
        storePropSlot(self, 38u, prop38);
        storePropSlot(self, 39u, prop39);
        writeGuestU8(kAddrMaterialRegisteredFlag, 1u);
    }

    {
        u8* const prop40 = allocAndConstructEnumProp(heap, 0x10324d14u, kEnum2Spec.count);
        u8* const prop41 = allocAndConstructEnumProp(heap, 0x10324d2cu, kEnum2Spec.count);
        for (u32 i = 0u; i < kEnum2Spec.count; ++i) {
            callVoid(kFnSetEnumPropEntry, prop40, i, getLazyEnumText(kEnum2Spec, i, nullChar));
            callVoid(kFnSetEnumPropEntry, prop41, i, getLazyEnumText(kEnum2Spec, i, nullChar));
        }
        storePropSlot(self, 40u, prop40);
        storePropSlot(self, 41u, prop41);
    }

    u8* const prop42 = callPtr(kFnAllocHeap, 96u, heap, 4u);
    const u32 maxABits = readGuestU32(kAddrFloatSharedMaxA);
    f32 curMaxVal = std::bit_cast<f32>(maxABits);
    if (prop42 != nullptr) {
        initInlineFloatPropertyBase(prop42, 0x10324e40u, nullChar, false);
        finishInlineFloatProperty(prop42, sharedMinBits, maxABits);
    }
    storePropSlot(self, 42u, prop42);

    populateFloatProp(self, heap, 43u, 0x10324e68u, sharedMinVal, curMaxVal);

    {
        u8* prop44 = callPtr(kFnAllocHeap, 96u, heap, 4u);
        curMaxVal = readGuestF32(kAddrFloatSharedMaxB);
        if (prop44 != nullptr)
            prop44 =
                callPtr(kFnConstructFloatProp, prop44, 0x10324d44u, 0u, sharedMinVal, curMaxVal);
        storePropSlot(self, 44u, prop44);
    }

    populateFloatProp(self, heap, 45u, 0x10324d5cu, sharedMinVal, curMaxVal);
    populateFloatProp(self, heap, 46u, 0x10324cd4u, sharedMinVal, curMaxVal);
    populateFloatProp(self, heap, 47u, 0x10324e90u, sharedMinVal, curMaxVal);
    populateFloatProp(self, heap, 48u, 0x10324eacu, sharedMinVal, curMaxVal);
    populateFloatProp(self, heap, 49u, 0x10324ec0u, sharedMinVal, curMaxVal);

    {
        u8* prop50 = callPtr(kFnAllocHeap, 96u, heap, 4u);
        curMaxVal = readGuestF32(kAddrFloatSharedMaxC);
        if (prop50 != nullptr)
            prop50 =
                callPtr(kFnConstructFloatProp, prop50, 0x10324d74u, 0u, sharedMinVal, curMaxVal);
        storePropSlot(self, 50u, prop50);
    }

    populateFloatProp(self, heap, 51u, 0x10324cc4u, sharedMinVal, curMaxVal);

    {
        u8* prop52 = callPtr(kFnAllocHeap, 96u, heap, 4u);
        if (prop52 != nullptr)
            prop52 = callPtr(kFnConstructFloatProp, prop52, 0x10324cb4u, 0u, sharedMinVal,
                             readGuestF32(kAddrFloatProp52Max));
        storePropSlot(self, 52u, prop52);
    }

    {
        u8* prop53 = callPtr(kFnAllocHeap, 96u, heap, 4u);
        if (prop53 != nullptr)
            prop53 = callPtr(kFnConstructFloatProp, prop53, 0x10324cbcu, 0u, sharedMinVal,
                             readGuestF32(kAddrFloatProp53Max));
        storePropSlot(self, 53u, prop53);
    }

    populateEnumPropWithGetter(self, heap, 54u, 0x10324ed4u, 4u, kFnGetEnum4Text);

    {
        u8* prop55 = callPtr(kFnAllocHeap, 96u, heap, 4u);
        if (prop55 != nullptr)
            prop55 = callPtr(kFnConstructFloatProp, prop55, 0x10324ee4u, 0u, sharedMinVal,
                             readGuestF32(kAddrFloatProp55Max));
        storePropSlot(self, 55u, prop55);
    }

    {
        u8* prop56 = callPtr(kFnAllocHeap, 96u, heap, 4u);
        if (prop56 != nullptr) {
            const f32 min56 = readGuestF32(kAddrFloatProp56Min);
            const f32 max56 = readGuestF32(kAddrFloatProp56Max);
            prop56 = callPtr(kFnConstructFloatProp, prop56, 0x10324ef4u, 0u, min56, max56);
        }
        storePropSlot(self, 56u, prop56);
    }

    populateFloatProp(self, heap, 57u, 0x10324c9cu, sharedMinVal, curMaxVal);
    populateFloatProp(self, heap, 58u, 0x10324ca4u, sharedMinVal, curMaxVal);
    populateFloatProp(self, heap, 59u, 0x10324cacu, sharedMinVal, curMaxVal);

    populateEnumPropWithGetter(self, heap, 60u, 0x10324f04u, 2u, kFnGetEnum2Text);
}

#else

void initPropertyDefinitions_03836618(u8* self, u8* heap) {
    (void)self;
    (void)heap;
}

#endif

} // namespace ksys

BOTW_EXPORT(0x03836618, &ksys::initPropertyDefinitions_03836618);
