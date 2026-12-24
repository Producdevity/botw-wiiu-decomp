#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kCafeOsGx2SetGeometryUniformBlockAddr = 0x04004818u;
[[maybe_unused]] constexpr u32 kCafeOsGx2SetPixelUniformBlockAddr = 0x04004848u;
[[maybe_unused]] constexpr u32 kCafeOsGx2SetVertexUniformBlockAddr = 0x04004918u;
[[maybe_unused]] constexpr u32 kCafeOsInitMutexAddr = 0x040050e0u;

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*botw::guest_to_host<botw::be<u16>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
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

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline s8 readS8(const u8* p) { return static_cast<s8>(*p); }

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline u64 readU64(const u8* p) {
    return static_cast<u64>(*reinterpret_cast<const botw::be<u64>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writePtr(u8* p, const void* ptr) { writeU32(p, toGuestAddr(ptr)); }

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

template <typename... Args> [[maybe_unused]] inline s64 callS64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ll;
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

[[maybe_unused]] inline s32 ppcFctiwz(f64 v) {
    if (std::isnan(v)) {
        return std::numeric_limits<s32>::min();
    }
    if (v >= 2147483647.0) {
        return std::numeric_limits<s32>::max();
    }
    if (v <= -2147483648.0) {
        return std::numeric_limits<s32>::min();
    }
    return static_cast<s32>(v);
}

[[maybe_unused]] inline f32 uint32ToF32ViaBias(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val);
    return static_cast<f32>(std::bit_cast<f64>(bits) - bias);
}

[[maybe_unused]] inline u32 f32ToU32Ppc(f32 val, f32 limit) {
    if (val >= limit) {
        return static_cast<u32>(ppcFctiwz(static_cast<f64>(val - limit))) + 0x80000000u;
    }
    return static_cast<u32>(ppcFctiwz(static_cast<f64>(val)));
}

[[maybe_unused]] inline void initSafeString(u8* buf, u32 strAddr) {
    writeU32(buf + 0x00u, strAddr);
    writeU32(buf + 0x04u, 0x10263910u);
}

[[maybe_unused]] inline void initPairZero(u8* node) {
    writeU32(node + 0x00u, 0u);
    writeU32(node + 0x04u, 0u);
}

[[maybe_unused]] inline void initListHeaderZero(u8* node) {
    writeU32(node + 0x00u, 0u);
    writeU32(node + 0x04u, 0u);
    writeU32(node + 0x08u, 0u);
}

[[maybe_unused]] inline void initSelfLinkedList(u8* node) {
    writePtr(node + 0x00u, node);
    writePtr(node + 0x04u, node);
    writeU32(node + 0x08u, 0u);
}

[[maybe_unused]] inline void initSubSelfLinkedList(u8* node) {
    u8* const head = node + 0x04u;
    writeU32(node + 0x00u, 0u);
    writePtr(head + 0x00u, head);
    writePtr(head + 0x04u, head);
}

[[maybe_unused]] inline void initFixedString(u8* buf, u32 strBufSize, u32 subVtableAddr,
                                             u32 outerVtableAddr) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, 0x10263910u);
    writeU32(buf + 0x08u, strBufSize);
    writeU32(buf + 0x04u, 0x10263950u);
    callVoid(0x030b0fbcu, buf);
    writeU32(buf + 0x04u, subVtableAddr);
    writeU8(readPtr(buf + 0x00u), readGuestU8(0x10263a00u));
    writeU32(buf + 0x04u, outerVtableAddr);
}

[[maybe_unused]] inline void initAglBoolParam(u8* owner, u8* param, u32 nameAddr, u32 labelAddr,
                                              u8 initVal) {
    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    botw::GuestLocal<std::array<u8, 8>> labelStr{};
    botw::GuestLocal<std::array<u8, 8>> typeStr{};
    initSafeString(nameStr.ptr()->data(), nameAddr);
    initSafeString(labelStr.ptr()->data(), labelAddr);
    initSafeString(typeStr.ptr()->data(), 0x10360f21u);

    callVoid(0x03acfe58u, param);
    writeU32(param + 0x08u, 0x10361158u);
    callVoid(0x03acfdfcu, param, nameStr.ptr()->data(), labelStr.ptr()->data(),
             typeStr.ptr()->data(), owner);
    writeU8(param + 0x0cu, initVal);
}

