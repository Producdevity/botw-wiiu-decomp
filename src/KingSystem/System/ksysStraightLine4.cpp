#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <utility>

#include "hkClass.h"

namespace {

struct GuestSafeString {
    be<u32> cstr;
    be<u32> vtbl;
};

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = *botw::guest_to_host<be<u32>>(addr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }

[[maybe_unused]] inline s32 readS32(const u8* p) { return *reinterpret_cast<const be<s32>*>(p); }

[[maybe_unused]] inline u16 readU16(const u8* p) { return *reinterpret_cast<const be<u16>*>(p); }

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline f32 readF32(const u8* p) { return *reinterpret_cast<const be<f32>*>(p); }

[[maybe_unused]] inline u8* readPtr(const u8* p) { return *reinterpret_cast<const gptr<u8>*>(p); }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<gptr<u8>*>(p) = v; }

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

template <typename... Args> [[maybe_unused]] inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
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

[[maybe_unused]] inline void initFixedSafeString(u8* buf, u32 capacity, u32 vtblAddr) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, 0x10263950u);
    writeU32(buf + 0x08u, capacity);
    callVoid(0x030b0fbcu, buf);
    const u8 nul = static_cast<u8>(readGuestU8(0x10263a00u));
    writeU8(readPtr(buf + 0x00u), nul);
    writeU32(buf + 0x04u, vtblAddr);
}

[[maybe_unused]] inline void writeGuestSafeString(u32 addr, u32 cstrAddr) {
    writeGuestU32(addr + 0x00u, cstrAddr);
    writeGuestU32(addr + 0x04u, 0x10263910u);
}

[[maybe_unused]] inline void emitFormattedDebugMetric(u8* ctx, u8* param1, u8* outBuf,
                                                      const u8* stylePtr, u8* labelStr,
                                                      u32 fmtStrAddr, s32 metricIntVal) {
    callVoid(readGuestU32(readU32(labelStr + 4u) + 0x1cu), labelStr);
    botw::GuestLocal<std::array<u8, 76>> formattedStr{};
    callVoid(0x0343f684u, formattedStr.ptr(), guestPtr(fmtStrAddr), readPtr(labelStr));
    botw::GuestLocal<be<u32>> handleOut{};
    *handleOut = callU32(0x0398a7bcu, outBuf, 1u, formattedStr.ptr());
    const f32 metricVal = static_cast<f32>(metricIntVal);
    callVoid(0x034332b0u, metricVal, ctx, param1, outBuf, readU32(stylePtr), handleOut.ptr());
}

[[maybe_unused]] inline void initParamListNode(u8* node, u32 nameAddr, u32 labelAddr, u32 descAddr,
                                               u8* parentNode,
                                               botw::GuestLocal<GuestSafeString>& strA,
                                               botw::GuestLocal<GuestSafeString>& strB,
                                               botw::GuestLocal<GuestSafeString>& strC) {
    strA->cstr = nameAddr;
    strA->vtbl = 0x10263910u;
    strB->cstr = labelAddr;
    strB->vtbl = 0x10263910u;
    strC->cstr = descAddr;
    strC->vtbl = 0x10263910u;
    callVoid(0x03acfdfcu, node, strA.ptr(), strB.ptr(), strC.ptr(), parentNode);
}

} // namespace

