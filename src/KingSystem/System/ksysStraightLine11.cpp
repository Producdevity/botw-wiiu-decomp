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

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const be<s16>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) { return *reinterpret_cast<const gptr<u8>*>(p); }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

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

[[maybe_unused]] inline void emitXlinkEvent(u8* self, u8* posPtr, u8* bitfieldPtr, u8* propPtr,
                                            u32 eventNameAddr) {
    const u32 propVal = readU32(propPtr);
    u8* owner = readPtr(self + 0x18u);
    u8* xlinkUser = readPtr(readPtr(owner + 0x398u) + 0x40u);
    if (xlinkUser != nullptr) {
        callVoid(0x03b9fe0cu, xlinkUser, 4u);
        const u32 bits = readU32(bitfieldPtr);
        const u32 lowBits = bits & 0x3fu;
        const u32 mapped =
            callU32(0x0383a3a0u, readGuestPtr(0x1047c6e0u), lowBits, (bits >> 6) & 0xfu);
        callVoid(0x03b9fc80u, xlinkUser, 0u, lowBits);
        callVoid(0x03b9fc80u, xlinkUser, 1u, mapped);
        callVoid(0x03b9fc80u, xlinkUser, 6u, propVal);
        owner = readPtr(self + 0x18u);
    }

    const u64 foundPair = callU64(0x031abb78u, owner, guestPtr(eventNameAddr));
    const u32 handleAddr = static_cast<u32>(foundPair >> 32);
    const u32 handleTag = static_cast<u32>(foundPair & 0xffffffffu);
    if (handleAddr != 0u) {
        u8* handleObj = guestPtr(handleAddr);
        if (handleObj != nullptr && readU32(handleObj + 0x0cu) == handleTag) {
            callVoid(0x03c6fe5cu, posPtr, handleObj + 0x7cu);
            const u32 scaleVal = readGuestU32(0x1032f5b0u);
            writeU32(handleObj + 0x138u, readU32(handleObj + 0x138u) | 8u);
            writeU32(handleObj + 0x70u, scaleVal);
            writeU32(handleObj + 0x74u, scaleVal);
            writeU32(handleObj + 0x78u, scaleVal);
        }
    }
}

[[maybe_unused]] inline u8 queryTypedParam(u8* src, u8* key, u8* outStr, u32 typeAddr,
                                           u32 typeCount, u32 lookupFnAddr) {
    if (callS32(0x03420900u, outStr, guestPtr(typeAddr), typeCount) != 0) {
        callVoid(readGuestU32(readU32(outStr + 0x04u) + 0x1cu), outStr);
        return static_cast<u8>(callU32(lookupFnAddr, src, key, readPtr(outStr)));
    }

    botw::GuestLocal<std::array<u8, 8>> fallback{};
    callVoid(0x0396bd98u, fallback.ptr());
    u8 ok = 0u;
    if (callS32(0x0396c904u, src, fallback.ptr(), 0u) != 0) {
        callVoid(readGuestU32(readU32(outStr + 0x04u) + 0x1cu), outStr);
        if (callS32(lookupFnAddr, fallback.ptr(), key, readPtr(outStr)) != 0) {
            ok = 1u;
        }
    }
    return ok;
}

} // namespace