[[maybe_unused]] inline void initAglFloatParam(u8* owner, u8* param, u32 nameAddr, u32 labelAddr,
                                               f32 initVal) {
    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    botw::GuestLocal<std::array<u8, 8>> labelStr{};
    botw::GuestLocal<std::array<u8, 8>> typeStr{};
    initSafeString(nameStr.ptr()->data(), nameAddr);
    initSafeString(labelStr.ptr()->data(), labelAddr);
    initSafeString(typeStr.ptr()->data(), 0x10360f24u);

    callVoid(0x03acfe58u, param);
    writeU32(param + 0x08u, 0x10361278u);
    callVoid(0x03acfdfcu, param, nameStr.ptr()->data(), labelStr.ptr()->data(),
             typeStr.ptr()->data(), owner);
    writeF32(param + 0x0cu, initVal);
}

[[maybe_unused]] inline void bindRenderPassUniformBlocks(u8* self, u8* drawCtx, const u8* uboDesc,
                                                         u32 globalMgrOff) {
    const u8* const globalMgr = readGuestPtr(0x1047ed58u);
    const u8* arrObj = nullptr;
    if (readU32(globalMgr + 0x14u) > 0x70u) {
        arrObj = readPtr(readPtr(globalMgr + 0x1cu) + 0x1c0u);
    }

    const s32 modeIdx = callS32(readGuestU32(readU32(self + 0x08u) + 0x1cu), self);
    const u8* const base = readPtr(arrObj);
    u8* progObj = nullptr;
    if (modeIdx < 1) {
        progObj = readPtr(base + 0x08u);
        callVoid(0x03a7ad10u, progObj, drawCtx, 1u);
    } else {
        progObj = readPtr(base + 0x10u);
        if (static_cast<u32>(modeIdx - 1) < readU32(base + 0x0cu)) {
            progObj = progObj + static_cast<u32>(modeIdx) * 0xacu - 0xacu;
        }
        callVoid(0x03a7ad10u, progObj, drawCtx, 1u);
    }

    const u8* const blockTable = readPtr(progObj + 0x3cu);
    const u32 blockData = readU32(uboDesc + 0x04u);
    const u32 blockSize = readU32(uboDesc + 0x08u);
    if (readS32(blockTable) != -1) {
        const s32 pixelSlot = static_cast<s32>(readS8(blockTable + 0x01u));
        if (pixelSlot != -1) {
            callVoid(kCafeOsGx2SetPixelUniformBlockAddr, pixelSlot, blockSize, blockData);
        }
        const s32 vertexSlot = static_cast<s32>(readS8(blockTable + 0x00u));
        if (vertexSlot != -1) {
            callVoid(kCafeOsGx2SetVertexUniformBlockAddr, vertexSlot, blockSize, blockData);
        }
        const s32 geomSlot = static_cast<s32>(readS8(blockTable + 0x02u));
        if (geomSlot != -1) {
            callVoid(kCafeOsGx2SetGeometryUniformBlockAddr, geomSlot, blockSize, blockData);
        }
    }
    callVoid(0x03a84740u, readGuestPtr(0x1047ec50u) + globalMgrOff, drawCtx);
}

[[maybe_unused]] inline void applyArchiveFloatParam(const u8* resEntry, u8* archiveObj, u32 keyAddr,
                                                    u8* dstPtr) {
    u8* found = callPtr(0x03c49d3cu, readPtr(resEntry + 0x0cu), guestPtr(keyAddr));
    if (found == nullptr) {
        found = callPtr(0x03c47680u, archiveObj, guestPtr(keyAddr));
    }
    if (found != nullptr && readU16(found + 0x08u) != 0u) {
        writeU32(dstPtr, readU32(found + readU32(found + 0x04u)));
    }
}

[[maybe_unused]] inline void clearShaderFlagBit(u8* obj) {
    writeU8(obj + 0x33u, readU8(obj + 0x33u) & 0xdfu);
}

[[maybe_unused]] inline u32 setOptionalTextureSlot(u8* archiveObj, u8* resEntry, u32 keyAddr,
                                                   u8* outPtr) {
    u8* const nameStr = callPtr(0x03c475fcu, archiveObj, guestPtr(keyAddr));
    if (nameStr != nullptr && readU8(nameStr) != 0u) {
        u8* const tex = callPtr(0x03a2f84cu, resEntry, nameStr, 1u);
        writePtr(outPtr, tex);
        if (tex != nullptr) {
            clearShaderFlagBit(tex);
        }
    }
    return 0u;
}

} // namespace