namespace ksys {

void initRenderTextureAndBuffers0397b510(u8* owner, u32 width, u32 height, u32 formatIdx,
                                         u8* heap) {
    const u32 formatVal = readGuestU32(0x10348738u + formatIdx * 4u);
    callVoid(0x03a7e618u, owner + 0x270u, 1u, formatVal, width, height, 1u, 1u, 0u, 0u, 1u);

    u8* texHeap = readPtr(owner + 0x2a8u);
    u8* mem = callPtr(0x0308e5a0u, 0x1cu, heap, 4u);
    if (mem != nullptr) {
        callVoid(0x03a4d9f4u, mem);
        writeU32(mem + 0x18u, 0x10348728u);
    }

    botw::GuestLocal<std::array<be<u32>, 3>> allocInfo{};
    callVoid(0x03a4db98u, mem, texHeap, heap, 0x2000u, 0u);
    callVoid(0x03a4d844u, allocInfo.ptr(), mem, 0u);
    writeU32(owner + 0x31cu, static_cast<u32>((*allocInfo)[0]));
    writeU32(owner + 0x320u, static_cast<u32>((*allocInfo)[1]));
    writeU32(owner + 0x324u, static_cast<u32>((*allocInfo)[2]));
    callVoid(0x03a4d724u, owner + 0x31cu, readPtr(owner + 0x2a8u));

    botw::GuestLocal<std::array<be<u32>, 3>> texAlloc{};
    (*texAlloc)[0] = readU32(owner + 0x31cu);
    (*texAlloc)[1] = readU32(owner + 0x320u);
    (*texAlloc)[2] = readU32(owner + 0x324u);
    callVoid(0x03a7e6f8u, owner + 0x270u, texAlloc.ptr(), 0u);

    botw::GuestLocal<std::array<be<f32>, 2>> sizeVec{};
    (*sizeVec)[0] = static_cast<f32>(width);
    (*sizeVec)[1] = static_cast<f32>(height);
    callVoid(0x0397b088u, owner, sizeVec.ptr(), sizeVec.ptr());
    callVoid(0x03a7e7fcu, owner + 0x270u);

    u8* gsysMgr = readGuestPtr(readGuestU32(0x1047ed30u) + 0x3cu);
    botw::GuestLocal<GuestSafeString> str;
    str->cstr = 0x10348778u;
    str->vtbl = 0x10263910u;
    callVoid(0x03abd63cu, owner + 0x4bcu, 1u, str.ptr(), gsysMgr);

    str->cstr = 0x10348768u;
    str->vtbl = 0x10263910u;
    callVoid(0x03a1bc78u, owner + 0x310u, 4u, str.ptr(), gsysMgr);
}

void writeGdtDebugParams0330e7c4(u8* owner, const u8* params, u32 flagArg) {
    if ((readU16(owner + 0x180u) & 1u) == 0u) {
        return;
    }

    botw::GuestLocal<GuestSafeString> keyStr;
    auto writeBool = [&](u32 paramOff, u32 keyAddr) {
        u8* gdtMgr = readGuestPtr(0x1046d5b0u);
        keyStr->cstr = keyAddr;
        keyStr->vtbl = 0x10263910u;
        callVoid(0x032035ecu, gdtMgr, readU32(params + paramOff), keyStr.ptr(), flagArg);
    };
    auto writeS32 = [&](u32 paramOff, u32 keyAddr) {
        u8* gdtMgr = readGuestPtr(0x1046d5b0u);
        keyStr->cstr = keyAddr;
        keyStr->vtbl = 0x10263910u;
        callVoid(0x03204564u, gdtMgr, readU32(params + paramOff), keyStr.ptr(), flagArg);
    };

    writeBool(0x00u, 0x102ae41cu);
    {
        u8* gdtMgr = readGuestPtr(0x1046d5b0u);
        keyStr->cstr = 0x102ae458u;
        keyStr->vtbl = 0x10263910u;
        callVoid(0x03204630u, gdtMgr, readF32(params + 0x18u), keyStr.ptr(), flagArg);
    }
    writeS32(0x1cu, 0x102ae488u);
    writeS32(0x20u, 0x102ae4a0u);
    writeBool(0x04u, 0x102ae4b4u);
    writeBool(0x08u, 0x102ae430u);
    writeBool(0x0cu, 0x102ae4c8u);
    writeBool(0x10u, 0x102ae4e0u);
    writeBool(0x14u, 0x102ae404u);
    writeS32(0x24u, 0x102ae470u);
    writeS32(0x28u, 0x102ae444u);
}

void initStaticSafeStrings033199cc() {
    writeGuestU32(0x1054de08u, 0u);
    writeGuestU32(0x1054de0cu, readGuestU32(0x102ae8fcu));
    writeGuestU32(0x1054de10u, readGuestU32(0x102ae900u));
    writeGuestU32(0x1054de14u, 0x008004efu);

    writeGuestSafeString(0x1054de18u, 0x102ae904u);
    writeGuestSafeString(0x1054de20u, 0x102ae940u);
    writeGuestSafeString(0x1054de28u, 0x102aea04u);
    writeGuestSafeString(0x1054de30u, 0x102aea18u);
    callVoid(0x0420ce6cu, guestPtr(0x1046d768u));

    writeGuestSafeString(0x1054de38u, 0x102ae92cu);
    writeGuestSafeString(0x1054de40u, 0x102ae95cu);
    callVoid(0x0420ce6cu, guestPtr(0x1046d774u));

    struct Entry {
        u32 addr;
        u32 str;
    };
    static constexpr std::array<Entry, 11> kTailEntries = {{
        {0x1054de48u, 0x102ae914u},
        {0x1054de50u, 0x102ae97cu},
        {0x1054de58u, 0x102ae99cu},
        {0x1054de60u, 0x102aea38u},
        {0x1054de68u, 0x102aea58u},
        {0x1054de70u, 0x102ae9bcu},
        {0x1054de78u, 0x102aea70u},
        {0x1054de80u, 0x102ae9d4u},
        {0x1054de88u, 0x102aea88u},
        {0x1054de90u, 0x102aeaa0u},
        {0x1054de98u, 0x102ae9ecu},
    }};
    for (const auto& entry : kTailEntries) {
        writeGuestSafeString(entry.addr, entry.str);
    }
}

u32 startArchiveLoad034f5ca0(u8* owner, const u8* params) {
    botw::GuestLocal<std::array<u8, 112>> req{};
    u8* r = req->data();
    writeU8(r + 0x00u, 1u);
    writeU8(r + 0x01u, 1u);
    writeU8(r + 0x02u, 4u);
    writeU32(r + 0x04u, readU32(owner + 0x28u));
    writeU32(r + 0x08u, 0u);
    writeU32(r + 0x0cu, toGuestAddr(owner + 0xe4u));
    writeU32(r + 0x10u, 0u);
    writeU32(r + 0x14u, 0u);
    writeU32(r + 0x18u, 0u);
    writeU32(r + 0x1cu, 0x10263a00u);
    writeU32(r + 0x20u, 0x10263910u);
    writeU32(r + 0x24u, 0x102d03a8u);
    writeU8(r + 0x28u, readU8(params + 0x00u));
    writeU8(r + 0x29u, readU8(params + 0x01u));
    writeU8(r + 0x2au, readU8(params + 0x02u));
    writeU8(r + 0x2bu, readU8(params + 0x03u));
    writeU8(r + 0x2cu, readU8(params + 0x04u));
    writeU32(r + 0x30u, readU32(params + 0x08u));
    writeU32(r + 0x34u, readU32(params + 0x0cu));
    writeU32(r + 0x38u, readU32(params + 0x10u));
    writeU32(r + 0x3cu, 0x10263a00u);
    writeU32(r + 0x40u, 0x10263910u);
    writeU32(r + 0x44u, 0u);
    writeU32(r + 0x48u, 0x10263a00u);
    writeU32(r + 0x4cu, 0x10263910u);
    writeU32(r + 0x50u, 0u);
    writeU32(r + 0x54u, 0u);
    writeU32(r + 0x58u, 0u);
    writeU32(r + 0x5cu, 0u);
    writeU32(r + 0x60u, 0x10263a00u);
    writeU32(r + 0x64u, 0x10263910u);

    callVoid(0x030b0cb8u, r + 0x3cu, params + 0x14u);
    writeU32(r + 0x44u, readU32(params + 0x1cu));
    callVoid(0x030b0cb8u, r + 0x48u, params + 0x20u);
    writeU32(r + 0x50u, readU32(params + 0x28u));

    botw::GuestLocal<GuestSafeString> pathStr;
    pathStr->cstr = 0x102d06d0u;
    pathStr->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, r + 0x1cu, pathStr.ptr());

