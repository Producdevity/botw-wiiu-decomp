#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kCafeOsBlockMoveAddr = 0x04004fd0u;
[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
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

[[maybe_unused]] inline u32 readGuestU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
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
    const u32 target = static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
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

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writePtr(u8* p, const u8* v) {
    *reinterpret_cast<botw::gptr<const u8>*>(p) = v;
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

template <typename... Args> [[maybe_unused]] inline f64 callF64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0;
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

[[maybe_unused]] inline u32 writeStreamWordHelper(u8* self, u8* source) {
    const u8 mode = readU8(self + 0x938u);
    const u32 pos = readU32(self + 0x928u);
    const u32 limit = (mode == 0u) ? readU32(self + 0x924u) : readU32(self + 0x940u);
    if (!(pos + 4u < limit)) {
        return 0u;
    }

    const u32 value = callU32(readGuestU32(readU32(source) + 0x14u), source);
    botw::GuestLocal<std::array<u8, 4>> wordBuf{};
    writeU32(wordBuf.ptr()->data(), value);

    const u32 curPos = readU32(self + 0x928u);
    u8* basePtr = (readU8(self + 0x938u) == 0u) ? readPtr(self + 0x920u) : readPtr(self + 0x93cu);
    callVoid(kCafeOsBlockMoveAddr, basePtr + curPos, wordBuf.ptr()->data(), 4u, 0u);
    writeU32(self + 0x928u, readU32(self + 0x928u) + 4u);
    return 1u;
}

[[maybe_unused]] inline void destroySoundHandleHelper(u8* self, u32 flags, u32 vtblAddr) {
    if (self == nullptr) {
        return;
    }
    const u32 initVal = readGuestU32(0x10331a10u);
    writeU32(self + 0x48u, vtblAddr);
    writeU32(self + 0xc0u, initVal);
    if (readPtr(self + 0xbcu) != nullptr) {
        callVoid(0x033e2f30u, readPtr(self + 0x40u) + 0x448u);
        writePtr(self + 0xbcu, nullptr);
    }
    if (readPtr(self + 0x80u) != nullptr) {
        (void)readU32(self + 0x7cu);
        u8* mgr = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        callVoid(readGuestU32(readU32(mgr + 0x0cu) + 0x3cu), mgr, readPtr(self + 0x80u));
        writeU32(self + 0x7cu, 0u);
        writeU32(self + 0x80u, 0u);
    }
    callVoid(0x03a83798u, self + 0x50u, 2u);
    callVoid(0x038b5bb8u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

[[maybe_unused]] inline void destroyResourceTaskHelper(u8* self, u32 flags, u32 vtbl238,
                                                       u32 vtbl220, u32 vtbl18c, u32 vtbl20,
                                                       u32 baseVtbl18c, u32 handleFlagOff,
                                                       u32 handlePtrOff) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x238u, vtbl238);
    writeU32(self + 0x220u, vtbl220);
    writeU32(self + 0x18cu, vtbl18c);
    writeU32(self + 0x20u, vtbl20);
    if (readPtr(self + handlePtrOff) != nullptr) {
        (void)readU32(self + handleFlagOff);
        u8* mgr = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        callVoid(readGuestU32(readU32(mgr + 0x0cu) + 0x3cu), mgr, readPtr(self + handlePtrOff));
        writeU32(self + handleFlagOff, 0u);
        writeU32(self + handlePtrOff, 0u);
    }
    callVoid(0x037e58bcu, self + 0x220u, 0u);
    writeU32(self + 0x18cu, baseVtbl18c);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

[[maybe_unused]] inline bool checkSharedParamHandle(u8* paramObj) {
    if (readGuestU32(0x1048ba40u) == 0u) {
        writeGuestU32(0x1048ba40u, 1u);
        writeGuestU32(0x1048ba44u, 0x1028b564u);
    }
    return paramObj != nullptr && callS32(readGuestU32(readU32(paramObj) + 0x0cu), paramObj) != 0;
}

} // namespace

namespace ksys {

u32 writeStreamWordA_0325d670(u8* self, u8* source) { return writeStreamWordHelper(self, source); }

u32 writeStreamWordB_0325d8d8(u8* self, u8* source) { return writeStreamWordHelper(self, source); }

u32 writeStreamWordC_0325db40(u8* self, u8* source) { return writeStreamWordHelper(self, source); }

u32 writeStreamWordD_0325dfa0(u8* self, u8* source) { return writeStreamWordHelper(self, source); }

u32 writeStreamWordE_0325e400(u8* self, u8* source) { return writeStreamWordHelper(self, source); }

u32 writeStreamWordF_0325e860(u8* self, u8* source) { return writeStreamWordHelper(self, source); }

u32 writeStreamWordG_0325eabc(u8* self, u8* source) { return writeStreamWordHelper(self, source); }

u32 writeStreamWordH_0325ed24(u8* self, u8* source) { return writeStreamWordHelper(self, source); }

void resetActorComponents_037dc208(u8* self, u8* val_1, u8* heap) {
    callVoid(0x038f0e80u, readPtr(self + 0x38u));
    u8* comp = readPtr(self + 0x18u);
    callVoid(readGuestU32(readU32(comp) + 0x14u), comp, val_1);
    callVoid(0x0359a78cu, readPtr(self + 0x20u), val_1);
    callVoid(0x0355f058u, readPtr(self + 0x1cu), val_1);
    callVoid(0x03586368u, readPtr(self + 0x48u), val_1);
    callVoid(0x038fb8fcu, readPtr(self + 0x30u) + 0x24u, val_1);

    if (readGuestU32(0x1046fefcu) != 0u && heap != nullptr) {
        u8* mem = callPtr(0x0308e5a0u, 0x3cu, heap, 4u);
        u8* obj = nullptr;
        if (mem != nullptr) {
            obj = callPtr(0x0357e358u, mem);
        }
        writePtr(self + 0x158u, obj);
    }

    callVoid(0x037dbd24u, self, 1u);
    callVoid(0x037dc16cu, self);
    u8* tailObj = readPtr(self + 0x164u);
    if (tailObj != nullptr) {
        callVoid(0x038f832cu, tailObj);
    }
}

bool dispatchEvent_0327fe90(u8* self, u8* eventArg) {
    if (readPtr(eventArg + 0x04u) == nullptr) {
        return false;
    }

    u8* vtbl = readPtr(self + 0x0cu);
    if (callS32(readGuestU32(vtbl + 0x12cu), self, eventArg) != 0) {
        writeS32(self + 0x1cu, readS32(self + 0x1cu) + 1);
        if (*readPtr(self + 0x24u) != 0u) {
            botw::GuestLocal<std::array<u8, 4>> flagBuf{};
            writeU32(flagBuf.ptr()->data(), 0x03000009u);
            u8* val = callPtr(0x030e0414u, eventArg);
            callVoid(0x030e9a28u, self, val, flagBuf.ptr()->data(), 0u);
        }
    }

    if (*readPtr(self + 0x24u) == 0u) {
        return readS32(readPtr(self + 0x20u)) <= readS32(self + 0x1cu);
    }
    return false;
}

void updateNavMaskOrCallback_034874dc(u8* self, u8* target) {
    const u32 valA = callU32(0x03487148u, self);
    const u32 valB = callU32(0x03487488u, self);
    u8* node = callPtr(0x034870f8u, self);
    const u32 tag = readU32(node + 0x1cu);
    const u32 selfFlags = readU32(self + 0x50u);

    if (target == nullptr) {
        if ((selfFlags & 1u) == 0u) {
            callVoid(0x03487248u, self, valA | (valB << 26u));
        } else {
            const u32 outVal = (valA == 0x37u) ? 0x80000017u : (valA - 0x20u);
            callVoid(0x03487248u, self, outVal);
        }
    } else if (readU32(target + 0x0cu) == (selfFlags & 1u)) {
        botw::GuestLocal<std::array<u8, 4>> bufA{};
        botw::GuestLocal<std::array<u8, 4>> bufB{};
        writeU32(bufA.ptr()->data(), valA);
        writeU32(bufB.ptr()->data(), valB);
        u8* vtbl = readPtr(target + 0x20u);
        const u32 res = callU32(readGuestU32(vtbl + 0x24u), target, tag, bufA.ptr()->data(),
                                bufB.ptr()->data());
        callVoid(0x03487248u, self, res);
    }
}

u32 copyScaledParams_03180730(u8* self, u8* outParams) {
    if (!checkSharedParamHandle(outParams)) {
        return 0u;
    }

    const f32 scale = callF32(0x03181cecu, self);
    const f32 baseVal = readF32(self + 0x3cu);
    const u32 v0 = readU32(self + 0x40u);
    const u32 v1 = readU32(self + 0x44u);
    const u32 v2 = readU32(self + 0x48u);
    const u32 v3 = readU32(self + 0x4cu);
    writeU32(outParams + 0x18u, readU32(self + 0x50u));
    writeF32(outParams + 0x04u, baseVal * scale);
    writeU32(outParams + 0x14u, v3);
    writeU32(outParams + 0x10u, v2);
    writeU32(outParams + 0x08u, v0);
    writeU32(outParams + 0x0cu, v1);
    return 1u;
}

u32 resolveTrackEntry_034da4e4(u8* outPrimary, u8* outSecondary, u8* track, const u8* idxPtr) {
    if (readS32(idxPtr) == -1) {
        writeU32(outPrimary, 0u);
        writeU32(outSecondary, 0u);
        return 1u;
    }

    if (readU8(track + 0x1du) != 0u && readU32(track + 0x24u) != 0u) {
        writeU32(outSecondary, callU32(readGuestU32(readU32(track) + 0xd4u), track));
    }

    if (readU8(track + 0x1eu) == 0u) {
        writeU32(outPrimary, readU32(track + 0x0cu));
    } else {
        writeU32(outPrimary, callU32(0x040f2254u, track, readS32(idxPtr)));
    }
    return 0u;
}

void loadAndBindResource_0378298c(u8* self, u8* pathStr) {
    botw::GuestLocal<std::array<u8, 80>> reqBuf{};
    botw::GuestLocal<std::array<u8, 8>> extStr{};
    u8* req = reqBuf.ptr()->data();
    u8* ext = extStr.ptr()->data();

    callVoid(0x037e5bfcu, req);
    callVoid(0x030b0cb8u, req + 0x08u, pathStr);
    writeU32(ext + 0x00u, 0x10319030u);
    writeU32(ext + 0x04u, kSafeStringVtblAddr);

    u8* handle = callPtr(0x037e6210u, self + 0x6ed8u, ext, req, 0u);
    if (readGuestU32(0x10485eecu) == 0u) {
        writeGuestU32(0x10485eecu, 1u);
        writeGuestU32(0x104868ecu, 0x10318b84u);
    }
    if (handle != nullptr && callS32(readGuestU32(readU32(handle) + 0x0cu), handle) == 0) {
        handle = nullptr;
    }

    callVoid(0x03b9abacu, readGuestPtr(0x1047f018u), readPtr(handle + 0x04u));
    callVoid(0x037e5be8u, req, 0u);
}

u8* lookupSubEntry_031c6cdc(u8* self) {
    u8* actor = callPtr(0x0378df20u, readPtr(self + 0x00u), nullptr);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x1029082cu);
    }
    if (actor != nullptr && callS32(readGuestU32(readU32(actor + 0xe8u) + 0x0cu), actor) == 0) {
        actor = nullptr;
    }
    if (actor == nullptr) {
        return nullptr;
    }

    botw::GuestLocal<std::array<u8, 8>> keyStr{};
    u8* ks = keyStr.ptr()->data();
    writeU32(ks + 0x00u, readU32(readPtr(self + 0x04u)) + 2u);
    writeU32(ks + 0x04u, kSafeStringVtblAddr);
    return callPtr(0x0314cc4cu, readPtr(actor + 0x390u) + 0x74u, ks);
}

u8* createNavMeshHandleA_034bce18(u8* val_0, u8* owner, u8* val_2, u8* heap) {
    u8* mem = callPtr(0x0308e5a0u, 0x24u, heap, 4u);
    u8* obj = nullptr;
    if (mem != nullptr) {
        obj = callPtr(0x038d9938u, mem, owner + 0x50u, val_2);
    }

    botw::GuestLocal<std::array<u8, 12>> ctx{};
    u8* ctxPtr = ctx.ptr()->data();
    writeU32(ctxPtr + 0x00u, 0x102cc46cu);
    writePtr(ctxPtr + 0x04u, val_0);
    writePtr(ctxPtr + 0x08u, owner);

    if (callS32(0x038d9b08u, obj, ctxPtr, heap) != 0) {
        return obj;
    }
    if (obj != nullptr) {
        callVoid(readGuestU32(readU32(obj) + 0x14u), obj, 3u);
    }
    return nullptr;
}

void accumulateWeightedValue_03865594(u8* ctx, u8* valuePtr, u8* table, u8* obj) {
    if (readGuestU32(0x10489e8cu) == 0u) {
        writeGuestU32(0x10489e8cu, 1u);
        writeGuestU32(0x10496664u, 0x10328798u);
    }
    if (obj != nullptr && callS32(readGuestU32(readU32(obj + 0x54u) + 0x0cu), obj) != 0) {
        const f32 cur = readF32(valuePtr);
        const f32 fallback = readGuestF32(0x103287c0u);
        writeF32(valuePtr, (cur >= 0.0f) ? cur : fallback);

        u8* key = callPtr(0x03718e6cu, ctx, obj);
        u8* entry = callPtr(0x0385de60u, table, key);
        const f32 weight = readF32(obj + 0xa4u);
        const f32 factor = readF32(entry + 0x04u);
        const f32 base = readF32(valuePtr);
        writeF32(valuePtr, std::fmaf(factor, weight, base));
    }
}

u32 readParams_03180818(u8* self, u8* outParams) {
    if (!checkSharedParamHandle(outParams)) {
        return 0u;
    }

    const u32 v0 = readU32(self + 0x50u);
    const u32 v1 = readU32(self + 0x48u);
    const u32 v2 = readU32(self + 0x3cu);
    const u32 v3 = readU32(self + 0x44u);
    const u32 v4 = readU32(self + 0x4cu);
    writeU32(outParams + 0x08u, readU32(self + 0x40u));
    writeU32(outParams + 0x04u, v2);
    writeU32(outParams + 0x14u, v4);
    writeU32(outParams + 0x18u, v0);
    writeU32(outParams + 0x0cu, v3);
    writeU32(outParams + 0x10u, v1);
    return 1u;
}

u32 writeParams_031808f4(u8* self, const u8* inParams) {
    if (!checkSharedParamHandle(const_cast<u8*>(inParams))) {
        return 0u;
    }

    const u32 v0 = readU32(inParams + 0x18u);
    const u32 v1 = readU32(inParams + 0x10u);
    const u32 v2 = readU32(inParams + 0x04u);
    const u32 v3 = readU32(inParams + 0x0cu);
    const u32 v4 = readU32(inParams + 0x14u);
    writeU32(self + 0x40u, readU32(inParams + 0x08u));
    writeU32(self + 0x3cu, v2);
    writeU32(self + 0x4cu, v4);
    writeU32(self + 0x50u, v0);
    writeU32(self + 0x44u, v3);
    writeU32(self + 0x48u, v1);
    return 1u;
}

u8* createNavMeshHandleB_034bcc74(u8* val_0, u8* owner, u8* heap) {
    u8* mem = callPtr(0x0308e5a0u, 0x18u, heap, 4u);
    u8* obj = nullptr;
    if (mem != nullptr) {
        obj = callPtr(0x038da288u, mem, owner + 0x50u);
    }

    botw::GuestLocal<std::array<u8, 12>> ctx{};
    u8* ctxPtr = ctx.ptr()->data();
    writeU32(ctxPtr + 0x00u, 0x102cc46cu);
    writePtr(ctxPtr + 0x04u, val_0);
    writePtr(ctxPtr + 0x08u, owner);

    if (callS32(0x038da43cu, obj, ctxPtr, heap) != 0) {
        return obj;
    }
    if (obj != nullptr) {
        callVoid(readGuestU32(readU32(obj) + 0x14u), obj, 3u);
    }
    return nullptr;
}

void destroySoundHandleA_038b5ef4(u8* self, u32 flags) {
    destroySoundHandleHelper(self, flags, 0x10331b48u);
}

void destroySoundHandleB_038bad80(u8* self, u32 flags) {
    destroySoundHandleHelper(self, flags, 0x10331d90u);
}

void updateSyncState_039a8d54(u8* self, u32 enableFlag, u8* val_2) {
    const u32 masked = enableFlag & readU32(self + 0x46dcu) & 1u;
    if (masked == 0u) {
        callVoid(0x03a2406cu, self + 0x40c0u);
        writeU32(self + 0x46dcu, (readU32(self + 0x46dcu) | 0x100u) & 0xfffffffdu);
        callVoid(0x03a24088u, self + 0x40c0u);
    } else {
        callVoid(0x03a240a4u, self + 0x40c0u, 0u, 1u, val_2);
        writeU32(self + 0x46dcu, readU32(self + 0x46dcu) & 0xfffffeffu);
        callVoid(0x03a24088u, self + 0x40c0u);
    }

    if (callS32(0x039a5f98u, self) != 0) {
        callVoid(0x03b257b0u, readPtr(self + 0x4708u));
    }
    if (callS32(0x039a5f78u, self) != 0) {
        u8* listener = readPtr(self + 0x46d8u);
        callVoid(readGuestU32(readU32(listener) + 0x24u), listener, self, masked);
    }
}

void destroyResourceTaskA_035ddcc4(u8* self, u32 flags) {
    destroyResourceTaskHelper(self, flags, 0x102eeef0u, 0x102eef00u, 0x102eeee0u, 0x102eee38u,
                              0x102eeb58u, 0x2e4u, 0x2e8u);
}

void destroyResourceTaskB_035e9878(u8* self, u32 flags) {
    destroyResourceTaskHelper(self, flags, 0x102f21d8u, 0x102f21e8u, 0x102f21c8u, 0x102f2130u,
                              0x102f1e50u, 0x240u, 0x244u);
}

void createArenaHeap_037c0ec4(u8* self, u8* val_1, u8* parentHeap, u8* flagObj) {
    s32 sizeMb = 0x55;
    if (callS32(readGuestU32(readU32(flagObj) + 0x0cu), flagObj) != 0) {
        sizeMb = 0x4b;
    }
    u8* globalCfg = readGuestPtr(0x1047b3fcu);
    if (readU8(globalCfg + 0x316u) != 0u && parentHeap == nullptr) {
        sizeMb -= 0x0f;
    }
    sizeMb += 5;

    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    writeU32(nameStr.ptr()->data() + 0x00u, 0x1031c250u);
    writeU32(nameStr.ptr()->data() + 0x04u, kSafeStringVtblAddr);

    u8* heap = callPtr(0x03625220u, static_cast<u32>(sizeMb) << 20u, nameStr.ptr()->data(), val_1,
                       parentHeap, 4u, 1u, 0u);
    writePtr(self + 0xe4u, heap);
    writeU16(heap + 0x90u, static_cast<u16>(readU16(heap + 0x90u) | 1u));
}

void configureCollisionBody_0337a3bc(u8* unusedSelf, u8* body) {
    (void)unusedSelf;
    if (readGuestU32(0x10486ce0u) == 0u) {
        writeGuestU32(0x10486ce0u, 1u);
        writeGuestU32(0x10486cdcu, 0x102b71d0u);
    }
    if (body != nullptr && callS32(readGuestU32(readPtr(body + 0x0cu) + 0x14u), body) != 0) {
        const f32 val = readGuestF32(0x102b7278u);
        callVoid(0x0348e624u, body, static_cast<f64>(val));

        u8* maskPtr = callPtr(0x034914fcu, body);
        botw::GuestLocal<std::array<u8, 12>> matMask{};
        u8* mm = matMask.ptr()->data();
        writeU32(mm + 0x08u, 0x102b3138u);
        const u32 loMask = readU32(maskPtr + 0x00u);
        writeU32(mm + 0x04u, readU32(maskPtr + 0x04u));
        writeU32(mm + 0x00u, loMask | 0x40000000u);
        callVoid(0x034914f4u, body, mm);
        callVoid(0x0333bcecu, mm, 2u);
    }
}

u8* findOrLookupEntry_033aea30(u8* self, u8* key) {
    u8* actor = callPtr(0x0378de50u, self + 0x540u, nullptr, nullptr);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x102ba314u);
    }
    if (actor == nullptr || callS32(readGuestU32(readU32(actor + 0xe8u) + 0x0cu), actor) == 0) {
        return callPtr(0x0379c1c4u, self, key);
    }
    return nullptr;
}