namespace sead {

u8* constructAglParamGroup03a66bc0(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x8cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03ad4ed0u, self);
    writeU32(self + 0x18u, 0x10361398u);

    initAglBoolParam(self, self + 0x1cu, 0x10361428u, 0x10361430u, 0u);
    initAglBoolParam(self, self + 0x2cu, 0x103614a8u, 0x1036147cu, 0u);
    initAglFloatParam(self, self + 0x3cu, 0x103614c4u, 0x103614d4u, readGuestF32(0x10360f10u));
    initAglBoolParam(self, self + 0x4cu, 0x10361494u, 0x10361438u, 1u);
    initAglBoolParam(self, self + 0x5cu, 0x10361460u, 0x103614f0u, 1u);
    initAglBoolParam(self, self + 0x6cu, 0x10361524u, 0x10361540u, 1u);
    initAglBoolParam(self, self + 0x7cu, 0x10361564u, 0x1036157cu, 1u);
    return self;
}

u8* constructAglShaderProg03a93c04(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x338u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03a92040u, self);
    callVoid(0x03ace508u, self + 0x1cu);
    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    initSafeString(nameStr.ptr()->data(), 0x103641b0u);
    callVoid(0x03ad3140u, self + 0x58u, nameStr.ptr()->data(), 0u);

    writeU32(self + 0x18u, 0x103641fcu);
    writeU32(self + 0x78u, 0x10364294u);
    writeU32(self + 0x1cu, 0x10364254u);
    writeU32(self + 0x1e4u, 0u);
    initListHeaderZero(self + 0x1e8u);
    initPairZero(self + 0x1f4u);
    writeF32(self + 0x1fcu, readGuestF32(0x10364198u));
    callVoid(0x030bb49cu, self + 0x200u);
    callVoid(0x03a94f5cu, self + 0x23cu);
    writeU32(self + 0x318u, 2u);
    initPairZero(self + 0x31cu);
    initListHeaderZero(self + 0x324u);
    writeU32(self + 0x334u, 0u);
    writeU32(self + 0x330u, 0u);
    return self;
}

u8* constructAglEnvNode03a84c80(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x69cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03a82f34u, self);
    callVoid(0x03a7e38cu, self + 0x17cu);
    initListHeaderZero(self + 0x21cu);
    initListHeaderZero(self + 0x228u);
    writeU32(self + 0x234u, 0u);
    callVoid(0x03a7e38cu, self + 0x238u);
    writeU32(self + 0x2d8u, 0u);
    initListHeaderZero(self + 0x2dcu);
    callVoid(0x03a7e38cu, self + 0x2e8u);
    writeU32(self + 0x394u, 0xffffffffu);
    writeU32(self + 0x390u, 0xffffffffu);
    writeU32(self + 0x38cu, 0xffffffffu);
    writeU32(self + 0x388u, 0xffffffffu);
    callVoid(0x03a75964u, self + 0x398u);
    callVoid(0x03a7732cu, self + 0x3d8u);
    callVoid(0x03a777d8u, self + 0x530u);
    writeU8(self + 0x698u, 0u);

    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    initSafeString(nameStr.ptr()->data(), 0x10362b70u);
    callVoid(0x03a7fc84u, self + 0x17cu, nameStr.ptr()->data());
    return self;
}

u8* constructAglBufferDesc03a792e8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xacu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0xa8u, 0x10362790u);
    writeU8(self + 0x04u, 0u);
    writeU16(self + 0x06u, 0u);
    callVoid(0x03a74684u, self + 0x08u);
    initPairZero(self + 0x28u);
    initPairZero(self + 0x30u);
    initPairZero(self + 0x38u);
    initPairZero(self + 0x40u);
    initPairZero(self + 0x48u);
    initPairZero(self + 0x50u);
    callVoid(0x03b4cbc4u, self + 0x58u);
    writeU32(self + 0x68u, 0x10362698u);
    callVoid(0x03b4cbc4u, self + 0x6cu);
    writeU32(self + 0x7cu, 0x103626c0u);
    callVoid(0x03b4cbc4u, self + 0x80u);
    writeU32(self + 0x90u, 0x103626e8u);
    callVoid(0x03b4cbc4u, self + 0x94u);
    writeU32(self + 0xa4u, 0x10362710u);
    return self;
}

