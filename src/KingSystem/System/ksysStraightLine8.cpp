#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <utility>

namespace {

struct GuestSafeString {
    be<u32> cstr;
    be<u32> vtbl;
};

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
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
    const u32 target = static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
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

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(p));
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) { return *reinterpret_cast<const gptr<u8>*>(p); }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<be<f32>*>(p) = v; }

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

template <typename... Args> [[maybe_unused]] inline f32 callF32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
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

[[maybe_unused]] inline u8* lookupShaderEntry(u8* paramMgr, u32 nameAddr) {
    botw::GuestLocal<GuestSafeString> nameStr;
    nameStr->cstr = nameAddr;
    nameStr->vtbl = 0x10263910u;
    const u32 idx = callU32(0x03a7dc28u, paramMgr, nameStr.ptr());
    if (static_cast<s32>(idx) < 0 || readU32(paramMgr + 0x1cu) <= idx) {
        return nullptr;
    }
    return readPtr(paramMgr + 0x20u) + idx * 0xacu;
}

[[maybe_unused]] inline void bindFourSlotShader(u8* paramMgr, u8* resArg, u32 progNameAddr,
                                                const std::array<u32, 4>& slots,
                                                const std::array<u32, 4>& slotNames,
                                                u32 outNameAddr) {
    u8* entry = lookupShaderEntry(paramMgr, progNameAddr);
    callVoid(0x03a7b300u, entry, 4u, resArg);

    botw::GuestLocal<GuestSafeString> nameStr;
    for (u32 i = 0u; i < 4u; ++i) {
        nameStr->cstr = slotNames[i];
        nameStr->vtbl = 0x10263910u;
        callVoid(0x03a7b4d4u, entry, slots[i], nameStr.ptr());
    }

    callVoid(0x03a7b7e8u, entry, 1u, resArg);
    nameStr->cstr = outNameAddr;
    nameStr->vtbl = 0x10263910u;
    callVoid(0x03a7b9bcu, entry, 0u, nameStr.ptr());
}

[[maybe_unused]] inline void emitFormattedDebugMetric(u8* ctx, u8* param1, u8* modelObj,
                                                      u32 styleWord, u8* labelStr, u32 fmtStrAddr,
                                                      s32 metricIntVal) {
    callVoid(readGuestU32(readU32(labelStr + 0x04u) + 0x1cu), labelStr);
    botw::GuestLocal<std::array<u8, 80>> formattedStr{};
    callVoid(0x0343f684u, formattedStr.ptr(), guestPtr(fmtStrAddr), readPtr(labelStr));
    botw::GuestLocal<be<u32>> handleOut{};
    *handleOut = callU32(0x0398a7bcu, modelObj, 1u, formattedStr.ptr());
    const f32 metricVal = static_cast<f32>(static_cast<f64>(metricIntVal));
    callVoid(0x034332b0u, metricVal, ctx, param1, modelObj, styleWord, handleOut.ptr());
}

