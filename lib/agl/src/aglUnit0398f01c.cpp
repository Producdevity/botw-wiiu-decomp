// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace agl {

#if BOTW_GUEST_LAYOUT
namespace detail_0398f01c {

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kOperatorNew = 0x0308e578u;
constexpr u32 kHeapAlloc = 0x0308e5a0u;
constexpr u32 kHeapAllocAligned = 0x0308e5b4u;
constexpr u32 kGetHeap = 0x030aa1acu;
constexpr u32 kGlobalHeapMgr = 0x1046c8b0u;
constexpr u32 kOsBlockMove = 0x04004fd0u;

constexpr u32 kParameterBaseCtor = 0x03acfe58u;
constexpr u32 kParameterBaseInitListNode = 0x03acfdfcu;
constexpr u32 kParameterS32Vtable = 0x10349590u;
constexpr u32 kParameterF32Vtable = 0x10349620u;
constexpr u32 kParameterBoolVtable = 0x10349500u;
constexpr u32 kParameterColor4fVtable = 0x10349740u;
constexpr u32 kParameterVec3fVtable = 0x103496b0u;

constexpr u32 kGlobalShaderCtx = 0x1047d988u;
constexpr u32 kGlobalResourceMgr = 0x1047ed30u;
constexpr u32 kGlobalDrawMgr = 0x1047dc04u;
constexpr u32 kTypeInfoGuard = 0x10486344u;
constexpr u32 kTypeInfoNamePtr = 0x10486b2cu;
constexpr u32 kTypeInfoNameStr = 0x1034a264u;

constexpr u32 kZeroFloatAddr = 0x1027b338u;
constexpr u32 kOneFloatAddr = 0x1027b334u;

inline u32 toGuestAddr(const void* ptr) { return botw::host_to_guest(ptr); }

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline u32 readGuestU16(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u16>>(addr));
}

inline s32 readGuestS16(u32 addr) {
    return static_cast<s32>(*botw::guest_to_host<botw::be<s16>>(addr));
}

inline u32 readGuestU8(u32 addr) { return static_cast<u32>(*botw::guest_to_host<u8>(addr)); }

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline f64 readGuestF64(u32 addr) {
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
}

inline void writeGuestU32(u32 addr, u32 val) { *botw::guest_to_host<botw::be<u32>>(addr) = val; }

inline void writeGuestU16(u32 addr, u16 val) { *botw::guest_to_host<botw::be<u16>>(addr) = val; }

inline void writeGuestU8(u32 addr, u8 val) { *botw::guest_to_host<u8>(addr) = val; }

inline u32 resolveRelAddr(u32 fieldAddr) {
    const u32 rel = readGuestU32(fieldAddr);
    return (rel != 0u) ? (fieldAddr + rel) : 0u;
}

inline u32 resolveHeap(u32 heapAddr) {
    return (heapAddr != 0u) ? heapAddr
                            : botw::abi::call<u32>(kGetHeap, readGuestU32(kGlobalHeapMgr));
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename... Args>
inline u32 vcallU32(u32 objAddr, u32 vtblOff, u32 slotOff, Args&&... args) {
    const u32 vtbl = readGuestU32(objAddr + vtblOff);
    return botw::abi::call<u32>(readGuestU32(vtbl + slotOff), std::forward<Args>(args)...);
}

template <typename... Args>
inline void vcallVoid(u32 objAddr, u32 vtblOff, u32 slotOff, Args&&... args) {
    const u32 vtbl = readGuestU32(objAddr + vtblOff);
    botw::abi::call<void>(readGuestU32(vtbl + slotOff), std::forward<Args>(args)...);
}

inline void writeSafeString(u8* buf, u32 cstrAddr) {
    const u32 base = toGuestAddr(buf);
    writeGuestU32(base, cstrAddr);
    writeGuestU32(base + 4u, kSafeStringVtable);
}

inline void initParameterBase(u32 paramAddr, u32 vtblAddr, u32 nameAddr, u32 labelAddr,
                              u32 metaAddr, u32 ownerAddr, bool initColorDefault) {
    callVoid(kParameterBaseCtor, paramAddr);
    writeGuestU32(paramAddr + 8u, vtblAddr);
    if (initColorDefault) {
        u32 valueAddr = paramAddr + 0x0cu;
        if (valueAddr == 0u) {
            valueAddr = callU32(kOperatorNew, 0x10u);
        }
        if (valueAddr != 0u) {
            const u32 zeroBits = readGuestU32(kZeroFloatAddr);
            const u32 oneBits = readGuestU32(kOneFloatAddr);
            writeGuestU32(valueAddr + 0u, zeroBits);
            writeGuestU32(valueAddr + 4u, zeroBits);
            writeGuestU32(valueAddr + 8u, zeroBits);
            writeGuestU32(valueAddr + 12u, oneBits);
        }
    }
    botw::GuestLocal<std::array<u8, 8>> nameStr;
    botw::GuestLocal<std::array<u8, 8>> labelStr;
    botw::GuestLocal<std::array<u8, 8>> metaStr;
    writeSafeString(nameStr.ptr()->data(), nameAddr);
    writeSafeString(labelStr.ptr()->data(), labelAddr);
    writeSafeString(metaStr.ptr()->data(), metaAddr);
    callVoid(kParameterBaseInitListNode, paramAddr, nameStr.ptr()->data(), labelStr.ptr()->data(),
             metaStr.ptr()->data(), ownerAddr);
}

inline u32 allocParameterSlot(u32 selfAddr, u32 offset, u32 size) {
    u32 paramAddr = selfAddr + offset;
    if (paramAddr == 0u) {
        paramAddr = callU32(kOperatorNew, size);
    }
    return paramAddr;
}

inline u32 u32ToF32ViaBias(u32 rawValue, f64 bias) {
    const f64 biased = std::bit_cast<f64>((u64{0x43300000u} << 32) | static_cast<u64>(rawValue));
    return std::bit_cast<u32>(static_cast<f32>(biased - bias));
}

inline u32 lookupEnvEntry(u32 envMgr, u32 index) {
    const u32 count = readGuestU32(envMgr + 0x190u);
    const u32 base = readGuestU32(envMgr + 0x194u);
    return (index < count) ? (base + index * 0x7a0u) : base;
}

inline u32 resolveSubEnvSlot(u32 envEntry, s32 slotIndex) {
    if (slotIndex == -1) {
        return 0xffffffffu;
    }
    if (slotIndex == 0) {
        return readGuestU8(envEntry + 0x2f9u);
    }
    const u32 subIdx = static_cast<u32>(slotIndex - 1);
    const u32 subCount = readGuestU32(envEntry + 0x638u);
    const u32 subObj =
        (subIdx < subCount) ? readGuestU32(readGuestU32(envEntry + 0x640u) + subIdx * 4u) : 0u;
    return readGuestU8(subObj + 0x2f9u);
}

inline void filterModelSection(u32 selfAddr, u32 resModelAddr, u32 countOff, u32 tableOff,
                               u32 entryBias, u32 elemOff, u32 dstArrayOff, u32 str0Addr,
                               u32 str1Addr, u32 str2Addr, u32 str3Addr) {
    for (s32 i = 0; i < static_cast<s32>(readGuestU16(resModelAddr + countOff)); ++i) {
        const u32 tableBase = resolveRelAddr(resModelAddr + tableOff);
        const u32 entryAddr = tableBase + entryBias + static_cast<u32>(i) * 0x10u;
        const u32 elemAddr = resolveRelAddr(entryAddr + elemOff);
        const u32 nameFieldAddr = elemAddr + 4u;

        bool isHigh = true;
        vcallVoid(str2Addr, 4u, 0x1cu, str2Addr);
        if (callU32(0x0398fb20u, readGuestU32(str2Addr), resolveRelAddr(nameFieldAddr)) == 0u) {
            vcallVoid(str3Addr, 4u, 0x1cu, str3Addr);
            if (callU32(0x0398fb20u, readGuestU32(str3Addr), resolveRelAddr(nameFieldAddr)) == 0u) {
                isHigh = false;
            }
        }

        vcallVoid(str0Addr, 4u, 0x1cu, str0Addr);
        bool matched =
            callU32(0x0398fb20u, readGuestU32(str0Addr), resolveRelAddr(nameFieldAddr)) != 0u;
        if (!matched) {
            vcallVoid(str1Addr, 4u, 0x1cu, str1Addr);
            matched =
                callU32(0x0398fb20u, readGuestU32(str1Addr), resolveRelAddr(nameFieldAddr)) != 0u;
        }

        if (matched || isHigh) {
            const u32 flagIdx = readGuestU32(selfAddr + 0x2b0u);
            writeGuestU32(selfAddr + 0x2b0u, flagIdx + 1u);
            const u32 flagSlot = selfAddr + 0x230u + ((flagIdx < 0x80u) ? flagIdx : 0u);
            writeGuestU8(flagSlot, isHigh ? 1u : 0u);

            const s32 count = static_cast<s32>(readGuestU32(selfAddr + dstArrayOff));
            const s32 cap = static_cast<s32>(readGuestU32(selfAddr + dstArrayOff + 4u));
            if (count < cap) {
                const u32 buf = readGuestU32(selfAddr + dstArrayOff + 8u);
                writeGuestU32(buf + static_cast<u32>(count) * 4u, elemAddr);
                writeGuestU32(selfAddr + dstArrayOff, static_cast<u32>(count + 1));
            }
        }
    }
}

} // namespace detail_0398f01c
#endif