namespace ksys {

void resetChannels037f0058(u8* self) {
    callVoid(0x037fbff0u);
    callVoid(0x037fbff0u);
    u8* groupD = readPtr(self + 0xecu);
    callVoid(0x037d71ecu, groupD, 1u);
    callVoid(0x037d71ecu, groupD, 0u);
    callVoid(0x037d71ecu, groupD, 3u);
    callVoid(0x037d71ecu, groupD, 4u);

    callVoid(0x037fbff0u);
    callVoid(0x037fbff0u);
    u8* groupB = readPtr(self + 0xe4u);
    callVoid(0x037d71ecu, groupB, 0u);
    callVoid(0x037d71ecu, groupB, 1u);
    callVoid(0x037d71ecu, groupB, 2u);

    callVoid(0x037fbff0u);
    callVoid(0x037fbff0u);
    u8* groupC = readPtr(self + 0xe8u);
    callVoid(0x037d71ecu, groupC, 1u);
    callVoid(0x037d71ecu, groupC, 2u);
    callVoid(0x037d71ecu, groupC, 3u);
    callVoid(0x037d71ecu, groupC, 4u);
    callVoid(0x037d71ecu, groupC, 5u);
    callVoid(0x037d71ecu, groupC, 6u);

    callVoid(0x037fbff0u);
    callVoid(0x037fbff0u);
    u8* groupA = readPtr(self + 0xe0u);
    callVoid(0x037d71ecu, groupA, 0u);
    callVoid(0x037d71ecu, groupA, 1u);
    callVoid(0x037d71ecu, groupA, 2u);

    callVoid(0x037fbff0u);
    callVoid(0x037fbff0u);
}

u8* createResourceEntry03828748(u8* ctx, u8* heap) {
    botw::GuestLocal<GuestSafeString> emptyStr;
    emptyStr->cstr = 0x10263a00u;
    emptyStr->vtbl = 0x10263910u;

    botw::GuestLocal<std::array<u8, 76>> fixedStr{};
    initFixedSafeString(fixedStr->data(), 0x40u, 0x1032380cu);

    if (callS32(0x0383ee0cu, fixedStr.ptr(), emptyStr.ptr(), ctx + 0x04u, ctx + 0x0cu) == 0) {
        return nullptr;
    }

    u8* mem = callPtr(0x0308e5a0u, 0xc4u, heap, 4u);
    u8* obj = (mem != nullptr) ? callPtr(0x03824e4cu, mem, ctx, heap) : nullptr;
    callVoid(0x03827570u, obj, ctx, fixedStr.ptr(), emptyStr.ptr(), heap);
    return obj;
}

void formatNamedState038f39f0(u8* self, u8* outStr, u8* modePtr) {
    callVoid(0x038f32ecu, self);
    if (readU8(self + 0x54u) == 0u) {
        callVoid(readGuestU32(readU32(self + 0x10u) + 0x1cu), self + 0x0cu);
        const u32 mode = readU32(modePtr);
        const u32 kind = readU32(self + 0x00u);
        callVoid(0x030b0e10u, outStr, guestPtr(0x10335d24u), readPtr(self + 0x0cu),
                 readGuestPtr(0x1047ccc8u + mode * 4u), readGuestPtr(0x1047cce8u + kind * 4u));
        return;
    }

    u32 tableAddr = 0x1047cd00u;
    if (readU32(modePtr) == 3u) {
        tableAddr = 0x1047ccf4u;
    }
    callVoid(readGuestU32(readU32(self + 0x10u) + 0x1cu), self + 0x0cu);
    callVoid(0x030b0e10u, outStr, guestPtr(0x10335d34u), readPtr(self + 0x0cu),
             readGuestPtr(tableAddr + readU32(self + 0x00u) * 4u));
}

void finishStreamRead0325318c(u8* self) {
    writeU32(self + 0x20u, 4u);
    u8* mgr = readGuestPtr(0x1046c86cu);
    if (mgr == nullptr) {
        writeU32(self + 0x1cu, 0u);
        writeU32(self + 0x20u, 3u);
        return;
    }

    if (callS32(0x03252198u, self, self + 0x54u, self + 0x158u, 1u, 1u) == 0) {
        callVoid(readGuestU32(readU32(self + 0x58u) + 0x1cu), self + 0x54u);
        botw::GuestLocal<GuestSafeString> strTmp;
        strTmp->cstr = readU32(self + 0x54u);
        strTmp->vtbl = 0x10263910u;
        callVoid(0x03098b7cu, mgr, strTmp.ptr());
        writeU32(self + 0x20u, 3u);
        callVoid(0x03251d08u, self);
        return;
    }

    callVoid(0x03253140u, self);
    if (callS32(0x03251d08u, self) == 0) {
        writeU32(self + 0x20u, 3u);
    }
}

u32 readStreamU320325bdfc(u8* self, u8* stream) {
    if (readU32(self + 0x928u) + 4u >= readU32(self + 0x924u)) {
        return 0u;
    }

    callVoid(readGuestU32(readU32(stream) + 0x34u), stream);
    if (callS32(0x0324d200u) != 0) {
        botw::GuestLocal<std::array<be<u32>, 2>> valPair{};
        callVoid(0x04004fd0u, valPair.ptr(), readPtr(self + 0x920u) + readU32(self + 0x928u), 4u,
                 0u);
        (*valPair)[1] = 1u;
        u32 val = static_cast<u32>((*valPair)[0]);
        if ((readU8(self + 0xaecu) & 2u) != 0u) {
            val = callU32(readGuestU32(0x102630ecu), val);
            (*valPair)[0] = val;
        }
        callVoid(readGuestU32(readU32(stream) + 0xacu), stream, val);
    }

    writeU32(self + 0x928u, readU32(self + 0x928u) + 4u);
    writeU32(self + 0x92cu, readU32(self + 0x92cu) - 4u);
    return 1u;
}

void emitTargetMarker03286ed4(u8* self) {
    botw::GuestLocal<std::array<u8, 12>> handle{};
    u8* h = handle->data();
    writeU8(h + 0x00u, 0u);
    writeU32(h + 0x04u, 0u);
    writeU8(h + 0x08u, 0u);

    const s32 idx = callS32(0x03286d84u, self, handle.ptr(), -1);
    if (idx < 0) {
        u8* holder = readPtr(self);
        if (holder != nullptr) {
            u8* target = readPtr(holder);
            if (target != nullptr) {
                botw::GuestLocal<std::array<u8, 76>> strA{};
                botw::GuestLocal<std::array<u8, 76>> strB{};
                u8 nul = 0u;
                initFixedSafeString(strA->data(), 0x40u, 0x102a0fd8u, &nul);
                initFixedSafeString(strB->data(), 0x40u, 0x102a0fd8u);
                (void)nul;
                callVoid(0x033a0184u, target, strA.ptr(), strB.ptr());

                botw::GuestLocal<std::array<u8, 144>> msgBuf{};
                const f32 x = readF32(target + 0x204u);
                const f32 y = readF32(target + 0x214u);
                const f32 z = readF32(target + 0x224u);
                callVoid(0x03287c20u, msgBuf.ptr(), guestPtr(0x102a10e0u), static_cast<f64>(x),
                         static_cast<f64>(y), static_cast<f64>(z));
            }
        }
    }

    callVoid(0x031f9d70u, handle.ptr(), 2u);
}

void initShapeTable033c15bc() {
    writeGuestU32(0x1054f834u, 0u);
    writeGuestU32(0x1054f82cu, readGuestU32(0x102bb86cu));
    writeGuestU32(0x1054f838u, readGuestU32(0x102bb864u));
    writeGuestU32(0x1054f830u, readGuestU32(0x102bb870u));
    writeGuestU32(0x1054f844u, readGuestU32(0x102bb874u));
    writeGuestU32(0x1054f848u, readGuestU32(0x102bb814u));
    writeGuestU32(0x1054f84cu, readGuestU32(0x102bb878u));
    writeGuestU32(0x1054f850u, readGuestU32(0x102bb814u));
    writeGuestU32(0x1054f854u, readGuestU32(0x102bb870u));
    writeGuestU32(0x1054f858u, readGuestU32(0x102bb814u));
    writeGuestU32(0x1054f85cu, readGuestU32(0x102bb87cu));
    writeGuestU32(0x1054f860u, readGuestU32(0x102bb814u));
    writeGuestU32(0x1054f864u, readGuestU32(0x102bb814u));
    writeGuestU32(0x1054f868u, readGuestU32(0x102bb87cu));
    writeGuestU32(0x1054f86cu, readGuestU32(0x102bb814u));
    writeGuestU32(0x1054f870u, readGuestU32(0x102bb870u));
    writeGuestU32(0x1054f874u, readGuestU32(0x102bb814u));
    writeGuestU32(0x1054f878u, readGuestU32(0x102bb878u));
    writeGuestU32(0x1054f87cu, readGuestU32(0x102bb814u));
    writeGuestU32(0x1054f880u, readGuestU32(0x102bb874u));
    writeGuestU32(0x1054f840u, 0x008004efu);
    writeGuestU32(0x1054f884u, readGuestU32(0x102bb87cu));
    writeGuestU32(0x1054f888u, readGuestU32(0x102bb880u));
    writeGuestU32(0x1054f88cu, readGuestU32(0x102bb870u));
    writeGuestU32(0x1054f890u, readGuestU32(0x102bb880u));
    writeGuestU32(0x1054f894u, readGuestU32(0x102bb878u));
    writeGuestU32(0x1054f898u, readGuestU32(0x102bb880u));
    writeGuestU32(0x1054f89cu, readGuestU32(0x102bb874u));
    writeGuestU32(0x1054f8a0u, readGuestU32(0x102bb880u));
    writeGuestU32(0x1054f8a4u, readGuestU32(0x102bb880u));
    writeGuestU32(0x1054f8a8u, readGuestU32(0x102bb874u));
    writeGuestU32(0x1054f8acu, readGuestU32(0x102bb880u));
    writeGuestU32(0x1054f8b0u, readGuestU32(0x102bb878u));
    writeGuestU32(0x1054f8b4u, readGuestU32(0x102bb880u));
    writeGuestU32(0x1054f8b8u, readGuestU32(0x102bb870u));
    writeGuestU32(0x1054f8bcu, readGuestU32(0x102bb880u));
    writeGuestU32(0x1054f83cu, readGuestU32(0x102bb868u));
    writeGuestU32(0x1054f8c0u, readGuestU32(0x102bb87cu));
}

void updateCameraLens03435ad4(u8* self, u8* modelObj) {
    botw::GuestLocal<std::array<be<f32>, 2>> lensParams{};
    callVoid(0x0343fe78u, lensParams.ptr(), readPtr(self + 0x84u));

    const s32 matIdx =
        callS32(readGuestU32(readU32(modelObj + 0x74u) + 0xc4u), modelObj, guestPtr(0x10554160u));
    if (matIdx >= 0) {
        const u32 slot = callU32(readGuestU32(readU32(modelObj + 0x74u) + 0xd4u), modelObj, matIdx,
                                 guestPtr(0x10554158u));
        botw::GuestLocal<std::array<be<f32>, 2>> scaleVec{};
        botw::GuestLocal<be<f32>> rotVal{};
        botw::GuestLocal<std::array<be<f32>, 2>> offsetVec{};
        callVoid(readGuestU32(readU32(modelObj + 0x74u) + 0x174u), modelObj, matIdx, slot,
                 scaleVec.ptr(), rotVal.ptr(), offsetVec.ptr());

        const f32 p0 = static_cast<f32>((*lensParams)[0]);
        const f32 p1 = static_cast<f32>((*lensParams)[1]);
        const f32 base = readGuestF32(0x10554598u);
        (*offsetVec)[0] = static_cast<f32>((*offsetVec)[0]) + (base - base / p0);
        (*scaleVec)[0] = p0;
        (*scaleVec)[1] = p0 * p1;

        callVoid(readGuestU32(readU32(modelObj + 0x74u) + 0x17cu), modelObj, matIdx, slot,
                 scaleVec.ptr(), offsetVec.ptr(), static_cast<f32>(*rotVal));
    }
}

u8* constructRenderBank034c6cd0(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x195dcu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x195d8u, 0x102cca40u);
    callVoid(0x03ad348cu, self);
    callVoid(0x03ad417cu, self + 0x18cu);
    writeU32(self + 0x1acu, 0x102cc8ecu);
    callVoid(0x0420cbd8u, self + 0x1b0u, 0x24u, 0x2ecu, 0x034c883cu);