u32 mapTextureFormat03a4382c(u8* outFmt, u32 formatCode, u32 subFormat) {
    if (formatCode > 0x10u) {
        if (formatCode < 0x22u) {
            if (formatCode == 0x11u) {
                writeU32(outFmt, 7u);
                return 1u;
            }
            if (formatCode == 0x1du) {
                writeU32(outFmt, 9u);
                return 1u;
            }
            if (formatCode == 0x21u) {
                writeU32(outFmt, 0x14u);
                return 1u;
            }
            return 0u;
        }
        if (formatCode == 0x22u) {
            writeU32(outFmt, 0x18u);
            return 1u;
        }
        if (formatCode < 0x2fu) {
            return 0u;
        }
        if (formatCode < 0x35u) {
            writeU32(outFmt, static_cast<u32>(readGuestU8(0x1035df5du + formatCode)));
            return 1u;
        }
        if (formatCode == 0x35u) {
            writeU32(outFmt, subFormat == 0u ? 0x0fu : 0x10u);
            return 1u;
        }
        if (formatCode == 0x37u) {
            writeU32(outFmt, 0x11u);
            return 1u;
        }
        return 0u;
    }
    if (formatCode == 1u) {
        writeU32(outFmt, subFormat);
        return 1u;
    }
    if (formatCode == 10u) {
        writeU32(outFmt, 3u);
        return 1u;
    }
    if (formatCode == 0x0eu) {
        writeU32(outFmt, 5u);
        return 1u;
    }
    if (formatCode == 0x10u) {
        writeU32(outFmt, 8u);
        return 1u;
    }
    return 0u;
}

void assignRenderTargetSlot03a13f24(u8* self, u32 slotIdx) {
    const u8* const globalMgr = readGuestPtr(0x1047ec78u);
    const u8* entries = readPtr(globalMgr + 0x1cu);
    if (slotIdx < readU32(globalMgr + 0x18u)) {
        entries = entries + slotIdx * 4u;
    }
    const u8* const entry = readPtr(entries);
    u8* targetPtr = nullptr;
    if (((readU32(entry + 0x7e8u) >> 10u) & 1u) != 0u) {
        targetPtr = guestPtr(readU32(entries) + 0x56cu);
    }
    if (targetPtr == nullptr) {
        return;
    }

    u8* obj = callPtr(0x030a0964u, self);
    if (readGuestU32(0x104863b0u) == 0u) {
        writeGuestU32(0x104863b0u, 1u);
        writeGuestU32(0x10490d48u, 0x10357ea4u);
    }
    if (obj == nullptr || callU32(readGuestU32(readU32(obj) + 0x14u), obj) == 0u) {
        obj = nullptr;
    }
    if (slotIdx == 1u) {
        if (((readU32(self + 0x314u) >> 12u) & 1u) == 1u) {
            writeU32(obj + 0x36cu, 0u);
        } else {
            writePtr(obj + 0x36cu, targetPtr);
        }
        return;
    }
    if (((readU32(self + 0x314u) >> 11u) & 1u) == 1u) {
        writeU32(obj + 0x368u, 0u);
    } else {
        writePtr(obj + 0x368u, targetPtr);
    }
}

void allocAglNameEntry03a79d84(u8* outEntryPtr, u32 nameArg, s32 capCount, u32 heap) {
    u8* const entry = callPtr(0x0308e5a0u, 0x38u, heap, 4u);
    if (entry != nullptr) {
        callVoid(0x04211384u, entry, 0x38u);
        writeU32(entry + 0x04u, 0x10263910u);
        writeU32(entry + 0x00u, 0x10263a00u);
        callVoid(0x03a79c10u, entry + 0x08u);
        writeU32(entry + 0x28u, 0u);
        writeU32(entry + 0x2cu, 0u);
    }
    writePtr(outEntryPtr, entry);
    writeU32(entry + 0x20u, 0u);
    callVoid(0x030b0cb8u, entry, nameArg);
    writePtr(entry + 0x08u, outEntryPtr);
    writeU32(entry + 0x24u, 4u);
    writeU32(entry + 0x30u, 0u);
    writeU32(entry + 0x34u, 0u);

    u8* const inner = readPtr(outEntryPtr);
    callVoid(readGuestU32(readU32(inner + 0x04u) + 0x1cu), inner);
    writeU32(outEntryPtr + 0x20u, readU32(inner));
    writeU32(readPtr(outEntryPtr) + 0x28u, 0u);
    writeU32(readPtr(outEntryPtr) + 0x2cu, 0u);
    if (capCount > 0) {
        callVoid(0x03a79cacu, readPtr(outEntryPtr) + 0x08u, capCount, heap);
    }
}