u8* constructMaterialParamObj(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0398f01c;

    u32 selfAddr = toGuestAddr(self);
    if (selfAddr == 0u) {
        selfAddr = callU32(kOperatorNew, 0x2f8u);
        if (selfAddr == 0u) {
            return nullptr;
        }
    }

    callVoid(0x039a4430u, selfAddr);
    writeGuestU32(selfAddr + 0x18u, 0x1034999cu);
    writeGuestU32(selfAddr + 0x1cu, 0x10349a84u);

    u32 listNodeAddr = selfAddr + 0x1b4u;
    if (listNodeAddr == 0u) {
        listNodeAddr = callU32(kOperatorNew, 0x0cu);
    }
    if (listNodeAddr != 0u) {
        writeGuestU32(listNodeAddr + 4u, listNodeAddr);
        writeGuestU32(listNodeAddr + 8u, 0u);
        writeGuestU32(listNodeAddr + 0u, listNodeAddr);
    }
    writeGuestU32(selfAddr + 0x1c0u, 0xffffffffu);

    if (const u32 param = allocParameterSlot(selfAddr, 0x1c4u, 0x10u); param != 0u) {
        initParameterBase(param, kParameterS32Vtable, 0x10349d2cu, 0x10349d34u, 0x10349429u,
                          selfAddr, false);
        writeGuestU32(param + 0x0cu, 0u);
    }

    const u32 defaultScalarBits = readGuestU32(0x10349860u);
    if (const u32 param = allocParameterSlot(selfAddr, 0x1d4u, 0x10u); param != 0u) {
        initParameterBase(param, kParameterF32Vtable, 0x10349d48u, 0x10349d54u, 0x10349d6cu,
                          selfAddr, false);
        writeGuestU32(param + 0x0cu, defaultScalarBits);
    }

    if (const u32 param = allocParameterSlot(selfAddr, 0x1e4u, 0x10u); param != 0u) {
        initParameterBase(param, kParameterBoolVtable, 0x10349d78u, 0x10349d84u, 0x10349428u,
                          selfAddr, false);
        writeGuestU8(param + 0x0cu, 1u);
    }

    if (const u32 param = allocParameterSlot(selfAddr, 0x1f4u, 0x10u); param != 0u) {
        initParameterBase(param, kParameterBoolVtable, 0x10349da0u, 0x10349dacu, 0x10349428u,
                          selfAddr, false);
        writeGuestU8(param + 0x0cu, 0u);
    }

    if (const u32 param = allocParameterSlot(selfAddr, 0x204u, 0x1cu); param != 0u) {
        initParameterBase(param, kParameterColor4fVtable, 0x10349dccu, 0x10349dd4u, 0x1034942cu,
                          selfAddr, true);
        for (u32 i = 0u; i < 4u; ++i) {
            writeGuestU32(param + 0x0cu + i * 4u, readGuestU32(0x1054a51cu + i * 4u));
        }
    }

    const u32 splatColorBits = readGuestU32(0x10349880u);
    if (const u32 param = allocParameterSlot(selfAddr, 0x220u, 0x1cu); param != 0u) {
        initParameterBase(param, kParameterColor4fVtable, 0x10349df0u, 0x10349dfcu, 0x1034942cu,
                          selfAddr, true);
        for (u32 i = 0u; i < 4u; ++i) {
            writeGuestU32(param + 0x0cu + i * 4u, splatColorBits);
        }
    }

    if (const u32 param = allocParameterSlot(selfAddr, 0x23cu, 0x1cu); param != 0u) {
        initParameterBase(param, kParameterColor4fVtable, 0x10349e18u, 0x10349e28u, 0x1034942cu,
                          selfAddr, true);
        for (u32 i = 0u; i < 4u; ++i) {
            writeGuestU32(param + 0x0cu + i * 4u, readGuestU32(0x1054a4fcu + i * 4u));
        }
    }

    if (const u32 param = allocParameterSlot(selfAddr, 0x258u, 0x10u); param != 0u) {
        initParameterBase(param, kParameterF32Vtable, 0x10349e44u, 0x10349e4cu, 0x1034942au,
                          selfAddr, false);
        writeGuestU32(param + 0x0cu, readGuestU32(0x10349884u));
    }

    if (const u32 param = allocParameterSlot(selfAddr, 0x268u, 0x10u); param != 0u) {
        initParameterBase(param, kParameterF32Vtable, 0x10349e54u, 0x10349e64u, 0x1034942au,
                          selfAddr, false);
        writeGuestU32(param + 0x0cu, defaultScalarBits);
    }

    if (const u32 param = allocParameterSlot(selfAddr, 0x278u, 0x10u); param != 0u) {
        initParameterBase(param, kParameterF32Vtable, 0x10349e7cu, 0x10349e84u, 0x1034942au,
                          selfAddr, false);
        writeGuestU32(param + 0x0cu, readGuestU32(0x10349888u));
    }

    if (const u32 param = allocParameterSlot(selfAddr, 0x288u, 0x10u); param != 0u) {
        initParameterBase(param, kParameterF32Vtable, 0x10349e98u, 0x10349ea0u, 0x1034942au,
                          selfAddr, false);
        writeGuestU32(param + 0x0cu, readGuestU32(0x1034988cu));
    }

    if (const u32 param = allocParameterSlot(selfAddr, 0x298u, 0x10u); param != 0u) {
        initParameterBase(param, kParameterF32Vtable, 0x10349eb4u, 0x10349ebcu, 0x1034942au,
                          selfAddr, false);
        writeGuestU32(param + 0x0cu, readGuestU32(0x10349890u));
    }

    if (const u32 param = allocParameterSlot(selfAddr, 0x2a8u, 0x10u); param != 0u) {
        initParameterBase(param, kParameterF32Vtable, 0x10349edcu, 0x10349ee4u, 0x1034942au,
                          selfAddr, false);
        writeGuestU32(param + 0x0cu, readGuestU32(0x10349894u));
    }

    if (const u32 param = allocParameterSlot(selfAddr, 0x2b8u, 0x10u); param != 0u) {
        initParameterBase(param, kParameterF32Vtable, 0x10349f04u, 0x10349f10u, 0x1034942au,
                          selfAddr, false);
        writeGuestU32(param + 0x0cu, readGuestU32(0x10349898u));
    }

    if (const u32 param = allocParameterSlot(selfAddr, 0x2c8u, 0x18u); param != 0u) {
        initParameterBase(param, kParameterVec3fVtable, 0x10349f28u, 0x10349f30u, 0x1034942bu,
                          selfAddr, false);
        for (u32 i = 0u; i < 3u; ++i) {
            writeGuestU32(param + 0x0cu + i * 4u, readGuestU32(0x10549dd0u + i * 4u));
        }
    }

    if (const u32 param = allocParameterSlot(selfAddr, 0x2e0u, 0x10u); param != 0u) {
        initParameterBase(param, kParameterBoolVtable, 0x10349f40u, 0x10349f50u, 0x10349428u,
                          selfAddr, false);
        writeGuestU8(param + 0x0cu, 0u);
    }

    writeGuestU32(selfAddr + 0x2f0u, 0u);
    writeGuestU32(selfAddr + 0x2f4u, 0u);
    writeGuestU32(selfAddr + 0x1c0u, 0x278u);
    return guestPtr(selfAddr);
#else
    return self;
#endif
}

