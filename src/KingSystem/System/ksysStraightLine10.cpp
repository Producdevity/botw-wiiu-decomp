#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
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

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) { return *reinterpret_cast<const gptr<u8>*>(p); }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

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

[[maybe_unused]] inline void initFixedSafeString(u8* buf, u32 capacity, u32 vtblAddr,
                                                 u8* nulOut = nullptr) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, 0x10263950u);
    writeU32(buf + 0x08u, capacity);
    callVoid(0x030b0fbcu, buf);
    const u8 nul = static_cast<u8>(readGuestU8(0x10263a00u));
    writeU8(readPtr(buf + 0x00u), nul);
    writeU32(buf + 0x04u, vtblAddr);
    if (nulOut != nullptr) {
        *nulOut = nul;
    }
}

[[maybe_unused]] inline u8* lookupEffectTarget(u8* mgr, const u8* desc) {
    const u32 idx = readU8(desc);
    u8* entry = readPtr(mgr + 0x08u);
    if (idx < readU32(mgr + 0x04u)) {
        entry += idx * 0x3444u;
    }
    return readPtr(entry + 0x2e5cu);
}

[[maybe_unused]] inline u32 queryWorldPos(u8* key, u8* outVec, u32 lookupFnAddr) {
    if (callS32(0x032893bcu) == 0) {
        writeU32(outVec + 0x00u, readGuestU32(0x10549dd0u));
        writeU32(outVec + 0x04u, readGuestU32(0x10549dd4u));
        writeU32(outVec + 0x08u, readGuestU32(0x10549dd8u));
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> handle{};
    if (callS32(0x0328949cu, key, handle.ptr()) == 0) {
        writeU32(outVec + 0x00u, readGuestU32(0x10549dd0u));
        writeU32(outVec + 0x04u, readGuestU32(0x10549dd4u));
        writeU32(outVec + 0x08u, readGuestU32(0x10549dd8u));
        callVoid(0x031f9d70u, handle.ptr(), 2u);
        return 0u;
    }

    u8* posPtr = callPtr(lookupFnAddr, handle.ptr());
    writeU32(outVec + 0x00u, readU32(posPtr + 0x00u));
    writeU32(outVec + 0x04u, readU32(posPtr + 0x04u));
    writeU32(outVec + 0x08u, readU32(posPtr + 0x08u));
    callVoid(0x031f9d70u, handle.ptr(), 2u);
    return 1u;
}

[[maybe_unused]] inline void initParamEntry(u8* entry, u8* arg, u32 initVecAddr, u32 initValAddr,
                                            u32 buildFnAddr, u32 applyFnAddr) {
    botw::GuestLocal<std::array<u8, 64>> work{};
    u8* w = work->data();

    const u32 cVec = readGuestU32(initVecAddr);
    const u32 cVal = readGuestU32(initValAddr);
    const u32 z0 = readGuestU32(0x10549dd0u);
    const u32 z1 = readGuestU32(0x10549dd4u);
    const u32 z2 = readGuestU32(0x10549dd8u);

    writeU32(w + 0x00u, cVec);
    writeU32(w + 0x04u, cVec);
    writeU32(w + 0x08u, cVec);
    writeU32(w + 0x0cu, z0);
    writeU32(w + 0x10u, z1);
    writeU32(w + 0x14u, z2);
    writeU32(w + 0x18u, z0);
    writeU32(w + 0x1cu, z1);
    writeU32(w + 0x20u, z2);
    writeU32(w + 0x24u, cVal);
    writeU32(w + 0x28u, 0u);

    callVoid(readGuestU32(readGuestU32(0x10549ff0u) + 0x1cu), guestPtr(0x10549fecu));

    writeU32(w + 0x00u, readU32(entry + 0x04u));
    writeU32(w + 0x04u, readU32(entry + 0x08u));
    writeU32(w + 0x08u, readU32(entry + 0x0cu));
    writeU32(w + 0x0cu, readU32(entry + 0x14u));
    writeU32(w + 0x10u, readU32(entry + 0x18u));
    writeU32(w + 0x14u, readU32(entry + 0x1cu));
    writeU32(w + 0x18u, readU32(entry + 0x20u));
    writeU32(w + 0x1cu, readU32(entry + 0x24u));
    writeU32(w + 0x20u, readU32(entry + 0x28u));
    writeU32(w + 0x2cu, readGuestU32(0x10549fecu));
    writeU32(w + 0x30u, 0u);
    writeU32(w + 0x34u, 0u);
    writeU8(w + 0x38u, 0u);

    u8* built = callPtr(buildFnAddr, work.ptr(), arg);
    callVoid(applyFnAddr, built, entry + 0x30u);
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

} // namespace

namespace ksys {

void submitEffectPassA039b1bc4(u8* mgr, u8* drawCtx, u8* desc) {
    botw::GuestLocal<be<u32>> maskOut(0x40u);
    if (callS32(0x039bd5dcu, desc, 1u, maskOut.ptr()) == 0) {
        return;
    }

    u8* target = lookupEffectTarget(readPtr(mgr + 0x1f0u), desc);
    callVoid(0x03977338u, target);
    callVoid(0x03976bacu, target, drawCtx, 0u);

    botw::GuestLocal<GuestSafeString> labelStr;
    labelStr->cstr = 0x1034c70cu;
    labelStr->vtbl = 0x10263910u;

    botw::GuestLocal<be<u32>> flagArg(0x40u);
    u8* elemPtr = callPtr(0x039bd5ccu, desc, 1u);

    botw::GuestLocal<std::array<u8, 64>> drawInfo{};
    callVoid(0x0399c408u, drawInfo.ptr(), labelStr.ptr(), elemPtr, flagArg.ptr(), 2u, 0u, 0x20020u,
             0xffffu);
    u8* info = drawInfo->data();
    writeU32(info + 0x24u, 0xffu);
    writeU32(info + 0x28u, readU32(target + 0x1e0cu));
    writeU32(info + 0x34u, 7u);
    callVoid(0x0399be9cu, desc, drawCtx, drawInfo.ptr());
    callVoid(0x03977338u, target);
}

u32 queryWorldPosA0328ad78(u8* key, u8* outVec) { return queryWorldPos(key, outVec, 0x0328ac88u); }

u32 queryWorldPosB0328b0b4(u8* key, u8* outVec) { return queryWorldPos(key, outVec, 0x0328afc4u); }

void initParamEntryA034ab2e8(u8* entry, u8* arg) {
    initParamEntry(entry, arg, 0x102cb6d8u, 0x102cb704u, 0x034ab08cu, 0x034aae98u);
}

void initParamEntryB034abe7c(u8* entry, u8* arg) {
    initParamEntry(entry, arg, 0x102cb828u, 0x102cb82cu, 0x034abd08u, 0x034ababcu);
}

u32 commitState036b4240(u8* self, u8* targetObj, u8* keyPtr, u8* modeObj, u32 flag) {
    u8* lockPtr = self + 0xec4u;
    callVoid(0x030bc4e8u, lockPtr);
    callVoid(0x036aaa7cu, self, 0u);
    callVoid(0x036de5a8u, readGuestPtr(readGuestU32(0x1047bf14u) + 0x2c8u));
    callVoid(0x036af720u, self, modeObj, (flag ^ 1u) & 0xffu);
    if (callS32(0x036b1cc0u, self, targetObj, readU32(keyPtr)) == 0) {
        callVoid(0x030bc56cu, lockPtr);
        return 0u;
    }

    if (flag == 0u) {
        botw::GuestLocal<std::array<u8, 8>> keyInfo{};
        writePtr(keyInfo->data() + 0x00u, self);
        writeU8(keyInfo->data() + 0x04u, 1u);

        botw::GuestLocal<GuestSafeString> strTmp;
        strTmp->cstr = readGuestU32(0x10304a10u);
        strTmp->vtbl = readGuestU32(0x10304a14u);

        botw::GuestLocal<std::array<u8, 20>> outBuf{};
        u8* resPtr = callPtr(0x036b41b0u, keyInfo.ptr(), strTmp.ptr(), outBuf.ptr());
        callVoid(0x03693c44u, readPtr(self + 0x04u), 4u, resPtr);
    }

    if ((readGuestU32(readGuestU32(0x1047bf14u) + 0x944u) & 1u) == 0u) {
        callVoid(0x036accdcu, self);
    }
    callVoid(0x036abb08u, self);
    callVoid(0x030bc56cu, lockPtr);
    return 1u;
}

void submitEffectPassB039b1ce8(u8* mgr, u8* drawCtx, u8* desc) {
    botw::GuestLocal<be<u32>> maskOut(0x20u);
    if (callS32(0x039bd5dcu, desc, 1u, maskOut.ptr()) == 0) {
        return;
    }

    if (readU8(readPtr(mgr + 0x04u) + 0x600u) == 0u) {
        return;
    }

    u8* target = lookupEffectTarget(readPtr(mgr + 0x1f0u), desc);
    callVoid(0x03976bacu, target, drawCtx, 0u);

    botw::GuestLocal<GuestSafeString> labelStr;
    labelStr->cstr = 0x1034c724u;
    labelStr->vtbl = 0x10263910u;

    botw::GuestLocal<be<u32>> flagArg(0x20u);
    u8* elemPtr = callPtr(0x039bd5ccu, desc, 1u);

    botw::GuestLocal<std::array<u8, 64>> drawInfo{};
    callVoid(0x0399c408u, drawInfo.ptr(), labelStr.ptr(), elemPtr, flagArg.ptr(), 2u, 0u, 0u,
             0xffffu);
    u8* info = drawInfo->data();
    writeU32(info + 0x24u, readU32(target + 0x1e08u));
    writeU32(info + 0x28u, readU32(target + 0x1e0cu));
    writeU32(info + 0x34u, 8u);
    callVoid(0x0399be9cu, desc, drawCtx, drawInfo.ptr());
}

u32 readStreamF320325c11c(u8* stream, u8* writer) {
    const u32 pos = readU32(stream + 0x928u);
    if (readU32(stream + 0x924u) <= pos + 4u) {
        return 0u;
    }

    u8* cur = callPtr(readGuestU32(readU32(writer) + 0x34u), writer);
    if (callS32(0x0324d200u, cur) != 0) {
        botw::GuestLocal<std::array<be<u32>, 2>> tmpWord{};
        callVoid(0x04004fd0u, tmpWord.ptr(), readPtr(stream + 0x920u) + readU32(stream + 0x928u),
                 4u, 0u);
        (*tmpWord)[1] = 1u;
        u32 rawBits = static_cast<u32>((*tmpWord)[0]);
        if ((readU8(stream + 0xaecu) & 2u) != 0u) {
            rawBits = callU32(readGuestU32(0x102630ecu), rawBits);
        }
        const f32 valF = std::bit_cast<f32>(rawBits);
        callVoid(readGuestU32(readU32(writer) + 0xacu), writer, valF);
    }

    writeU32(stream + 0x928u, readU32(stream + 0x928u) + 4u);
    writeU32(stream + 0x92cu, readU32(stream + 0x92cu) - 4u);
    return 1u;
}

void syncRigidBody032edfd4(u8* actor, u8* body) {
    u8* comp = callPtr(0x037966a8u, actor);
    botw::GuestLocal<std::array<u8, 12>> localPos{};
    if (comp == nullptr || callS32(0x0330cb1cu, comp, 0u, 0u, localPos.ptr()) == 0) {
        callVoid(0x03799b88u, actor, body);
        return;
    }

    botw::GuestLocal<std::array<u8, 48>> mtx{};
    callVoid(0x0344e6bcu, comp, mtx.ptr());

    botw::GuestLocal<std::array<u8, 12>> worldPos{};
    callVoid(0x03c6fdb4u, mtx.ptr(), localPos.ptr(), worldPos.ptr());

    botw::GuestLocal<std::array<be<u32>, 3>> velSrc{};
    callVoid(0x0344a890u, comp, velSrc.ptr());

    botw::GuestLocal<std::array<be<u32>, 3>> velCopy{};
    (*velCopy)[0] = (*velSrc)[0];
    (*velCopy)[1] = (*velSrc)[1];
    (*velCopy)[2] = (*velSrc)[2];

    botw::GuestLocal<std::array<be<u32>, 3>> mtxTrans{};
    const u8* m = mtx->data();
    (*mtxTrans)[0] = readU32(m + 0x08u);
    (*mtxTrans)[1] = readU32(m + 0x18u);
    (*mtxTrans)[2] = readU32(m + 0x28u);

    callVoid(0x03467a54u, body, worldPos.ptr(), comp + 0x34u, velCopy.ptr(), mtxTrans.ptr());
}

void flushRenderBuffers0340d0a0(u8* self) {
    botw::GuestLocal<std::array<be<u32>, 3>> tmpVec{};

    u8* objA = readPtr(self + 0x1a0u);
    const u32 idxA = readU8(self + 0x238u);
    u8* srcA = self + 0x1b8u + (idxA < 2u ? idxA * 0x1cu : 0u);
    callVoid(0x03a4d844u, tmpVec.ptr(), srcA, 0u);

    botw::GuestLocal<std::array<be<u32>, 3>> copyA{};
    (*copyA)[0] = (*tmpVec)[0];
    (*copyA)[1] = (*tmpVec)[1];
    (*copyA)[2] = (*tmpVec)[2];
    callVoid(0x03a84c18u, objA, copyA.ptr(), readU32(objA + 0x154u));
    u8* objA2 = readPtr(self + 0x1a0u);
    callVoid(0x03a849f0u, objA2, 0u, readU32(objA2 + 0x154u));

    u8* objB = readPtr(self + 0x1a4u);
    const u32 idxB = readU8(self + 0x238u);
    u8* srcB = self + 0x1f8u + (idxB < 2u ? idxB * 0x1cu : 0u);
    callVoid(0x03a4d844u, tmpVec.ptr(), srcB, 0u);

    botw::GuestLocal<std::array<be<u32>, 3>> copyB{};
    (*copyB)[0] = (*tmpVec)[0];
    (*copyB)[1] = (*tmpVec)[1];
    (*copyB)[2] = (*tmpVec)[2];
    callVoid(0x03a84c18u, objB, copyB.ptr(), readU32(objB + 0x154u));
    u8* objB2 = readPtr(self + 0x1a4u);
    callVoid(0x03a849f0u, objB2, 0u, readU32(objB2 + 0x154u));

    u8* subC = readPtr(readPtr(self + 0x1a8u) + 0x1cu);
    callVoid(0x03a75840u, subC, 0u, readU32(subC + 0x14u));

    u8* subD = readPtr(readPtr(self + 0x1acu) + 0x1cu);
    callVoid(0x03a75840u, subD, 0u, readU32(subD + 0x14u));
}

void setupDrawPass036cfad8(u8* unusedObj, u8* drawCtx, u8* argA, u8* argB) {
    (void)unusedObj;
    botw::GuestLocal<std::array<u8, 160>> depthState{};
    callVoid(0x030c0928u, depthState.ptr());
    u8* ds = depthState->data();
    writeU32(ds + 0x6cu, 0u);
    writeU32(ds + 0x04u, (readU32(ds + 0x04u) & 0xfffffffbu) | 2u);
    writeU32(ds + 0x18u, (readU32(ds + 0x18u) & 0xffff008fu) | 0x10u);
    writeU32(ds + 0x00u, readU32(ds + 0x00u) & 0xfffffffcu);
    callVoid(0x030c0a80u, depthState.ptr(), drawCtx);

    u8* shaderEntry = readPtr(readGuestPtr(readGuestU32(0x1047bf14u) + 0x2c0u) + 0x26cu);
    callVoid(0x03a7ad10u, shaderEntry, drawCtx, 1u);

    u8* slot = readPtr(shaderEntry + 0x34u);
    if (readS32(slot) != -1) {
        callVoid(0x03a788f8u, slot, drawCtx, 0x10u, argA);
        slot = readPtr(shaderEntry + 0x34u);
    }
    if (1u < readU32(shaderEntry + 0x30u)) {
        slot += 0x0cu;
    }
    if (readS32(slot) != -1) {
        callVoid(0x03a788f8u, slot, drawCtx, 0x0cu, argB);
    }

    callVoid(0x03a84740u, readGuestPtr(0x1047ec50u) + 0x10u, drawCtx);
}

u8 dispatchArchiveCheck037d5a90(u8* self, u8* reqKey, u8* writer, u8* extraA, u8* extraB,
                                u8* extraC) {
    const u32 threadId = callU32(0x040050c0u, readGuestU32(readGuestU32(0x1046c920u) + 0x60u));
    if (readU32(self + 0x14u) != threadId) {
        return 0u;
    }

    u8* inner = readPtr(self + 0x1cu);
    if (readU8(inner + 0x80u) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<be<u32>, 2>> pairZero{};
    botw::GuestLocal<std::array<u8, 48>> ctx{};
    callVoid(0x03625a94u, ctx.ptr(), reqKey, extraA, extraB, pairZero.ptr(), extraC);

    u8* retPtr = callPtr(readGuestU32(readU32(writer) + 0x34u), writer);
    writeU32(ctx->data() + 0x2cu, readU32(retPtr));

    botw::GuestLocal<std::array<u8, 16>> msg{};
    u8* m = msg->data();
    writeU32(m + 0x00u, 0x1031d584u);
    writeU32(m + 0x04u, toGuestAddr(inner + 0x5cu));
    writeU32(m + 0x08u, toGuestAddr(ctx.ptr()));
    writeU8(m + 0x0cu, 0u);

    callVoid(readGuestU32(readU32(writer) + 0x24u), writer, msg.ptr());
    const u8 res = readU8(m + 0x0cu);
    callVoid(0x03625ba8u, ctx.ptr(), 2u);
    return res;
}

void applyPresetSlot031fdef4(u8* self) {
    const u32 slot = readU32(self + 0x0cu);
    u32 offset = 0x32cu;
    if (slot == 0u) {
        offset = 0x14u;
    } else if (slot == 2u) {
        offset = 0x11cu;
    }

    u8* entryPtr = readGuestPtr(0x1046d594u) + offset;
    callVoid(0x030df838u, entryPtr);
    u8* mgr = readGuestPtr(0x1047c244u);
    writeU8(mgr + 0x110u, 1u);
    const u32 curSlot = readU32(self + 0x0cu);
    callVoid(0x03790760u, mgr, entryPtr, 0u, curSlot & 0xffu, curSlot == 0u ? 1u : 0u, 0u);
}

s32 updateFogState0397ed5c(u8* self, u8* outObj) {
    botw::GuestLocal<std::array<u8, 108>> stateBuf{};
    if (readU8(self + 0x1b8u) == 0u) {
        callVoid(0x03a72e90u, stateBuf.ptr());
        callVoid(0x03a65b4cu, outObj, 0u, stateBuf.ptr(), 0x1bu);
        return 0;
    }

    const s32 res =
        callS32(0x0397ea40u, self, stateBuf.ptr(), outObj + 0x98u, readU32(self + 0x1dcu));

    botw::GuestLocal<std::array<be<u32>, 4>> color{};
    (*color)[0] = readU32(self + 0x200u);
    (*color)[1] = readU32(self + 0x204u);
    (*color)[2] = readU32(self + 0x208u);
    (*color)[3] = readU32(self + 0x20cu);

    callVoid(0x030c032cu, color.ptr(), readF32(self + 0x1f0u));

    writeU32(outObj + 0xbcu, static_cast<u32>((*color)[1]));
    writeU32(outObj + 0xc0u, static_cast<u32>((*color)[2]));
    writeU32(outObj + 0xb8u, static_cast<u32>((*color)[0]));
    writeU32(outObj + 0xc4u, static_cast<u32>((*color)[3]));

    if (res == 0) {
        callVoid(0x03a72e90u, stateBuf.ptr());
    }
    callVoid(0x03a65b4cu, outObj, 0u, stateBuf.ptr(), 0x1bu);
    return res;
}

void copyConfigEntry031cf92c(u8* dst, u8* src) {
    callVoid(0x031ce7f8u, dst);

    callVoid(readGuestU32(readU32(src + 0x18u) + 0x1cu), src + 0x14u);
    u8* strA = readPtr(src + 0x14u);
    callVoid(readGuestU32(readU32(src + 0x64u) + 0x1cu), src + 0x60u);
    u8* strB = readPtr(src + 0x60u);
    callVoid(readGuestU32(readU32(src + 0xf0u) + 0x1cu), src + 0xecu);
    u8* strC = readPtr(src + 0xecu);

    callVoid(0x031cf3d4u, dst, strA, strB, strC);

    writeU32(dst + 0x00u, readU32(src + 0x00u));
    if (readU8(src + 0x04u) != 0u) {
        writeU8(dst + 0x04u, 1u);
    }
    writeU32(dst + 0x08u, readU32(src + 0x08u));
    writeU32(dst + 0x0cu, readU32(src + 0x0cu));
    writeU8(dst + 0x110u, readU8(src + 0x110u));
    writeU8(dst + 0x05u, readU8(src + 0x05u));
    writeU8(dst + 0x06u, readU8(src + 0x06u));
    writeU8(dst + 0x07u, readU8(src + 0x07u));
    writeU32(dst + 0x10u, readU32(src + 0x10u));

    u8* pDst = readPtr(dst + 0x10cu);
    if (pDst != nullptr) {
        u8* pSrc = readPtr(src + 0x10cu);
        if (pSrc != nullptr) {
            callVoid(0x031d19dcu, pDst, pSrc);
        }
    }
}

u32 readStreamBool03253608(u8* stream, u8* writer) {
    const u32 pos = readU32(stream + 0x928u);
    if (readU32(stream + 0x924u) <= pos + 4u) {
        return 0u;
    }

    u8* cur = callPtr(readGuestU32(readU32(writer) + 0x34u), writer);
    if (callS32(0x0324d200u, cur) != 0) {
        botw::GuestLocal<std::array<be<u32>, 2>> tmpWord{};
        callVoid(0x04004fd0u, tmpWord.ptr(), readPtr(stream + 0x920u) + readU32(stream + 0x928u),
                 4u, 0u);
        (*tmpWord)[1] = 1u;
        u32 raw = static_cast<u32>((*tmpWord)[0]);
        if ((readU8(stream + 0xaecu) & 2u) != 0u) {
            raw = callU32(readGuestU32(0x102630ecu), raw);
        }
        callVoid(readGuestU32(readU32(writer) + 0xacu), writer, raw != 0u ? 1u : 0u);
    }

    writeU32(stream + 0x928u, readU32(stream + 0x928u) + 4u);
    writeU32(stream + 0x92cu, readU32(stream + 0x92cu) - 4u);
    return 1u;
}

void buildRenderState03281a54(u8* self, u8* param) {
    callVoid(0x032847dcu, self, param);
    callVoid(0x0348799cu, param);

    u8* handler = readPtr(self + 0x570u);
    if (handler != nullptr) {
        callVoid(readGuestU32(readU32(handler) + 0x0cu), handler, param);
        return;
    }

    botw::GuestLocal<std::array<be<u32>, 7>> keys{};
    (*keys)[0] = 3u;
    u8* acc = callPtr(0x034b9fb0u, nullptr, keys->data() + 0);
    (*keys)[1] = 4u;
    acc = callPtr(0x034b9fb0u, acc, keys->data() + 1);
    (*keys)[2] = 5u;
    acc = callPtr(0x034b9fb0u, acc, keys->data() + 2);
    (*keys)[3] = 9u;
    acc = callPtr(0x034b9fb0u, acc, keys->data() + 3);
    (*keys)[4] = 10u;
    acc = callPtr(0x034b9fb0u, acc, keys->data() + 4);
    (*keys)[5] = 0x0bu;
    acc = callPtr(0x034b9fb0u, acc, keys->data() + 5);
    (*keys)[6] = 0x0du;
    acc = callPtr(0x034b9fb0u, acc, keys->data() + 6);

    const u32 val = callU32(0x03487148u, param);
    botw::GuestLocal<std::array<be<u32>, 2>> pair{};
    (*pair)[0] = val;
    (*pair)[1] = val;
    callVoid(0x034877bcu, param, pair.ptr(), acc);
}

void initGlobalDefaults032e1a60() {
    const u32 cA = readGuestU32(0x102ab43cu);
    const u32 cB = readGuestU32(0x102ab3e8u);
    const u32 cC = readGuestU32(0x102ab45cu);

    writeGuestU32(0x1054d530u, readGuestU32(0x102ab470u));
    writeGuestU32(0x1054d538u, cA);
    writeGuestU32(0x1054d558u, cA);
    writeGuestU32(0x1054d528u, 0u);
    writeGuestU32(0x1054d540u, cB);
    writeGuestU32(0x1054d54cu, cB);
    writeGuestU32(0x1054d53cu, cB);
    writeGuestU32(0x1054d554u, cB);
    writeGuestU32(0x1054d544u, cB);
    writeGuestU32(0x1054d564u, cB);
    writeGuestU32(0x1054d550u, cB);
    writeGuestU32(0x1054d568u, cB);
    writeGuestU32(0x1054d560u, cB);
    writeGuestU32(0x1054d520u, readGuestU32(0x102ab474u));
    writeGuestU32(0x1054d570u, cB);
    writeGuestU32(0x1054d56cu, cC);
    writeGuestU32(0x1054d55cu, cC);
    writeGuestU32(0x1054d548u, cA);
    writeGuestU32(0x1054d57cu, cC);
    writeGuestU32(0x1054d578u, cB);
    writeGuestU32(0x1054d52cu, readGuestU32(0x102ab46cu));
    writeGuestU32(0x1054d580u, cB);
    writeGuestU32(0x1054d534u, 0x008004efu);
    writeGuestU32(0x1054d584u, cB);
    writeGuestU32(0x1054d524u, readGuestU32(0x102ab478u));
    writeGuestU32(0x1054d574u, cB);

    callVoid(0x037e5ec0u, guestPtr(0x1054d588u));
    callVoid(0x0420ce6cu, guestPtr(0x1046d6f4u));
    writeGuestU32(0x1054d51cu, readGuestU32(0x102ab47cu));
}

void registerActorModel033b6350(u8* self) {
    u8* nameOut = callPtr(readGuestU32(readU32(self + 0xe8u) + 0x504u), self);
    botw::GuestLocal<GuestSafeString> nameStr;
    nameStr->cstr = readU32(nameOut);
    nameStr->vtbl = 0x10263910u;

    if (readU8(readPtr(nameOut)) == readGuestU8(0x10263a00u)) {
        return;
    }

    u8* regObj = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u), self);
    botw::GuestLocal<be<u32>> zero(0u);
    botw::GuestLocal<std::array<u8, 200>> infoBuf{};
    writeU32(infoBuf->data() + 0xc4u, 0x102ba8d8u);
    callVoid(0x031f9818u, infoBuf.ptr());

    if (((readU32(self + 0x364u) >> 9) & 1u) != 0u) {
        botw::GuestLocal<u8> flagByte(1u);
        botw::GuestLocal<GuestSafeString> tagStr;
        tagStr->cstr = 0x102ba928u;
        tagStr->vtbl = 0x10263910u;
        callVoid(0x031f9870u, infoBuf.ptr(), flagByte.ptr(), tagStr.ptr(), 1u, 3u);
    }

    callVoid(readGuestU32(static_cast<u32>(nameStr->vtbl) + 0x1cu), nameStr.ptr());
    callVoid(0x037b5e8cu, readGuestPtr(0x1047c2b8u), guestPtr(static_cast<u32>(nameStr->cstr)),
             regObj, self + 0x720u, zero.ptr(), 0u, 1u);
}

void emitDebugMetricA03433d84(u8* ctx, u8* param1, u8* modelObj, u8* targetObj, u8* stylePtr) {
    botw::GuestLocal<std::array<u8, 80>> labelStr{};
    initFixedSafeString(labelStr->data(), 0x40u, 0x102c5a84u);
    botw::GuestLocal<be<u32>> zero(0u);
    callVoid(0x03444e70u, labelStr.ptr(), zero.ptr(), targetObj);
    emitFormattedDebugMetric(ctx, param1, modelObj, readU32(stylePtr), labelStr->data(),
                             0x102c5ee0u, readS32(targetObj + 0x860u));
}

void emitDebugMetricB03434270(u8* ctx, u8* param1, u8* modelObj, u8* targetObj, u8* stylePtr) {
    botw::GuestLocal<std::array<u8, 80>> labelStr{};
    initFixedSafeString(labelStr->data(), 0x40u, 0x102c5a84u);
    botw::GuestLocal<be<u32>> zero(0u);
    callVoid(0x03445578u, labelStr.ptr(), zero.ptr(), targetObj);
    emitFormattedDebugMetric(ctx, param1, modelObj, readU32(stylePtr), labelStr->data(),
                             0x102c5f38u, readS32(targetObj + 0x944u));
}

void createTaskPair034efdd0(u8* outPair, u8* cfg) {
    u8* memA = callPtr(0x0308e5a0u, 0x40u, readPtr(cfg + 0x08u), 4u);
    u8* objA = (memA != nullptr) ? callPtr(0x03626e60u, memA, 0u, 2u, 0u) : nullptr;
    writePtr(outPair + 0x00u, objA);
    callVoid(0x03627028u, objA);

    u8* memB = callPtr(0x0308e5a0u, 0xb0u, readPtr(cfg + 0x08u), 4u);
    u8* objB = (memB != nullptr) ? callPtr(0x037ddbf0u, memB) : nullptr;
    writePtr(outPair + 0x04u, objB);

    botw::GuestLocal<std::array<u8, 40>> paramBuf{};
    u8* p = paramBuf->data();
    writeU8(p + 0x00u, 1u);
    writeU8(p + 0x01u, readU8(cfg));
    writeU8(p + 0x06u, 1u);
    writeU32(p + 0x08u, 4u);
    writeU32(p + 0x0cu, readU32(cfg + 0x04u));
    writeU32(p + 0x10u, readGuestU32(0x102cfcc8u));
    writeU32(p + 0x1cu, 0x10263a00u);
    writeU32(p + 0x20u, 0x10263910u);

    callVoid(0x030b0cb8u, p + 0x1cu, cfg + 0x14u);
    writeU32(p + 0x14u, readU32(cfg + 0x0cu));
    writeU32(p + 0x18u, readU32(cfg + 0x10u));
    callVoid(0x037de078u, readPtr(outPair + 0x04u), paramBuf.ptr());
}

void submitEmptyArchiveTask034f67f8(u8* owner) {
    botw::GuestLocal<std::array<u8, 104>> req{};
    u8* r = req->data();
    writeU8(r + 0x02u, 7u);
    writeU32(r + 0x04u, readU32(owner + 0x28u));
    writeU32(r + 0x0cu, toGuestAddr(owner + 0xd4u));
    writeU32(r + 0x1cu, 0x10263a00u);
    writeU32(r + 0x20u, 0x10263910u);
    writeU32(r + 0x24u, 0x102d03a8u);
    writeU8(r + 0x28u, 1u);
    writeU8(r + 0x2bu, 1u);
    writeU32(r + 0x3cu, 0x10263a00u);
    writeU32(r + 0x40u, 0x10263910u);
    writeU32(r + 0x48u, 0x10263a00u);
    writeU32(r + 0x4cu, 0x10263910u);
    writeU32(r + 0x60u, 0x10263a00u);
    writeU32(r + 0x64u, 0x10263910u);

    botw::GuestLocal<GuestSafeString> tmpStr;
    tmpStr->cstr = 0x102d074cu;
    tmpStr->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, r + 0x1cu, tmpStr.ptr());

    botw::GuestLocal<std::array<be<u32>, 3>> wrapper{};
    (*wrapper)[0] = 0u;
    (*wrapper)[1] = toGuestAddr(r);
    (*wrapper)[2] = 0u;
    callVoid(0x037d9294u, readPtr(owner + 0x24u), wrapper.ptr());
}