u32 initMediaTimeRange03cbee24(u8* self, u8* mediaObj, const u8* flagPtr, const u8* fallbackSpan) {
    if (mediaObj == nullptr || flagPtr == nullptr) {
        return 0xff676984u;
    }
    const u32 trackId = readU32(self + 0x20u);
    const u64 dur = callU64(0x03caab68u, mediaObj, trackId);
    writeU64(self + 0x08u, dur);

    if (readU8(flagPtr) != 0u) {
        const u64 curStart = readU64(self + 0x00u);
        if (curStart == 0ull || curStart == 0xffffffffffffffffull) {
            writeU64(self + 0x00u, callU64(0x03caacfcu, mediaObj, trackId));
        }
    }

    u64 startTime = readU64(self + 0x00u);
    if ((startTime == 0ull || startTime == 0xffffffffffffffffull) && fallbackSpan != nullptr) {
        const u64 base = readU64(fallbackSpan + 0x00u);
        if (base != 0xffffffffffffffffull) {
            startTime = base + readU64(fallbackSpan + 0x08u);
            writeU64(self + 0x00u, startTime);
        }
    }

    if (readU64(self + 0x08u) == 0ull) {
        startTime = readU64(self + 0x00u);
        writeU64(self + 0x10u, 0xffffffffffffffffull);
        writeU64(self + 0x18u, 0xffffffffffffffffull);
    } else {
        writeU64(self + 0x10u, startTime);
        writeU64(self + 0x18u, startTime);
        callVoid(0x03caae88u, mediaObj, trackId, self + 0x10u, self + 0x18u);
        startTime = readU64(self + 0x00u);
    }

    if (startTime == 0xffffffffffffffffull) {
        return 0x1e8486u;
    }
    return 0u;
}

s32 readMediaTrackHeader03cbcd70(u8* self, u8* stream) {
    if (stream == nullptr) {
        return -1;
    }
    s32 rc = callS32(0x03cb5c84u, self, stream);
    if (rc != 0) {
        return rc;
    }
    if (readU8(self + 0x10u) == 0u) {
        rc = callS32(0x03cbcad8u, self, self + 0x38u, 4u, stream);
        if (rc != 0) {
            return rc;
        }
        const u32 flags = readU32(self + 0x34u);
        if ((flags & 1u) != 0u) {
            rc = callS32(0x03cbcc18u, self, self + 0x50u, 8u, stream);
            if (rc != 0) {
                return rc;
            }
        }
        if ((flags & 2u) != 0u) {
            rc = callS32(0x03cbcad8u, self, self + 0x3cu, 4u, stream);
            if (rc != 0) {
                return rc;
            }
        }
        if ((flags & 8u) != 0u) {
            rc = callS32(0x03cbcad8u, self, self + 0x40u, 4u, stream);
            if (rc != 0) {
                return rc;
            }
        }
        if ((flags & 0x10u) != 0u) {
            rc = callS32(0x03cbcad8u, self, self + 0x44u, 4u, stream);
            if (rc != 0) {
                return rc;
            }
        }
        if ((flags & 0x20u) != 0u) {
            rc = callS32(0x03cbcad8u, self, self + 0x48u, 4u, stream);
            if (rc != 0) {
                return rc;
            }
        }
        writeU8(self + 0x10u, 1u);
        const s64 seekRes =
            callS64(0x03cbc888u, stream, readS32(self + 0x14u) + readS32(self + 0x08u), 1u);
        if (static_cast<s32>(seekRes) == -1) {
            callS64(0x03cbc888u, stream, 0u, 3u);
        }
    }
    return 0;
}