    botw::GuestLocal<std::array<u8, 24>> resultObj{};
    callVoid(0x036293f8u, resultObj.ptr());

    botw::GuestLocal<std::array<be<u32>, 3>> loadCtx{};
    (*loadCtx)[0] = 0u;
    (*loadCtx)[1] = toGuestAddr(req.ptr());
    (*loadCtx)[2] = toGuestAddr(resultObj.ptr());
    callVoid(0x037d9294u, readPtr(owner + 0x24u), loadCtx.ptr());

    if (readU32(resultObj->data() + 4u) == 3u) {
        callVoid(0x037fbff0u);
        botw::GuestLocal<be<u32>> errCode(4u);
        callVoid(0x034fbc28u, readPtr(params + 0x0cu), errCode.ptr());
        callVoid(0x03629580u, resultObj.ptr(), 2u);
        return 0u;
    }

    const u32 result = callU32(0x0362973cu, resultObj.ptr());
    callVoid(0x03629580u, resultObj.ptr(), 2u);
    return result;
}

void drawDebugMetricTriple03433764(u8* ctx, u8* param1, u8* outBuf, u8* state, u8* stylePtr,
                                   u8* labelStr, u8* defaultValPtr) {
    const s32 defaultVal = readS32(defaultValPtr);
    emitFormattedDebugMetric(ctx, param1, outBuf, stylePtr, labelStr, 0x102c5e28u, defaultVal);

    s32 val1 = readS32(state + 0x2ccu);
    if (val1 == -1) {
        val1 = readS32(defaultValPtr);
    }
    emitFormattedDebugMetric(ctx, param1, outBuf, stylePtr, labelStr, 0x102c5e3cu, val1);

    s32 val2 = readS32(state + 0x2dcu);
    if (val2 == -1) {
        val2 = readS32(defaultValPtr);
    }
    emitFormattedDebugMetric(ctx, param1, outBuf, stylePtr, labelStr, 0x102c5e4cu, val2);
}