void buildShapeBufferBindings(u8* self, u32 unusedParam, u8* configPtr, u8* scenePtr, u8* outDesc,
                              u8* heapPtr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0398f01c;
    (void)unusedParam;

    const u32 selfAddr = toGuestAddr(self);
    const u32 configAddr = toGuestAddr(configPtr);
    const u32 sceneAddr = toGuestAddr(scenePtr);
    const u32 outDescAddr = toGuestAddr(outDesc);
    const u32 heapAddr = toGuestAddr(heapPtr);

    if (static_cast<s32>(readGuestU32(configAddr)) <= 0) {
        return;
    }

    const u32 listCount = readGuestU32(selfAddr + 0x58u);
    const u32 listData = readGuestU32(selfAddr + 0x60u);
    const u32 listEnd = listData + listCount * 4u;
    if (listData == listEnd) {
        return;
    }

    s32 totalShapes = 0;
    for (u32 iter = listData; iter != listEnd; iter += 4u) {
        const u32 modelAddr = readGuestU32(iter);
        totalShapes += static_cast<s32>(readGuestU16(readGuestU32(modelAddr + 0x1cu) + 0x54u));
    }
    if (totalShapes <= 0) {
        return;
    }

    {
        const u32 allocHeap = resolveHeap(heapAddr);
        const u32 shapeArr =
            vcallU32(allocHeap, 0x0cu, 0x34u, allocHeap, static_cast<u32>(totalShapes) * 0x14u, 4u);
        if (shapeArr != 0u) {
            const s32 initCount = (totalShapes > 0) ? totalShapes : 1;
            for (s32 i = 0; i < initCount; ++i) {
                const u32 elem = shapeArr + static_cast<u32>(i) * 0x14u;
                if (elem != 0u) {
                    writeGuestU32(elem + 4u, 0u);
                    writeGuestU32(elem + 8u, 0u);
                    u32 tail = elem + 0x10u;
                    if (tail == 0u) {
                        tail = callU32(kOperatorNew, 4u);
                    }
                    if (tail != 0u) {
                        writeGuestU32(tail, 0u);
                    }
                }
            }
            writeGuestU32(selfAddr + 0x3cu, shapeArr);
            writeGuestU32(selfAddr + 0x38u, static_cast<u32>(totalShapes));
        }
    }

    botw::GuestLocal<std::array<u8, 0x40>> defaultDesc;
    const u32 defaultDescAddr = toGuestAddr(defaultDesc.ptr()->data());
    writeGuestU32(defaultDescAddr + 0x00u, 0xffffffffu);
    writeGuestU32(defaultDescAddr + 0x04u, 0xffffffffu);
    writeGuestU32(defaultDescAddr + 0x08u, 0xffffffffu);
    writeGuestU8(defaultDescAddr + 0x0cu, 1u);
    writeGuestU8(defaultDescAddr + 0x0du, 0u);
    writeGuestU8(defaultDescAddr + 0x0eu, 0u);
    writeGuestU32(defaultDescAddr + 0x10u, 0u);
    writeGuestU32(defaultDescAddr + 0x14u, 0u);
    writeGuestU32(defaultDescAddr + 0x38u, 0u);
    writeGuestU8(defaultDescAddr + 0x3cu, 0u);

    const u32 descAddr = (outDescAddr != 0u) ? outDescAddr : defaultDescAddr;
    writeGuestU32(descAddr + 0x00u, readGuestU16(selfAddr + 0x6eu));
    writeGuestU32(descAddr + 0x10u, 0u);
    writeGuestU32(descAddr + 0x14u, 0u);
    writeGuestU8(descAddr + 0x0eu, (readGuestU32(configAddr + 8u) != 0u) ? 1u : 0u);
    writeGuestU32(descAddr + 0x14u, 0u);
    writeGuestU32(descAddr + 0x10u, 0u);

    botw::GuestLocal<std::array<u8, 0x200>> matchIndices;
    const u32 matchIndicesAddr = toGuestAddr(matchIndices.ptr()->data());

    u32 listIdx = 0u;
    u32 flatIdx = 0u;
    const u32 outerEnd = readGuestU32(selfAddr + 0x60u) + readGuestU32(selfAddr + 0x58u) * 4u;
    for (u32 iter = readGuestU32(selfAddr + 0x60u); iter != outerEnd; iter += 4u, ++listIdx) {
        const u32 modelAddr = readGuestU32(iter);
        const u32 shapeCount = readGuestU16(readGuestU32(modelAddr + 0x1cu) + 0x54u);
        for (u32 s = 0u; s < shapeCount; ++s) {
            const u32 curModel = readGuestU32(iter);
            const u32 shapeRefAddr = callU32(0x0399f79cu, curModel, s);
            const u32 resShape = readGuestU32(shapeRefAddr);

            const s32 attrCount = static_cast<s32>(readGuestU16(resShape + 0x14u));
            if (attrCount > static_cast<s32>(readGuestU32(descAddr + 4u))) {
                writeGuestU32(descAddr + 4u, static_cast<u32>(attrCount));
            }
            const s32 elemCount = static_cast<s32>(readGuestU32(resShape + 0x18u));
            if (elemCount > static_cast<s32>(readGuestU32(descAddr + 8u))) {
                writeGuestU32(descAddr + 8u, static_cast<u32>(elemCount));
            }

            const u32 shapeFlags = readGuestU32(resShape + 0x0cu);
            writeGuestU32(descAddr + 0x14u, 0u);
            writeGuestU32(descAddr + 0x10u, 0u);
            writeGuestU8(descAddr + 0x0du,
                         static_cast<u8>(readGuestU8(descAddr + 0x0du) | ((shapeFlags & 1u) ^ 1u)));

            const u32 curFlat = flatIdx++;
            const u32 arrCap = readGuestU32(selfAddr + 0x38u);
            const u32 arrBase = readGuestU32(selfAddr + 0x3cu);
            const u32 slotAddr = (curFlat < arrCap) ? (arrBase + curFlat * 0x14u) : arrBase;
            writeGuestU32(slotAddr + 0u, callU32(0x0399f79cu, readGuestU32(iter), s));
            writeGuestU32(slotAddr + 0x10u, 2u);

            const u32 extraArr = readGuestU32(configAddr + 8u);
            writeGuestU32(slotAddr + 0x0cu,
                          (extraArr != 0u) ? readGuestU32(extraArr + listIdx * 4u) : 0u);

            s32 matchCount = 0;
            const s32 sceneCount = static_cast<s32>(readGuestU32(sceneAddr + 0x1cu));
            for (s32 k = 0; k < sceneCount; ++k) {
                const u32 curCount = readGuestU32(sceneAddr + 0x1cu);
                const u32 holder =
                    (static_cast<u32>(k) < curCount)
                        ? readGuestU32(readGuestU32(sceneAddr + 0x24u) + static_cast<u32>(k) * 4u)
                        : 0u;
                const u32 sceneObj = readGuestU32(holder);
                if (readGuestU32(kTypeInfoGuard) == 0u) {
                    writeGuestU32(kTypeInfoGuard, 1u);
                    writeGuestU32(kTypeInfoNamePtr, kTypeInfoNameStr);
                }
                if (sceneObj == 0u ||
                    vcallU32(sceneObj, 0x74u, 0x0cu, sceneObj, kTypeInfoNamePtr) == 0u) {
                    continue;
                }
                const u32 subCount = readGuestU16(resShape + 0x14u);
                if (subCount == 0u) {
                    continue;
                }
                const u32 targetField = readGuestU32(readGuestU32(sceneObj + 0x9cu)) + 0x10u;
                const u32 targetName = resolveRelAddr(targetField);
                for (u32 a = 0u; a < subCount; ++a) {
                    const u32 attribTable = resolveRelAddr(resShape + 0x20u);
                    const u32 attribName = resolveRelAddr(attribTable + a * 0x18u + 4u);
                    if (static_cast<s32>(callU32(0x03c071b4u, targetName, attribName)) >= 0) {
                        writeGuestU16(matchIndicesAddr + static_cast<u32>(matchCount) * 2u,
                                      static_cast<u16>(k));
                        ++matchCount;
                        break;
                    }
                }
            }

            if (matchCount > 0) {
                const u32 byteLen = static_cast<u32>(matchCount) * 2u;
                for (u32 prev = 0u; prev < curFlat; ++prev) {
                    const u32 prevBase = readGuestU32(selfAddr + 0x3cu);
                    const u32 prevCap = readGuestU32(selfAddr + 0x38u);
                    const u32 prevSlot = (prev < prevCap) ? (prevBase + prev * 0x14u) : prevBase;
                    if (readGuestU32(prevSlot + 4u) != static_cast<u32>(matchCount)) {
                        continue;
                    }
                    const u32 prevBuf = readGuestU32(prevSlot + 8u);
                    bool equal = true;
                    for (u32 b = 0u; b < byteLen; ++b) {
                        if (readGuestU8(prevBuf + b) != readGuestU8(matchIndicesAddr + b)) {
                            equal = false;
                            break;
                        }
                    }
                    if (equal) {
                        if (prevBuf != 0u) {
                            writeGuestU32(slotAddr + 8u, prevBuf);
                            writeGuestU32(slotAddr + 4u, static_cast<u32>(matchCount));
                        }
                        writeGuestU32(slotAddr + 0x10u, readGuestU32(slotAddr + 0x10u) | 1u);
                        break;
                    }
                }

                if ((readGuestU32(slotAddr + 0x10u) & 1u) == 0u) {
                    const u32 allocHeap = resolveHeap(heapAddr);
                    const u32 buf = vcallU32(allocHeap, 0x0cu, 0x34u, allocHeap, byteLen, 4u);
                    if (buf != 0u) {
                        writeGuestU32(slotAddr + 4u, static_cast<u32>(matchCount));
                        writeGuestU32(slotAddr + 8u, buf);
                        callVoid(kOsBlockMove, buf, matchIndices.ptr()->data(), byteLen, 0u);
                    } else {
                        callVoid(kOsBlockMove, readGuestU32(slotAddr + 8u),
                                 matchIndices.ptr()->data(), byteLen, 0u);
                    }
                }
            }
        }
    }

    const s32 objCount = static_cast<s32>(readGuestU32(configAddr));
    if (objCount > 0) {
        const u32 allocHeap = resolveHeap(heapAddr);
        const u32 objArr =
            vcallU32(allocHeap, 0x0cu, 0x34u, allocHeap, static_cast<u32>(objCount) * 0x6cu, 4u);
        if (objArr != 0u) {
            const s32 initCount = (objCount > 0) ? objCount : 1;
            for (s32 i = 0; i < initCount; ++i) {
                const u32 item = objArr + static_cast<u32>(i) * 0x6cu;
                if (item != 0u) {
                    writeGuestU16(item + 0u, 0xffffu);
                    writeGuestU16(item + 2u, 0xffffu);
                    u32 inner = item + 0x0cu;
                    if (inner == 0u) {
                        inner = callU32(kOperatorNew, 0x5cu);
                    }
                    if (inner != 0u) {
                        callVoid(0x03bf6d10u, inner);
                        writeGuestU32(inner + 0x44u, 0u);
                        writeGuestU32(inner + 0x34u, 0x103d1fe8u);
                        writeGuestU32(inner + 0x58u, 0u);
                    }
                    u32 tail = item + 0x68u;
                    if (tail == 0u) {
                        tail = callU32(kOperatorNew, 4u);
                    }
                    if (tail != 0u) {
                        writeGuestU32(tail, 0u);
                    }
                }
            }
            writeGuestU32(selfAddr + 0x2cu, objArr);
            writeGuestU32(selfAddr + 0x28u, static_cast<u32>(objCount));
        }
    }

    const u32 strideRaw = callU32(0x03bfb2c0u, descAddr);
    writeGuestU32(descAddr + 0x38u, strideRaw);
    const u32 strideAligned = (strideRaw + 0x3fu) & 0xffffffc0u;
    writeGuestU8(descAddr + 0x3cu, 1u);

    botw::GuestLocal<std::array<u8, 0x1c>> bufDesc;
    const u32 bufDescAddr = toGuestAddr(bufDesc.ptr()->data());
    writeGuestU32(bufDescAddr + 0x00u, readGuestU16(selfAddr + 0x6eu));
    writeGuestU32(bufDescAddr + 0x04u, 0u);
    writeGuestU32(bufDescAddr + 0x08u, 0u);
    writeGuestU32(bufDescAddr + 0x14u, 0u);
    writeGuestU8(bufDescAddr + 0x18u, 0u);

    const u32 extraSize = callU32(0x03bfc098u, bufDesc.ptr()->data());
    writeGuestU8(bufDescAddr + 0x18u, 1u);
    writeGuestU32(bufDescAddr + 0x14u, extraSize);

    const u32 totalSize = strideAligned * readGuestU32(configAddr) + extraSize;
    u32 memAddr = callU32(kHeapAllocAligned, totalSize, heapAddr, 0x40u);
    const u32 defaultValBits = readGuestU32(0x1034a35cu);
    const u32 itemBase = readGuestU32(selfAddr + 0x2cu);
    const u32 itemEnd = itemBase + readGuestU32(selfAddr + 0x28u) * 0x6cu;
    for (u32 item = itemBase; item != itemEnd; item += 0x6cu, memAddr += strideAligned) {
        callVoid(0x03bfb188u, item + 0x0cu, descAddr, memAddr, strideAligned);
        writeGuestU32(item + 0x04u, 0u);
        writeGuestU32(item + 0x68u, 0u);
        writeGuestU32(item + 0x08u, defaultValBits);
        writeGuestU16(item + 0x00u, 0xffffu);
        writeGuestU16(item + 0x02u, 0xffffu);
    }
    callVoid(0x03bfbff4u, selfAddr + 0x10u, bufDesc.ptr()->data(), memAddr, extraSize);
#else
    (void)self;
    (void)unusedParam;
    (void)configPtr;
    (void)scenePtr;
    (void)outDesc;
    (void)heapPtr;
#endif
}