    callVoid(0x03ad348cu, self + 0x6ae0u);
    callVoid(0x03ad417cu, self + 0x6c6cu);
    writeU32(self + 0x6c8cu, 0x102cc8ecu);
    callVoid(0x0420cbd8u, self + 0x6c90u, 0x24u, 0x2c0u, 0x034c88a8u);

    callVoid(0x03ad417cu, self + 0xcf90u);
    writeU32(self + 0xcfb0u, 0x102cc8ecu);
    callVoid(0x0420cbd8u, self + 0xcfb4u, 0x24u, 0x2c0u, 0x034c88a8u);

    callVoid(0x03ad417cu, self + 0x132b4u);
    writeU32(self + 0x132d4u, 0x102cc8ecu);
    callVoid(0x0420cbd8u, self + 0x132d8u, 0x24u, 0x2c0u, 0x034c88a8u);

    return self;
}

u64 resolveEntry035802ac(u8* self) {
    if (readPtr(self + 0x68u) != nullptr &&
        readU8(readPtr(self + 0x54u)) != static_cast<u8>(readGuestU8(0x10263a00u))) {
        u8* obj = callPtr(0x03580290u, self);
        if (obj != nullptr) {
            callVoid(readGuestU32(readU32(self + 0x6cu) + 0x24u), self, obj);
            callVoid(readGuestU32(readU32(self + 0x58u) + 0x1cu), self + 0x54u);
            const u64 res = callU64(0x03b91130u, obj, readPtr(self + 0x54u));
            writeU32(self + 0x5cu, static_cast<u32>(res >> 32));
            writeU32(self + 0x60u, static_cast<u32>(res & 0xffffffffu));
            callVoid(readGuestU32(readU32(self + 0x6cu) + 0x2cu), self, obj, self + 0x5cu);
            return (static_cast<u64>(readU32(self + 0x5cu)) << 32) |
                   static_cast<u64>(readU32(self + 0x60u));
        }
    }
    return 0ull;
}