void initHashTable03421694() {
    struct Entry {
        u32 dstAddr;
        u32 strAddr;
    };
    static constexpr std::array<Entry, 26> kHashes = {{
        {0x10553b18u, 0x102c3084u}, {0x10553b1cu, 0x102c3094u}, {0x10553b20u, 0x102c30acu},
        {0x10553b24u, 0x102c30f8u}, {0x10553b30u, 0x102c3108u}, {0x10553b34u, 0x102c3118u},
        {0x10553b38u, 0x102c3128u}, {0x10553b3cu, 0x102c3138u}, {0x10553b28u, 0x102c3148u},
        {0x10553b2cu, 0x102c308cu}, {0x10553b40u, 0x102c3154u}, {0x10553b44u, 0x102c3160u},
        {0x10553b48u, 0x102c316cu}, {0x10553b4cu, 0x102c317cu}, {0x10553b50u, 0x102c318cu},
        {0x10553b54u, 0x102c319cu}, {0x10553b58u, 0x102c30b4u}, {0x10553b5cu, 0x102c309cu},
        {0x10553b60u, 0x102c31acu}, {0x10553b64u, 0x102c30c4u}, {0x10553b68u, 0x102c30bcu},
        {0x10553b6cu, 0x102c30a4u}, {0x10553b70u, 0x102c30d0u}, {0x10553b74u, 0x102c31b8u},
        {0x10553b78u, 0x102c30dcu}, {0x10553b7cu, 0x102c30ecu},
    }};
    for (const auto& entry : kHashes) {
        writeGuestU32(entry.dstAddr, callU32(0x030c5d30u, guestPtr(entry.strAddr)));
    }
}