void filterResModelEntries(u8* self, u8* resModel, u8* modelMeta) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0398f01c;

    const u32 selfAddr = toGuestAddr(self);
    const u32 resModelAddr = toGuestAddr(resModel);
    const u32 modelMetaAddr = toGuestAddr(modelMeta);
    const u32 nameAddr = resolveRelAddr(modelMetaAddr + 4u);

    botw::GuestLocal<std::array<u8, 0x40c>> str0;
    botw::GuestLocal<std::array<u8, 0x40c>> str1;
    botw::GuestLocal<std::array<u8, 0x40c>> str2;
    botw::GuestLocal<std::array<u8, 0x40c>> str3;

    const u32 str0Addr = toGuestAddr(str0.ptr()->data());
    const u32 str1Addr = toGuestAddr(str1.ptr()->data());
    const u32 str2Addr = toGuestAddr(str2.ptr()->data());
    const u32 str3Addr = toGuestAddr(str3.ptr()->data());

    callVoid(0x03990930u, str0.ptr()->data(), 0x1034a4e0u, nameAddr);
    callVoid(0x03990930u, str1.ptr()->data(), 0x1034a4e8u, nameAddr);
    callVoid(0x03990930u, str2.ptr()->data(), 0x1034a4f0u, nameAddr);
    callVoid(0x03990930u, str3.ptr()->data(), 0x1034a4fcu, nameAddr);

    filterModelSection(selfAddr, resModelAddr, 0x54u, 0x28u, 0x00u, 0x24u, 0x000u, str0Addr,
                       str1Addr, str2Addr, str3Addr);
    filterModelSection(selfAddr, resModelAddr, 0x56u, 0x2cu, 0x00u, 0x24u, 0x08cu, str0Addr,
                       str1Addr, str2Addr, str3Addr);
    filterModelSection(selfAddr, resModelAddr, 0x58u, 0x30u, 0x00u, 0x24u, 0x08cu, str0Addr,
                       str1Addr, str2Addr, str3Addr);
    filterModelSection(selfAddr, resModelAddr, 0x5au, 0x34u, 0x08u, 0x1cu, 0x08cu, str0Addr,
                       str1Addr, str2Addr, str3Addr);
    filterModelSection(selfAddr, resModelAddr, 0x5cu, 0x38u, 0x00u, 0x24u, 0x118u, str0Addr,
                       str1Addr, str2Addr, str3Addr);
    filterModelSection(selfAddr, resModelAddr, 0x5eu, 0x3cu, 0x08u, 0x1cu, 0x1a4u, str0Addr,
                       str1Addr, str2Addr, str3Addr);
    filterModelSection(selfAddr, resModelAddr, 0x60u, 0x40u, 0x08u, 0x1cu, 0x1a4u, str0Addr,
                       str1Addr, str2Addr, str3Addr);