[[maybe_unused]] inline void resetBoneTransform(u8* modelObj, u32 boneNameAddr, u32 errFmtAddr,
                                                bool passVecToSetter) {
    if (modelObj == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 48>> xform{};
    callVoid(0x020225b4u, xform.ptr(), guestPtr(0x10554274u));

    botw::GuestLocal<GuestSafeString> boneName;
    boneName->cstr = boneNameAddr;
    boneName->vtbl = 0x10263910u;

    const u32 vtbl = readU32(modelObj + 0x74u);
    const s32 boneIdx = callS32(readGuestU32(vtbl + 0x3cu), modelObj, boneName.ptr());
    if (boneIdx < 0) {
        botw::GuestLocal<GuestSafeString> modelName;
        callVoid(readGuestU32(vtbl + 0x2cu), modelObj, modelName.ptr());
        callVoid(readGuestU32(static_cast<u32>(modelName->vtbl) + 0x1cu), modelName.ptr());
        botw::GuestLocal<std::array<u8, 268>> errMsg{};
        callVoid(0x0343f4ecu, errMsg.ptr(), guestPtr(errFmtAddr),
                 guestPtr(static_cast<u32>(modelName->cstr)));
        return;
    }

    botw::GuestLocal<std::array<u8, 48>> mtx{};
    botw::GuestLocal<std::array<u8, 12>> vec{};
    callVoid(readGuestU32(vtbl + 0x64u), modelObj, mtx.ptr(), vec.ptr(), boneIdx);
    callVoid(0x03c6fe90u, xform.ptr(), mtx.ptr(), mtx.ptr());

    u8* m = mtx->data();
    writeU32(m + 0x0cu, readGuestU32(0x10549dd0u));
    writeU32(m + 0x1cu, readGuestU32(0x10549dd4u));
    writeU32(m + 0x2cu, readGuestU32(0x10549dd8u));

    if (passVecToSetter) {
        callVoid(readGuestU32(vtbl + 0x4cu), modelObj, mtx.ptr(), vec.ptr(), boneIdx);
    } else {
        callVoid(readGuestU32(vtbl + 0x54u), modelObj, mtx.ptr(), boneIdx);
    }
}

[[maybe_unused]] inline void submitResourceClear(u8* owner, u8* arg, u8 flagByte, u32 strAddr) {
    u8* mgr = readPtr(readPtr(owner + 0xe4u) + 0x12cu);
    callVoid(0x03627c5cu, mgr, 5u);
    callVoid(0x03627c5cu, mgr, 4u);
    callVoid(0x03627c5cu, mgr, 3u);

    botw::GuestLocal<std::array<u8, 56>> req{};
    u8* r = req->data();
    writeU8(r + 0x00u, 1u);
    writeU8(r + 0x01u, flagByte);
    writeU8(r + 0x02u, 9u);
    writeU32(r + 0x04u, readU32(owner + 0xe8u));
    writeU32(r + 0x08u, 0u);
    writeU32(r + 0x0cu, toGuestAddr(owner + 0x22cu));
    writeU32(r + 0x10u, 0u);
    writeU32(r + 0x14u, 0u);
    writeU32(r + 0x18u, 0u);
    writeU32(r + 0x1cu, 0x10263a00u);
    writeU32(r + 0x20u, 0x10263910u);
    writeU32(r + 0x24u, 0x1031f80cu);
    writeU8(r + 0x28u, 0u);
    writeU32(r + 0x2cu, 0xffffffffu);
    writeU32(r + 0x30u, 0x10263a00u);
    writeU32(r + 0x34u, 0x10263910u);

    botw::GuestLocal<GuestSafeString> strTmp;
    strTmp->cstr = strAddr;
    strTmp->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, r + 0x1cu, strTmp.ptr());

    writeU8(r + 0x28u, 0u);
    writeU32(r + 0x2cu, 0xffffffffu);
    callVoid(0x030b0cb8u, r + 0x30u, readPtr(arg + 0x0cu) + 0x10u);

    botw::GuestLocal<std::array<be<u32>, 3>> wrapper{};
    (*wrapper)[0] = 0u;
    (*wrapper)[1] = toGuestAddr(r);
    (*wrapper)[2] = 0u;
    callVoid(0x037d9294u, readPtr(owner + 0xf8u), wrapper.ptr());
}

} // namespace

