#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cmath>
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

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(p));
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

[[maybe_unused]] inline u32 ppcShiftLeft1(u32 shift) {
    return (shift & 0x20u) == 0u ? (1u << (shift & 0x1fu)) : 0u;
}

[[maybe_unused]] inline f32 rsqrtFast(f32 x, u32 threeAddr, u32 halfAddr) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 halfEst = est * readGuestF32(halfAddr);
    const f32 sq = est * est;
    const f32 nr = std::fmaf(-sq, x, readGuestF32(threeAddr));
    return nr * halfEst;
}

[[maybe_unused]] inline void resolveActorHandle(u8* handle, u8* actorRef, u32 rttiAddr) {
    writeU32(handle + 0x04u, 0u);
    writeU8(handle + 0x08u, 0u);
    writeU8(handle + 0x00u, 0u);
    if (readS32(actorRef + 0x04u) == -1) {
        callVoid(0x031f9dc0u, handle, nullptr);
        return;
    }

    u8* lock = callPtr(0x0378d87cu, readPtr(actorRef + 0x00u));
    u8* actor = callPtr(0x0378d8dcu, readPtr(actorRef + 0x00u), readU32(actorRef + 0x04u),
                        readU8(actorRef + 0x08u));
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, rttiAddr);
        }
        if (callS32(readGuestU32(readU32(actor + 0xe8u) + 0x0cu), actor, guestPtr(0x10485cdcu)) ==
            0) {
            actor = nullptr;
        }
        callVoid(0x031f9dc0u, handle, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
}

[[maybe_unused]] inline void dispatchActorEventState(u8* receiver, u8* actorRef, u32 stateVal,
                                                     u32 msgType) {
    if (callS32(0x0378da88u, actorRef) == 0) {
        return;
    }
    botw::GuestLocal<std::array<u8, 16>> handle{};
    resolveActorHandle(handle.ptr()->data(), actorRef, 0x1028ee8cu);
    writeU32(receiver + 0x3cu, stateVal);
    u8* targetName = callPtr(0x030e0414u, handle.ptr());
    callVoid(0x031ca12cu, readGuestPtr(0x1046d3acu), targetName, msgType, receiver);
    callVoid(0x031f9d70u, handle.ptr(), 2u);
}

[[maybe_unused]] inline u32 readStreamCheckedWord(u8* stream, u8* reader) {
    const u32 pos = readU32(stream + 0x928u);
    if (pos + 4u >= readU32(stream + 0x924u)) {
        return 0u;
    }

    botw::GuestLocal<std::array<be<u32>, 3>> wordBuf{};
    (*wordBuf)[0] = 0u;
    callVoid(0x04004fd0u, wordBuf.ptr(), readPtr(stream + 0x920u) + pos, 4u);

    u32 val = static_cast<u32>((*wordBuf)[0]);
    (*wordBuf)[1] = 1u;
    if ((readU8(stream + 0xaecu) & 2u) != 0u) {
        val = callU32(readGuestU32(0x102630ecu), val);
        (*wordBuf)[0] = val;
    }

    const u32 expected = callU32(readGuestU32(readU32(reader) + 0x14u), reader);
    if (val != expected) {
        return 0u;
    }

    writeU32(stream + 0x928u, pos + 4u);
    writeU32(stream + 0x92cu, readU32(stream + 0x92cu) - 4u);
    if (callS32(readGuestU32(readU32(reader) + 0x6cu), reader) == -1 ||
        callS32(readGuestU32(readU32(reader) + 0x6cu), reader) <= readS32(stream + 0xa74u)) {
        return 1u;
    }
    return 0u;
}

[[maybe_unused]] inline u8* finalizeFlowLookup(u8* ctx, u8* flowKey, u8* nameStr, u8* paramA,
                                               u8* paramB, u8* fixedBuf, u8* scratchBuf,
                                               u8* kindOut) {
    callVoid(0x037e5bfcu, scratchBuf);
    callVoid(0x03593374u, ctx, scratchBuf, paramA, paramB, 0u);
    u8* node = callPtr(0x037e6210u, flowKey, fixedBuf, scratchBuf, kindOut);
    if (readGuestU32(0x10486c60u) == 0u) {
        writeGuestU32(0x10486c60u, 1u);
        writeGuestU32(0x10495410u, 0x102e6c6cu);
    }
    if (node == nullptr ||
        callS32(readGuestU32(readU32(node) + 0x0cu), node, guestPtr(0x10495410u)) == 0) {
        node = nullptr;
    } else if (readS32(kindOut) == 4) {
        callVoid(0x03592204u, node, nameStr);
    }
    callVoid(0x037e5be8u, scratchBuf, 0u);
    return node;
}