void initChannelSet03513fec(u8* self, u8* heap) {
    u8* mem = callPtr(0x0308e5a0u, 0x50u, heap, 4u);
    u8* obj = (mem != nullptr) ? callPtr(0x0352fc28u, mem) : nullptr;
    writePtr(self + 0x64u, obj);
    if (obj != nullptr) {
        callVoid(0x0352fcf8u, obj, heap);
    }

    callVoid(0x03511d6cu, self + 0x04u, 0x20u, heap);
    writePtr(self + 0x1cu, self + 0x84u);
    writePtr(self + 0x20u, self + 0x94u);

    botw::GuestLocal<std::array<be<u32>, 6>> channels{};
    (*channels)[0] = 1u;
    callVoid(0x03512208u, self + 0x04u, channels->data() + 0, heap);
    (*channels)[1] = 3u;
    callVoid(0x03512208u, self + 0x04u, channels->data() + 1, heap);
    (*channels)[2] = 0x12u;
    callVoid(0x03512208u, self + 0x04u, channels->data() + 2, heap);
    (*channels)[3] = 0x10u;
    callVoid(0x03512208u, self + 0x04u, channels->data() + 3, heap);
    (*channels)[4] = 0x11u;
    callVoid(0x03512208u, self + 0x04u, channels->data() + 4, heap);
    (*channels)[5] = 0x14u;
    callVoid(0x03512208u, self + 0x04u, channels->data() + 5, heap);
}