void registerShaderParamGroupA036b59b8(u8* owner, u8* paramA, u8* paramB) {
    for (u32 slotIdx = 7u; slotIdx <= 0xdu; ++slotIdx) {
        u8* mgr = readGuestPtr(readGuestU32(readGuestU32(0x1047bf14u) + 0x2c0u) + 0x4a4cu);
        const u32 slotVtbl = readU32(mgr + 0x130cu);
        const u32 slotVal = callU32(readGuestU32(slotVtbl + 0x1cu), mgr + 0x1308u, slotIdx);
        callVoid(0x03999c0cu, owner + 0x1110u, paramB, slotVal, paramA);
    }
}

void initPhysicsSystemHeaps037fd650(u8* owner, u8* heap, u8* subHeapArg) {
    callVoid(0x030deee8u, 1u);

    botw::GuestLocal<GuestSafeString> nameStr;
    nameStr->cstr = 0x10320f54u;
    nameStr->vtbl = 0x10263910u;
    callVoid(0x038dbe18u, readPtr(owner + 0x58u), heap, subHeapArg, 0x1e00000u, nameStr.ptr());

    u8* sub5c = readPtr(owner + 0x5cu);
    callVoid(0x03f7d028u, sub5c, readPtr(owner + 0x58u), 0u, 0u);
    writePtr(readPtr(owner + 0x5cu) + 0xad4u, readPtr(owner + 0x58u));

    nameStr->cstr = 0x10320f64u;
    nameStr->vtbl = 0x10263910u;
    writePtr(owner + 0x118u, callPtr(0x030a5fa0u, 0x20000u, nameStr.ptr(), heap, 4u, 1u, 1u));

    nameStr->cstr = 0x10320f74u;
    nameStr->vtbl = 0x10263910u;
    u8* heap2 = callPtr(0x030a8734u, 0x40000u, nameStr.ptr(), heap, 4u, 1u, 1u);
    writePtr(owner + 0x120u, heap2);
    writeU16(heap2 + 0x90u, static_cast<u16>(readU16(heap2 + 0x90u) | 2u));

    nameStr->cstr = 0x10320f88u;
    nameStr->vtbl = 0x10263910u;
    writePtr(owner + 0x124u, callPtr(0x030a5fa0u, 0x20000u, nameStr.ptr(), heap, 4u, 1u, 1u));

    const u32 heapVtbl = readU32(heap + 0x0cu);
    u8* allocMem = callPtr(readGuestU32(heapVtbl + 0x34u), heap, 0x4f28u, 0x10u);
    u8* physObj = nullptr;
    if (allocMem != nullptr) {
        u8* curSub = readPtr(owner + 0x5cu);
        physObj = callPtr(0x038dbd54u, allocMem, curSub, curSub, 0u, 5u);
    }
    writePtr(owner + 0xb0u, physObj);

    callVoid(0x03f923a0u);
    u8* curPhysObj = readPtr(owner + 0xb0u);
    const u32 physVtbl = readU32(curPhysObj);

    botw::GuestLocal<std::array<be<u32>, 2>> flagsBuf{};
    (*flagsBuf)[0] = 3u;
    (*flagsBuf)[1] = 3u;
    botw::GuestLocal<std::array<u8, 8>> scratchBuf{};
    u8* resPtr = callPtr(0x03f923b8u, scratchBuf.ptr(), 0x200000u, 0x8000u);
    u8* initRes = callPtr(readGuestU32(physVtbl + 0x14u), curPhysObj, resPtr, &(*flagsBuf)[1]);
    callVoid(0x037fd514u, owner, heap, initRes);
}