u8* constructActorParam03629db0(u8* self, u8* vec4Ptr, u8* paramMeta) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x5cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<std::array<u8, 4>> localOut{};
    callVoid(0x0329df04u, self, localOut.ptr(), paramMeta, 1u);

    writeU32(self + 0x08u, 0x102fdb34u);
    writeU32(self + 0x30u, readU32(vec4Ptr + 0x00u));
    writeU32(self + 0x34u, readU32(vec4Ptr + 0x04u));
    writeU32(self + 0x38u, readU32(vec4Ptr + 0x08u));
    writeU32(self + 0x3cu, readU32(vec4Ptr + 0x0cu));
    writeU32(self + 0x50u, 0u);
    writeU32(self + 0x48u, 0u);
    writeU32(self + 0x4cu, 0u);
    writeU32(self + 0x54u, 0u);
    writeU8(self + 0x41u, 0u);
    writeU32(self + 0x44u, 0u);
    writeU8(self + 0x40u, 0u);
    writeU32(self + 0x58u, readGuestU32(0x102fd56cu));

    botw::GuestLocal<std::array<u8, 40>> descBuf{};
    callVoid(0x03192504u, descBuf.ptr());

    botw::GuestLocal<GuestSafeString> typeStr;
    typeStr->cstr = 0x102fd570u;
    typeStr->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, descBuf.ptr(), typeStr.ptr());

    u8* regObj = callPtr(0x0367a1a0u, readGuestPtr(0x1047be88u));
    callVoid(0x031947c4u, self, descBuf.ptr(), regObj);
    return self;
}

void initTerrainSystem036e79b4(u8* self, u8* worldCtx, u8* cfgPtr, u8* resA, u8* resB) {
    writePtr(self + 0x00u, cfgPtr);
    u8* subArg = readPtr(self + 0x04u);

    callVoid(0x036e6f08u, self + 0x0008u, worldCtx, cfgPtr, subArg);
    callVoid(0x036f03bcu, self + 0x06ecu, worldCtx, cfgPtr, subArg);
    callVoid(0x036f0500u, self + 0x0cf0u, worldCtx, cfgPtr, subArg);
    callVoid(0x036f0644u, self + 0x1308u, worldCtx, cfgPtr, subArg);
    callVoid(0x036f0788u, self + 0x19bcu, worldCtx, cfgPtr, subArg);
    callVoid(0x036e7154u, self + 0x2ac4u, worldCtx, cfgPtr, subArg);
    callVoid(0x036f0a10u, self + 0x31b8u, worldCtx, cfgPtr, subArg);

    if (resA != nullptr && resB != nullptr) {
        callVoid(0x036e71c8u, self + 0x0008u, worldCtx, resA, resB);
        callVoid(0x036e746cu, self + 0x2ac4u, worldCtx, resA, resB);
        callVoid(0x036e7710u, self + 0x0cf0u, worldCtx, resA, resB);
    }
}

u32 resolveAndLoad0371f914(u8* mgr, u8* dst, u8* key, u8* loadOpt) {
    botw::GuestLocal<std::array<u8, 140>> pathStr{};
    initFixedSafeString(pathStr->data(), 0x80u, 0x1030bd38u);

    botw::GuestLocal<std::array<u8, 84>> tmpState{};
    callVoid(0x037e5bfcu, tmpState.ptr());

    if (callS32(0x0371e88cu, mgr, pathStr.ptr(), tmpState.ptr(), key, loadOpt) == 0) {
        callVoid(0x037e5be8u, tmpState.ptr(), 0u);
        return 0u;
    }

    const u32 result = callU32(0x037e63a4u, dst, pathStr.ptr(), tmpState.ptr(), 0u);
    callVoid(0x037e5be8u, tmpState.ptr(), 0u);
    return result;
}

void updateNodeEffects03832534(u8* self) {
    botw::GuestLocal<std::array<u8, 260>> items{};
    callVoid(0x0420cbd8u, items.ptr(), 0x10u, 0x10u, 0x0383325cu);

    u8* holder = readPtr(self + 0x04u);
    u8* target = readPtr(holder + 0x394u);
    if (target != nullptr) {
        botw::GuestLocal<std::array<be<u32>, 2>> paramA{};
        (*paramA)[0] = readGuestU32(0x10323e14u);
        (*paramA)[1] = readGuestU32(0x10323e18u);
        bool matched = (callS32(0x0370f324u, target, 0x26u, 0u, 0u, 0u, paramA.ptr(), 1u) != 0);
        if (!matched) {
            botw::GuestLocal<std::array<be<u32>, 2>> paramB{};
            (*paramB)[0] = readGuestU32(0x10323e14u);
            (*paramB)[1] = readGuestU32(0x10323e18u);
            matched = (callS32(0x0370f324u, target, 0x27u, 0u, 0u, 0u, paramB.ptr(), 1u) != 0);
        }
        if (matched) {
            u8* sub = readPtr(holder + 0x398u);
            callVoid(0x03b91130u, readPtr(sub + 0x44u), guestPtr(0x103241ecu));
        }
    }

    callVoid(0x0420cd64u, items.ptr(), 0x10u, 0x10u, 0x038332ccu, 0u, 0u);
}