void bindStageShaders0371ef58(u8* shaderMgr, u8* stageObj, u8* unusedArg, u8* bindA, u8* bindB,
                              u8* bindC) {
    (void)unusedArg;
    writeU32(stageObj + 0x64u, 0u);
    u8* inner = readPtr(stageObj + 0x68u);

    callVoid(readGuestU32(readU32(inner + 0x28cu) + 0x1cu), inner + 0x288u);
    callVoid(0x0372ee60u, shaderMgr, stageObj, 1u, guestPtr(0x1030d3ecu), guestPtr(0x1030d3fcu),
             readPtr(inner + 0x288u), bindA, bindB, bindC);

    callVoid(readGuestU32(readU32(inner + 0x430u) + 0x1cu), inner + 0x42cu);
    callVoid(0x0372f670u, shaderMgr, stageObj, 0x17u, guestPtr(0x1030d408u), guestPtr(0x1030d3dcu),
             readPtr(inner + 0x42cu), bindA, bindB, bindC);

    callVoid(readGuestU32(readU32(inner + 0x278u) + 0x1cu), inner + 0x274u);
    callVoid(0x0372fe80u, shaderMgr, stageObj, 2u, guestPtr(0x1030d414u), guestPtr(0x1030d3e4u),
             readPtr(inner + 0x274u), bindA, bindB, bindC);
}