u32 loadResourceWithPrefix038fffcc(u8* owner, u8* strArg, u32 useSubPath) {
    botw::GuestLocal<std::array<u8, 140>> pathStr{};
    initFixedSafeString(pathStr->data(), 0x80u, 0x10336df4u);

    botw::GuestLocal<std::array<u8, 80>> loadReq{};
    if (useSubPath == 0u) {
        callVoid(readGuestU32(readGuestU32(0x10594ca4u) + 0x1cu), guestPtr(0x10594ca0u));
        u8* prefixCstr = readGuestPtr(0x10594ca0u);
        callVoid(readGuestU32(readU32(strArg + 4u) + 0x1cu), strArg);
        u8* argCstr = readPtr(strArg);
        callVoid(0x030b0e10u, pathStr.ptr(), guestPtr(0x10336e54u), prefixCstr, argCstr);
        callVoid(0x037e5bfcu, loadReq.ptr());
    } else {
        callVoid(readGuestU32(readGuestU32(0x10594c9cu) + 0x1cu), guestPtr(0x10594c98u));
        u8* prefixCstr = readGuestPtr(0x10594c98u);
        callVoid(readGuestU32(readU32(strArg + 4u) + 0x1cu), strArg);
        u8* argCstr = readPtr(strArg);
        u8* subCstr = callPtr(0x0359d3c4u, 0u);
        callVoid(0x030b0e10u, pathStr.ptr(), guestPtr(0x10336e60u), prefixCstr, subCstr, argCstr);
        callVoid(0x037e5bfcu, loadReq.ptr());
    }

    writeU32(loadReq->data() + 0x20u, 0x80u);
    botw::GuestLocal<GuestSafeString> extStr;
    extStr->cstr = 0x10336e4cu;
    extStr->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, loadReq->data() + 0x08u, extStr.ptr());

    writeU32(loadReq->data() + 0x04u, 2u);
    writeU8(loadReq->data() + 0x16u, 1u);
    writeU32(loadReq->data() + 0x38u,
             readGuestU32(readGuestU32(readGuestU32(0x1047c390u) + 0x30u) + 0x10u));

    if (useSubPath != 0u) {
        callVoid(0x0359cf10u, loadReq.ptr());
    }

    const u32 result = callU32(0x037e63a4u, owner + 0x9cu, pathStr.ptr(), loadReq.ptr(), 0u);
    callVoid(0x037e5be8u, loadReq.ptr(), 0u);
    return result;
}

void initShaderParamNodes035d7054(u8* owner, u8* paramArg) {
    botw::GuestLocal<GuestSafeString> strA;
    botw::GuestLocal<GuestSafeString> strB;
    botw::GuestLocal<GuestSafeString> strC;
    u8* parentNode = owner + 8u;

    initParamListNode(owner + 0xb0u, readGuestU32(0x1047ae9cu), 0x102edb50u, 0x102edb34u,
                      parentNode, strA, strB, strC);
    writeU8(owner + 0xbcu, 0u);

    initParamListNode(owner + 0xc0u, readGuestU32(0x1047ae84u), 0x102edb38u, 0x102edb70u,
                      parentNode, strC, strB, strA);
    writeU32(owner + 0xccu, readGuestU32(0x102ed45cu));

    initParamListNode(owner + 0xd0u, readGuestU32(0x1047aec0u), 0x102edb84u, 0x102edba8u,
                      parentNode, strC, strB, strA);
    writeU32(owner + 0xdcu, readGuestU32(0x102edb30u));

    initParamListNode(owner + 0xe0u, readGuestU32(0x1047aebcu), 0x102edbbcu, 0x102edb34u,
                      parentNode, strC, strB, strA);
    writeU8(owner + 0xecu, 0u);

    initParamListNode(owner + 0xf0u, readGuestU32(0x1047aea0u), 0x102edbe0u, 0x102edb70u,
                      parentNode, strC, strB, strA);
    writeU32(owner + 0xfcu, readGuestU32(0x102ed458u));

    callVoid(0x035d6a68u, owner, paramArg);
}