u8* constructAudioSystem03c17df0(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x3cb0u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x103db948u);
    callVoid(0x04218024u, self + 0x04u, self);
    callVoid(0x042181c8u, self + 0x6d8u);
    writeU32(self + 0x920u, 0u);
    writeU32(self + 0x924u, 0u);
    writeU8(self + 0x954u, 1u);
    callVoid(kCafeOsInitMutexAddr, self + 0x928u);
    initSubSelfLinkedList(self + 0x958u);
    initSubSelfLinkedList(self + 0x964u);
    writeU8(self + 0x97eu, 0u);
    writeU32(self + 0x3c98u, 0u);
    writeU32(self + 0x988u, 0u);
    writeU32(self + 0x3c9cu, 0xffffffffu);
    writeU8(self + 0x97du, 0u);
    writeU32(self + 0x98cu, 0u);
    writeU32(self + 0x994u, 0u);
    writeU32(self + 0x980u, 0u);
    writeU32(self + 0x990u, 0u);
    writeU8(self + 0x97cu, 0u);
    initSubSelfLinkedList(self + 0x3ca0u);
    return self;
}

s32 getMediaTrackBitrate03ca3b4c(const u8* self) {
    const u8 tag = readU8(self + 0x940u);
    s32 rateKbps = 0;
    if (tag == 'B' || tag == 'M' || tag == 'X') {
        if (readU8(self + 0x942u) == 0x0bu) {
            if (((readU8(self + 0x941u) >> 4u) & 1u) == 0u) {
                return 500000;
            }
            return 350000;
        }
    } else {
        const u32 code = static_cast<u32>(readU8(self + 0x942u));
        if (code < 0x28u) {
            if (code > 10u) {
                if (code < 0x0eu) {
                    return static_cast<s32>(readGuestU16(0x103e4caau + code * 2u)) * 1000;
                }
                if (code > 0x13u) {
                    if (code < 0x17u) {
                        return static_cast<s32>(readGuestU16(0x103e4ca0u + code * 2u)) * 1000;
                    }
                    if (code > 0x1du && code < 0x21u) {
                        return static_cast<s32>(readGuestU16(0x103e4c94u + code * 2u)) * 1000;
                    }
                }
            }
            rateKbps = 0xaf;
        } else {
            if (code < 0x2bu) {
                return static_cast<s32>(readGuestU16(0x103e4c88u + code * 2u)) * 1000;
            }
            if (code == 0x32u) {
                return 135000000;
            }
            if (code == 0x33u) {
                return 240000000;
            }
            rateKbps = 0xaf;
        }
    }
    return rateKbps * 1000;
}

u32 queryMediaStreamFlags03ca2548(const u8* self, u8* outFlagA, u8* outFlagB, u8* outFlagC) {
    if (outFlagA == nullptr || outFlagB == nullptr || outFlagC == nullptr) {
        return 0xff676984u;
    }

    u8 availA = 0u;
    if (readU8(self + 0x418u) != 0u) {
        availA = readU8(readPtr(self + 0x420u));
    }
    u8 availB = 0u;
    if (readU8(self + 0x419u) != 0u) {
        availB = readU8(readPtr(self + 0x424u));
    }
    u8 availC = 0u;
    if (readU8(self + 0x41au) != 0u) {
        availC = readU8(readPtr(self + 0x428u));
    }

    u8 midA = availA != 0u ? readU8(self + 0x42cu) : 0u;
    u8 midB = availB != 0u ? readU8(self + 0x42du) : 0u;
    u8 midC = availC != 0u ? readU8(self + 0x42eu) : 0u;

    u8 resA = midA != 0u ? readU8(self + 0x42fu) : 0u;
    u8 resB = midB != 0u ? readU8(self + 0x430u) : 0u;
    u8 resC = midC != 0u ? readU8(self + 0x431u) : 0u;

    const s32 mode = readS32(self + 0x414u);
    if (mode >= 0) {
        if (resB != 0u) {
            resB = (mode == 2) ? 1u : 0u;
        }
        if (resA != 0u) {
            resA = (mode == 1) ? 1u : 0u;
        }
        if (resC != 0u) {
            resC = (mode == 3) ? 1u : 0u;
        }
    }

    writeU8(outFlagA, resA);
    writeU8(outFlagB, resB);
    writeU8(outFlagC, resC);
    return 0u;
}