namespace ksys {

void bindShaderParams038a2648(u8* paramMgr, u8* resArg) {
    bindFourSlotShader(paramMgr, resArg, 0x1032fd24u, {0u, 1u, 2u, 3u},
                       {0x1032fd14u, 0x1032fd1cu, 0x1032fd34u, 0x1032fd40u}, 0x1032fd4cu);
}

void bindShaderParams038bfacc(u8* paramMgr, u8* resArg) {
    bindFourSlotShader(paramMgr, resArg, 0x1033207cu, {2u, 0u, 1u, 3u},
                       {0x10332090u, 0x10332070u, 0x10332068u, 0x1033209cu}, 0x103320acu);
}

void applyModelParamPair03433944(u8* ctx, u8* param1, u8* modelObj, u8* owner, u8* stylePtr,
                                 u8* labelStr, u8* countPtr) {
    const u32 styleWord = readU32(stylePtr);
    emitFormattedDebugMetric(ctx, param1, modelObj, styleWord, labelStr, 0x102c5e5cu,
                             readS32(countPtr));
    s32 count = readS32(owner + 0x30cu);
    if (count == -1) {
        count = readS32(countPtr);
    }
    emitFormattedDebugMetric(ctx, param1, modelObj, styleWord, labelStr, 0x102c5e70u, count);
}

void initSystemGlobals03554760() {
    writeGuestU32(0x105561fcu, readGuestU32(0x102e13acu));
    writeGuestU32(0x10556200u, readGuestU32(0x102e13b0u));
    writeGuestU32(0x10556204u, 0x008004efu);

    const u64 ticks = callU64(0x040050a8u);
    writeGuestU32(0x105561e8u, static_cast<u32>(ticks >> 32));
    writeGuestU32(0x105561ecu, static_cast<u32>(ticks));

    writeGuestU32(0x105561f0u, 0u);
    writeGuestU32(0x105561f4u, 0u);
    writeGuestU32(0x105561f8u, 0u);
    writeGuestU32(0x10556258u, 0u);
    writeGuestU32(0x105561e0u, 0x102e13c4u);
    writeGuestU32(0x105561e4u, 0x10263910u);
    callVoid(0x0420cbd8u, guestPtr(0x10556248u), 2u, 8u, 0x03554e10u);

    writeGuestU32(0x10556208u, 0x102e13bcu);
    writeGuestU32(0x1055620cu, 0x10263910u);
    writeGuestU32(0x10556210u, 0x102e13f4u);
    writeGuestU32(0x10556214u, 0x10263910u);
    writeGuestU32(0x10556218u, 0x102e13e4u);
    writeGuestU32(0x1055621cu, 0x10263910u);
    writeGuestU32(0x10556220u, 0x102e13ccu);
    writeGuestU32(0x10556224u, 0x10263910u);
    writeGuestU32(0x10556228u, 0x102e13d8u);
    writeGuestU32(0x1055622cu, 0x10263910u);
    writeGuestU32(0x10556230u, 0x102e13b4u);
    writeGuestU32(0x10556234u, 0x10263910u);
    callVoid(0x0420cbd8u, guestPtr(0x10556238u), 2u, 8u, 0x03554e10u);
}

void formatAndApplyTag031c786c(u8* owner, u8* outIter, u8* strA, u8* strB) {
    botw::GuestLocal<std::array<u8, 268>> buf{};
    initFixedSafeString(buf->data(), 0x100u, 0x10290aa0u);

    const u8 nul = static_cast<u8>(readGuestU8(0x10263a00u));
    const u8 b0 = readU8(readPtr(strB));
    callVoid(readGuestU32(readU32(strA + 0x04u) + 0x1cu), strA);
    u8* ptrA = readPtr(strA);

    if (b0 == nul) {
        callVoid(readGuestU32(readU32(strA + 0x04u) + 0x1cu), strA);
        callVoid(0x030b0e10u, buf.ptr(), guestPtr(0x10290b08u), ptrA, readPtr(strA));
    } else {
        callVoid(readGuestU32(readU32(strB + 0x04u) + 0x1cu), strB);
        callVoid(0x030b0e10u, buf.ptr(), guestPtr(0x10290b08u), ptrA, readPtr(strB));
    }

    callVoid(readGuestU32(readU32(buf->data() + 0x04u) + 0x1cu), buf.ptr());
    callVoid(0x0396c2bcu, readPtr(owner + 0x10u), outIter, readPtr(buf->data()));
}

void drawDebugRange037010c8(u8* owner, u8* drawCtx, u8* vecArg, u8* paramArg) {
    const f32 rawVal = callF32(0x0370440cu, readPtr(owner + 0x24u));
    f32 diff = readGuestF32(0x1030a4f4u) - rawVal;
    const f32 minVal = readGuestF32(0x1030a440u);
    const f32 maxVal = readGuestF32(0x1030a44cu);

    botw::GuestLocal<std::array<be<u32>, 4>> vec4{};
    (*vec4)[0] = readU32(vecArg + 0x00u);
    (*vec4)[1] = readU32(vecArg + 0x04u);
    (*vec4)[2] = readU32(vecArg + 0x08u);
    (*vec4)[3] = readU32(vecArg + 0x0cu);

    botw::GuestLocal<std::array<be<u32>, 4>> color{};
    (*color)[0] = readGuestU32(0x1054a52cu);
    (*color)[1] = readGuestU32(0x1054a530u);
    (*color)[2] = readGuestU32(0x1054a534u);
    (*color)[3] = readGuestU32(0x1054a538u);

    if (diff < minVal) {
        callVoid(0x036fcaa4u, maxVal, minVal * minVal, drawCtx, 0u, vec4.ptr(), paramArg,
                 color.ptr());
        return;
    }

    if (diff > maxVal) {
        diff = maxVal;
    }
    callVoid(0x036fcaa4u, maxVal, diff * diff, drawCtx, 0u, vec4.ptr(), paramArg, color.ptr());
}

void clearSlotBitAndReset037dd250(u8* owner, u8* tagPtr, u8* bitPtr) {
    const u32 tag = readU32(tagPtr);
    const u32 shift = readU32(bitPtr) & 0x3fu;
    const u32 mask = (shift < 32u) ? ((1u << shift) & 0xffu) : 0u;
    const u8 updated = static_cast<u8>(readU8(owner + 0x88u) & ~mask);
    writeU8(owner + 0x88u, updated);
    if (updated != 0u) {
        return;
    }

    u8* mgr = readPtr(owner + 0x40u);
    u8* elem = readPtr(mgr + 0x08u);
    if (0x14u < readU32(mgr + 0x04u)) {
        elem += 0x14u * 0xa0u;
    }
    const u32 val = callU32(readGuestU32(readU32(elem) + 0x14u), elem) & 0xffu;

    botw::GuestLocal<be<u32>> slotId0(0x11u);
    callVoid(0x0357a9ccu, readPtr(owner + 0x40u), slotId0.ptr(), val);
    botw::GuestLocal<be<u32>> slotId1(0x12u);
    callVoid(0x0357a9ccu, readPtr(owner + 0x40u), slotId1.ptr(), val);
    botw::GuestLocal<be<u32>> slotId2(0x13u);
    callVoid(0x0357a9ccu, readPtr(owner + 0x40u), slotId2.ptr(), val);
    botw::GuestLocal<be<u32>> slotId3(0x15u);
    callVoid(0x0357a9ccu, readPtr(owner + 0x40u), slotId3.ptr(), val);
    botw::GuestLocal<be<u32>> slotId4(0x14u);
    callVoid(0x0357a9ccu, readPtr(owner + 0x40u), slotId4.ptr(), 0u);
    botw::GuestLocal<be<u32>> slotId5(0x23u);
    callVoid(0x0357a9ccu, readPtr(owner + 0x40u), slotId5.ptr(), 0u);

    botw::GuestLocal<be<u32>> tagOut(tag);
    callVoid(0x0357565cu, readPtr(owner + 0x4cu), tagOut.ptr());
}

void registerActorEffect033b6210(u8* actor) {
    u8* nameSafeStr = callPtr(readGuestU32(readU32(actor + 0xe8u) + 0x4fcu), actor);
    botw::GuestLocal<GuestSafeString> nameStr;
    nameStr->cstr = readU32(nameSafeStr);
    nameStr->vtbl = 0x10263910u;

    const u8 nul = static_cast<u8>(readGuestU8(0x10263a00u));
    if (readU8(guestPtr(static_cast<u32>(nameStr->cstr))) == nul) {
        return;
    }

    const u32 ctxVal = callU32(0x030a9eb8u, readGuestPtr(0x1046c8b0u), actor);
    botw::GuestLocal<be<u32>> zeroOut(0u);
    botw::GuestLocal<std::array<u8, 200>> params{};
    callVoid(0x031f9818u, params.ptr());
    writeU32(params->data() + 0xc4u, 0x102ba8d8u);

    if (((readU32(actor + 0x364u) >> 9) & 1u) != 0u) {
        botw::GuestLocal<u8> flagVal(1u);
        botw::GuestLocal<GuestSafeString> keyA;
        keyA->cstr = 0x102ba920u;
        keyA->vtbl = 0x10263910u;
        callVoid(0x031f9870u, params.ptr(), flagVal.ptr(), keyA.ptr(), 1u, 3u);
    }

    botw::GuestLocal<be<u32>> modeVal(2u);
    botw::GuestLocal<GuestSafeString> keyB;
    keyB->cstr = 0x102ba924u;
    keyB->vtbl = 0x10263910u;
    callVoid(0x031f9870u, params.ptr(), modeVal.ptr(), keyB.ptr(), 4u, 0u);

    callVoid(readGuestU32(static_cast<u32>(nameStr->vtbl) + 0x1cu), nameStr.ptr());
    callVoid(0x037b5e8cu, readGuestPtr(0x1047c2b8u), guestPtr(static_cast<u32>(nameStr->cstr)),
             ctxVal, actor + 0x720u, zeroOut.ptr(), 0u, 2u);
}

void resetBoneTransformA03438084(u8* unusedOwner, u8* modelObj) {
    (void)unusedOwner;
    resetBoneTransform(modelObj, 0x102c6068u, 0x102c6060u, false);
}

void resetBoneTransformB03439f20(u8* unusedOwner, u8* modelObj) {
    (void)unusedOwner;
    resetBoneTransform(modelObj, 0x102c6188u, 0x102c6180u, false);
}

void initMatrixTable036bbd48(f32 angle, u8* outBuf) {
    const f32 scale = readGuestF32(0x103059a4u);
    const f32 a = (angle + readGuestF32(0x103059a8u)) * scale;
    const f32 b = -(angle * scale);
    const u32 zeroBits = readGuestU32(0x10305870u);
    const u32 oneBits = readGuestU32(0x1030586cu);

    for (u32 i = 0u; i < 64u; ++i) {
        writeU32(outBuf + i * 4u, zeroBits);
    }

    writeU32(outBuf + 0x14u, oneBits);

    writeF32(outBuf + 0x50u, b);
    writeF32(outBuf + 0x54u, a);
    writeF32(outBuf + 0x58u, a);
    writeF32(outBuf + 0x5cu, b);

    writeF32(outBuf + 0x84u, b);
    writeF32(outBuf + 0x94u, a);
    writeF32(outBuf + 0xa4u, a);
    writeF32(outBuf + 0xb4u, b);

    const f32 aa = a * a;
    const f32 bb = b * b;
    const f32 ab = a * b;

    writeF32(outBuf + 0xc0u, bb);
    writeF32(outBuf + 0xc4u, ab);
    writeF32(outBuf + 0xc8u, ab);
    writeF32(outBuf + 0xccu, bb);
    writeF32(outBuf + 0xd0u, ab);
    writeF32(outBuf + 0xd4u, aa);
    writeF32(outBuf + 0xd8u, aa);
    writeF32(outBuf + 0xdcu, ab);
    writeF32(outBuf + 0xe0u, ab);
    writeF32(outBuf + 0xe4u, aa);
    writeF32(outBuf + 0xe8u, aa);
    writeF32(outBuf + 0xecu, ab);
    writeF32(outBuf + 0xf0u, bb);
    writeF32(outBuf + 0xf4u, ab);
    writeF32(outBuf + 0xf8u, ab);
    writeF32(outBuf + 0xfcu, bb);
}

void dispatchConfigEntry038cafa8(u8* owner, u8* configData) {
    botw::GuestLocal<std::array<u8, 260>> entries{};
    callVoid(0x0420cbd8u, entries.ptr(), 0x10u, 0x10u, 0x038cb2b8u);

    botw::GuestLocal<GuestSafeString> keyA;
    keyA->cstr = readGuestU32(0x10332370u);
    keyA->vtbl = readGuestU32(0x10332374u);

    if (callU32(0x0370f4fcu, configData, 0x3cu, 0u, keyA.ptr(), 1u) != 0u) {
        callVoid(0x038caa68u, owner);
        callVoid(0x0420cd64u, entries.ptr(), 0x10u, 0x10u, 0x038cb328u, 0u, 0u);
        return;
    }

    botw::GuestLocal<GuestSafeString> keyB;
    keyB->cstr = readGuestU32(0x10332378u);
    keyB->vtbl = readGuestU32(0x1033237cu);

    if (callU32(0x0370f62cu, configData, entries.ptr(), 9u, keyB.ptr(), 1u) != 0u) {
        callVoid(0x038cad60u, owner, entries.ptr());
        callVoid(0x0420cd64u, entries.ptr(), 0x10u, 0x10u, 0x038cb328u, 0u, 0u);
        return;
    }

    botw::GuestLocal<be<u32>> zeroVal(0u);
    callVoid(0x038cacecu, owner, zeroVal.ptr());
    callVoid(0x0420cd64u, entries.ptr(), 0x10u, 0x10u, 0x038cb328u, 0u, 0u);
}

void resetBoneTransformC03438aa8(u8* unusedOwner, u8* modelObj) {
    (void)unusedOwner;
    resetBoneTransform(modelObj, 0x102c6100u, 0x102c60f8u, true);
}

void resetActorTintA03303784(u8* actor) {
    if ((readU8(actor + 0xd70u) & 1u) != 0u) {
        callVoid(0x0379a7a8u, actor);
    }
    writeU8(actor + 0xd70u, 0u);
    callVoid(0x0385a894u, actor + 0x548u);
    callVoid(0x03798804u, actor, actor + 0x548u);
    writeU32(actor + 0xd68u, 0u);

    const f32 denom = readGuestF32(0x102acc60u);
    botw::GuestLocal<std::array<be<f32>, 4>> color{};
    (*color)[0] = static_cast<f32>(static_cast<f64>(readU8(actor + 0xd68u))) / denom;
    (*color)[1] = static_cast<f32>(static_cast<f64>(readU8(actor + 0xd69u))) / denom;
    (*color)[2] = static_cast<f32>(static_cast<f64>(readU8(actor + 0xd6au))) / denom;
    (*color)[3] = static_cast<f32>(static_cast<f64>(readU8(actor + 0xd6bu))) / denom;

    callVoid(0x033ed9b8u, readGuestPtr(0x1046f37cu), readU32(actor + 0x330u), color.ptr());
    writeU32(actor + 0xd6cu, readGuestU32(0x102acc5cu));
    callVoid(0x033ee66cu, readGuestPtr(0x1046f37cu), readU32(actor + 0x330u));
}

void bindShaderParams0340e074(u8* unusedOwner, u8* paramMgr, u8* resArg) {
    (void)unusedOwner;
    u8* entry = lookupShaderEntry(paramMgr, 0x102c0e08u);
    callVoid(0x03a7b08cu, entry, 2u, resArg);

    botw::GuestLocal<GuestSafeString> nameStr;
    nameStr->cstr = 0x102c0de8u;
    nameStr->vtbl = 0x10263910u;
    callVoid(0x03a7b260u, entry, 0u, nameStr.ptr());

    nameStr->cstr = 0x102c0e18u;
    nameStr->vtbl = 0x10263910u;
    callVoid(0x03a7b260u, entry, 1u, nameStr.ptr());

    callVoid(0x03a7ae18u, entry, 2u, resArg);

    nameStr->cstr = 0x102c0dfcu;
    nameStr->vtbl = 0x10263910u;
    callVoid(0x03a7afecu, entry, 0u, nameStr.ptr());

    nameStr->cstr = 0x102c0e24u;
    nameStr->vtbl = 0x10263910u;
    callVoid(0x03a7afecu, entry, 1u, nameStr.ptr());
}

void initModelUnit03606f48(u8* unit, u8* initArg) {
    callVoid(0x03603c24u);
    writeU8(unit + 0x184u, readU8(unit + 0x94u));
    writeU8(unit + 0x185u, readU8(unit + 0x9cu));

    const u32 vtbl = readU32(unit + 0x0cu);
    callVoid(readGuestU32(vtbl + 0x38cu), unit);
    callVoid(readGuestU32(vtbl + 0x394u), unit, initArg);
    callVoid(readGuestU32(vtbl + 0x3a4u), unit);

    callVoid(0x0360691cu, unit, readU32(unit + 0x18u));
    callVoid(0x03606e18u, unit, initArg, readU32(unit + 0x18u));
    callVoid(0x03606ed4u, unit, initArg);
    callVoid(readGuestU32(readU32(unit + 0x0cu) + 0x2ecu), unit, initArg);

    const u32 val = callU32(0x0339257cu);
    callVoid(0x03603b78u, unit, val);
    callVoid(readGuestU32(readU32(unit + 0x0cu) + 0x384u), unit, initArg);

    writeU16(unit + 0x182u, static_cast<u16>(readU16(unit + 0x182u) | 0x1fu));
    const u32 flag = callU32(0x033924dcu, readPtr(unit + 0x74u)) & 0xffu;
    if (flag == 1u) {
        writeU16(unit + 0x182u, static_cast<u16>(readU16(unit + 0x182u) & 0xffdfu));
        writeU8(unit + 0x180u, 0u);
    } else {
        writeU16(unit + 0x182u, static_cast<u16>(readU16(unit + 0x182u) | 0x20u));
        writeU8(unit + 0x180u, 0u);
    }
}

void initTextureSampler038ad834(u8* dst, u8* src) {
    const u32 tag = readU32(src + 0x00u);
    callVoid(0x03a837f4u, dst + 0x04u, 3u, tag);
    callVoid(0x03a83d34u, dst + 0x04u, 6u, 4u, 0u, 1u);
    callVoid(0x03a83d34u, dst + 0x04u, 6u, 3u, 0u, 1u);
    callVoid(0x03a83d34u, dst + 0x04u, 6u, 1u, 0u, 1u);
    callVoid(0x03a83958u, dst + 0x04u, tag, 2u, 1u);

    writeU8(dst + 0x25u, 0u);
    writeU16(dst + 0xc4u, 8u);
    writeU32(dst + 0x08u, readU32(dst + 0x18u) + readU32(dst + 0x1cu));
    if (readU8(src + 0x14u) != 0u) {
        writeU16(dst + 0xc4u, 0x28u);
    }

    callVoid(0x030b0f34u, dst + 0x30u, guestPtr(0x10330cd9u), readU32(src + 0x0cu));
    writeU32(dst + 0xb0u, readU32(src + 0x08u));
    writeU32(dst + 0xb4u, readU32(src + 0x0cu));
    writeU32(dst + 0xb8u, readU32(src + 0x10u));
    writeU32(dst + 0xbcu, readU32(src + 0x18u));
    writeU32(dst + 0xc0u, readU32(src + 0x1cu));

    if (readU8(src + 0x14u) != 0u) {
        writeU16(dst + 0xc4u, static_cast<u16>(readU16(dst + 0xc4u) | 5u));
    }
}

void resetActorTintB033048c4(u8* actor) {
    if (((readU8(actor + 0x55cu) >> 2) & 1u) != 0u) {
        callVoid(0x0379a7a8u, actor);
    }
    writeU32(actor + 0x554u, 0u);
    writeU32(actor + 0x364u, readU32(actor + 0x364u) & 0xffffffdfu);

    const f32 denom = readGuestF32(0x102ad1d0u);
    botw::GuestLocal<std::array<be<f32>, 4>> color{};
    (*color)[0] = static_cast<f32>(static_cast<f64>(readU8(actor + 0x554u))) / denom;
    (*color)[1] = static_cast<f32>(static_cast<f64>(readU8(actor + 0x555u))) / denom;
    (*color)[2] = static_cast<f32>(static_cast<f64>(readU8(actor + 0x556u))) / denom;
    (*color)[3] = static_cast<f32>(static_cast<f64>(readU8(actor + 0x557u))) / denom;

    writeU8(actor + 0x55cu, 3u);
    callVoid(0x033ed9b8u, readGuestPtr(0x1046f37cu), readU32(actor + 0x330u), color.ptr());
    writeU32(actor + 0x558u, readGuestU32(0x102ad1ccu));
    callVoid(0x033ee66cu, readGuestPtr(0x1046f37cu), readU32(actor + 0x330u));
}

void formatObjectLabel0338da40(u8* obj, u8* outStr, u8* arg) {
    botw::GuestLocal<std::array<u8, 44>> strA{};
    initFixedSafeString(strA->data(), 0x20u, 0x102b7ee8u);

    botw::GuestLocal<std::array<u8, 44>> strB{};
    initFixedSafeString(strB->data(), 0x20u, 0x102b7ee8u);

    const u32 vtbl = readU32(obj + 0x00u);
    callVoid(readGuestU32(vtbl + 0x44u), obj, strA.ptr(), arg);
    callVoid(readGuestU32(readU32(obj + 0x00u) + 0x4cu), obj, strB.ptr(), arg);

    callVoid(readGuestU32(readU32(strA->data() + 0x04u) + 0x1cu), strA.ptr());
    u8* ptrA = readPtr(strA->data());
    callVoid(readGuestU32(readU32(strB->data() + 0x04u) + 0x1cu), strB.ptr());
    u8* ptrB = readPtr(strB->data());
    callVoid(readGuestU32(readU32(strB->data() + 0x04u) + 0x1cu), strB.ptr());

    callVoid(0x030b0e10u, outStr, guestPtr(0x102b7f98u), ptrA, ptrB, readPtr(strB->data()));
}

u8* ctor03595cec(u8* self, u8* heap) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x5b4u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03795650u, self, heap);
    writeU32(self + 0x0e8u, 0x102e72d0u);
    writeU32(self + 0x000u, 0x102e7770u);
    writeU32(self + 0x0ecu, 0x102e7798u);
    writeU32(self + 0x0f0u, 0x102e7780u);
    writeU32(self + 0x53cu, 0u);

    const u32 c0 = readGuestU32(0x10549dd0u);
    const u32 c1 = readGuestU32(0x10549dd4u);
    const u32 c2 = readGuestU32(0x10549dd8u);
    writeU32(self + 0x540u, c0);
    writeU32(self + 0x544u, c1);
    writeU32(self + 0x548u, c2);
    writeU32(self + 0x54cu, c0);
    writeU32(self + 0x550u, c1);
    writeU32(self + 0x554u, c2);
    writeU32(self + 0x558u, c0);
    writeU32(self + 0x55cu, c1);
    writeU32(self + 0x560u, c2);
    writeU32(self + 0x564u, 0u);

    callVoid(0x030bb49cu, self + 0x568u);
    writeU32(self + 0x5a8u, 0u);
    writePtr(self + 0x164u, self);
    writeU16(self + 0x16au, 0xffffu);
    writeU32(self + 0x10cu, 0xfu);
    writeU16(self + 0x168u, 0u);
    writeU32(self + 0x5b0u, 0u);
    writeU32(self + 0x5acu, 0u);
    writeU32(self + 0x16cu, 0x037a7cb8u);
    writeU8(self + 0x5a4u, 0u);
    writeU32(self + 0x080u, 0u);

    callVoid(0x0359690cu, readGuestPtr(readGuestU32(0x1047c390u) + 0x50u), self);
    return self;
}