void initReflectedTypeInfos034d38b4() {
    struct TypeInfoSpec {
        u32 typeInfoAddr;
        u32 nameAddr;
        u32 size;
        u32 membersAddr;
        u32 memberCount;
        u32 parentNameAddr;
        u32 ctorAddr;
    };

    static constexpr std::array<TypeInfoSpec, 3> kSpecs = {{
        {0x105552b8u, 0x102cd740u, 0x0cu, 0x102cd624u, 4u, 0x102cd758u, 0x034d37d4u},
        {0x10555300u, 0x102cd74cu, 0x10u, 0x102cd684u, 4u, 0x102cd764u, 0x034d37d8u},
        {0x10555348u, 0x102cd770u, 0x1cu, 0x102cd6e4u, 3u, 0x102cd72cu, 0x034d37dcu},
    }};

    for (const auto& spec : kSpecs) {
        hk::registerHkClass(spec.typeInfoAddr, spec.nameAddr, 0u, spec.size, 0u, 0u, 0u, 0u,
                            spec.membersAddr, spec.memberCount, 0u, 0u, 0u, 0u);
        const u32 descAddr = spec.typeInfoAddr + 0x30u;
        writeGuestU32(descAddr + 0x00u, spec.nameAddr);
        writeGuestU32(descAddr + 0x04u, spec.parentNameAddr);
        writeGuestU32(descAddr + 0x08u, 0u);
        writeGuestU32(descAddr + 0x0cu, spec.ctorAddr);
        writeGuestU32(descAddr + 0x10u, 0u);
        writeGuestU32(descAddr + 0x14u, spec.size);
    }
}

void submitResourceRequest034f6504(u8* owner, u8* resArg) {
    botw::GuestLocal<std::array<u8, 104>> req{};
    u8* r = req->data();

    writeU8(r + 0x00u, 0u);
    writeU8(r + 0x01u, 1u);
    writeU8(r + 0x02u, 0u);
    writeU32(r + 0x04u, 0u);
    writeU32(r + 0x08u, 0u);
    writeU32(r + 0x0cu, 0u);
    writeU32(r + 0x10u, 0u);
    writeU32(r + 0x14u, 0u);
    writeU32(r + 0x18u, 0u);
    writeU32(r + 0x1cu, 0x10263a00u);
    writeU32(r + 0x20u, 0x10263910u);
    writeU32(r + 0x24u, 0x102d03a8u);
    writeU8(r + 0x28u, 1u);
    writeU8(r + 0x29u, 0u);
    writeU8(r + 0x2au, 0u);
    writeU8(r + 0x2bu, 1u);
    writeU8(r + 0x2cu, 0u);
    writeU32(r + 0x30u, 0u);
    writeU32(r + 0x34u, 0u);
    writeU32(r + 0x38u, 0u);
    writeU32(r + 0x3cu, 0x10263a00u);
    writeU32(r + 0x40u, 0x10263910u);
    writeU32(r + 0x44u, 0u);
    writeU32(r + 0x48u, 0x10263a00u);
    writeU32(r + 0x4cu, 0x10263910u);
    writeU32(r + 0x50u, 0u);
    writeU32(r + 0x54u, 0u);
    writeU32(r + 0x58u, 0u);
    writeU32(r + 0x5cu, 0u);
    writeU32(r + 0x60u, 0x10263a00u);
    writeU32(r + 0x64u, 0x10263910u);

    botw::GuestLocal<GuestSafeString> modeStr;
    if (callU32(0x034f19b4u, resArg) == 0u) {
        writeU8(r + 0x02u, 1u);
        modeStr->cstr = 0x102d0724u;
        modeStr->vtbl = 0x10263910u;
    } else {
        writeU8(r + 0x02u, 0u);
        modeStr->cstr = 0x102d071cu;
        modeStr->vtbl = 0x10263910u;
    }
    callVoid(0x030b0cb8u, r + 0x1cu, modeStr.ptr());

    writeU32(r + 0x04u, readU32(owner + 0x28u));
    writeU32(r + 0x0cu, toGuestAddr(owner + 0x104u));
    writeU32(r + 0x14u, toGuestAddr(owner + 0x164u));
    writeU32(r + 0x18u, toGuestAddr(owner + 0x134u));
    writeU8(r + 0x01u, 0u);
    writeU8(r + 0x00u, 1u);
    writeU32(r + 0x58u, toGuestAddr(resArg));

    botw::GuestLocal<std::array<be<u32>, 3>> submitCtx{};
    (*submitCtx)[0] = 0u;
    (*submitCtx)[1] = toGuestAddr(req.ptr());
    (*submitCtx)[2] = toGuestAddr(resArg + 0xd4u);
    callVoid(0x037d93b8u, readPtr(owner + 0x24u), submitCtx.ptr());
}