s32 roundUpPoolAllocSize04081468(s32 size) {
    struct SizeBucket {
        s32 limit;
        s32 rounded;
    };
    static constexpr std::array<SizeBucket, 15> kBuckets{{
        {0x11, 0x10},
        {0x21, 0x20},
        {0x31, 0x30},
        {0x41, 0x40},
        {0x61, 0x60},
        {0x81, 0x80},
        {0xa1, 0xa0},
        {0xc1, 0xc0},
        {0x101, 0x100},
        {0x141, 0x140},
        {0x201, 0x200},
        {0x281, 0x280},
        {0x401, 0x400},
        {0x801, 0x800},
        {0x1001, 0x1000},
    }};
    for (const auto& bucket : kBuckets) {
        if (size < bucket.limit) {
            return bucket.rounded;
        }
    }
    return size < 0x2000 ? 0x2000 : size;
}

void dispatchTaskItem0407d174(u8* taskItem) {
    u8* const dispatcher = readPtr(taskItem + 0x08u);
    if (dispatcher == nullptr) {
        return;
    }
    if (readU32(dispatcher + 0x8cu) != 0u) {
        botw::GuestLocal<std::array<u8, 8>> queuedMsg{};
        u8* const msg = queuedMsg.ptr()->data();
        writeU8(msg + 0x00u, 0x17u);
        writePtr(msg + 0x04u, taskItem);
        callVoid(0x0408a6c8u, dispatcher, msg);
        return;
    }

    writeU32(dispatcher + 0x8cu, 1u);
    botw::GuestLocal<std::array<u8, 4>> itemRef{};
    writePtr(itemRef.ptr()->data(), taskItem);
    u8* const subTarget = readPtr(dispatcher + 0x08u);
    callVoid(readGuestU32(readU32(subTarget) + 0x74u), subTarget, itemRef.ptr()->data(), 1u,
             dispatcher, 7u);

    if (readU32(taskItem + 0x10u) != 0u) {
        callVoid(0x04085b20u, itemRef.ptr()->data(), 1u, dispatcher);
    }

    const u32 status = callU32(0x0406f87cu, taskItem);
    if ((status >> 24u) == 0u) {
        if (readU8(dispatcher + 0xd2u) != 0u && readU8(taskItem + 0xe8u) != 5u) {
            callVoid(0x0406f650u, taskItem);
        }
        callVoid(0x040a21ccu, dispatcher, taskItem);
    }

    const s32 nextDepth = readS32(dispatcher + 0x8cu) - 1;
    writeS32(dispatcher + 0x8cu, nextDepth);
    if (nextDepth == 0 && readU8(dispatcher + 0x94u) == 0u) {
        if (readU32(dispatcher + 0x84u) != 0u) {
            callVoid(0x0408a6d0u, dispatcher);
        }
        if (readS32(dispatcher + 0x9cu) == 1 && readU32(dispatcher + 0x88u) != 0u) {
            callVoid(0x0408a6e4u, dispatcher);
        }
    }
}

} // namespace sead

BOTW_EXPORT(0x03a66bc0, &sead::constructAglParamGroup03a66bc0);
BOTW_EXPORT(0x03a93c04, &sead::constructAglShaderProg03a93c04);
BOTW_EXPORT(0x03a84c80, &sead::constructAglEnvNode03a84c80);
BOTW_EXPORT(0x03a792e8, &sead::constructAglBufferDesc03a792e8);
BOTW_EXPORT(0x03a4382c, &sead::mapTextureFormat03a4382c);
BOTW_EXPORT(0x03a13f24, &sead::assignRenderTargetSlot03a13f24);
BOTW_EXPORT(0x03a79d84, &sead::allocAglNameEntry03a79d84);
BOTW_EXPORT(0x03cbee24, &sead::initMediaTimeRange03cbee24);
BOTW_EXPORT(0x03cbcd70, &sead::readMediaTrackHeader03cbcd70);
BOTW_EXPORT(0x03c17df0, &sead::constructAudioSystem03c17df0);
BOTW_EXPORT(0x03ca3b4c, &sead::getMediaTrackBitrate03ca3b4c);
BOTW_EXPORT(0x03ca2548, &sead::queryMediaStreamFlags03ca2548);
BOTW_EXPORT(0x04081468, &sead::roundUpPoolAllocSize04081468);
BOTW_EXPORT(0x0407d174, &sead::dispatchTaskItem0407d174);
