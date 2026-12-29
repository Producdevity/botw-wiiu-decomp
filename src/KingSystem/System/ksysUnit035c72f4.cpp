#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <utility>

namespace ksys {

namespace detail_035c72f4 {

#if BOTW_GUEST_LAYOUT
constexpr s32 kMaxSafeStringLen = 0x80000;
constexpr u32 kPtrArrayAlign = 4u;
constexpr u32 kTableEntryStride = 0x0cu;
constexpr u32 kString32Cap = 0x20u;
constexpr u32 kString64Cap = 0x40u;

constexpr u32 kFnOperatorNew = 0x0308e578u;
constexpr u32 kFnOperatorNewHeap = 0x0308e5a0u;
constexpr u32 kFnOperatorNewArrayHeap = 0x0308e5b4u;
constexpr u32 kFnGetCurrentHeap = 0x030aa1acu;
constexpr u32 kFnBufferedSafeStringFormat = 0x030b0f34u;
constexpr u32 kFnBufferedSafeStringAssureTerm = 0x030b0fbcu;
constexpr u32 kFnParamBaseInitListNode = 0x03acfdfcu;
constexpr u32 kFnParamBaseCtor = 0x03acfe58u;
constexpr u32 kFnParamListCtor = 0x03ad417cu;
constexpr u32 kFnParamListAddObj = 0x03ad425cu;
constexpr u32 kFnParamObjCtor = 0x03ad4ed0u;
constexpr u32 kFnCtorParamObj300c = 0x035c300cu;
constexpr u32 kFnCtorSubObj24 = 0x035c3558u;
constexpr u32 kFnCtorSubObjB0 = 0x035c3860u;
constexpr u32 kFnCtorParamList505c = 0x035c505cu;
constexpr u32 kFnCtorParamList567c = 0x035c567cu;
constexpr u32 kFnCtorParamList5700 = 0x035c5700u;
constexpr u32 kFnOsBlockMove = 0x04004fd0u;

constexpr u32 kDefaultHeapMgrGlobalAddr = 0x1046c8b0u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kFixedString32BaseVtblAddr = 0x102e9a60u;
constexpr u32 kFixedString32VtblAddr = 0x102e9a90u;
constexpr u32 kFixedString64BaseVtblAddr = 0x102e9ac8u;
constexpr u32 kFixedString64VtblAddr = 0x102e9af8u;

constexpr u32 kParamBoolVtblAddr = 0x102e9ca4u;
constexpr u32 kParamS32VtblAddr = 0x102e9d34u;
constexpr u32 kParamF32VtblAddr = 0x102e9dc4u;
constexpr u32 kParamColorVtblAddr = 0x102e9e54u;
constexpr u32 kParamString64VtblAddr = 0x102e9ee4u;
constexpr u32 kParamBufferIntVtblAddr = 0x102e9f74u;
constexpr u32 kParamBufferF32VtblAddr = 0x102ea094u;

constexpr u32 kObj3d0cVtblAddr = 0x102ea1b4u;
constexpr u32 kObj4780VtblAddr = 0x102ea1fcu;
constexpr u32 kObj2388VtblAddr = 0x102ea994u;
constexpr u32 kList505cVtblAddr = 0x102eaa24u;

constexpr u32 kColorDefaultXyzAddr = 0x1027b338u;
constexpr u32 kColorDefaultWAddr = 0x1027b334u;

constexpr u32 kMetaBoolAddr = 0x102e99a0u;
constexpr u32 kMetaS32Addr = 0x102e99a1u;
constexpr u32 kMetaF32Addr = 0x102e99a2u;
constexpr u32 kMetaColorAddr = 0x102e99a3u;
constexpr u32 kMetaString64Addr = 0x102e99a4u;
constexpr u32 kMetaBufferIntAddr = 0x102e99a5u;
constexpr u32 kMetaBufferF32Addr = 0x102e99a6u;

constexpr u32 kOuterNameTableAddr = 0x102e9c68u;
constexpr u32 kInnerNameTableAddr = 0x102e9c80u;

constexpr u32 kValZeroF32Addr = 0x102ea310u;
constexpr u32 kValAltF32Addr = 0x102ea314u;
constexpr u32 kValOneF32Addr = 0x102ea39cu;

constexpr u32 kObj2388Name0Addr = 0x102ea350u;
constexpr u32 kObj2388Label0Addr = 0x102ea320u;
constexpr u32 kObj2388Name1Addr = 0x102ea328u;
constexpr u32 kObj2388Label1Addr = 0x102ea330u;
constexpr u32 kObj2388Name2Addr = 0x102ea358u;
constexpr u32 kObj2388Label2Addr = 0x102ea360u;
constexpr u32 kObj2388Name3Addr = 0x102ea338u;
constexpr u32 kObj2388Label3Addr = 0x102ea368u;
constexpr u32 kObj2388Name4Addr = 0x102ea318u;
constexpr u32 kObj2388Label4Addr = 0x102ea390u;
constexpr u32 kObj2388Name5Addr = 0x102ea340u;
constexpr u32 kObj2388Label5Addr = 0x102ea370u;
constexpr u32 kObj2388EntryPrefixAddr = 0x102ea348u;
constexpr u32 kObj2388EntryFmtAddr = 0x102ea378u;
constexpr u32 kObj2388EntryDefaultAddr = 0x102ea380u;
constexpr u32 kObj2388EntryLabelAddr = 0x102ea388u;

constexpr u32 kObj3d0cStrInitAddr = 0x102ea55cu;
constexpr u32 kObj3d0cStrNameAddr = 0x102ea564u;
constexpr u32 kObj3d0cStrLabelAddr = 0x102ea56cu;
constexpr u32 kObj3d0cBool0NameAddr = 0x102ea574u;
constexpr u32 kObj3d0cBool0LabelAddr = 0x102ea53cu;
constexpr u32 kObj3d0cColor0NameAddr = 0x102ea538u;
constexpr u32 kObj3d0cColor0LabelAddr = 0x102ea544u;
constexpr u32 kObj3d0cColor0XyzAddr = 0x102ea518u;
constexpr u32 kObj3d0cColor1NameAddr = 0x102ea5b4u;
constexpr u32 kObj3d0cColor1LabelAddr = 0x102ea620u;
constexpr u32 kObj3d0cColor1AllAddr = 0x102ea51cu;

constexpr u32 kObj4780StrInitAddr = 0x102ea670u;
constexpr u32 kObj4780StrNameAddr = 0x102ea678u;
constexpr u32 kObj4780StrLabelAddr = 0x102ea680u;
constexpr u32 kObj4780ColorNameAddr = 0x102ea65cu;
constexpr u32 kObj4780ColorLabelAddr = 0x102ea660u;
constexpr u32 kObj4780ColorXwAddr = 0x102ea648u;

constexpr u32 kList505cObjANameAddr = 0x102ea748u;
constexpr u32 kList505cObjBNameAddr = 0x102ea750u;
constexpr u32 kList505cSeparatorAddr = 0x102ea758u;

constexpr u32 kIo5784List0PrefixAddr = 0x102ea794u;
constexpr u32 kIo5784List1PrefixAddr = 0x102ea7acu;
constexpr u32 kIo5784List2PrefixAddr = 0x102ea774u;

struct GuestSafeString {
    botw::be<u32> cstrAddr;
    botw::be<u32> vtblAddr;
};
BOTW_CHECK_SIZE(GuestSafeString, 0x08);
BOTW_CHECK_OFFSET(GuestSafeString, cstrAddr, 0x00);
BOTW_CHECK_OFFSET(GuestSafeString, vtblAddr, 0x04);

struct GuestBufferedSafeString {
    botw::be<u32> cstrAddr;
    botw::be<u32> vtblAddr;
    botw::be<s32> bufferSize;
};
BOTW_CHECK_SIZE(GuestBufferedSafeString, 0x0c);
BOTW_CHECK_OFFSET(GuestBufferedSafeString, cstrAddr, 0x00);
BOTW_CHECK_OFFSET(GuestBufferedSafeString, vtblAddr, 0x04);
BOTW_CHECK_OFFSET(GuestBufferedSafeString, bufferSize, 0x08);

struct ScalarParamSpec {
    u32 offset;
    u32 nameAddr;
    u32 labelAddr;
    u32 metaAddr;
    u32 defaultValAddr;
};

struct BufferParamSpec {
    u32 offset;
    u32 nameAddr;
    u32 labelAddr;
    u32 metaAddr;
    u32 fillValAddr;
    bool fillLiteralNegOne;
};

struct ChildListArraySpec {
    u32 arrayOffset;
    u32 count;
    u32 prefixAddr;
    u32 itemSize;
    u32 itemCtorAddr;
};

constexpr std::array<ScalarParamSpec, 9> kObj3d0cFloatParams = {{
    {0x0bcu, 0x102ea5c0u, 0x102ea5c0u, kMetaF32Addr, 0x102ea520u},
    {0x0ccu, 0x102ea5ccu, 0x102ea5ccu, kMetaF32Addr, 0x102ea524u},
    {0x0dcu, 0x102ea5d8u, 0x102ea5d8u, kMetaF32Addr, kValOneF32Addr},
    {0x0ecu, 0x102ea57cu, 0x102ea57cu, kMetaF32Addr, 0x102ea528u},
    {0x0fcu, 0x102ea584u, 0x102ea584u, kMetaF32Addr, 0x102ea52cu},
    {0x10cu, 0x102ea54cu, 0x102ea54cu, kMetaF32Addr, 0x102ea530u},
    {0x11cu, 0x102ea554u, 0x102ea554u, kMetaF32Addr, 0x102ea534u},
    {0x12cu, 0x102ea59cu, 0x102ea5e4u, kMetaF32Addr, kValOneF32Addr},
    {0x13cu, 0x102ea5a8u, 0x102ea5f0u, kMetaF32Addr, kValAltF32Addr},
}};

constexpr std::array<ScalarParamSpec, 3> kObj3d0cZeroParams = {{
    {0x14cu, 0x102ea62cu, 0x102ea63cu, kMetaBoolAddr, 0u},
    {0x15cu, 0x102ea5fcu, 0x102ea58cu, kMetaBoolAddr, 0u},
    {0x16cu, 0x102ea610u, 0x102ea594u, kMetaS32Addr, 0u},
}};

constexpr std::array<ScalarParamSpec, 8> kObj4780FloatParams = {{
    {0x090u, 0x102ea6d4u, 0x102ea71cu, kMetaF32Addr, kValAltF32Addr},
    {0x0a0u, 0x102ea668u, 0x102ea668u, kMetaF32Addr, 0x102ea64cu},
    {0x0b0u, 0x102ea688u, 0x102ea688u, kMetaF32Addr, 0x102ea650u},
    {0x0c0u, 0x102ea690u, 0x102ea690u, kMetaF32Addr, 0x102ea654u},
    {0x0d0u, 0x102ea698u, 0x102ea698u, kMetaF32Addr, 0x102ea658u},
    {0x0e0u, 0x102ea6b0u, 0x102ea6b0u, kMetaF32Addr, kValAltF32Addr},
    {0x0f0u, 0x102ea6bcu, 0x102ea6e0u, kMetaF32Addr, kValOneF32Addr},
    {0x100u, 0x102ea6c8u, 0x102ea6ecu, kMetaF32Addr, kValAltF32Addr},
}};

constexpr std::array<ScalarParamSpec, 3> kObj4780ZeroParams = {{
    {0x110u, 0x102ea72cu, 0x102ea73cu, kMetaBoolAddr, 0u},
    {0x120u, 0x102ea6f8u, 0x102ea6a0u, kMetaBoolAddr, 0u},
    {0x130u, 0x102ea70cu, 0x102ea6a8u, kMetaS32Addr, 0u},
}};

constexpr std::array<BufferParamSpec, 6> kObj2388BufferParams = {{
    {0x1cu, kObj2388Name0Addr, kObj2388Label0Addr, kMetaBufferIntAddr, 0u, true},
    {0x34u, kObj2388Name1Addr, kObj2388Label1Addr, kMetaBufferF32Addr, kValZeroF32Addr, false},
    {0x4cu, kObj2388Name2Addr, kObj2388Label2Addr, kMetaBufferF32Addr, kValAltF32Addr, false},
    {0x64u, kObj2388Name3Addr, kObj2388Label3Addr, kMetaBufferF32Addr, kValZeroF32Addr, false},
    {0x7cu, kObj2388Name4Addr, kObj2388Label4Addr, kMetaBufferF32Addr, kValZeroF32Addr, false},
    {0x94u, kObj2388Name5Addr, kObj2388Label5Addr, kMetaBufferF32Addr, kValZeroF32Addr, false},
}};

inline u8* addOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    botw::be<u32> val{};
    std::memcpy(&val, botw::guest_to_host<const u8>(addr), sizeof(val));
    return static_cast<u32>(val);
}

inline u8* readGuestPtr(u32 addr) {
    const u32 target = readGuestU32(addr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
}

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline u8* readPtr(const u8* ptr) {
    botw::gptr<u8> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u8*>(val);
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32(u8* ptr, u32 val) {
    const botw::be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writePtr(u8* ptr, u8* val) {
    const botw::gptr<u8> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename Ret, typename... Args>
inline Ret vcallAt(u8* obj, u32 vtblPtrOffset, u32 slotOffset, Args&&... args) {
    const u32 vtblAddr = readU32(addOffset(obj, vtblPtrOffset));
    const u32 fnAddr = readGuestU32(vtblAddr + slotOffset);
    return botw::abi::call<Ret>(fnAddr, obj, std::forward<Args>(args)...);
}

inline u8* placementOrNew(u8* ptr, u32 size) {
    return ptr != nullptr ? ptr : callPtr(kFnOperatorNew, size);
}

inline s32 calcLengthBounded(u32 strAddr, u8 nul) {
    const u8* scan = botw::guest_to_host<const u8>(strAddr);
    if (*scan == nul) {
        return 0;
    }
    s32 length = 0;
    do {
        ++length;
        ++scan;
        if (length > kMaxSafeStringLen) {
            return 0;
        }
    } while (*scan != nul);
    return length;
}

inline void callAssureTermVirtual(u8* safeStr) { vcallAt<void>(safeStr, 0x04u, 0x1cu); }

inline void copyBufferedSafeString(u8* dstStr, u8* srcStr) {
    const u32 dstAddr = readU32(addOffset(dstStr, 0x00u));
    callAssureTermVirtual(srcStr);
    const u32 srcAddr = readU32(addOffset(srcStr, 0x00u));
    if (dstAddr == srcAddr) {
        return;
    }
    callAssureTermVirtual(srcStr);
    const u8 nul = readGuestU8(kNullCharAddr);
    s32 length = calcLengthBounded(readU32(addOffset(srcStr, 0x00u)), nul);
    const s32 bufSize = readS32(addOffset(dstStr, 0x08u));
    if (length >= bufSize) {
        length = bufSize - 1;
    }
    callVoid(kFnOsBlockMove, botw::guest_to_host<u8>(dstAddr),
             botw::guest_to_host<const u8>(srcAddr), static_cast<u32>(length), 0u);
    *botw::guest_to_host<u8>(dstAddr + static_cast<u32>(length)) = nul;
}

inline void appendBufferedSafeString(u8* dstStr, u8* srcStr, bool useVirtualDst) {
    const u32 dstAddr = readU32(addOffset(dstStr, 0x00u));
    if (useVirtualDst) {
        callAssureTermVirtual(dstStr);
    } else {
        callVoid(kFnBufferedSafeStringAssureTerm, dstStr);
    }
    const u8 nul = readGuestU8(kNullCharAddr);
    const s32 dstLen = calcLengthBounded(readU32(addOffset(dstStr, 0x00u)), nul);
    callAssureTermVirtual(srcStr);
    s32 srcLen = calcLengthBounded(readU32(addOffset(srcStr, 0x00u)), nul);
    const s32 avail = readS32(addOffset(dstStr, 0x08u)) - dstLen;
    if (srcLen >= avail) {
        srcLen = avail - 1;
    }
    if (srcLen > 0) {
        callAssureTermVirtual(srcStr);
        const u32 srcAddr = readU32(addOffset(srcStr, 0x00u));
        callVoid(kFnOsBlockMove, botw::guest_to_host<u8>(dstAddr + static_cast<u32>(dstLen)),
                 botw::guest_to_host<const u8>(srcAddr), static_cast<u32>(srcLen), 0u);
        *botw::guest_to_host<u8>(dstAddr + static_cast<u32>(dstLen + srcLen)) = nul;
    }
}

inline void initFixedSafeString(GuestBufferedSafeString* str, u8* buffer, s32 capacity,
                                u32 finalVtblAddr) {
    str->cstrAddr = botw::host_to_guest(buffer);
    str->vtblAddr = kBufferedSafeStringVtblAddr;
    str->bufferSize = capacity;
    callVoid(kFnBufferedSafeStringAssureTerm, str);
    str->vtblAddr = finalVtblAddr;
}

inline void initParamNode(u8* param, u32 nameAddr, u32 labelAddr, u32 metaAddr, u8* ownerObj) {
    botw::GuestLocal<GuestSafeString> nameStr{};
    botw::GuestLocal<GuestSafeString> labelStr{};
    botw::GuestLocal<GuestSafeString> metaStr{};
    nameStr->cstrAddr = nameAddr;
    nameStr->vtblAddr = kSafeStringVtblAddr;
    labelStr->cstrAddr = labelAddr;
    labelStr->vtblAddr = kSafeStringVtblAddr;
    metaStr->cstrAddr = metaAddr;
    metaStr->vtblAddr = kSafeStringVtblAddr;
    callVoid(kFnParamBaseInitListNode, param, nameStr.ptr(), labelStr.ptr(), metaStr.ptr(),
             ownerObj);
}

inline void constructString64Param(u8* param) {
    callVoid(kFnParamBaseCtor, param);
    writeU32(addOffset(param, 0x08u), kParamString64VtblAddr);
    u8* const strObj = placementOrNew(addOffset(param, 0x0cu), 0x4cu);
    if (strObj != nullptr) {
        u8* const bufStr = placementOrNew(strObj, 0x0cu);
        if (bufStr != nullptr) {
            u8* const baseStr = placementOrNew(bufStr, 0x08u);
            if (baseStr != nullptr) {
                writeU32(addOffset(baseStr, 0x04u), kSafeStringVtblAddr);
                writePtr(addOffset(baseStr, 0x00u), addOffset(strObj, 0x0cu));
            }
            writeU32(addOffset(bufStr, 0x04u), kBufferedSafeStringVtblAddr);
            writeU32(addOffset(bufStr, 0x08u), kString64Cap);
            callVoid(kFnBufferedSafeStringAssureTerm, bufStr);
        }
        writeU32(addOffset(strObj, 0x04u), kFixedString64BaseVtblAddr);
        *readPtr(addOffset(strObj, 0x00u)) = readGuestU8(kNullCharAddr);
    }
    writeU32(addOffset(param, 0x10u), kFixedString64VtblAddr);
}

inline void constructColorParam(u8* param) {
    callVoid(kFnParamBaseCtor, param);
    writeU32(addOffset(param, 0x08u), kParamColorVtblAddr);
    u8* const color = placementOrNew(addOffset(param, 0x0cu), 0x10u);
    if (color != nullptr) {
        const u32 xyzBits = readGuestU32(kColorDefaultXyzAddr);
        const u32 wBits = readGuestU32(kColorDefaultWAddr);
        writeU32(addOffset(color, 0x00u), xyzBits);
        writeU32(addOffset(color, 0x04u), xyzBits);
        writeU32(addOffset(color, 0x08u), xyzBits);
        writeU32(addOffset(color, 0x0cu), wBits);
    }
}

inline void constructScalarParam(u8* param, u32 vtblAddr) {
    callVoid(kFnParamBaseCtor, param);
    writeU32(addOffset(param, 0x08u), vtblAddr);
}

inline void constructBufferParam(u8* param, u32 vtblAddr) {
    callVoid(kFnParamBaseCtor, param);
    writeU32(addOffset(param, 0x08u), vtblAddr);
    writeU32(addOffset(param, 0x10u), 0u);
    writeU8(addOffset(param, 0x14u), 0u);
}

inline void initPtrArrayHeader(u8* field) {
    u8* const header = placementOrNew(field, 8u);
    if (header != nullptr) {
        writeU32(addOffset(header, 0x00u), 0u);
        writeU32(addOffset(header, 0x04u), 0u);
    }
}

inline void allocPtrArrayBuffer(u8* self, u32 arrayOffset, u32 count, u8* heap) {
    u8* const allocHeap = heap != nullptr
                              ? heap
                              : callPtr(kFnGetCurrentHeap, readGuestPtr(kDefaultHeapMgrGlobalAddr));
    u8* const buffer = vcallAt<u8*>(allocHeap, 0x0cu, 0x34u, count * sizeof(u32), kPtrArrayAlign);
    if (buffer != nullptr) {
        writePtr(addOffset(self, arrayOffset + 0x04u), buffer);
        writeU32(addOffset(self, arrayOffset), count);
    }
}

inline u8* getPtrArraySlot(u8* self, u32 arrayOffset, u32 index) {
    const u32 capacity = readU32(addOffset(self, arrayOffset));
    u8* const base = readPtr(addOffset(self, arrayOffset + 0x04u));
    return index < capacity ? addOffset(base, index * sizeof(u32)) : base;
}

inline void initTempString64(GuestBufferedSafeString* tmpStr, u8* buffer, u32 initStrAddr) {
    botw::GuestLocal<GuestSafeString> initSrc{};
    initSrc->cstrAddr = initStrAddr;
    initSrc->vtblAddr = kSafeStringVtblAddr;
    initFixedSafeString(tmpStr, buffer, static_cast<s32>(kString64Cap), kFixedString64BaseVtblAddr);
    copyBufferedSafeString(reinterpret_cast<u8*>(tmpStr), reinterpret_cast<u8*>(initSrc.ptr()));
    tmpStr->vtblAddr = kFixedString64VtblAddr;
}
#endif

} // namespace detail_035c72f4

u8* constructParamObj_035c3d0c(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_035c72f4;

    if (self == nullptr) {
        self = callPtr(kFnOperatorNew, 0x17cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(kFnParamObjCtor, self);
    writeU32(addOffset(self, 0x18u), kObj3d0cVtblAddr);

    if (u8* const param = placementOrNew(addOffset(self, 0x1cu), 0x58u); param != nullptr) {
        constructString64Param(param);
    }
    if (u8* const param = placementOrNew(addOffset(self, 0x74u), 0x10u); param != nullptr) {
        constructScalarParam(param, kParamBoolVtblAddr);
    }
    if (u8* const param = placementOrNew(addOffset(self, 0x84u), 0x1cu); param != nullptr) {
        constructColorParam(param);
    }
    if (u8* const param = placementOrNew(addOffset(self, 0xa0u), 0x1cu); param != nullptr) {
        constructColorParam(param);
    }
    for (const auto& spec : kObj3d0cFloatParams) {
        if (u8* const param = placementOrNew(addOffset(self, spec.offset), 0x10u);
            param != nullptr) {
            constructScalarParam(param, kParamF32VtblAddr);
        }
    }
    for (const auto& spec : kObj3d0cZeroParams) {
        if (u8* const param = placementOrNew(addOffset(self, spec.offset), 0x10u);
            param != nullptr) {
            const u32 vtbl =
                spec.metaAddr == kMetaBoolAddr ? kParamBoolVtblAddr : kParamS32VtblAddr;
            constructScalarParam(param, vtbl);
        }
    }

    botw::GuestLocal<std::array<u8, kString64Cap>> tmpBuf{};
    botw::GuestLocal<GuestBufferedSafeString> tmpStr{};
    initTempString64(tmpStr.ptr(), tmpBuf.ptr()->data(), kObj3d0cStrInitAddr);

    initParamNode(addOffset(self, 0x1cu), kObj3d0cStrNameAddr, kObj3d0cStrLabelAddr,
                  kMetaString64Addr, self);
    copyBufferedSafeString(addOffset(self, 0x28u), reinterpret_cast<u8*>(tmpStr.ptr()));

    initParamNode(addOffset(self, 0x74u), kObj3d0cBool0NameAddr, kObj3d0cBool0LabelAddr,
                  kMetaBoolAddr, self);
    writeU32(addOffset(self, 0x80u), 0u);

    initParamNode(addOffset(self, 0x84u), kObj3d0cColor0NameAddr, kObj3d0cColor0LabelAddr,
                  kMetaColorAddr, self);
    const u32 color0Xyz = readGuestU32(kObj3d0cColor0XyzAddr);
    const u32 color0W = readGuestU32(kValOneF32Addr);
    writeU32(addOffset(self, 0x90u), color0Xyz);
    writeU32(addOffset(self, 0x94u), color0Xyz);
    writeU32(addOffset(self, 0x98u), color0Xyz);
    writeU32(addOffset(self, 0x9cu), color0W);

    initParamNode(addOffset(self, 0xa0u), kObj3d0cColor1NameAddr, kObj3d0cColor1LabelAddr,
                  kMetaColorAddr, self);
    const u32 color1Val = readGuestU32(kObj3d0cColor1AllAddr);
    writeU32(addOffset(self, 0xacu), color1Val);
    writeU32(addOffset(self, 0xb0u), color1Val);
    writeU32(addOffset(self, 0xb4u), color1Val);
    writeU32(addOffset(self, 0xb8u), color1Val);

    for (const auto& spec : kObj3d0cFloatParams) {
        initParamNode(addOffset(self, spec.offset), spec.nameAddr, spec.labelAddr, spec.metaAddr,
                      self);
        writeU32(addOffset(self, spec.offset + 0x0cu), readGuestU32(spec.defaultValAddr));
    }
    for (const auto& spec : kObj3d0cZeroParams) {
        initParamNode(addOffset(self, spec.offset), spec.nameAddr, spec.labelAddr, spec.metaAddr,
                      self);
        writeU32(addOffset(self, spec.offset + 0x0cu), 0u);
    }

    return self;
#else
    return self;
#endif
}

u8* constructParamObj_035c4780(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_035c72f4;

    if (self == nullptr) {
        self = callPtr(kFnOperatorNew, 0x140u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(kFnParamObjCtor, self);
    writeU32(addOffset(self, 0x18u), kObj4780VtblAddr);

    if (u8* const param = placementOrNew(addOffset(self, 0x1cu), 0x58u); param != nullptr) {
        constructString64Param(param);
    }
    if (u8* const param = placementOrNew(addOffset(self, 0x74u), 0x1cu); param != nullptr) {
        constructColorParam(param);
    }
    for (const auto& spec : kObj4780FloatParams) {
        if (u8* const param = placementOrNew(addOffset(self, spec.offset), 0x10u);
            param != nullptr) {
            constructScalarParam(param, kParamF32VtblAddr);
        }
    }
    for (const auto& spec : kObj4780ZeroParams) {
        if (u8* const param = placementOrNew(addOffset(self, spec.offset), 0x10u);
            param != nullptr) {
            const u32 vtbl =
                spec.metaAddr == kMetaBoolAddr ? kParamBoolVtblAddr : kParamS32VtblAddr;
            constructScalarParam(param, vtbl);
        }
    }

    botw::GuestLocal<std::array<u8, kString64Cap>> tmpBuf{};
    botw::GuestLocal<GuestBufferedSafeString> tmpStr{};
    initTempString64(tmpStr.ptr(), tmpBuf.ptr()->data(), kObj4780StrInitAddr);

    initParamNode(addOffset(self, 0x1cu), kObj4780StrNameAddr, kObj4780StrLabelAddr,
                  kMetaString64Addr, self);
    copyBufferedSafeString(addOffset(self, 0x28u), reinterpret_cast<u8*>(tmpStr.ptr()));

    initParamNode(addOffset(self, 0x74u), kObj4780ColorNameAddr, kObj4780ColorLabelAddr,
                  kMetaColorAddr, self);
    const u32 colorXw = readGuestU32(kObj4780ColorXwAddr);
    const u32 colorYz = readGuestU32(kValOneF32Addr);
    writeU32(addOffset(self, 0x80u), colorXw);
    writeU32(addOffset(self, 0x84u), colorYz);
    writeU32(addOffset(self, 0x88u), colorYz);
    writeU32(addOffset(self, 0x8cu), colorXw);

    for (const auto& spec : kObj4780FloatParams) {
        initParamNode(addOffset(self, spec.offset), spec.nameAddr, spec.labelAddr, spec.metaAddr,
                      self);
        writeU32(addOffset(self, spec.offset + 0x0cu), readGuestU32(spec.defaultValAddr));
    }
    for (const auto& spec : kObj4780ZeroParams) {
        initParamNode(addOffset(self, spec.offset), spec.nameAddr, spec.labelAddr, spec.metaAddr,
                      self);
        writeU32(addOffset(self, spec.offset + 0x0cu), 0u);
    }

    return self;
#else
    return self;
#endif
}

u8* constructParamObj_035c2388(u8* self, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_035c72f4;

    if (self == nullptr) {
        self = callPtr(kFnOperatorNew, 0xb4u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(kFnParamObjCtor, self);
    writeU32(addOffset(self, 0x18u), kObj2388VtblAddr);

    for (const auto& spec : kObj2388BufferParams) {
        if (u8* const param = placementOrNew(addOffset(self, spec.offset), 0x18u);
            param != nullptr) {
            const u32 vtbl =
                spec.fillLiteralNegOne ? kParamBufferIntVtblAddr : kParamBufferF32VtblAddr;
            constructBufferParam(param, vtbl);
        }
    }
    initPtrArrayHeader(addOffset(self, 0xacu));

    for (const auto& spec : kObj2388BufferParams) {
        const u32 bufOffset = spec.offset + 0x0cu;
        initParamNode(addOffset(self, spec.offset), spec.nameAddr, spec.labelAddr, spec.metaAddr,
                      self);
        writeU32(addOffset(self, bufOffset), 0u);
        u8* const buffer = callPtr(kFnOperatorNewArrayHeap, 0x100u, heap, kPtrArrayAlign);
        writePtr(addOffset(self, bufOffset), buffer);
        writeU32(addOffset(self, bufOffset + 0x04u), 0x40u);
        writeU8(addOffset(self, bufOffset + 0x08u), 1u);
        const u32 fillVal = spec.fillLiteralNegOne ? 0xffffffffu : readGuestU32(spec.fillValAddr);
        for (u32 idx = 0u; idx < 0x40u; ++idx) {
            u8* const data = readPtr(addOffset(self, bufOffset));
            writeU32(addOffset(data, idx * sizeof(u32)), fillVal);
        }
    }

    allocPtrArrayBuffer(self, 0xacu, 0x40u, heap);

    for (u32 idx = 0u; idx < 0x40u; ++idx) {
        botw::GuestLocal<std::array<u8, kString32Cap>> nameBuf{};
        botw::GuestLocal<GuestBufferedSafeString> nameStr{};
        botw::GuestLocal<GuestSafeString> prefixSrc{};
        prefixSrc->cstrAddr = kObj2388EntryPrefixAddr;
        prefixSrc->vtblAddr = kSafeStringVtblAddr;
        initFixedSafeString(nameStr.ptr(), nameBuf.ptr()->data(), static_cast<s32>(kString32Cap),
                            kFixedString32BaseVtblAddr);
        copyBufferedSafeString(reinterpret_cast<u8*>(nameStr.ptr()),
                               reinterpret_cast<u8*>(prefixSrc.ptr()));
        nameStr->vtblAddr = kFixedString32VtblAddr;
        callVoid(kFnBufferedSafeStringFormat, nameStr.ptr(), kObj2388EntryFmtAddr, idx);

        u8* const slotAlloc = getPtrArraySlot(self, 0xacu, idx);
        u8* const item = callPtr(kFnOperatorNewHeap, 0x58u, heap, kPtrArrayAlign);
        if (item != nullptr) {
            constructString64Param(item);
        }
        writePtr(slotAlloc, item);

        u8* const slot = getPtrArraySlot(self, 0xacu, idx);
        botw::GuestLocal<std::array<u8, kString64Cap>> defaultBuf{};
        botw::GuestLocal<GuestBufferedSafeString> defaultStr{};
        initTempString64(defaultStr.ptr(), defaultBuf.ptr()->data(), kObj2388EntryDefaultAddr);

        callAssureTermVirtual(reinterpret_cast<u8*>(nameStr.ptr()));
        u8* const curItem = readPtr(slot);
        initParamNode(curItem, nameStr->cstrAddr, kObj2388EntryLabelAddr, kMetaString64Addr, self);
        copyBufferedSafeString(addOffset(curItem, 0x0cu), reinterpret_cast<u8*>(defaultStr.ptr()));
    }

    return self;
#else
    (void)heap;
    return self;
#endif
}

u8* constructParamList_035c505c(u8* self, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_035c72f4;

    if (self == nullptr) {
        self = callPtr(kFnOperatorNew, 0x158u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(kFnParamListCtor, self);
    writeU32(addOffset(self, 0x20u), kList505cVtblAddr);
    callVoid(kFnCtorSubObj24, addOffset(self, 0x24u));
    callVoid(kFnCtorSubObjB0, addOffset(self, 0xb0u));

    botw::GuestLocal<GuestSafeString> objAName{};
    objAName->cstrAddr = kList505cObjANameAddr;
    objAName->vtblAddr = kSafeStringVtblAddr;
    callVoid(kFnParamListAddObj, self, addOffset(self, 0x24u), objAName.ptr());

    botw::GuestLocal<GuestSafeString> objBName{};
    objBName->cstrAddr = kList505cObjBNameAddr;
    objBName->vtblAddr = kSafeStringVtblAddr;
    callVoid(kFnParamListAddObj, self, addOffset(self, 0xb0u), objBName.ptr());

    for (u32 outerIdx = 0u; outerIdx < 2u; ++outerIdx) {
        const u32 outerNameAddr = readGuestU32(kOuterNameTableAddr + outerIdx * kTableEntryStride);
        for (u32 innerIdx = 0u; innerIdx < 3u; ++innerIdx) {
            botw::GuestLocal<std::array<u8, kString32Cap>> nameBuf{};
            botw::GuestLocal<GuestBufferedSafeString> nameStr{};
            botw::GuestLocal<GuestSafeString> partStr{};

            partStr->cstrAddr = outerNameAddr;
            partStr->vtblAddr = kSafeStringVtblAddr;
            initFixedSafeString(nameStr.ptr(), nameBuf.ptr()->data(),
                                static_cast<s32>(kString32Cap), kFixedString32BaseVtblAddr);
            copyBufferedSafeString(reinterpret_cast<u8*>(nameStr.ptr()),
                                   reinterpret_cast<u8*>(partStr.ptr()));
            nameStr->vtblAddr = kFixedString32VtblAddr;

            partStr->cstrAddr = kList505cSeparatorAddr;
            partStr->vtblAddr = kSafeStringVtblAddr;
            appendBufferedSafeString(reinterpret_cast<u8*>(nameStr.ptr()),
                                     reinterpret_cast<u8*>(partStr.ptr()), false);

            partStr->cstrAddr = readGuestU32(kInnerNameTableAddr + innerIdx * kTableEntryStride);
            partStr->vtblAddr = kSafeStringVtblAddr;
            appendBufferedSafeString(reinterpret_cast<u8*>(nameStr.ptr()),
                                     reinterpret_cast<u8*>(partStr.ptr()), true);

            const u32 slotOffset = 0x98u + outerIdx * 0x0cu + innerIdx * sizeof(u32);
            u8* const slot = addOffset(self, slotOffset);
            u8* item = callPtr(kFnOperatorNewHeap, 0x9cu, heap, kPtrArrayAlign);
            if (item != nullptr) {
                item = callPtr(kFnCtorParamObj300c, item, heap);
            }
            writePtr(slot, item);
            callVoid(kFnParamListAddObj, self, readPtr(slot), nameStr.ptr());
        }
    }

    return self;
#else
    (void)heap;
    return self;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x035c3d0c, &ksys::constructParamObj_035c3d0c);
BOTW_EXPORT(0x035c4780, &ksys::constructParamObj_035c4780);
BOTW_EXPORT(0x035c2388, &ksys::constructParamObj_035c2388);
BOTW_EXPORT(0x035c505c, &ksys::constructParamList_035c505c);