void initThreadMetricState03608264() {
    writeGuestU32(0x105584d8u, 0x008004efu);
    writeGuestU32(0x105584d0u, readGuestU32(0x102f9560u));
    writeGuestU32(0x105584d4u, readGuestU32(0x102f9564u));

    const u64 timeVal = callU64(0x040050a8u);
    writeGuestU32(0x105584c0u, static_cast<u32>(timeVal >> 32));
    writeGuestU32(0x105584c4u, static_cast<u32>(timeVal));
    writeGuestU32(0x105584c8u, 0u);
    writeGuestU32(0x105584ccu, 0u);

    u32 metricId = 1u;
    if (readGuestU32(0x10486770u) == 0u) {
        writeGuestU32(0x10486770u, 1u);
    } else {
        metricId = readGuestU32(0x10490b54u) + 1u;
    }

    writeGuestU32(0x105584dcu, metricId);
    writeGuestU32(0x105584e0u, 0x102f9568u);
    writeGuestU32(0x105584e4u, 0x102f9294u);
    writeGuestU32(0x105584e8u, 0x45u);
    writeGuestU32(0x105584ecu, 0xcu);
    writeGuestU32(0x105584f0u, 0x46u);
    writeGuestU32(0x105584f4u, 0xcu);
    writeGuestU32(0x105584f8u, 0x47u);
    writeGuestU32(0x105584fcu, 0xcu);
    writeGuestU32(0x10558500u, 0x48u);
    writeGuestU32(0x10558504u, 0xcu);
    writeGuestU32(0x10558508u, 0x1055890cu);
    writeGuestU32(0x10490b54u, metricId);
}

BOTW_EXPORT(0x0397b510, &initRenderTextureAndBuffers0397b510);
BOTW_EXPORT(0x0330e7c4, &writeGdtDebugParams0330e7c4);
BOTW_EXPORT(0x033199cc, &initStaticSafeStrings033199cc);
BOTW_EXPORT(0x034f5ca0, &startArchiveLoad034f5ca0);
BOTW_EXPORT(0x03433764, &drawDebugMetricTriple03433764);
BOTW_EXPORT(0x03421694, &initHashTable03421694);
BOTW_EXPORT(0x036b59b8, &registerShaderParamGroupA036b59b8);
BOTW_EXPORT(0x037fd650, &initPhysicsSystemHeaps037fd650);
BOTW_EXPORT(0x038fffcc, &loadResourceWithPrefix038fffcc);
BOTW_EXPORT(0x035d7054, &initShaderParamNodes035d7054);
BOTW_EXPORT(0x034d38b4, &initReflectedTypeInfos034d38b4);
BOTW_EXPORT(0x034f6504, &submitResourceRequest034f6504);
BOTW_EXPORT(0x03608264, &initThreadMetricState03608264);

} // namespace ksys