[[maybe_unused]] inline void initFixedFlowName(u8* fixedBuf) {
    u8* fixed = fixedBuf;
    writePtr(fixed + 0x00u, fixed + 0x0cu);
    writeU32(fixed + 0x04u, 0x10263950u);
    writeU32(fixed + 0x08u, 0x80u);
    callVoid(0x030b0fbcu, fixed);
    writeU8(readPtr(fixed + 0x00u), static_cast<u8>(readGuestU8(0x10263a00u)));
    writeU32(fixed + 0x04u, 0x102e6d24u);
}

[[maybe_unused]] inline u32 resolveAndFormatVariant(u8* outStr, u8* resMgr, u8* outDst,
                                                    u32 sectionNameAddr, u8* argStrPtr) {
    if (callS32(0x0396c2bcu, resMgr, outStr, guestPtr(sectionNameAddr)) == 0) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 20>> tmpFmt{};
    u8* fmt = tmpFmt.ptr()->data();
    callVoid(0x0343f368u, fmt, guestPtr(0x102c5cfcu), readPtr(argStrPtr));
    callVoid(readGuestU32(readU32(fmt + 0x04u) + 0x1cu), fmt);
    return callU32(0x0396c384u, outStr, outDst, readPtr(fmt));
}

} // namespace

namespace ksys {

u32 acquireResourceEntry0352739c(u8* mgr, u8* name) {
    u8* lock = mgr + 0x14u;
    callVoid(0x030bb668u, lock);
    u8* existing = callPtr(0x0352725cu, mgr, name);
    if (existing == nullptr) {
        u8* created = callPtr(0x0351a7d8u, name, readPtr(readGuestPtr(0x1047c318u) + 0xe4u));
        if (created == nullptr) {
            callVoid(0x030bb69cu, lock);
            return 0u;
        }
        callVoid(readGuestU32(readU32(created) + 0x44u), created);
        writeU32(created + 0x130u, 1u);
        callVoid(0x0308e7e8u, mgr + 0x04u, created + readS32(mgr + 0x10u));
        writeU32(mgr + 0x0cu, readU32(mgr + 0x0cu) + 1u);
    } else {
        writeU32(existing + 0x130u, readU32(existing + 0x130u) + 1u);
    }
    callVoid(0x030bb69cu, lock);
    return 1u;
}

u32 submitBoxBounds03701dfc(u8* unusedCtx, u8* entry) {
    (void)unusedCtx;
    callVoid(readGuestU32(readU32(entry + 0x04u) + 0x1cu), entry);
    if (callS32(0x0310e844u, readGuestPtr(0x1046ca84u), readPtr(entry), 0xe91ea5f6u) == 0) {
        return 0u;
    }

    u8* target = readPtr(entry + 0x68u);
    if (target != nullptr) {
        const f32 halfScale = readGuestF32(0x1030a4ecu);
        const f32 dx = (readF32(entry + 0x5cu) - readF32(entry + 0x50u)) * halfScale;
        const f32 dy = (readF32(entry + 0x60u) - readF32(entry + 0x54u)) * halfScale;
        const f32 dz = (readF32(entry + 0x64u) - readF32(entry + 0x58u)) * halfScale;
        const f32 radius = callF32(0x04210488u, std::fmaf(dy, dy, std::fmaf(dx, dx, dz * dz)));

        botw::GuestLocal<std::array<be<f32>, 3>> scaleVec{};
        (*scaleVec)[0] = radius;
        (*scaleVec)[1] = radius;
        (*scaleVec)[2] = radius;

        botw::GuestLocal<std::array<u8, 48>> mtx{};
        callVoid(0x02523e94u, mtx.ptr(), scaleVec.ptr(), entry + 0x10u);
        callVoid(0x0383c93cu, readGuestPtr(0x1047c6e0u), target, mtx.ptr(), 1u);
    }
    return 1u;
}

u32 resolveActorLabel033a51c4(u8* actorRef, u8* outLabel) {
    botw::GuestLocal<GuestSafeString> directStr;
    directStr->cstr = 0x10263a00u;
    directStr->vtbl = 0x10263910u;
    if (callS32(0x0339c384u, directStr.ptr(), actorRef) != 0) {
        return callU32(0x033a4ae4u, directStr.ptr(), outLabel);
    }

    botw::GuestLocal<std::array<u8, 12>> handle{};
    resolveActorHandle(handle.ptr()->data(), actorRef, 0x102b9c80u);
    u8* actorName = callPtr(0x030e0578u, handle.ptr());
    const u32 res = callU32(0x033a4ae4u, actorName, outLabel);
    callVoid(0x031f9d70u, handle.ptr(), 2u);
    return res;
}

void syncActorTransform032bd308(u8* actorRef) {
    if (callS32(0x0378da88u, actorRef) == 0) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> handle{};
    resolveActorHandle(handle.ptr()->data(), actorRef, 0x102a6d00u);

    u8* posPtr = callPtr(0x030e3c50u, handle.ptr());
    writeU32(actorRef + 0x0cu, readU32(posPtr + 0x00u));
    writeU32(actorRef + 0x10u, readU32(posPtr + 0x04u));
    writeU32(actorRef + 0x14u, readU32(posPtr + 0x08u));

    u8* mtxPtr = callPtr(0x030e3a9cu, handle.ptr());
    writeU32(actorRef + 0x18u, readU32(mtxPtr + 0x0cu));
    writeU32(actorRef + 0x1cu, readU32(mtxPtr + 0x1cu));
    writeU32(actorRef + 0x20u, readU32(mtxPtr + 0x2cu));

    callVoid(0x031f9d70u, handle.ptr(), 2u);
}

u8* lookupFlowGlobal03593430(u8* ctx, u8* flowKey, u8* nameStr, u8* paramA, u8* paramB) {
    botw::GuestLocal<std::array<u8, 140>> fixedBuf{};
    initFixedFlowName(fixedBuf.ptr()->data());

    callVoid(readGuestU32(readGuestU32(0x10557decu) + 0x1cu), guestPtr(0x10557de8u));
    u8* prefixStr = readGuestPtr(0x10557de8u);
    callVoid(readGuestU32(readU32(nameStr + 0x04u) + 0x1cu), nameStr);
    callVoid(0x030b0e10u, fixedBuf.ptr(), guestPtr(0x102e7070u), prefixStr, readPtr(nameStr));

    botw::GuestLocal<std::array<u8, 80>> scratchBuf{};
    botw::GuestLocal<be<s32>> kindOut{};
    return finalizeFlowLookup(ctx, flowKey, nameStr, paramA, paramB, fixedBuf.ptr()->data(),
                              scratchBuf.ptr()->data(), reinterpret_cast<u8*>(kindOut.ptr()));
}

u32 openSubFile034bded0(u8* owner, u8* heap, u8* nameWrapper, u8* arg) {
    callVoid(0x034bde54u, owner);
    u8* subInfo = readPtr(readPtr(owner + 0x0cu) + 0x38u);
    u8* nameStr = nullptr;
    if (nameWrapper == nullptr) {
        if (subInfo == nullptr) {
            return 0u;
        }
        nameStr = subInfo + 0x2cu;
    } else {
        nameStr = callPtr(readGuestU32(readU32(nameWrapper) + 0x14u), nameWrapper);
    }

    if (readU8(readPtr(nameStr)) == static_cast<u8>(readGuestU8(0x10263a00u))) {
        callVoid(0x034bde54u, owner);
        return 0u;
    }

    u8* mem = callPtr(0x0308e5a0u, 0x30u, heap, 4u);
    u8* fileObj = (mem != nullptr) ? callPtr(0x037e5ec0u, mem) : nullptr;
    writePtr(owner + 0x80u, fileObj);

    callVoid(readGuestU32(readU32(nameStr + 0x04u) + 0x1cu), nameStr);
    botw::GuestLocal<std::array<u8, 144>> pathBuf{};
    callVoid(0x034c50f0u, pathBuf.ptr(), guestPtr(0x102cc5dcu), readPtr(nameStr));

    if (callS32(0x034c68b8u, readPtr(owner + 0x80u), pathBuf.ptr(), arg, owner + 0x04u, 1u) == 0) {
        callVoid(0x034bde54u, owner);
        return 0u;
    }
    return 1u;
}

u8* lookupFlowNamed03593e34(u8* ctx, u8* flowKey, u8* nameStr, u8* prefixStr, u8* paramA,
                            u8* paramB) {
    botw::GuestLocal<std::array<u8, 140>> fixedBuf{};
    initFixedFlowName(fixedBuf.ptr()->data());

    callVoid(readGuestU32(readU32(prefixStr + 0x04u) + 0x1cu), prefixStr);
    u8* prefixCstr = readPtr(prefixStr);
    callVoid(readGuestU32(readU32(nameStr + 0x04u) + 0x1cu), nameStr);
    callVoid(0x030b0e10u, fixedBuf.ptr(), guestPtr(0x102e70f4u), prefixCstr, readPtr(nameStr));

    botw::GuestLocal<std::array<u8, 80>> scratchBuf{};
    botw::GuestLocal<be<s32>> kindOut{};
    return finalizeFlowLookup(ctx, flowKey, nameStr, paramA, paramB, fixedBuf.ptr()->data(),
                              scratchBuf.ptr()->data(), reinterpret_cast<u8*>(kindOut.ptr()));
}

void initWorldSystem031d3f74(u8* sys, s32 enableFlag) {
    const u32 flags27c = readU32(sys + 0x27cu) & 0xfffffff7u;
    const u32 flags278 = readU32(sys + 0x278u);
    writeU32(sys + 0x278u, enableFlag == 0 ? (flags278 & 0xfffffbffu) : (flags278 | 0x400u));
    writeU32(sys + 0x27cu, flags27c);

    u8* memA = callPtr(0x0308e5a0u, 0x124u, readPtr(sys + 0x04u), 4u);
    u8* objA = (memA != nullptr) ? callPtr(0x031e8a9cu, memA, readPtr(sys + 0x04u)) : nullptr;
    writePtr(sys + 0xe4u, objA);

    u8* memB = callPtr(0x0308e5a0u, 0x3cu, readPtr(sys + 0x04u), 4u);
    u8* objB = (memB != nullptr) ? callPtr(0x031b08c4u, memB, sys) : nullptr;
    writePtr(sys + 0xe8u, objB);

    writeGuestU32(0x1046d3d0u, toGuestAddr(sys));
    u8* debugMgr = readGuestPtr(0x1046fefcu);
    if (debugMgr != nullptr) {
        botw::GuestLocal<GuestSafeString> keyStr;
        keyStr->cstr = 0x10291de0u;
        keyStr->vtbl = 0x10263910u;

        botw::GuestLocal<GuestSafeString> valStr;
        valStr->cstr = callU32(0x031d3c64u);
        valStr->vtbl = 0x10263910u;
        callVoid(0x034de3d0u, debugMgr, keyStr.ptr(), valStr.ptr());
    }

    u8* sub = readPtr(sys + 0xe0u);
    callVoid(readGuestU32(readU32(sub + 0x04u) + 0x24u), sub);
    writeGuestU32(0x1046d3d0u, 0u);

    if ((readU32(sys + 0x278u) & 0x4000u) != 0u) {
        callVoid(0x0317a358u, readGuestPtr(0x1046ce60u), 1u);
    }
    writeU32(sys + 0x27cu, readU32(sys + 0x27cu));
    writeU32(sys + 0x278u, readU32(sys + 0x278u) | 0x200u);
}

u32 bindEffectRenderState039b13d8(u8* mgr, u8* drawCtx, u8* desc) {
    const u32 idx = readU8(desc);
    u8* table = readPtr(mgr + 0x1f0u);
    const u32 count = readU32(table + 0x04u);
    u8* entryA = readPtr(table + 0x08u);
    if (idx < count) {
        entryA += idx * 0x3444u;
    }
    u8* target = readPtr(entryA + 0x2e5cu);

    if (((readU8(mgr + 0x1096u) >> 5) & 1u) != 1u) {
        u8* entryB = readPtr(table + 0x08u);
        if (idx < readU32(table + 0x04u)) {
            entryB += idx * 0x3444u;
        }
        if (callS32(0x03976c08u, target, drawCtx, entryB + 0x3e0u) != 0) {
            u8* base = target + 0x08u;
            const u32 flags = readU32(target + 0x788u);
            writePtr(desc + 0x30u, base + ((flags & 1u) ^ 1u) * 0x92cu + 0x04u);
            writePtr(desc + 0x34u, base + (((flags >> 1) & 1u) ^ 1u) * 0x92cu + 0x184u);
            writePtr(desc + 0x38u, base + (((flags >> 3) & 1u) ^ 1u) * 0x92cu + 0x484u);
            writePtr(desc + 0x3cu, base + (((flags >> 2) & 1u) ^ 1u) * 0x92cu + 0x304u);
            writePtr(desc + 0x40u, base + (((flags >> 4) & 1u) ^ 1u) * 0x92cu + 0x604u);
            return 1u;
        }
    }

    callVoid(0x0399c200u, desc, drawCtx, 0u);
    return 0u;
}

u32 queueActorRequest033b5a38(u8* owner, u8* vecA, u8* vecB, u8 flagA, u8 flagB, u32 unusedVal,
                              u8 flagC) {
    (void)unusedVal;
    u8* lock = owner + 0x53cu;
    callVoid(0x030bb668u, lock);
    if (readU8(owner + 0x5fdu) != 0u) {
        callVoid(0x030bb69cu, lock);
        return 0u;
    }

    callVoid(0x0378da14u, owner + 0x578u);
    writeU32(owner + 0x5f4u, 0xffffffffu);
    writeU8(owner + 0x5f8u, 2u);
    writeU32(owner + 0x5e8u, readU32(vecB + 0x00u));
    writeU32(owner + 0x5ecu, readU32(vecB + 0x04u));
    writeU32(owner + 0x5f0u, readU32(vecB + 0x08u));
    writeU8(owner + 0x5fbu, flagC);
    writeU8(owner + 0x5fcu, flagA);
    writeU8(owner + 0x5fau, flagB);

    if (callS32(0x0378da88u, owner + 0x628u) != 0) {
        u8* actor = callPtr(0x0378de50u, owner + 0x628u, 0u, 0u);
        if (readGuestU32(0x1048823cu) == 0u) {
            writeGuestU32(0x1048823cu, 1u);
            writeGuestU32(0x10488240u, 0x102ba8e8u);
        }
        if (actor != nullptr && callS32(readGuestU32(readU32(actor + 0xe8u) + 0x0cu), actor,
                                        guestPtr(0x10488240u)) != 0) {
            callVoid(0x033af364u, actor);
        }
        callVoid(0x0378da14u, owner + 0x584u);
    }

    writeU8(owner + 0x60eu, 1u);
    writeU32(owner + 0x600u, readU32(vecA + 0x00u));
    writeU32(owner + 0x604u, readU32(vecA + 0x04u));
    writeU32(owner + 0x608u, readU32(vecA + 0x08u));
    callVoid(0x030bb69cu, lock);
    return 1u;
}

void dispatchActorEventA031b5a00(u8* receiver, u8* actorRef) {
    dispatchActorEventState(receiver, actorRef, 0u, 0x800006u);
}

void dispatchActorEventB031b5b68(u8* receiver, u8* actorRef) {
    dispatchActorEventState(receiver, actorRef, 1u, 0x800008u);
}

u32 queryParamEntry03830660(u8* mgr, u8* key, u8* outInfo) {
    botw::GuestLocal<be<u32>> modeArg(0xfu);
    botw::GuestLocal<std::array<u8, 156>> queryBuf{};
    u8* q = queryBuf.ptr()->data();

    callVoid(0x034cc1f8u, q, 0u, modeArg.ptr());
    if (callS32(0x038301e0u, mgr, q, key) != 0) {
        if (callS32(0x034cc2ccu, q, 0u) != 0) {
            callVoid(0x034c9f68u, q, outInfo);
            callVoid(0x034ca034u, q, outInfo + 0x0cu);
            const u32 flags = readU32(q + 0x58u);
            writeU32(outInfo + 0x18u, flags);
            writeU32(outInfo + 0x24u, (flags >> 6) & 0xfu);
            writeU32(outInfo + 0x1cu, 0u);
            writeU32(outInfo + 0x28u, 0u);
            u8* sub = readPtr(q + 0x94u);
            if (sub != nullptr) {
                const s32 subKind = readS32(sub + 0x7cu);
                if (subKind == 4 || subKind == 6) {
                    writeU32(outInfo + 0x28u, 1u);
                }
            }
            callVoid(0x034cc278u, q, 2u);
            return 1u;
        }
        if (readS32(mgr + 0x24u) == 0xf) {
            const u32 fallback = callU32(0x038304b8u, mgr, key, outInfo);
            callVoid(0x034cc278u, q, 2u);
            return fallback;
        }
    }
    callVoid(0x034cc278u, q, 2u);
    return 0u;
}

void updateTimedTrigger0387e8f4(u8* owner, u8* ctx) {
    u8* worldMgr = readGuestPtr(0x1047c258u);
    if (((readU32(readGuestPtr(0x1047c210u) + 0x1353cu) >> 11) & 1u) != 0u) {
        return;
    }

    const u32 coreId = callU32(0x04005070u);
    const u32 slotIdx = readGuestU32(0x1054aba0u + coreId * 4u);
    u8* dtPtr = readPtr(worldMgr + 0x3cu + (slotIdx < 3u ? slotIdx * 4u : 0u));
    const f32 remaining = readF32(owner + 0x3cu) - readF32(dtPtr);
    const f32 minTime = readGuestF32(0x1032b498u);

    botw::GuestLocal<std::array<u8, 12>> sampleA{};
    botw::GuestLocal<std::array<u8, 12>> sampleB{};
    s32 fired = 0;

    if (remaining < minTime) {
        writeF32(owner + 0x3cu, minTime);
        writeU8(owner + 0x34u, 1u);
        callVoid(0x0387d2f4u, owner, ctx, sampleA.ptr());
        fired = callS32(readGuestU32(readU32(owner + 0x4cu) + 0x24u), owner, ctx, sampleA.ptr(),
                        sampleB.ptr());
    } else {
        writeF32(owner + 0x3cu, remaining);
        if (readU8(owner + 0x34u) == 0u) {
            return;
        }
        callVoid(0x0387d2f4u, owner, ctx, sampleA.ptr());
        fired = callS32(readGuestU32(readU32(owner + 0x4cu) + 0x24u), owner, ctx, sampleA.ptr(),
                        sampleB.ptr());
    }

    if (fired != 0) {
        writeU8(owner + 0x34u, 0u);
        writeF32(owner + 0x3cu, readF32(owner + 0x40u) * readGuestF32(0x1032b49cu));
        callVoid(0x0387d944u, owner, guestPtr(0x1032b55cu), sampleB.ptr());
    }
}

u32 readStreamChecked0325bb34(u8* stream, u8* reader) {
    return readStreamCheckedWord(stream, reader);
}

u32 readStreamChecked0325bc98(u8* stream, u8* reader) {
    return readStreamCheckedWord(stream, reader);
}

u32 readStreamChecked0325bfb8(u8* stream, u8* reader) {
    return readStreamCheckedWord(stream, reader);
}

u32 readStreamChecked0325c2e4(u8* stream, u8* reader) {
    return readStreamCheckedWord(stream, reader);
}

u32 readStreamChecked0325c59c(u8* stream, u8* reader) {
    return readStreamCheckedWord(stream, reader);
}

u32 readStreamChecked0325c854(u8* stream, u8* reader) {
    return readStreamCheckedWord(stream, reader);
}

u32 readStreamChecked0325cb0c(u8* stream, u8* reader) {
    return readStreamCheckedWord(stream, reader);
}

u32 readStreamChecked0325ce4c(u8* stream, u8* reader) {
    return readStreamCheckedWord(stream, reader);
}

u32 readStreamChecked0325d1b4(u8* stream, u8* reader) {
    return readStreamCheckedWord(stream, reader);
}

void destroyTableSet0338fff4(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    u8* sub = self + 0x168u;
    writeU32(self + 0x184u, 0x102b8b68u);
    callVoid(0x037fc104u, self + 0x1c0u, 2u);
    writeU32(self + 0x1b4u, 0x102b8b88u);
    writeU32(self + 0x184u, 0x1027a664u);
    callVoid(0x030b6ff0u, sub, 0u);

    for (u32 i = 0u; i < 7u; ++i) {
        callVoid(0x037e6024u, self + 0x130u - i * 0x30u, 2u);
    }

    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u32 formatTypedParam034311c0(u8* owner, u8* outDst, u8* argStrPtr, u8* modePtr) {
    u8* resMgr = readPtr(owner + 0x88u);
    if (resMgr == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 8>> outStr{};
    callVoid(0x0396bd98u, outStr.ptr());

    const u32 mode = readU32(modePtr);
    if (mode == 1u) {
        return resolveAndFormatVariant(outStr.ptr()->data(), resMgr, outDst, 0x102c5cecu,
                                       argStrPtr);
    }
    if (mode == 3u) {
        return resolveAndFormatVariant(outStr.ptr()->data(), resMgr, outDst, 0x102c5cf4u,
                                       argStrPtr);
    }
    return 0u;
}

void updateFocusBounds0340eedc() {
    if (readGuestPtr(0x1047c318u) == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<be<u32>, 3>> posA{};
    (*posA)[0] = readGuestU32(0x10549dd0u);
    (*posA)[1] = readGuestU32(0x10549dd4u);
    (*posA)[2] = readGuestU32(0x10549dd8u);

    u8* focusMgr = readGuestPtr(0x1046cf88u);
    if (focusMgr != nullptr) {
        u8* focusInfo = callPtr(0x03191b70u, focusMgr);
        if (focusInfo != nullptr) {
            (*posA)[0] = readU32(focusInfo + 0x34u);
            (*posA)[1] = readU32(focusInfo + 0x38u);
            (*posA)[2] = readU32(focusInfo + 0x3cu);
        }
    }

    botw::GuestLocal<std::array<be<u32>, 3>> posB{};
    (*posB)[0] = readGuestU32(0x10549dd0u);
    (*posB)[1] = readGuestU32(0x10549dd4u);
    (*posB)[2] = readGuestU32(0x10549dd8u);

    u8* stageMgr = readGuestPtr(0x1046cd00u);
    if (stageMgr != nullptr) {
        u8* cameraMgr = readPtr(stageMgr + 0x90u);
        if (cameraMgr != nullptr) {
            u8* mtx = callPtr(readGuestU32(readU32(cameraMgr) + 0x29cu), cameraMgr);
            (*posB)[0] = readU32(mtx + 0x204u);
            (*posB)[1] = readU32(mtx + 0x214u);
            (*posB)[2] = readU32(mtx + 0x224u);
        }
    }

    if (readGuestU32(0x1046f57cu) == 4u) {
        (*posA)[0] = readGuestU32(0x10553890u);
        (*posA)[1] = readGuestU32(0x10553894u);
        (*posA)[2] = readGuestU32(0x10553898u);
    }

    callVoid(0x037c2614u, readGuestPtr(0x1047c318u), posA.ptr(), posB.ptr(), 2u, 0x400000u);
}

u8* createTaskHandle035287b0(u8* self, u8* params) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x14cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    const u32 argVal = readU32(params + 0x04u);
    writeU32(self + 0x00u, 0x102d7abcu);
    botw::GuestLocal<be<u32>> initVal(argVal);
    callVoid(0x03548524u, self + 0x04u, initVal.ptr());
    writeU8(self + 0x12cu, 0u);
    writeU32(self + 0x138u, 0u);
    writeU32(self + 0x04u, 0x102d7b34u);
    writeU32(self + 0x130u, 0u);
    writeU32(self + 0x00u, 0x102d7aecu);
    writeU8(self + 0x12du, 1u);
    writeU32(self + 0x134u, 0u);

    writeU32(self + 0x13cu, 1u);
    writeU32(self + 0x04u, 0x102d7c04u);
    writeU32(self + 0x00u, 0x102d7bbcu);

    writeU32(self + 0x00u, 0x102d7cb4u);
    writeU32(self + 0x04u, 0x102d7d0cu);

    u8* base = callPtr(0x03519568u);
    writeU32(self + 0x140u, readU32(base + 0x48u));
    writeU32(self + 0x144u, readGuestU32(0x102d7c8cu));
    writeU8(self + 0x148u, 0u);

    botw::GuestLocal<GuestSafeString> labelStr;
    labelStr->cstr = 0x102d7c90u;
    labelStr->vtbl = 0x10263910u;
    callVoid(0x03548710u, self + 0x04u, readPtr(params + 0x08u), labelStr.ptr(), 0u);
    return self;
}

void bindShaderUniforms039190e4(u8* owner, u8* drawArg, u32 unusedVal, u8* renderCtx) {
    (void)unusedVal;
    u8* item = readPtr(drawArg + 0x00u);
    u8* state = readPtr(drawArg + 0x04u);

    callVoid(0x036f36d0u, readGuestPtr(0x1047bf14u), readU8(item + 0x18u));
    callVoid(0x0399e7f8u, state);
    const u32 paramVal = callU32(0x0399e810u, state);
    callVoid(0x0399b3b4u, item, state);

    const u32 slotIdx = readU8(item + 0x19u);
    u8* shaderTarget = readPtr(readPtr(state + 0x14u) + slotIdx * 0x80u + 0x1cu);
    callVoid(0x03aedd24u, shaderTarget, readPtr(item + 0x14u), paramVal, renderCtx);

    const u32 blockIdx = readU32(owner + 0xdcu);
    u8* envMgr = readGuestPtr(0x1047bf14u);
    u8* uniformMgr = readPtr(readPtr(envMgr + 0x2c0u) + 0x4a4cu);

    u8* bufEntry = readPtr(owner + 0x0cu);
    if (blockIdx < readU32(owner + 0x08u)) {
        bufEntry += blockIdx * 0x2cu;
    }

    u8* slotBase = readPtr(readPtr(drawArg + 0x08u) + 0x04u);
    const s32 mappedSlot = callS32(readGuestU32(readU32(uniformMgr + 0x130cu) + 0x2cu),
                                   uniformMgr + 0x1308u, blockIdx * 2u + 0x13u);
    u8* locEntry = slotBase + mappedSlot * 4;

    u8* bufPtr = readPtr(bufEntry + 0x04u);
    const u32 bufSize = readU32(bufEntry + 0x08u);
    if (readS32(locEntry + 0x94u) != -1) {
        const s32 pixelLoc = static_cast<s8>(readU8(locEntry + 0x95u));
        if (pixelLoc != -1) {
            callVoid(0x04004848u, pixelLoc, bufSize, bufPtr);
        }
        const s32 vertexLoc = static_cast<s8>(readU8(locEntry + 0x94u));
        if (vertexLoc != -1) {
            callVoid(0x04004918u, vertexLoc, bufSize, bufPtr);
        }
        const s32 geomLoc = static_cast<s8>(readU8(locEntry + 0x96u));
        if (geomLoc != -1) {
            callVoid(0x04004818u, geomLoc, bufSize, bufPtr);
        }
    }
}

void destroyResourceHolder031a4710(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x00u, 0x1028d464u);
    callVoid(0x0308ead0u, self + 0xc4u);
    callVoid(0x0308ead0u, self + 0xd0u);
    callVoid(0x0308ead0u, self + 0xdcu);
    callVoid(0x0308ead0u, self + 0xe8u);

    auto releaseSlot = [&](u32 flagOff, u32 ptrOff) {
        u8* ptr = readPtr(self + ptrOff);
        if (ptr != nullptr) {
            readU32(self + flagOff);
            u8* mgr = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
            callVoid(readGuestU32(readU32(mgr + 0x0cu) + 0x3cu), mgr, ptr);
            writeU32(self + flagOff, 0u);
            writeU32(self + ptrOff, 0u);
        }
    };

    releaseSlot(0xf4u, 0xf8u);
    releaseSlot(0x104u, 0x108u);
    releaseSlot(0x114u, 0x118u);

    callVoid(0x030bb614u, self + 0x7cu, 2u);
    callVoid(0x030bb614u, self + 0x40u, 2u);
    callVoid(0x030bb614u, self + 0x04u, 2u);

    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

BOTW_EXPORT(0x0352739c, &acquireResourceEntry0352739c);
BOTW_EXPORT(0x03701dfc, &submitBoxBounds03701dfc);
BOTW_EXPORT(0x033a51c4, &resolveActorLabel033a51c4);
BOTW_EXPORT(0x032bd308, &syncActorTransform032bd308);
BOTW_EXPORT(0x03593430, &lookupFlowGlobal03593430);
BOTW_EXPORT(0x034bded0, &openSubFile034bded0);
BOTW_EXPORT(0x03593e34, &lookupFlowNamed03593e34);
BOTW_EXPORT(0x031d3f74, &initWorldSystem031d3f74);
BOTW_EXPORT(0x039b13d8, &bindEffectRenderState039b13d8);
BOTW_EXPORT(0x033b5a38, &queueActorRequest033b5a38);
BOTW_EXPORT(0x031b5a00, &dispatchActorEventA031b5a00);
BOTW_EXPORT(0x031b5b68, &dispatchActorEventB031b5b68);
BOTW_EXPORT(0x03830660, &queryParamEntry03830660);
BOTW_EXPORT(0x0387e8f4, &updateTimedTrigger0387e8f4);
BOTW_EXPORT(0x0325bb34, &readStreamChecked0325bb34);
BOTW_EXPORT(0x0325bc98, &readStreamChecked0325bc98);
BOTW_EXPORT(0x0325bfb8, &readStreamChecked0325bfb8);
BOTW_EXPORT(0x0325c2e4, &readStreamChecked0325c2e4);
BOTW_EXPORT(0x0325c59c, &readStreamChecked0325c59c);
BOTW_EXPORT(0x0325c854, &readStreamChecked0325c854);
BOTW_EXPORT(0x0325cb0c, &readStreamChecked0325cb0c);
BOTW_EXPORT(0x0325ce4c, &readStreamChecked0325ce4c);
BOTW_EXPORT(0x0325d1b4, &readStreamChecked0325d1b4);
BOTW_EXPORT(0x0338fff4, &destroyTableSet0338fff4);
BOTW_EXPORT(0x034311c0, &formatTypedParam034311c0);
BOTW_EXPORT(0x0340eedc, &updateFocusBounds0340eedc);
BOTW_EXPORT(0x035287b0, &createTaskHandle035287b0);
BOTW_EXPORT(0x039190e4, &bindShaderUniforms039190e4);
BOTW_EXPORT(0x031a4710, &destroyResourceHolder031a4710);

} // namespace ksys