#else
    (void)self;
    (void)resModel;
    (void)modelMeta;
#endif
}

void updateModelEnvAndFog(u8* self, u8* envSystem, u8* pos, u32 hasEnv, u32 updateFog, u8* modelObj,
                          u32 shaderHandle) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0398f01c;

    const u32 selfAddr = toGuestAddr(self);
    const u32 envSystemAddr = toGuestAddr(envSystem);
    const u32 posAddr = toGuestAddr(pos);
    const u32 modelObjAddr = toGuestAddr(modelObj);

    if (hasEnv == 0u && readGuestU32(selfAddr + 4u) == 0u) {
        return;
    }

    const u32 baseBits = readGuestU32(0x1034a948u);
    const u32 oneBits = readGuestU32(0x1034a94cu);
    const f32 baseVal = std::bit_cast<f32>(baseBits);
    const f32 oneVal = std::bit_cast<f32>(oneBits);

    s32 envSlot0 = -1;
    s32 envSlot1 = -1;
    f32 blendFactor = baseVal;

    if (hasEnv != 0u) {
        botw::GuestLocal<std::array<u8, 16>> vecA;
        botw::GuestLocal<std::array<u8, 16>> vecB;
        botw::GuestLocal<std::array<u8, 12>> outPair;

        const u32 vecAAddr = toGuestAddr(vecA.ptr()->data());
        const u32 vecBAddr = toGuestAddr(vecB.ptr()->data());
        const u32 outPairAddr = toGuestAddr(outPair.ptr()->data());

        writeGuestU32(vecAAddr + 0u, baseBits);
        writeGuestU32(vecAAddr + 4u, baseBits);
        writeGuestU32(vecAAddr + 8u, baseBits);
        writeGuestU32(vecAAddr + 12u, oneBits);
        writeGuestU32(vecBAddr + 0u, baseBits);
        writeGuestU32(vecBAddr + 4u, baseBits);
        writeGuestU32(vecBAddr + 8u, baseBits);
        writeGuestU32(vecBAddr + 12u, oneBits);

        const u32 blendMgrAddr = envSystemAddr + 0xcc8u;
        if (readGuestU32(envSystemAddr + 0xebcu) != 0u &&
            ((readGuestU32(blendMgrAddr + 0x200u) >> 16) & 1u) != 0u) {
            if (callU32(0x039afa20u, blendMgrAddr, outPair.ptr()->data(), posAddr) == 0u) {
                const u32 item = callU32(0x039afbe8u, blendMgrAddr, 0u);
                envSlot0 = static_cast<s32>(readGuestU32(item + 0x0cu));
            } else {
                const u32 item0 = callU32(0x039afbb4u, blendMgrAddr, readGuestU32(outPairAddr), 0u);
                const u32 item1 =
                    callU32(0x039afbb4u, blendMgrAddr, readGuestU32(outPairAddr + 4u), 0u);
                const f64 bias = readGuestF64(0x1034a950u);
                const u32 x0 = u32ToF32ViaBias(readGuestU32(item0 + 0x0cu), bias);
                const u32 x1 = u32ToF32ViaBias(readGuestU32(item1 + 0x0cu), bias);
                const u32 y0 = u32ToF32ViaBias(readGuestU32(item0 + 0x10u), bias);
                const u32 y1 = u32ToF32ViaBias(readGuestU32(item1 + 0x10u), bias);
                const u32 blendBits = readGuestU32(outPairAddr + 8u);
                blendFactor = std::bit_cast<f32>(blendBits);

                writeGuestU32(vecAAddr + 0u, x0);
                writeGuestU32(vecAAddr + 4u, x1);
                writeGuestU32(vecAAddr + 8u, blendBits);
                writeGuestU32(vecAAddr + 12u, oneBits);
                writeGuestU32(vecBAddr + 0u, y0);
                writeGuestU32(vecBAddr + 4u, y1);
                writeGuestU32(vecBAddr + 8u, blendBits);
                writeGuestU32(vecBAddr + 12u, oneBits);

                envSlot0 = static_cast<s32>(readGuestU32(item0 + 0x0cu));
                envSlot1 = static_cast<s32>(readGuestU32(item1 + 0x0cu));
            }
        }

        const u32 shaderUniformCtx = readGuestU32(kGlobalShaderCtx) + 0x94u;
        if (shaderHandle != 0u) {
            callVoid(0x03a83f6cu, shaderUniformCtx, shaderHandle, 4u, vecA.ptr()->data(), 0u, 1u);
            callVoid(0x03a83f6cu, shaderUniformCtx, shaderHandle, 5u, vecB.ptr()->data(), 0u, 1u);
        }

        if (modelObjAddr != 0u) {
            const s32 subCount =
                (readGuestU8(modelObjAddr + 0x91u) != 0u)
                    ? static_cast<s32>(vcallU32(modelObjAddr, 0x74u, 0x204u, modelObjAddr))
                    : 1;
            const s32 shapeCount =
                static_cast<s32>(vcallU32(modelObjAddr, 0x74u, 0x1ccu, modelObjAddr));
            for (s32 i = 0; i < shapeCount; ++i) {
                const u32 shapeAddr =
                    readGuestU32(modelObjAddr + 0xa0u) + static_cast<u32>(i) * 0x34u;
                const u32 matIdx = readGuestU16(readGuestU32(shapeAddr) + 0x0eu);
                const u32 matFlags =
                    readGuestU16(readGuestU32(modelObjAddr + 0x44u) + matIdx * 0x0cu + 6u);
                if ((matFlags & 1u) != 0u) {
                    for (s32 j = 0; j < subCount; ++j) {
                        const u32 subFlag = readGuestU8(modelObjAddr + 0x80u) & 3u;
                        const u32 handle =
                            callU32(0x03a64a7cu, shapeAddr, static_cast<u32>(j), subFlag);
                        callVoid(0x03a83f6cu, shaderUniformCtx, handle, 4u, vecA.ptr()->data(), 0u,
                                 1u);
                        callVoid(0x03a83f6cu, shaderUniformCtx, handle, 5u, vecB.ptr()->data(), 0u,
                                 1u);
                        callVoid(0x03a64a98u, shapeAddr, static_cast<u32>(j), subFlag);
                    }
                }
            }

            const s32 matCount =
                static_cast<s32>(vcallU32(modelObjAddr, 0x74u, 0xbcu, modelObjAddr));
            for (s32 m = 0; m < matCount; ++m) {
                const u32 matFlags = readGuestU16(readGuestU32(modelObjAddr + 0x44u) +
                                                  static_cast<u32>(m) * 0x0cu + 6u);
                if ((matFlags & 1u) != 0u) {
                    const u32 matEntry =
                        readGuestU32(readGuestU32(readGuestU32(modelObjAddr + 0xa4u) +
                                                  static_cast<u32>(m) * 0x40u) +
                                     0x48u);
                    const s32 slot0 = readGuestS16(matEntry + 6u);
                    const s32 slot1 = readGuestS16(matEntry + 8u);
                    if (slot0 != -1) {
                        vcallVoid(modelObjAddr, 0x74u, 0x14cu, modelObjAddr, static_cast<u32>(m),
                                  static_cast<u32>(slot0), vecA.ptr()->data());
                    }
                    if (slot1 != -1) {
                        vcallVoid(modelObjAddr, 0x74u, 0x14cu, modelObjAddr, static_cast<u32>(m),
                                  static_cast<u32>(slot1), vecB.ptr()->data());
                    }
                }
            }
        }
    }

    const u32 targetObj = readGuestU32(selfAddr + 4u);
    if (targetObj == 0u) {
        return;
    }

    const s32 envIdx = static_cast<s32>(static_cast<s8>(readGuestU8(selfAddr + 0x0du)));
    const u32 fogObj = readGuestU32(envSystemAddr + 0x3f58u);
    if (envIdx != -1) {
        const u32 envMgr = readGuestU32(envSystemAddr + 0x3f68u);
        const u32 envEntry = lookupEnvEntry(envMgr, static_cast<u32>(envIdx));
        const u32 resolved0 = resolveSubEnvSlot(envEntry, envSlot0);
        const u32 resolved1 = resolveSubEnvSlot(envEntry, envSlot1);

        u32 dirty = 0u;
        if (resolved0 == 0xffffffffu && resolved1 == 0xffffffffu) {
            if (readGuestU32(envEntry + 0xd0u) == 0u) {
                dirty = callU32(0x03a65a0cu, oneVal, targetObj, 0u, static_cast<u32>(envIdx), 0u) &
                        0xffu;
                dirty |= (readGuestU8(envEntry + 0x2f8u) >> 5) & 1u;
                dirty |=
                    callU32(0x03a65a0cu, baseVal, readGuestU32(selfAddr + 4u), 1u, 0xffffffffu, 0u);
            } else {
                dirty = callU32(0x03a65a0cu, baseVal, targetObj, 0u, 0xffffffffu, 0u) & 0xffu;
                dirty |=
                    callU32(0x03a65a0cu, baseVal, readGuestU32(selfAddr + 4u), 1u, 0xffffffffu, 0u);
            }
        } else {
            dirty = callU32(0x03a65a0cu, static_cast<f32>(oneVal - blendFactor), targetObj, 0u,
                            resolved0, 0u) &
                    0xffu;
            dirty |=
                callU32(0x03a65a0cu, blendFactor, readGuestU32(selfAddr + 4u), 1u, resolved1, 0u);
            if (resolved0 != 0xffffffffu) {
                dirty |= (readGuestU8(lookupEnvEntry(envMgr, resolved0) + 0x2f8u) >> 5) & 1u;
            }
            if (resolved1 != 0xffffffffu) {
                dirty |= (readGuestU8(lookupEnvEntry(envMgr, resolved1) + 0x2f8u) >> 5) & 1u;
            }
        }
        if (dirty != 0u) {
            writeGuestU8(selfAddr + 0x0cu, static_cast<u8>(readGuestU8(selfAddr + 0x0cu) | 4u));
        }

        if (updateFog != 0u && fogObj != 0u) {
            const f32 distThresh = readGuestF32(fogObj + 0x220u);
            const u32 fogRes = callU32(0x0397eebcu, fogObj);
            const u32 curObj = readGuestU32(selfAddr + 4u);
            const f32 posX = readGuestF32(posAddr + 0u);
            const f32 posY = readGuestF32(posAddr + 4u);
            const f32 posZ = readGuestF32(posAddr + 8u);
            const f32 dx = readGuestF32(curObj + 0x98u) - posX;
            const f32 dy = readGuestF32(curObj + 0x9cu) - posY;
            const f32 dz = readGuestF32(curObj + 0xa0u) - posZ;
            const f32 distSq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
            if (distThresh < distSq) {
                writeGuestU8(selfAddr + 0x0cu, static_cast<u8>(readGuestU8(selfAddr + 0x0cu) | 2u));
                const u32 dstObj = readGuestU32(selfAddr + 4u);
                writeGuestU32(dstObj + 0x98u, readGuestU32(posAddr + 0u));
                writeGuestU32(dstObj + 0x9cu, readGuestU32(posAddr + 4u));
                writeGuestU32(dstObj + 0xa0u, readGuestU32(posAddr + 8u));
            }
            const u32 fogChanged = callU32(0x03a66900u, readGuestU32(selfAddr + 4u), fogRes);
            if (fogChanged != 0u || readGuestU8(fogObj + 0x1ccu) != 0u) {
                writeGuestU8(selfAddr + 0x0cu, static_cast<u8>(readGuestU8(selfAddr + 0x0cu) | 2u));
            }
        }

        u8 flags = static_cast<u8>(readGuestU8(selfAddr + 0x0cu));
        if ((flags & 2u) != 0u) {
            callVoid(0x03a65b08u, oneVal, readGuestU32(selfAddr + 4u), 0u, 0u);
            flags = static_cast<u8>(readGuestU8(selfAddr + 0x0cu));
        }
        if ((flags & 6u) == 0u) {
            return;
        }
        callVoid(0x039d3c14u, envSystemAddr + 0x3bd0u, posAddr, readGuestU32(selfAddr + 4u));
    }

    u8 flags = static_cast<u8>(readGuestU8(selfAddr + 0x0cu));
    if ((flags & 6u) != 0u) {
        if ((flags & 2u) != 0u && fogObj != 0u) {
            callVoid(0x0397ed5cu, fogObj, readGuestU32(selfAddr + 4u));
            flags = static_cast<u8>(readGuestU8(selfAddr + 0x0cu) & 0xfdu);
        }
        writeGuestU8(selfAddr + 0x0cu, static_cast<u8>(flags & 0xfbu));
        callVoid(0x03a65b98u, readGuestU32(selfAddr + 4u), readGuestU8(envSystemAddr + 0x46f8u));
        callVoid(0x03a65bf0u, readGuestU32(selfAddr + 4u));
    }