void emitXlinkEventA0389cb90(u8* self, u8* posPtr, u8* bitfieldPtr, u8* propPtr) {
    emitXlinkEvent(self, posPtr, bitfieldPtr, propPtr, 0x1032f5b4u);
}

void emitXlinkEventB0389cc9c(u8* self, u8* posPtr, u8* bitfieldPtr, u8* propPtr) {
    emitXlinkEvent(self, posPtr, bitfieldPtr, propPtr, 0x1032f5c4u);
}

f32 evalCurveParam03968f18(u8* mgr, u8* obj, u32 forceEval, u8* key) {
    u8* target = readPtr(obj + 0x00u);
    if (((readU32(obj + 0x59cu) >> 9) & 1u) != 0u) {
        botw::GuestLocal<std::array<be<u32>, 2>> defPair{};
        (*defPair)[0] = readGuestU32(0x10345570u);
        (*defPair)[1] = readGuestU32(0x10345574u);
        return callF32(0x03712f44u, target, 0x1eu, defPair.ptr(), 0u);
    }

    u8* keyId = callPtr(0x03718e6cu, mgr, key);
    u8* entry = callPtr(0x0385de60u, obj, keyId);
    if (forceEval == 0u) {
        return readF32(entry + 0x04u);
    }

    botw::GuestLocal<std::array<be<u32>, 2>> defPair{};
    (*defPair)[0] = readGuestU32(0x10345570u);
    (*defPair)[1] = readGuestU32(0x10345574u);
    const f32 val = callF32(0x03712f44u, target, 0x1eu, defPair.ptr(), 0u);
    writeF32(entry + 0x04u, val);
    return val;
}

void setupDebugBars035bfc78(u8* self, u8* drawCtx) {
    callVoid(0x035bf7bcu, self, 0x80u, 8u, 2u, drawCtx, readGuestF32(0x102e9924u));
    callVoid(0x035bfc08u, self, 0u, 0x27u, drawCtx);
    callVoid(0x035bfc08u, self, 1u, 0x1du, drawCtx);

    callVoid(0x035bf7bcu, self + 0x348u, 0xa0u, 8u, 2u, drawCtx, readGuestF32(0x102e9928u));
    callVoid(0x035bfc08u, self + 0x348u, 0u, 0x27u, drawCtx);
    callVoid(0x035bfc08u, self + 0x348u, 1u, 0x1du, drawCtx);

    callVoid(0x035bf7bcu, self + 0x690u, 0xc0u, 8u, 2u, drawCtx, readGuestF32(0x102e992cu));
    callVoid(0x035bfc08u, self + 0x690u, 0u, 0x27u, drawCtx);
    callVoid(0x035bfc08u, self + 0x690u, 1u, 0x1du, drawCtx);
}

u32 initHeapBlock035d2d24(u8* self, u8* buf, u32 size) {
    const u32 hdrSize = callU32(0x030a6124u, 4u);
    if (size <= hdrSize + 0x14u) {
        return 0u;
    }

    callVoid(0x030bc4e8u, self + 0x94u);

#if BOTW_GUEST_LAYOUT
    const u32 rawAddr = toGuestAddr(buf);
    const u32 alignedAddr = (rawAddr + 3u) & ~3u;
    u8* block = (alignedAddr != 0u) ? guestPtr(alignedAddr) : nullptr;
    const u32 availSize = (rawAddr + size) - (alignedAddr + 12u);
#else
    const uintptr_t rawAddr = reinterpret_cast<uintptr_t>(buf);
    const uintptr_t alignedAddr = (rawAddr + 3u) & ~uintptr_t(3u);
    u8* block = reinterpret_cast<u8*>(alignedAddr);
    const u32 availSize = static_cast<u32>((rawAddr + size) - (alignedAddr + 12u));
#endif

    if (block != nullptr) {
        writeU32(block + 0x04u, 0u);
        writeU32(block + 0x00u, 0u);
    }

    botw::GuestLocal<GuestSafeString> tagStr;
    tagStr->cstr = 0x102ec924u;
    tagStr->vtbl = 0x10263910u;
    u8* heap = callPtr(0x030a5fa4u, block + 0x0cu, availSize, tagStr.ptr(),
                       static_cast<u32>(readU16(self + 0x90u) & 1u));
    writePtr(block + 0x08u, heap);

    u8* node = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u), buf);
    callVoid(readGuestU32(readU32(node + 0x0cu) + 0xd4u), node, heap);
    callVoid(0x0308e7e8u, self + 0x10cu, block + readS32(self + 0x118u));
    writeU32(self + 0x114u, readU32(self + 0x114u) + 1u);
    callVoid(0x030bc56cu, self + 0x94u);
    return 1u;
}