u8* findArchiveResource_03588e60(u8* unusedSelf, u8* pathStr, u8* val_2) {
    (void)unusedSelf;
    botw::GuestLocal<std::array<u8, 88>> queryBuf{};
    u8* qb = queryBuf.ptr()->data();
    callVoid(0x037e5bfcu, qb);
    writeU32(qb + 0x50u, 0u);
    callVoid(0x030b0cb8u, qb + 0x48u, pathStr);
    writePtr(qb + 0x50u, val_2);
    writeU32(qb + 0x20u, 4u);

    u8* res = callPtr(0x037f0eb8u, readGuestPtr(0x1047c3c8u), qb);
    if (readGuestU32(0x10485eecu) == 0u) {
        writeGuestU32(0x10485eecu, 1u);
        writeGuestU32(0x104868ecu, 0x102e5a50u);
    }
    if (res != nullptr && callS32(readGuestU32(readU32(res) + 0x0cu), res) == 0) {
        res = nullptr;
    }
    callVoid(0x037e5be8u, qb, 0u);
    return res;
}

void syncMessageValue_03609ca4(u8* self, u8* strArg, const u8* valuePtr) {
    if (*readPtr(strArg + 0x00u) != readGuestU8(0x10263a00u) && readU32(valuePtr) != 0u) {
        botw::GuestLocal<std::array<u8, 8>> changedBuf{};
        writeU8(changedBuf.ptr()->data(), 0u);

        u8* strVtbl = readPtr(strArg + 0x04u);
        callVoid(readGuestU32(strVtbl + 0x1cu), strArg);
        callVoid(0x03a30730u, readPtr(self + 0x00u), readPtr(strArg + 0x00u), valuePtr,
                 changedBuf.ptr()->data(), readU32(self + 0x28u), 1u, 0u);

        const u32 nextState = (readU8(changedBuf.ptr()->data()) != 0u) ? 1u : 0xffffffffu;
        writeU32(self + 0x28u, nextState);
        callVoid(0x03a35310u, readPtr(self + 0x08u), self + 0x58u);
        writeU8(self + 0x35u, 1u);
    }
}