void submitArchiveTask034f66c8(u8* owner, u8* arg) {
    botw::GuestLocal<std::array<u8, 104>> req{};
    u8* r = req->data();
    writeU8(r + 0x00u, 1u);
    writeU8(r + 0x01u, 1u);
    writeU8(r + 0x02u, 6u);
    writeU32(r + 0x04u, readU32(owner + 0x28u));
    writeU32(r + 0x08u, 0u);
    writeU32(r + 0x0cu, toGuestAddr(owner + 0x104u));
    writeU32(r + 0x10u, 0u);
    writeU32(r + 0x14u, toGuestAddr(owner + 0x164u));
    writeU32(r + 0x18u, toGuestAddr(owner + 0x134u));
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
    writeU32(r + 0x58u, toGuestAddr(arg));
    writeU32(r + 0x5cu, 0u);
    writeU32(r + 0x60u, 0x10263a00u);
    writeU32(r + 0x64u, 0x10263910u);

    botw::GuestLocal<GuestSafeString> strTmp;
    strTmp->cstr = 0x102d0734u;
    strTmp->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, r + 0x1cu, strTmp.ptr());

    botw::GuestLocal<std::array<be<u32>, 3>> wrapper{};
    (*wrapper)[0] = 0u;
    (*wrapper)[1] = toGuestAddr(r);
    (*wrapper)[2] = toGuestAddr(arg + 0xd4u);
    callVoid(0x037d9294u, readPtr(owner + 0x24u), wrapper.ptr());
    callVoid(0x037fbff0u);
}