u32 dispatchArchiveReq037d58a4(u8* self, u8* reqKey, u8* extraA, u8* extraB, u8* extraC,
                               u8* extraD) {
    const u32 threadId = callU32(0x040050c0u, readGuestU32(readGuestU32(0x1046c920u) + 0x60u));
    if (readU32(self + 0x14u) != threadId) {
        return 0u;
    }

    u8* inner = readPtr(self + 0x1cu);
    botw::GuestLocal<std::array<be<u32>, 2>> pairZero{};
    botw::GuestLocal<std::array<u8, 64>> reqBuf{};
    callVoid(0x03625968u, reqBuf.ptr(), reqKey, extraA, extraB, extraC, pairZero.ptr(), extraD);

    if (readU8(inner + 0x80u) == 0u) {
        callVoid(0x03625ba8u, reqBuf.ptr(), 2u);
        return 0u;
    }

    const u32 slotOffset = (readU32(inner + 0x5cu) ^ 1u) * 8u;
    u8* queueObj = inner + 0x60u + slotOffset;
    const u32 result = callU32(readGuestU32(readU32(queueObj) + 0x14u), queueObj, reqBuf.ptr());
    if (result != 0u) {
        writeU8(inner + 0x70u, 1u);
    }
    callVoid(0x03625ba8u, reqBuf.ptr(), 2u);
    return result;
}

u8* constructStateObj031b7e4c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x50u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU8(self + 0x1cu, 0u);
    writeU32(self + 0x0cu, 2u);
    writeU32(self + 0x4cu, 0x1028f16cu);
    writeU32(self + 0x2cu, 2u);
    writeU32(self + 0x34u, 4u);
    writeU32(self + 0x18u, 0x1028f0fcu);
    writeU32(self + 0x44u, 2u);
    writeU32(self + 0x28u, 0x1028f11cu);
    writeU32(self + 0x14u, 5u);
    writeU32(self + 0x38u, 0x1028f14cu);
    writeU32(self + 0x3cu, 6u);
    writeU32(self + 0x48u, 0x1028f15cu);
    writeU32(self + 0x24u, 3u);
    writeU32(self + 0x30u, 0x1028f12cu);
    writeU32(self + 0x40u, 0x1028f13cu);
    writeU32(self + 0x10u, 0x1028f0ecu);
    writeU32(self + 0x20u, 0x1028f10cu);
    writeU8(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0x1028f0dcu);
    callVoid(0x031b66fcu, self, 0u, guestPtr(0x10549fecu));
    return self;
}

u32 dequeueAndLink034c4af4(u8* self, u8* item, u8* outArg) {
    if ((readU32(self + 0x9cu) & 0x3fffffffu) == 0u) {
        return 0xffffffffu;
    }

    u8* queueHead = readPtr(self + 0xa4u);
    u8* entry = readPtr(queueHead);
    const u32 idx = static_cast<u32>(static_cast<s32>(readS16(entry + 0x00u)));

    u8* tbl = readPtr(self + 0x18u);
    u8* slotPtr = nullptr;
    if (idx < readU32(tbl + 0x1cu)) {
        slotPtr = readPtr(readPtr(tbl + 0x24u) + idx * 4u);
    }

    u8* target = readPtr(slotPtr);
    botw::GuestLocal<std::array<u8, 12>> outVec{};
    callVoid(readGuestU32(readU32(target + 0x74u) + 0x64u), target, outArg, outVec.ptr(),
             static_cast<s32>(readS16(entry + 0x02u)));

    u8* prevList = readPtr(item + 0x0cu);
    if (prevList != nullptr) {
        writePtr(item + 0x0cu, nullptr);
        callVoid(0x0308e808u, item);
        writeU32(prevList + 0x08u, readU32(prevList + 0x08u) - 1u);
    }

    writePtr(item + 0x0cu, self + 0xc4u);
    callVoid(0x0308e7e8u, self + 0xc4u, item);
    writeU32(self + 0xccu, readU32(self + 0xccu) + 1u);
    return 0u;
}

void resetUiState03586b0c() {
    u8* mgr = readGuestPtr(0x1047c390u);
    callVoid(0x03589694u, readPtr(mgr + 0x28u));

    botw::GuestLocal<be<u32>> cmdA(5u);
    callVoid(0x0357a9ccu, readPtr(readGuestPtr(0x1047c390u) + 0x40u), cmdA.ptr(), 0u);

    botw::GuestLocal<be<u32>> cmdB(4u);
    callVoid(0x0357a9ccu, readPtr(readGuestPtr(0x1047c390u) + 0x40u), cmdB.ptr(), 0u);

    u8* holder = callPtr(0x03bb14d8u);
    if (holder != nullptr) {
        u8* target = readPtr(holder + 0x08u);
        botw::GuestLocal<u8> flagA(1u);
        callVoid(readGuestU32(readU32(target + 0x08u) + 0x4cu), target, flagA.ptr(), 1u);
        botw::GuestLocal<u8> flagB(1u);
        callVoid(readGuestU32(readU32(target + 0x08u) + 0x3cu), target, flagB.ptr(), 0u,
                 readGuestF32(0x104722ccu));
    }

    callVoid(0x03bb5860u, readPtr(readGuestPtr(0x1047c390u) + 0x4cu) + 0x504u,
             readGuestF32(0x102e5914u), readGuestF32(0x104722ccu));
}