void insertNamedNode0379013c(u8* self, u8* node) {
    u8* lockPtr = self + 0x18u;
    callVoid(0x030bb668u, lockPtr);

    callVoid(readGuestU32(readU32(node + 0x08u) + 0x1cu), node + 0x04u);
    writeU32(node + 0xc0u, callU32(0x030c5d30u, readPtr(node + 0x04u)));

    botw::GuestLocal<GuestSafeString> nameTmp;
    nameTmp->cstr = readU32(node + 0x04u);
    nameTmp->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, node + 0xc4u, nameTmp.ptr());

    u8* bucket = callPtr(0x03790ff8u, self + 0x6cu, readPtr(self + 0x6cu), node + 0xc0u);
    u8* entryNode = node + 0xb4u;
    if (bucket == nullptr) {
        u8* head = callPtr(0x03791268u, self + 0x6cu, readPtr(self + 0x6cu), entryNode);
        writePtr(self + 0x6cu, head);
        writeU32(head + 0x08u, 1u);
    } else {
        u8* prevNext = readPtr(bucket + 0x24u);
        writePtr(node + 0xd4u, bucket);
        writePtr(node + 0xd8u, prevNext);
        writePtr(bucket + 0x24u, entryNode);
        if (prevNext != nullptr) {
            writePtr(prevNext + 0x20u, entryNode);
        }
    }

    writeU8(node + 0xdcu, 1u);
    callVoid(0x030bb69cu, lockPtr);
}