#else
    (void)self;
    (void)envSystem;
    (void)pos;
    (void)hasEnv;
    (void)updateFog;
    (void)modelObj;
    (void)shaderHandle;
#endif
}

bool initializeModelDrawObj(u8* self, u8* initParam, u8* heapPtr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0398f01c;

    const u32 selfAddr = toGuestAddr(self);
    const u32 paramAddr = toGuestAddr(initParam);
    const u32 heapAddr = toGuestAddr(heapPtr);

    u32 lodCount = readGuestU32(paramAddr + 8u);
    if (lodCount == 0xffffffffu) {
        lodCount = callU32(0x03972d58u, readGuestU32(readGuestU32(paramAddr) + 0x2cu));
    }
    writeGuestU8(selfAddr + 0xc6u, static_cast<u8>(lodCount));
    lodCount &= 0xffu;

    botw::GuestLocal<std::array<u8, 4>> localHeap;
    const u32 localHeapAddr = toGuestAddr(localHeap.ptr()->data());
    if (heapAddr == 0u) {
        writeGuestU32(localHeapAddr, callU32(kGetHeap, readGuestU32(kGlobalHeapMgr)));
        lodCount = readGuestU8(selfAddr + 0xc6u);
    } else {
        writeGuestU32(localHeapAddr, heapAddr);
    }

    const u32 resModelAddr = readGuestU32(paramAddr);
    botw::GuestLocal<std::array<u8, 0x7c>> desc;
    const u32 descAddr = toGuestAddr(desc.ptr()->data());
    writeGuestU32(descAddr + 0x00u, resModelAddr);
    writeGuestU32(descAddr + 0x04u, 0u);
    writeGuestU32(descAddr + 0x08u, 1u);
    writeGuestU32(descAddr + 0x0cu, 1u);
    writeGuestU32(descAddr + 0x10u, 1u);
    writeGuestU32(descAddr + 0x14u, 1u);
    writeGuestU32(descAddr + 0x18u, 1u);
    writeGuestU32(descAddr + 0x1cu, 0u);
    writeGuestU8(descAddr + 0x20u, 0u);
    writeGuestU32(descAddr + 0x24u, 0u);
    writeGuestU32(descAddr + 0x28u, 0u);

    for (s32 i = 0; i < static_cast<s32>(readGuestU16(resModelAddr + 0x22u)); ++i) {
        const u32 tableBase = resolveRelAddr(resModelAddr + 0x14u);
        const u32 shapeAddr = resolveRelAddr(tableBase + static_cast<u32>(i) * 0x10u + 0x24u);
        const s32 shapeVal = static_cast<s32>(readGuestU8(shapeAddr + 0x17u));
        if (shapeVal > static_cast<s32>(readGuestU32(descAddr + 0x18u))) {
            writeGuestU32(descAddr + 0x18u, static_cast<u32>(shapeVal));
        }
    }

    writeGuestU32(descAddr + 0x08u, lodCount);
    writeGuestU32(descAddr + 0x0cu, lodCount);
    writeGuestU32(descAddr + 0x10u, lodCount);
    writeGuestU32(descAddr + 0x1cu, 0x30u);
    writeGuestU8(descAddr + 0x20u, 1u);
    writeGuestU32(descAddr + 0x24u, 0u);
    writeGuestU32(descAddr + 0x28u, 0u);
    writeGuestU32(descAddr + 0x14u, readGuestU32(paramAddr + 4u));
    writeGuestU32(descAddr + 0x74u, 0u);
    writeGuestU8(descAddr + 0x78u, 0u);

    const u32 modelBufSize = callU32(0x03bf7afcu, desc.ptr()->data());
    writeGuestU8(descAddr + 0x78u, 1u);
    writeGuestU32(descAddr + 0x74u, modelBufSize);

    const u32 shapeTableOff = modelBufSize + readGuestU16(resModelAddr + 0x22u) * 4u;
    const u32 totalBufSize = shapeTableOff + readGuestU16(resModelAddr + 0x24u) * 8u;
    const u32 memAddr = callU32(0x03983fb0u, localHeap.ptr()->data(), totalBufSize, 0x40u);
    if (memAddr == 0u) {
        return false;
    }

    callVoid(0x03bf7ca8u, selfAddr + 0x84u, desc.ptr()->data(), memAddr, modelBufSize);
    writeGuestU32(selfAddr + 0xd0u, memAddr + modelBufSize);

    const u32 extraBufSize = callU32(0x03bf8158u, selfAddr + 0x84u);
    if (extraBufSize != 0u) {
        const u32 resolvedHeap = readGuestU32(localHeapAddr);
        const u32 holder = callU32(kHeapAlloc, 0x1cu, resolvedHeap, 4u);
        botw::GuestLocal<std::array<u8, 12>> chunkInfo;
        const u32 chunkInfoAddr = toGuestAddr(chunkInfo.ptr()->data());
        if (holder != 0u) {
            callVoid(0x03a4d9f4u, holder);
            writeGuestU32(holder + 0x18u, 0x1034ab20u);
            callVoid(0x03a4db98u, holder, extraBufSize, resolvedHeap, 0x100u, 2u);
            callVoid(0x03a4d844u, chunkInfo.ptr()->data(), holder, 0u);
        } else {
            callVoid(0x03a4db98u, 0u, extraBufSize, resolvedHeap, 0x100u, 2u);
            callVoid(0x03a4d844u, chunkInfo.ptr()->data(), 0u, 0u);
        }
        const u32 chunkBase = readGuestU32(chunkInfoAddr + 0u);
        const u32 chunkOff = readGuestU32(chunkInfoAddr + 4u);
        const u32 chunkSize = readGuestU32(chunkInfoAddr + 8u);
        writeGuestU32(selfAddr + 0xf8u, chunkBase);
        writeGuestU32(selfAddr + 0xfcu, chunkOff);
        writeGuestU32(selfAddr + 0x100u, chunkSize);
        callVoid(0x03bf825cu, selfAddr + 0x84u, chunkBase + chunkOff, extraBufSize);
    }

    const u32 matCount = readGuestU16(selfAddr + 0x9au);
    u32 matSlotAddr = memAddr + shapeTableOff;
    for (u32 i = 0u; i < matCount; ++i) {
        const u32 matAddr = readGuestU32(selfAddr + 0xa4u) + i * 0x40u;
        const u32 copyLen = readGuestU32(matAddr + 0x18u);
        const u32 srcOwner = readGuestU32(readGuestU32(matAddr) + 0x48u);
        if (copyLen != 0u) {
            const u32 subCount = readGuestU8(matAddr + 7u);
            for (u32 j = 0u; j < subCount; ++j) {
                const u32 dst = callU32(0x03a64a6cu, matAddr, j);
                const u32 src = callU32(0x03a64a6cu, srcOwner + 0x164u, 0u);
                callVoid(kOsBlockMove, dst, src, copyLen, 0u);
                callVoid(0x03a64a74u, matAddr, j);
            }
        }
        writeGuestU16(matSlotAddr + 4u, static_cast<u16>(i));
        writeGuestU32(matSlotAddr + 0u, selfAddr);
        writeGuestU32(matAddr + 0x30u, matSlotAddr);
        matSlotAddr += 8u;
    }

    vcallVoid(selfAddr, 0x74u, 0x264u, selfAddr);
    if (const u32 subObjAddr = selfAddr + 0xe8u; subObjAddr != 0u) {
        writeGuestU32(subObjAddr + 4u, 1u);
        writeGuestU32(subObjAddr + 0u, 0x1034ab48u);
    }

    const u32 rawIdx = readGuestU16(readGuestU32(selfAddr + 0x9cu) + 0x2eu);
    const u32 shapeCountArg =
        callU32(0x0399523cu, selfAddr, (rawIdx < 0xffffu) ? rawIdx : 0xffffffffu);

    const u32 valABits = readGuestU32(0x1034ab60u);
    const u32 valBBits = readGuestU32(0x1034ab64u);
    const f32 valA = std::bit_cast<f32>(valABits);
    const f32 valB = std::bit_cast<f32>(valBBits);

    botw::GuestLocal<std::array<u8, 4>> tmpValA;
    botw::GuestLocal<std::array<u8, 4>> tmpValB;
    const u32 tmpValAAddr = toGuestAddr(tmpValA.ptr()->data());
    const u32 tmpValBAddr = toGuestAddr(tmpValB.ptr()->data());

    u8 minSubVal = 8u;
    s32 shapeCount = static_cast<s32>(vcallU32(selfAddr, 0x74u, 0x1ccu, shapeCountArg));
    for (s32 i = 0; i < shapeCount; ++i) {
        const u32 shapeAddr = readGuestU32(selfAddr + 0xa0u) + static_cast<u32>(i) * 0x34u;
        s32 subCount = static_cast<s32>(vcallU32(selfAddr, 0x74u, 0x204u, selfAddr));
        for (s32 j = 0; j < subCount; ++j) {
            const u32 passCount = readGuestU8(selfAddr + 0xc6u);
            for (u32 k = 0u; k < passCount; ++k) {
                const u32 handle = callU32(0x03a64a7cu, shapeAddr, static_cast<u32>(j), k);
                const u32 ctx = readGuestU32(kGlobalShaderCtx) + 0x94u;
                writeGuestU32(tmpValAAddr, valABits);
                callVoid(0x03a83f6cu, ctx, handle, 2u, tmpValA.ptr()->data(), 0u, 1u);
                writeGuestU32(tmpValBAddr, valBBits);
                callVoid(0x03a83f6cu, ctx, handle, 6u, tmpValB.ptr()->data(), 0u, 1u);
                callVoid(0x03a64a98u, shapeAddr, static_cast<u32>(j), k);
            }
            subCount = static_cast<s32>(vcallU32(selfAddr, 0x74u, 0x204u, selfAddr));
        }

        writeGuestU32(readGuestU32(selfAddr + 0xd0u) + static_cast<u32>(i) * 4u, 0u);
        const u32 created = vcallU32(selfAddr, 0x74u, 0x2a4u, selfAddr, static_cast<u32>(i),
                                     readGuestU32(localHeapAddr));
        if (created == 0u) {
            return false;
        }
        const u32 shapeSubVal = readGuestU8(readGuestU32(shapeAddr) + 0x17u);
        if (shapeSubVal < static_cast<u32>(minSubVal)) {
            minSubVal = static_cast<u8>(shapeSubVal);
        }
        if (static_cast<s32>(vcallU32(created, 0x10u, 0x3cu, created, 0u)) > 1) {
            writeGuestU16(selfAddr + 0x0au, static_cast<u16>(readGuestU16(selfAddr + 0x0au) | 8u));
            writeGuestU8(created + 0x1eu, static_cast<u8>(readGuestU8(created + 0x1eu) | 1u));
        }
        shapeCount = static_cast<s32>(vcallU32(selfAddr, 0x74u, 0x1ccu, selfAddr));
    }

    vcallVoid(selfAddr, 0x74u, 0x23cu, selfAddr, static_cast<u32>(minSubVal));

    s32 checkCount = static_cast<s32>(vcallU32(selfAddr, 0x74u, 0x1ccu, selfAddr));
    for (s32 i = 0; i < checkCount; ++i) {
        const u32 obj = readGuestU32(readGuestU32(selfAddr + 0xd0u) + static_cast<u32>(i) * 4u);
        if (((readGuestU16(selfAddr + 0x0au) >> 3) & 1u) != 0u) {
            callVoid(0x0399f1c4u, obj, heapAddr);
        }
        checkCount = static_cast<s32>(vcallU32(selfAddr, 0x74u, 0x1ccu, selfAddr));
    }

    if (((readGuestU16(selfAddr + 0x0au) >> 3) & 1u) != 0u) {
        s32 outerCount = static_cast<s32>(vcallU32(selfAddr, 0x74u, 0x204u, selfAddr));
        for (s32 j = 0; j < outerCount; ++j) {
            u32 curPtr = vcallU32(selfAddr, 0x74u, 0x1e4u, selfAddr, heapAddr);
            s32 innerCount = static_cast<s32>(vcallU32(selfAddr, 0x74u, 0x1ccu, selfAddr));
            for (s32 i = 0; i < innerCount; ++i) {
                const u32 obj =
                    readGuestU32(readGuestU32(selfAddr + 0xd0u) + static_cast<u32>(i) * 4u);
                const u32 arr = readGuestU32(obj + 0x11cu);
                if (arr != 0u) {
                    writeGuestU32(arr + static_cast<u32>(j) * 0x0cu, curPtr);
                }
                const u32 shapeRef =
                    readGuestU32(readGuestU32(selfAddr + 0xa0u) + static_cast<u32>(i) * 0x34u);
                const u32 sub = resolveRelAddr(shapeRef + 0x24u);
                const u32 stride =
                    callU32(0x039952b0u, readGuestU8(shapeRef + 0x17u), readGuestU16(sub + 0x0cu));
                curPtr += stride * 6u;
                innerCount = static_cast<s32>(vcallU32(selfAddr, 0x74u, 0x1ccu, selfAddr));
            }
            outerCount = static_cast<s32>(vcallU32(selfAddr, 0x74u, 0x204u, selfAddr));
        }
    }

    if (callU32(0x039e60ccu, selfAddr, heapAddr) == 0u) {
        return false;
    }

    callVoid(0x039e5364u, valA, selfAddr, 0xffffffffu, readGuestU8(selfAddr + 2u) - 1u);

    if (const u32 optObj = readGuestU32(paramAddr + 0x0cu); optObj != 0u) {
        writeGuestU32(selfAddr + 0xd4u, optObj);
        callVoid(0x0398f160u, valA, optObj, selfAddr);
    } else {
        const u32 extra = readGuestU32(readGuestU32(selfAddr + 0x84u) + 0x2cu);
        if (readGuestU32(extra + 0x2c4u) != 0u) {
            u32 allocObj = callU32(kHeapAlloc, 0x28u, heapAddr, 4u);
            if (allocObj != 0u) {
                allocObj = callU32(0x0398f478u, allocObj);
            }
            writeGuestU32(selfAddr + 0xd4u, allocObj);
            callVoid(0x0398f688u, allocObj, extra + 0x14u, selfAddr, heapAddr);
        }
    }

    if (readGuestU8(paramAddr + 0x10u) != 0u) {
        callVoid(0x03995374u, selfAddr, heapAddr, 0u);
    }

    if (readGuestU8(paramAddr + 0x11u) != 0u) {
        u32 allocObj = callU32(kHeapAlloc, 0x10u, heapAddr, 4u);
        if (allocObj != 0u) {
            allocObj = callU32(0x03992684u, allocObj);
        }
        writeGuestU32(selfAddr + 0xd8u, allocObj);
    }

    vcallVoid(selfAddr, 0x74u, 0x274u, selfAddr, 0x10549864u, 0x10549e00u);
    vcallVoid(selfAddr, 0x74u, 0x24cu, selfAddr);
    callVoid(0x03995454u, valA, selfAddr);
    callVoid(0x03995590u, valB, selfAddr);
    writeGuestU32(selfAddr + 0xe4u,
                  readGuestU32(readGuestU32(readGuestU32(selfAddr + 0x84u) + 0x2cu) + 4u));

    const u32 labelArg = readGuestU32(readGuestU32(kGlobalResourceMgr) + 0x3cu);
    callVoid(0x03a1bbd4u, selfAddr + 0x7cu, 0x2cu, labelArg);
    if (const u32 debugView = readGuestU32(selfAddr + 0xd8u); debugView != 0u) {
        callVoid(0x03a1bd38u, debugView, 0u, 0u, labelArg);
    }

    if (const u32 drawMgr = readGuestU32(readGuestU32(kGlobalDrawMgr) + 0x40u); drawMgr != 0u) {
        vcallVoid(drawMgr, 0u, 0x5cu, drawMgr, selfAddr, heapAddr);
    }

    callVoid(0x039952e8u, selfAddr);

    const u32 shift = readGuestU8(selfAddr + 0xc6u) & 0x3fu;
    const u32 bit = (shift < 32u) ? (1u << shift) : 0u;
    const u32 mask = (bit - 1u) & 0x0fu;
    const u32 prevFlags = readGuestU8(selfAddr + 0xc5u);
    writeGuestU8(selfAddr + 0xc5u, static_cast<u8>((prevFlags & 0x0fu) | (mask << 4)));

    return readGuestU32(localHeapAddr) != 0u;
#else
    (void)self;
    (void)initParam;
    (void)heapPtr;
    return false;
#endif
}

BOTW_EXPORT(0x03983438, &constructMaterialParamObj);
BOTW_EXPORT(0x039889c8, &buildShapeBufferBindings);
BOTW_EXPORT(0x0398fb58, &filterResModelEntries);
BOTW_EXPORT(0x039928b8, &updateModelEnvAndFog);
BOTW_EXPORT(0x03995638, &initializeModelDrawObj);

} // namespace agl