void submitResourceClearA037ec680(u8* owner, u8* arg) {
    submitResourceClear(owner, arg, 0u, 0x1031fbc0u);
}

void submitResourceClearB037efb78(u8* owner, u8* arg) {
    submitResourceClear(owner, arg, 1u, 0x1031fd54u);
}

void submitPhysicsShape03814efc(u8* owner, u8* arg) {
    botw::GuestLocal<std::array<u8, 132>> shape{};
    u8* s = shape->data();

    const u32 cZero = readGuestU32(0x10321fc0u);
    const u32 cA = readGuestU32(0x10321fc4u);
    const u32 cB = readGuestU32(0x10321fc8u);
    const u32 cC = readGuestU32(0x10321fccu);
    const u32 cD = readGuestU32(0x10321fd0u);

    const u32 v0 = readGuestU32(0x10549e00u);
    const u32 v1 = readGuestU32(0x10549e04u);
    const u32 v2 = readGuestU32(0x10549e08u);
    const u32 z0 = readGuestU32(0x10549dd0u);
    const u32 z1 = readGuestU32(0x10549dd4u);
    const u32 z2 = readGuestU32(0x10549dd8u);

    writeU32(s + 0x00u, 0x10321f6cu);
    writeU32(s + 0x04u, 0xffffffffu);
    writeU32(s + 0x08u, 1u);
    writeU32(s + 0x0cu, cZero);
    writeU32(s + 0x10u, v0);
    writeU32(s + 0x14u, v1);
    writeU32(s + 0x18u, v2);
    writeU32(s + 0x1cu, z0);
    writeU32(s + 0x20u, z1);
    writeU32(s + 0x24u, z2);
    writeU32(s + 0x28u, cA);
    writeU32(s + 0x2cu, cB);
    writeU32(s + 0x30u, cZero);
    writeU32(s + 0x34u, cZero);
    writeU32(s + 0x38u, cC);
    writeU32(s + 0x3cu, cC);
    writeU32(s + 0x40u, cD);
    writeU32(s + 0x44u, cZero);
    writeU32(s + 0x48u, cZero);
    writeU32(s + 0x4cu, cZero);
    writeU32(s + 0x50u, cZero);
    writeU32(s + 0x54u, cZero);
    writeU32(s + 0x58u, cZero);
    writeU8(s + 0x5cu, 1u);
    writeU8(s + 0x5du, 0u);
    writeU8(s + 0x5eu, 0u);
    writeU32(s + 0x60u, 0u);
    writeU32(s + 0x64u, 0u);
    writeU32(s + 0x68u, 0xfu);
    writeU32(s + 0x6cu, 0u);
    writeU32(s + 0x70u, 0u);
    writeU32(s + 0x74u, 0x80000000u);
    writeU8(s + 0x78u, 0u);
    writeU8(s + 0x79u, 0u);
    writeU8(s + 0x7au, 0u);
    writeU8(s + 0x7bu, 0u);
    writeU8(s + 0x7cu, 0u);
    writeU32(s + 0x80u, 0x10321f94u);

    callVoid(0x0348fbbcu, owner, shape.ptr(), arg);
}