u8* constructActorEntry0366dabc(u8* self, u8* paramVec, u8* entryMeta) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x48u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<std::array<u8, 4>> localOut{};
    callVoid(0x0329df04u, self, localOut.ptr(), entryMeta, 1u);

    writeU32(self + 0x08u, 0x10302864u);
    writeU32(self + 0x2cu, readU32(paramVec + 0x00u));
    writeU32(self + 0x30u, readU32(paramVec + 0x04u));
    writeU32(self + 0x34u, readU32(paramVec + 0x08u));
    writeU32(self + 0x38u, readU32(paramVec + 0x0cu));
    writeU32(self + 0x3cu, readU32(paramVec + 0x10u));
    writeU8(self + 0x44u, 0u);
    writeU32(self + 0x40u, readU32(paramVec + 0x14u));
    writeU8(self + 0x45u, 0u);

    botw::GuestLocal<std::array<u8, 40>> descBuf{};
    callVoid(0x03192504u, descBuf.ptr());
    writeU32(descBuf->data() + 0x08u, readU32(paramVec + 0x00u));

    botw::GuestLocal<GuestSafeString> typeStr;
    typeStr->cstr = 0x103025e8u;
    typeStr->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, descBuf.ptr(), typeStr.ptr());

    u8* regObj = callPtr(0x0367a1a0u, readGuestPtr(0x1047be88u));
    callVoid(0x031947c4u, self, descBuf.ptr(), regObj);
    return self;
}

u8* lookupNamedNode0378f924(u8* self, u8* nameStr, u8* checkPtr) {
    const u32 checkVal = readU32(checkPtr);
    u8* lockPtr = self + 0x18u;
    callVoid(0x030bb668u, lockPtr);

    callVoid(readGuestU32(readU32(nameStr + 0x04u) + 0x1cu), nameStr);

    botw::GuestLocal<std::array<be<u32>, 3>> key{};
    (*key)[0] = callU32(0x030c5d30u, readPtr(nameStr));
    (*key)[1] = readU32(nameStr);
    (*key)[2] = 0x10263910u;

    u8* bucket = callPtr(0x03790ff8u, self + 0x6cu, readPtr(self + 0x6cu), key.ptr());
    if (bucket != nullptr) {
        u8* node = readPtr(bucket + 0x1cu);
        botw::GuestLocal<be<u32>> checkLocal(checkVal);
        if (callS32(0x0378f478u, self, node, checkLocal.ptr()) != 0) {
            callVoid(0x030bb69cu, lockPtr);
            return node;
        }
    }

    callVoid(0x030bb69cu, lockPtr);
    return nullptr;
}

void buildDrawTarget031d4a10(u8* self) {
    callVoid(0x031b0f10u, readPtr(self + 0xe8u));
    callVoid(readGuestU32(readU32(self) + 0x5cu), self);

    botw::GuestLocal<std::array<be<u32>, 9>> cfg{};
    (*cfg)[0] = 0x40u;
    (*cfg)[1] = 0u;
    (*cfg)[2] = 8u;
    (*cfg)[3] = 0u;
    (*cfg)[4] = 8u;
    (*cfg)[5] = 0u;
    (*cfg)[6] = 0xffffffffu;
    callVoid(0x03c5c268u, cfg.ptr());

    const u32 size = static_cast<u32>((*cfg)[1]);
    botw::GuestLocal<std::array<u8, 4>> outFlag{};
    u8* mem = callPtr(0x0308e5e0u, size, readPtr(self + 0x04u), outFlag.ptr());
    writePtr(self + 0xf0u, mem);

    botw::GuestLocal<std::array<be<u32>, 2>> memDesc{};
    (*memDesc)[0] = toGuestAddr(mem);
    (*memDesc)[1] = size;
    callVoid(0x03c5c318u, cfg.ptr(), self + 0xf4u, memDesc.ptr());

    u8* sub = readPtr(self + 0xe0u);
    callVoid(readGuestU32(readU32(sub + 0x04u) + 0x44u), sub, self + 0xf4u,
             readPtr(self + 0xecu) + 0x10u);

    if (callS32(0x031d20c0u, self) != 0) {
        callVoid(0x031d20d8u, self);
    }
    callVoid(0x031d2128u, self);
}

void calcOrbitPoint0334393c(u8* unusedCtx, u8* outVec, u8* outClamped, f32 inputVal) {
    (void)unusedCtx;
    const f32 step = readGuestF32(0x102b4094u);
    const s32 q = static_cast<s32>(inputVal / step);
    const s32 evenQ = static_cast<s32>((static_cast<u32>(q) + (static_cast<u32>(q) >> 31)) & ~1u);
    const s32 snappedIdx = q + (q - evenQ);
    f32 clamped = static_cast<f32>(static_cast<f64>(snappedIdx)) * step;

    const f32 minVal = readGuestF32(0x102b40a0u);
    if (clamped < minVal) {
        clamped = minVal;
    } else {
        const f32 maxVal = readGuestF32(0x102b406cu);
        if (clamped > maxVal) {
            clamped = maxVal;
        }
    }
    writeF32(outClamped, clamped);

    botw::GuestLocal<std::array<be<f32>, 4>> mat{};
    callVoid(0x02f06044u, mat.ptr(), clamped * readGuestF32(0x102b4070u));

    const f32 c0 = readGuestF32(0x10549dc0u);
    const f32 c1 = readGuestF32(0x10549dc4u);
    const f32 m0 = static_cast<f32>((*mat)[0]);
    const f32 m1 = static_cast<f32>((*mat)[1]);
    const f32 m2 = static_cast<f32>((*mat)[2]);
    const f32 m3 = static_cast<f32>((*mat)[3]);

    writeF32(outVec + 0x00u, std::fmaf(m0, c0, m1 * c1));
    writeF32(outVec + 0x04u, std::fmaf(m2, c0, m3 * c1));
}