BOTW_EXPORT(0x039b1bc4, &submitEffectPassA039b1bc4);
BOTW_EXPORT(0x0328ad78, &queryWorldPosA0328ad78);
BOTW_EXPORT(0x0328b0b4, &queryWorldPosB0328b0b4);
BOTW_EXPORT(0x034ab2e8, &initParamEntryA034ab2e8);
BOTW_EXPORT(0x034abe7c, &initParamEntryB034abe7c);
BOTW_EXPORT(0x036b4240, &commitState036b4240);
BOTW_EXPORT(0x039b1ce8, &submitEffectPassB039b1ce8);
BOTW_EXPORT(0x0325c11c, &readStreamF320325c11c);
BOTW_EXPORT(0x032edfd4, &syncRigidBody032edfd4);
BOTW_EXPORT(0x0340d0a0, &flushRenderBuffers0340d0a0);
BOTW_EXPORT(0x036cfad8, &setupDrawPass036cfad8);
BOTW_EXPORT(0x037d5a90, &dispatchArchiveCheck037d5a90);
BOTW_EXPORT(0x031fdef4, &applyPresetSlot031fdef4);
BOTW_EXPORT(0x0397ed5c, &updateFogState0397ed5c);
BOTW_EXPORT(0x031cf92c, &copyConfigEntry031cf92c);
BOTW_EXPORT(0x03253608, &readStreamBool03253608);
BOTW_EXPORT(0x03281a54, &buildRenderState03281a54);
BOTW_EXPORT(0x032e1a60, &initGlobalDefaults032e1a60);
BOTW_EXPORT(0x033b6350, &registerActorModel033b6350);
BOTW_EXPORT(0x03433d84, &emitDebugMetricA03433d84);
BOTW_EXPORT(0x03434270, &emitDebugMetricB03434270);
BOTW_EXPORT(0x034efdd0, &createTaskPair034efdd0);
BOTW_EXPORT(0x034f67f8, &submitEmptyArchiveTask034f67f8);
BOTW_EXPORT(0x03513fec, &initChannelSet03513fec);
BOTW_EXPORT(0x0371ef58, &bindStageShaders0371ef58);
BOTW_EXPORT(0x0379013c, &insertNamedNode0379013c);

} // namespace ksys