BOTW_EXPORT(0x038a2648, &bindShaderParams038a2648);
BOTW_EXPORT(0x038bfacc, &bindShaderParams038bfacc);
BOTW_EXPORT(0x03433944, &applyModelParamPair03433944);
BOTW_EXPORT(0x03554760, &initSystemGlobals03554760);
BOTW_EXPORT(0x031c786c, &formatAndApplyTag031c786c);
BOTW_EXPORT(0x037010c8, &drawDebugRange037010c8);
BOTW_EXPORT(0x037dd250, &clearSlotBitAndReset037dd250);
BOTW_EXPORT(0x033b6210, &registerActorEffect033b6210);
BOTW_EXPORT(0x03438084, &resetBoneTransformA03438084);
BOTW_EXPORT(0x03439f20, &resetBoneTransformB03439f20);
BOTW_EXPORT(0x036bbd48, &initMatrixTable036bbd48);
BOTW_EXPORT(0x038cafa8, &dispatchConfigEntry038cafa8);
BOTW_EXPORT(0x03438aa8, &resetBoneTransformC03438aa8);
BOTW_EXPORT(0x03303784, &resetActorTintA03303784);
BOTW_EXPORT(0x0340e074, &bindShaderParams0340e074);
BOTW_EXPORT(0x03606f48, &initModelUnit03606f48);
BOTW_EXPORT(0x038ad834, &initTextureSampler038ad834);
BOTW_EXPORT(0x033048c4, &resetActorTintB033048c4);
BOTW_EXPORT(0x0338da40, &formatObjectLabel0338da40);
BOTW_EXPORT(0x03595cec, &ctor03595cec);
BOTW_EXPORT(0x034f66c8, &submitArchiveTask034f66c8);
BOTW_EXPORT(0x037ec680, &submitResourceClearA037ec680);
BOTW_EXPORT(0x037efb78, &submitResourceClearB037efb78);
BOTW_EXPORT(0x03814efc, &submitPhysicsShape03814efc);

} // namespace ksys