void initDrawConfig0338b6e8() {
    writeGuestU32(0x1054f5ccu, readGuestU32(0x102b7920u));
    writeGuestU32(0x1054f5fcu, readGuestU32(0x102b7278u));
    writeGuestU32(0x1054f600u, readGuestU32(0x102b7278u));
    writeGuestU32(0x1054f604u, readGuestU32(0x102b7278u));
    writeGuestU32(0x1054f5f0u, readGuestU32(0x102b7278u));
    writeGuestU32(0x1054f5d0u, readGuestU32(0x102b7924u));
    writeGuestU32(0x1054f5f4u, readGuestU32(0x102b7278u));
    writeGuestU32(0x1054f5e0u, readGuestU32(0x102b727cu));
    writeGuestU32(0x1054f60cu, readGuestU32(0x102b7278u));
    writeGuestU32(0x1054f610u, readGuestU32(0x102b7278u));
    writeGuestU32(0x1054f5d8u, readGuestU32(0x102b7278u));
    writeGuestU32(0x1054f5dcu, readGuestU32(0x102b7278u));
    writeGuestU32(0x1054f5f8u, readGuestU32(0x102b7278u));
    writeGuestU32(0x1054f5c4u, 0u);
    writeGuestU32(0x1054f608u, readGuestU32(0x102b7278u));
    writeGuestU32(0x1054f5e4u, readGuestU32(0x102b728cu));
    writeGuestU32(0x1054f5e8u, readGuestU32(0x102b7398u));
    writeGuestU32(0x1054f5ecu, readGuestU32(0x102b728cu));
    writeGuestU32(0x1054f5d4u, 0x008004efu);
    writeGuestU32(0x1054f5c8u, readGuestU32(0x102b727cu));
    writeGuestU32(0x1054f614u, readGuestU32(0x102b727cu));
    writeGuestU32(0x1054f618u, readGuestU32(0x102b727cu));
    writeGuestU32(0x1054f61cu, readGuestU32(0x102b727cu));
    writeGuestU32(0x1054f630u, 0x0338b5ccu);
    writeGuestU32(0x1054f62cu, 0x102b71f0u);
    writeGuestU32(0x1054f620u, readGuestU32(0x102b7278u));
    writeGuestU32(0x1054f624u, readGuestU32(0x102b7278u));
    writeGuestU32(0x1054f628u, readGuestU32(0x102b7278u));
}

u32 bindMaterialNode033bceb4(u8* self, u8* nameKey, u8* target, u8* optA, u8* optB) {
    if (target != nullptr) {
        u8* fnTable = readPtr(target + 0xe8u);
        u8* ctx = readPtr(self + 0x60u);

        u8* strA = callPtr(0x033943e0u, ctx, nameKey);
        callVoid(readGuestU32(readU32(strA + 0x04u) + 0x1cu), strA);
        u8* cstrA = readPtr(strA);

        u8* strB = callPtr(0x033943e4u, ctx, nameKey);
        callVoid(readGuestU32(readU32(strB + 0x04u) + 0x1cu), strB);
        u8* cstrB = readPtr(strB);

        if (callS32(readU32(fnTable + 0x56cu), target, nameKey, readPtr(self + 0x60u), cstrA, cstrB,
                    optA, optB) != 0) {
            if (callS32(0x033bccd8u, self, nameKey) != 0) {
                callVoid(0x033bcdb0u, self, nameKey);
            }
            callVoid(0x033bce10u, self, nameKey, target);
            return 1u;
        }
    }
    return 0u;
}

BOTW_EXPORT(0x037f0058, &resetChannels037f0058);
BOTW_EXPORT(0x03828748, &createResourceEntry03828748);
BOTW_EXPORT(0x038f39f0, &formatNamedState038f39f0);
BOTW_EXPORT(0x0325318c, &finishStreamRead0325318c);
BOTW_EXPORT(0x0325bdfc, &readStreamU320325bdfc);
BOTW_EXPORT(0x03286ed4, &emitTargetMarker03286ed4);
BOTW_EXPORT(0x033c15bc, &initShapeTable033c15bc);
BOTW_EXPORT(0x03435ad4, &updateCameraLens03435ad4);
BOTW_EXPORT(0x034c6cd0, &constructRenderBank034c6cd0);
BOTW_EXPORT(0x035802ac, &resolveEntry035802ac);
BOTW_EXPORT(0x03629db0, &constructActorParam03629db0);
BOTW_EXPORT(0x036e79b4, &initTerrainSystem036e79b4);
BOTW_EXPORT(0x0371f914, &resolveAndLoad0371f914);
BOTW_EXPORT(0x03832534, &updateNodeEffects03832534);
BOTW_EXPORT(0x0389cb90, &emitXlinkEventA0389cb90);
BOTW_EXPORT(0x0389cc9c, &emitXlinkEventB0389cc9c);
BOTW_EXPORT(0x03968f18, &evalCurveParam03968f18);
BOTW_EXPORT(0x035bfc78, &setupDebugBars035bfc78);
BOTW_EXPORT(0x035d2d24, &initHeapBlock035d2d24);
BOTW_EXPORT(0x037d58a4, &dispatchArchiveReq037d58a4);
BOTW_EXPORT(0x031b7e4c, &constructStateObj031b7e4c);
BOTW_EXPORT(0x034c4af4, &dequeueAndLink034c4af4);
BOTW_EXPORT(0x03586b0c, &resetUiState03586b0c);
BOTW_EXPORT(0x0366dabc, &constructActorEntry0366dabc);
BOTW_EXPORT(0x0378f924, &lookupNamedNode0378f924);
BOTW_EXPORT(0x031d4a10, &buildDrawTarget031d4a10);
BOTW_EXPORT(0x0334393c, &calcOrbitPoint0334393c);
BOTW_EXPORT(0x0338b6e8, &initDrawConfig0338b6e8);
BOTW_EXPORT(0x033bceb4, &bindMaterialNode033bceb4);

} // namespace ksys