void unregisterRenderNode_0392a884(u8* self, u32 shouldRemove) {
    if (shouldRemove != 0u) {
        u8* mgr = readPtr(readGuestPtr(0x1047bf14u) + 0x364u);
        if (readGuestU32(0x10485f20u) == 0u) {
            writeGuestU32(0x10485f20u, 1u);
            writeGuestU32(0x10492358u, 0x10339c28u);
        }
        if (mgr == nullptr || callS32(readGuestU32(readPtr(mgr + 0x50u) + 0x0cu), mgr) == 0) {
            callVoid(0x03096d7cu, nullptr, self + 0x04u);
        } else {
            callVoid(0x03096d7cu, mgr, self + 0x04u);
        }
    }
    callVoid(0x03096af8u, readPtr(readGuestPtr(0x1047bf14u) + 0x364u), self + 0x04u);
    writeU32(self + 0x48u, readU32(self + 0x48u) & 0xfffffffeu);
}

} // namespace ksys

BOTW_EXPORT(0x0325d670, &ksys::writeStreamWordA_0325d670);
BOTW_EXPORT(0x0325d8d8, &ksys::writeStreamWordB_0325d8d8);
BOTW_EXPORT(0x0325db40, &ksys::writeStreamWordC_0325db40);
BOTW_EXPORT(0x0325dfa0, &ksys::writeStreamWordD_0325dfa0);
BOTW_EXPORT(0x0325e400, &ksys::writeStreamWordE_0325e400);
BOTW_EXPORT(0x0325e860, &ksys::writeStreamWordF_0325e860);
BOTW_EXPORT(0x0325eabc, &ksys::writeStreamWordG_0325eabc);
BOTW_EXPORT(0x0325ed24, &ksys::writeStreamWordH_0325ed24);
BOTW_EXPORT(0x037dc208, &ksys::resetActorComponents_037dc208);
BOTW_EXPORT(0x0327fe90, &ksys::dispatchEvent_0327fe90);
BOTW_EXPORT(0x034874dc, &ksys::updateNavMaskOrCallback_034874dc);
BOTW_EXPORT(0x03180730, &ksys::copyScaledParams_03180730);
BOTW_EXPORT(0x034da4e4, &ksys::resolveTrackEntry_034da4e4);
BOTW_EXPORT(0x0378298c, &ksys::loadAndBindResource_0378298c);
BOTW_EXPORT(0x031c6cdc, &ksys::lookupSubEntry_031c6cdc);
BOTW_EXPORT(0x034bce18, &ksys::createNavMeshHandleA_034bce18);
BOTW_EXPORT(0x03865594, &ksys::accumulateWeightedValue_03865594);
BOTW_EXPORT(0x03180818, &ksys::readParams_03180818);
BOTW_EXPORT(0x031808f4, &ksys::writeParams_031808f4);
BOTW_EXPORT(0x034bcc74, &ksys::createNavMeshHandleB_034bcc74);
BOTW_EXPORT(0x038b5ef4, &ksys::destroySoundHandleA_038b5ef4);
BOTW_EXPORT(0x038bad80, &ksys::destroySoundHandleB_038bad80);
BOTW_EXPORT(0x039a8d54, &ksys::updateSyncState_039a8d54);
BOTW_EXPORT(0x035ddcc4, &ksys::destroyResourceTaskA_035ddcc4);
BOTW_EXPORT(0x035e9878, &ksys::destroyResourceTaskB_035e9878);
BOTW_EXPORT(0x037c0ec4, &ksys::createArenaHeap_037c0ec4);
BOTW_EXPORT(0x0337a3bc, &ksys::configureCollisionBody_0337a3bc);
BOTW_EXPORT(0x033aea30, &ksys::findOrLookupEntry_033aea30);
BOTW_EXPORT(0x03588e60, &ksys::findArchiveResource_03588e60);
BOTW_EXPORT(0x03609ca4, &ksys::syncMessageValue_03609ca4);
BOTW_EXPORT(0x0392a884, &ksys::unregisterRenderNode_0392a884);
