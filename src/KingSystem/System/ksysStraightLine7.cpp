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

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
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

[[maybe_unused]] inline void initArchiveRequestBase(u8* req, u8 flag0, u8 flag1, u8 mode,
                                                    u32 handleId, u32 cb0Addr, u32 cb2Addr,
                                                    u32 dataVal) {
    writeU8(req + 0x00u, flag0);
    writeU8(req + 0x01u, flag1);
    writeU8(req + 0x02u, mode);
    writeU32(req + 0x04u, handleId);
    writeU32(req + 0x08u, 0u);
    writeU32(req + 0x0cu, cb0Addr);
    writeU32(req + 0x10u, 0u);
    writeU32(req + 0x14u, 0u);
    writeU32(req + 0x18u, cb2Addr);
    writeU32(req + 0x1cu, 0x10263a00u);
    writeU32(req + 0x20u, 0x10263910u);
    writeU32(req + 0x24u, 0x102d03a8u);
    writeU8(req + 0x28u, 1u);
    writeU8(req + 0x29u, 0u);
    writeU8(req + 0x2au, 0u);
    writeU8(req + 0x2bu, 1u);
    writeU8(req + 0x2cu, 0u);
    writeU32(req + 0x30u, 0u);
    writeU32(req + 0x34u, 0u);
    writeU32(req + 0x38u, 0u);
    writeU32(req + 0x3cu, 0x10263a00u);
    writeU32(req + 0x40u, 0x10263910u);
    writeU32(req + 0x44u, 0u);
    writeU32(req + 0x48u, 0x10263a00u);
    writeU32(req + 0x4cu, 0x10263910u);
    writeU32(req + 0x50u, 0u);
    writeU32(req + 0x54u, dataVal);
    writeU32(req + 0x58u, 0u);
    writeU32(req + 0x5cu, 0u);
    writeU32(req + 0x60u, 0x10263a00u);
    writeU32(req + 0x64u, 0x10263910u);
}

[[maybe_unused]] inline void initSamplerSlots(u8* owner, u8* arg, u32 keyAddr,
                                              const std::array<u32, 5>& slotNames, u32 endKeyAddr) {
    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = keyAddr;
    keyStr->vtbl = 0x10263910u;

    const s32 idx = static_cast<s32>(callU32(0x03a7dc28u, owner, keyStr.ptr()));
    u8* entry = nullptr;
    if (idx >= 0 && static_cast<u32>(idx) < readU32(owner + 0x1cu)) {
        entry = readPtr(owner + 0x20u) + static_cast<u32>(idx) * 0xacu;
    }
    callVoid(0x03a7b300u, entry, 5u, arg);

    for (u32 i = 0u; i < 5u; ++i) {
        keyStr->cstr = slotNames[i];
        keyStr->vtbl = 0x10263910u;
        callVoid(0x03a7b4d4u, entry, i, keyStr.ptr());
    }

    callVoid(0x03a7b7e8u, entry, 1u, arg);
    keyStr->cstr = endKeyAddr;
    keyStr->vtbl = 0x10263910u;
    callVoid(0x03a7b9bcu, entry, 0u, keyStr.ptr());
}

[[maybe_unused]] inline void initTextureSlot(u8* slot, u8* texOwner, u32 nameAddr) {
    callVoid(0x04004fd8u, slot, 0u, 0xc0u);
    callVoid(0x03aee2e0u, slot, texOwner + 0xa8u, guestPtr(nameAddr));
    callVoid(0x038e7c64u, slot, guestPtr(0x102d05f0u));
}

} // namespace

namespace ksys {

void dispatchEffectSpawn036cb380(u8* owner, u8* handlePair, u8* source, u32 spawnTag, u8 flagA,
                                 u8 flagB, u32 userParam, u8 flagC) {
    botw::GuestLocal<std::array<u8, 96>> desc{};
    u8* d = desc.ptr()->data();

    writePtr(d + 0x00u, readPtr(handlePair + 0x00u));
    writeU8(d + 0x08u, flagA);
    writeU8(d + 0x09u, flagB);
    writeU32(d + 0x0cu, userParam);
    writeU16(d + 0x10u, 0u);
    writeU16(d + 0x12u, 0xffffu);
    writeU32(d + 0x14u, 0x036ce4b8u);
    writePtr(d + 0x18u, source);
    writePtr(d + 0x1cu, readPtr(handlePair + 0x04u));
    writeU8(d + 0x40u, flagC);
    writeU8(d + 0x41u, 1u);
    writeU8(d + 0x42u, readU32(owner + 0x53fcu) == 0u ? 1u : 0u);
    writeU8(d + 0x43u, 1u);

    auto resolveChannelPtr = [&](u32 channelArg) -> u8* {
        u8* base = readPtr(readPtr(readPtr(handlePair + 0x00u) + 0x08u) + 0x04u);
        const u32 idx = callU32(readGuestU32(readU32(source + 0x04u) + 0x2cu), source, channelArg);
        return base + 0x94u + idx * 4u;
    };

    writePtr(d + 0x44u, resolveChannelPtr(1u));
    writePtr(d + 0x48u, resolveChannelPtr(2u));
    writePtr(d + 0x4cu, resolveChannelPtr(3u));
    writePtr(d + 0x50u, resolveChannelPtr(4u));
    writeU32(d + 0x58u, 0u);
    writeU32(d + 0x5cu, readU32(readPtr(readPtr(handlePair + 0x00u)) + 0x14u));

    u32 active = 0u;
    u8* sub = readPtr(owner + 0x18u);
    if (sub != nullptr && readU8(sub + 0x743du) != 0u &&
        readU32(sub + 0x3a0cu) == readU32(owner + 0xd40u)) {
        u8* mgr = readPtr(readGuestPtr(0x1047bf14u) + 0x940u);
        if (readU32(mgr + 0x2cu) == 0u && ((readU32(mgr + 0x10u) >> 26) & 1u) == 0u) {
            active = 1u;
        }
    }

    callVoid(0x036cb0a0u, owner, d, spawnTag, active);
}

void releaseBuffersAndDestroy033501f4(u8* owner) {
    auto releaseBuf = [&](u32 ptrOff) {
        u8* mgr = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        callVoid(readGuestU32(readU32(mgr + 0x0cu) + 0x3cu), mgr, readPtr(owner + ptrOff));
    };

    if (readPtr(owner + 0x24u) != nullptr) {
        releaseBuf(0x24u);
        writeU32(owner + 0x20u, 0u);
        writeU32(owner + 0x24u, 0u);
    }
    if (readPtr(owner + 0x28u) != nullptr) {
        releaseBuf(0x28u);
        writeU32(owner + 0x2cu, 0u);
        writeU32(owner + 0x34u, 0u);
        writeU32(owner + 0x28u, 0u);
        writeU32(owner + 0x30u, 0u);
    }
    if (readPtr(owner + 0x3cu) != nullptr) {
        releaseBuf(0x3cu);
        writeU32(owner + 0x38u, 0u);
        writeU32(owner + 0x3cu, 0u);
    }
    if (readPtr(owner + 0x128u) != nullptr) {
        releaseBuf(0x128u);
        writeU32(owner + 0x12cu, 0u);
        writeU32(owner + 0x134u, 0u);
        writeU32(owner + 0x128u, 0u);
        writeU32(owner + 0x130u, 0u);
    }
    if (readPtr(owner + 0x138u) != nullptr) {
        releaseBuf(0x138u);
        writeU32(owner + 0x13cu, 0u);
        writeU32(owner + 0x144u, 0u);
        writeU32(owner + 0x138u, 0u);
        writeU32(owner + 0x140u, 0u);
    }
    if (readPtr(owner + 0x148u) != nullptr) {
        releaseBuf(0x148u);
        writeU32(owner + 0x14cu, 0u);
        writeU32(owner + 0x154u, 0u);
        writeU32(owner + 0x148u, 0u);
        writeU32(owner + 0x150u, 0u);
    }

    callVoid(readGuestU32(readU32(owner + 0x00u) + 0x0cu), owner, 3u);
}

void requestAsyncArchiveLoad037fa950(u8* unit, u8* outSuccess, u8* flagAndHandle) {
    if (callU32(0x037fbcf8u) != 0u) {
        callVoid(0x037fbff0u);
    }

    if (readU32(unit + 0x0cu) == 5u) {
        if (readU8(flagAndHandle) == 0u) {
            botw::GuestLocal<std::array<u8, 192>> req{};
            u8* r = req.ptr()->data();
            writeU8(r + 0x00u, 0u);
            writeU32(r + 0x30u, 0u);
            writeU32(r + 0x14u, 0u);
            writeU32(r + 0x0cu, 0u);
            writeU32(r + 0x1cu, 0x10263a00u);
            writeU32(r + 0x04u, 0u);
            writePtr(r + 0x34u, r + 0x40u);
            writeU8(r + 0x28u, 0u);
            writeU32(r + 0x38u, 0x10263950u);
            writeU32(r + 0x2cu, 0u);
            writeU32(r + 0x3cu, 0x80u);
            writeU32(r + 0x08u, 0u);
            writeU8(r + 0x01u, 1u);
            writeU8(r + 0x02u, 0u);
            writeU32(r + 0x24u, 0x10320110u);
            writeU32(r + 0x10u, 0u);
            writeU32(r + 0x20u, 0x10263910u);
            writeU32(r + 0x18u, 0u);
            callVoid(0x030b0fbcu, r + 0x34u);
            writeU8(readPtr(r + 0x34u), static_cast<u8>(readGuestU8(0x10263a00u)));
            writeU32(r + 0x38u, 0x1031fff8u);

            botw::GuestLocal<std::array<u8, 80>> tmpObj{};
            callVoid(0x037e5bfcu, tmpObj.ptr()->data());

            u8* resMgr = readGuestPtr(0x1047c3c8u);
            writeU8(r + 0x01u, 0u);
            writePtr(r + 0x0cu, resMgr + 0x21cu);
            writeU8(r + 0x02u, 9u);
            writeU8(r + 0x00u, 1u);
            writeU32(r + 0x04u, readU32(resMgr + 0xe8u));
            writePtr(r + 0x18u, resMgr + 0x224u);
            writePtr(r + 0x10u, unit);

            botw::GuestLocal<GuestSafeString> pathStr;
            pathStr->cstr = 0x1032049cu;
            pathStr->vtbl = 0x10263910u;
            callVoid(0x030b0cb8u, r + 0x1cu, pathStr.ptr());
            callVoid(0x037d8690u, readPtr(flagAndHandle + 0x04u), r);
            callVoid(0x037e5be8u, tmpObj.ptr()->data(), 0u);

            if (callU32(0x037fbcf8u) != 0u) {
                callVoid(0x037fbff0u);
            }
            writeU8(outSuccess, 1u);
        } else {
            if (callU32(0x037fbcf8u) != 0u) {
                callVoid(0x037fbff0u);
            }
            writeU8(outSuccess, 0u);
        }
        return;
    }

    botw::GuestLocal<gptr<u8>> unitPtr(unit);
    callVoid(0x037eefacu, readGuestPtr(0x1047c3c8u), unitPtr.ptr());
    writeU8(outSuccess, 0u);
    if (callU32(0x037fbcf8u) != 0u) {
        callVoid(0x037fbff0u);
    }
}

u8* ctor0343ffb0(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x43c8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<GuestSafeString> nameStr;
    nameStr->cstr = 0x102c6e44u;
    nameStr->vtbl = 0x10263910u;
    callVoid(0x03ad3140u, self, nameStr.ptr(), 0u);

    writeU32(self + 0x18cu, 0x102c6804u);
    writeU32(self + 0x20u, 0x102c6ddcu);
    callVoid(0x0420cbd8u, self + 0x190u, 6u, 0x1cu, 0x034433e4u);
    callVoid(0x0420cbd8u, self + 0x238u, 6u, 0x168u, 0x0344372cu);
    callVoid(0x0420cbd8u, self + 0xaa8u, 2u, 0x1cu, 0x034433e4u);
    callVoid(0x0420cbd8u, self + 0xae0u, 2u, 0x20u, 0x034437f8u);
    callVoid(0x0420cbd8u, self + 0xb20u, 7u, 0x1cu, 0x034433e4u);
    callVoid(0x0420cbd8u, self + 0xbe4u, 7u, 0x600u, 0x034439d8u);

    callVoid(0x03ad4ed0u, self + 0x35e4u);
    writeU32(self + 0x35fcu, 0x102c6d4cu);
    callVoid(0x0420cbd8u, self + 0x3600u, 0x8bu, 0x18u, 0x03443a30u);

    callVoid(0x03ad4ed0u, self + 0x4308u);
    writeU32(self + 0x4320u, 0x102c6d4cu);
    callVoid(0x0420cbd8u, self + 0x4324u, 5u, 0x18u, 0x03443a30u);

    u8* sub = self + 0x439cu;
    if (static_cast<u32>(toGuestAddr(self) + 0x439cu) == 0u) {
        sub = callPtr(0x0308e578u, 0x2cu);
        if (sub == nullptr) {
            return self;
        }
    }

    callVoid(0x03ad4ed0u, sub);
    writeU32(sub + 0x18u, 0x102c6d94u);
    u8* param = sub + 0x1cu;
    if (static_cast<u32>(toGuestAddr(sub) + 0x1cu) == 0u) {
        param = callPtr(0x0308e578u, 0x10u);
    }
    if (param != nullptr) {
        callVoid(0x03acfe58u, param);
        writeU32(param + 0x08u, 0x102c6c2cu);
    }
    return self;
}

u32 loadActorAnimInfo038814ec(u8* owner, u8* nameCstr, u32 flags) {
    botw::GuestLocal<std::array<u8, 80>> req{};
    u8* r = req.ptr()->data();
    callVoid(0x037e5bfcu, r);
    writeU32(r + 0x20u, 0x4000u);

    botw::GuestLocal<GuestSafeString> nameStr;
    nameStr->cstr = toGuestAddr(nameCstr);
    nameStr->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, r + 0x08u, nameStr.ptr());
    writeU32(r + 0x3cu, flags);

    if (readU8(nameCstr) != 0u) {
        botw::GuestLocal<std::array<u8, 144>> pathBuf{};
        callVoid(0x0388225cu, pathBuf.ptr()->data(), guestPtr(0x1032bb74u), nameCstr);
        u8* res = callPtr(0x037e6210u, owner + 0x64u, pathBuf.ptr()->data(), r, 0u);

        if (readGuestU32(0x10485eecu) == 0u) {
            writeGuestU32(0x10485eecu, 1u);
            writeGuestU32(0x104868ecu, 0x1032b920u);
        }

        if (res != nullptr && callU32(readGuestU32(readU32(res) + 0x0cu), res) == 0u) {
            res = nullptr;
        }
        writePtr(owner + 0x14u, res);

        if (res != nullptr) {
            writeU32(owner + 0x0cu, readU32(res + 0x0cu));
            u8* target = readPtr(readPtr(owner + 0x6cu) + 0x310u);
            const u32 val = callU32(readGuestU32(readU32(target + 0x0cu) + 0x74u), target);
            writeU32(owner + 0x10u, val);
            if (readPtr(owner + 0x14u) != nullptr) {
                callVoid(0x03788e70u, readGuestPtr(0x1047c210u), guestPtr(0x1032bb48u),
                         readU32(owner + 0x04u), nameCstr);
                callVoid(0x037e5be8u, r, 0u);
                return 1u;
            }
        }
        callVoid(0x03788e70u, readGuestPtr(0x1047c210u), guestPtr(0x1032bb10u), nameCstr);
    }

    callVoid(0x037e5be8u, r, 0u);
    return 0u;
}

void submitArchiveMount034f8ae0(u8* owner, u8* outSubmitted, u8* arg) {
    u8* handle = readPtr(arg + 0x08u);
    if (readGuestU32(0x10493fb0u) == 0u) {
        writeGuestU32(0x10493fb0u, 1u);
        writeGuestU32(0x10493fb4u, 0x102d03d8u);
    }

    if (handle == nullptr || callU32(readGuestU32(readU32(handle) + 0x0cu), handle) == 0u) {
        return;
    }

    if (callU32(0x034eee74u, owner + 0x548u) == 0u && callU32(0x034eee80u, owner + 0x548u) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 104>> req{};
    u8* r = req.ptr()->data();
    initArchiveRequestBase(r, 1u, 0u, 3u, readU32(owner + 0x28u), toGuestAddr(owner + 0x114u),
                           toGuestAddr(owner + 0x144u), 0u);
    writeU32(r + 0x58u, readU32(handle + 0x34u));
    writeU32(r + 0x5cu, readU32(handle + 0x38u));
    callVoid(0x030b0cb8u, r + 0x60u, handle + 0x3cu);

    botw::GuestLocal<GuestSafeString> modeStr;
    modeStr->cstr = 0x102d083cu;
    modeStr->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, r + 0x1cu, modeStr.ptr());

    callVoid(0x037d8690u, readPtr(arg + 0x04u), r);
    writeU8(outSubmitted, 1u);
}

void resolveMessageText0360d2b4(u8* unusedCtx, u8* outText, u8* keyCstr) {
    (void)unusedCtx;
    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = toGuestAddr(keyCstr);
    keyStr->vtbl = 0x10263910u;

    if (callU32(0x0310d48cu, readGuestPtr(0x1046ca84u), keyCstr) == 0u) {
        botw::GuestLocal<GuestSafeString> fallbackStr;
        fallbackStr->cstr = toGuestAddr(keyCstr);
        fallbackStr->vtbl = 0x10263910u;
        callVoid(0x0339c5c4u, keyStr.ptr(), fallbackStr.ptr());
    }

    callVoid(readGuestU32(static_cast<u32>(keyStr->vtbl) + 0x1cu), keyStr.ptr());

    botw::GuestLocal<be<u32>> resolvedCstr{};
    callVoid(0x0310f1a0u, readGuestPtr(0x1046ca84u), resolvedCstr.ptr(),
             guestPtr(static_cast<u32>(keyStr->cstr)));

    botw::GuestLocal<std::array<u8, 268>> pathBuf{};
    initFixedSafeString(pathBuf.ptr()->data(), 0x100u, 0x102fa8e0u);
    callVoid(0x030b0e10u, pathBuf.ptr()->data(), guestPtr(0x102fa95cu),
             guestPtr(static_cast<u32>(*resolvedCstr)));

    u8* entry = callPtr(0x03a37d9cu, readGuestPtr(0x1047e628u), pathBuf.ptr()->data());
    if (entry == nullptr) {
        callVoid(0x03a38bf4u, outText);
        return;
    }

    callVoid(readGuestU32(static_cast<u32>(keyStr->vtbl) + 0x1cu), keyStr.ptr());
    callVoid(0x030b0e10u, pathBuf.ptr()->data(), guestPtr(0x102fa954u),
             guestPtr(static_cast<u32>(keyStr->cstr)));
    callVoid(readGuestU32(readU32(pathBuf.ptr()->data() + 0x04u) + 0x1cu), pathBuf.ptr()->data());
    callVoid(0x03a38ad0u, entry, outText, readPtr(pathBuf.ptr()->data() + 0x00u));
}

void dispatchQuadBatchB036f1a98(u8* owner, u8* bufA, u8* bufB) {
    const u32 width = readU32(owner + 0x24u);
    const u32 halfW = width >> 1;
    const u32 height = readU32(owner + 0x28u);
    const u32 halfH = height >> 1;
    u8* baseB = bufB + (readU32(owner + 0x14u) << 1);
    u8* baseA = bufA + (readU32(owner + 0x0cu) << 3);
    writeU32(owner + 0x1cu, readU32(owner + 0x1cu) | 0x80000000u);

    callVoid(0x039272e0u, owner, baseA + (readU32(owner + 0x2cu) << 3), 0u, halfW, 0u, halfH);
    callVoid(0x039272e0u, owner, baseA + (readU32(owner + 0x34u) << 3), halfW, width, 0u, halfH);
    callVoid(0x039272e0u, owner, baseA + (readU32(owner + 0x3cu) << 3), 0u, halfW, halfH, height);
    callVoid(0x039272e0u, owner, baseA + (readU32(owner + 0x44u) << 3), halfW, width, halfH,
             height);

    callVoid(0x039273acu, owner, baseB + (readU32(owner + 0x4cu) << 1), 0u, halfW, 0u, halfH,
             readU32(owner + 0x2cu));
    callVoid(0x039273acu, owner, baseB + (readU32(owner + 0x54u) << 1), halfW, width, 0u, halfH,
             readU32(owner + 0x34u));
    callVoid(0x039273acu, owner, baseB + (readU32(owner + 0x5cu) << 1), 0u, halfW, halfH, height,
             readU32(owner + 0x3cu));
    callVoid(0x039273acu, owner, baseB + (readU32(owner + 0x64u) << 1), halfW, width, halfH, height,
             readU32(owner + 0x44u));
}

void initRenderTarget03940a78(u8* owner, u8* heap) {
    writeU32(owner + 0x18u, 0x40u);
    writeU32(owner + 0x0cu, 0x140u);
    writeU32(owner + 0x04u, readGuestU32(0x1033f038u));
    writeU32(owner + 0x14u, 0x140u);
    writeU32(owner + 0x10u, 0x40u);

    u8* texMem = callPtr(0x0308e5a0u, 0xa0u, heap, 4u);
    u8* tex = (texMem != nullptr) ? callPtr(0x03a7e38cu, texMem) : nullptr;
    writePtr(owner + 0x28u, tex);

    callVoid(0x03a7e618u, tex, 1u, 9u, readU32(owner + 0x0cu), readU32(owner + 0x10u), 1u, 1u, 0u,
             0u, 1u);

    const u32 align = readU32(tex + 0x50u);
    const u32 size = readU32(tex + 0x38u);
    u8* allocMem = callPtr(0x0308e5a0u, 0x1cu, heap, 4u);
    botw::GuestLocal<std::array<be<u32>, 3>> allocInfo{};

    if (allocMem == nullptr) {
        callVoid(0x03a4db98u, nullptr, size, heap, align, 0u);
        callVoid(0x03a4d844u, allocInfo.ptr()->data(), nullptr, 0u);
    } else {
        callVoid(0x03a4d9f4u, allocMem);
        writeU32(allocMem + 0x18u, 0x1033f028u);
        callVoid(0x03a4db98u, allocMem, size, heap, align, 0u);
        callVoid(0x03a4d844u, allocInfo.ptr()->data(), allocMem, 0u);
    }

    writeU32(owner + 0x1cu, static_cast<u32>((*allocInfo)[0]));
    writeU32(owner + 0x20u, static_cast<u32>((*allocInfo)[1]));
    writeU32(owner + 0x24u, static_cast<u32>((*allocInfo)[2]));

    botw::GuestLocal<std::array<be<u32>, 3>> texAlloc{};
    (*texAlloc)[0] = (*allocInfo)[0];
    (*texAlloc)[1] = (*allocInfo)[1];
    (*texAlloc)[2] = (*allocInfo)[2];
    callVoid(0x03a7e6f8u, readPtr(owner + 0x28u), texAlloc.ptr()->data(), 0u);
    callVoid(0x04004fd8u, owner + 0x1a8u, 0u, 0xc0u);
    callVoid(0x039407b8u, owner);
}

u32 initParamList0392cc8c(u8* owner) {
    if (callU32(0x0392c450u, owner) == 0u) {
        return 0u;
    }

    botw::GuestLocal<GuestSafeString> keyStr;
    botw::GuestLocal<GuestSafeString> labelStr;
    botw::GuestLocal<GuestSafeString> descStr;

    keyStr->cstr = readGuestU32(0x1047d078u);
    keyStr->vtbl = 0x10263910u;
    labelStr->cstr = 0x1033ad30u;
    labelStr->vtbl = 0x10263910u;
    descStr->cstr = 0x1033a0a8u;
    descStr->vtbl = 0x10263910u;
    callVoid(0x03acfdfcu, owner + 0x7cu, keyStr.ptr(), labelStr.ptr(), descStr.ptr(),
             owner + 0x60u);
    writeU8(owner + 0x88u, 0u);

    keyStr->cstr = readGuestU32(0x1047d074u);
    keyStr->vtbl = 0x10263910u;
    labelStr->cstr = 0x1033ad3cu;
    labelStr->vtbl = 0x10263910u;
    descStr->cstr = 0x1033a0a8u;
    descStr->vtbl = 0x10263910u;
    callVoid(0x03acfdfcu, owner + 0x8cu, keyStr.ptr(), labelStr.ptr(), descStr.ptr(),
             owner + 0x60u);
    writeU8(owner + 0x98u, 0u);

    keyStr->cstr = readGuestU32(0x1047d07cu);
    keyStr->vtbl = 0x10263910u;
    labelStr->cstr = 0x1033ad58u;
    labelStr->vtbl = 0x10263910u;
    descStr->cstr = 0x1033a0a9u;
    descStr->vtbl = 0x10263910u;
    callVoid(0x03acfdfcu, owner + 0x9cu, keyStr.ptr(), labelStr.ptr(), descStr.ptr(),
             owner + 0x60u);

    writeU32(owner + 0xa8u, readGuestU32(0x1033ad2cu));

    keyStr->cstr = readGuestU32(0x1047d064u);
    keyStr->vtbl = 0x10263910u;
    callVoid(0x03ad425cu, owner + 0x04u, owner + 0x60u, keyStr.ptr());
    return 1u;
}

void formatLockedStatus036222e8(u8* owner) {
    if (readU8(owner + 0x10u) == 0u) {
        return;
    }

    u8* mutex = owner + 0x14u;
    callVoid(0x030bb668u, mutex);

    if (readU8(readPtr(owner + 0x50u)) != static_cast<u8>(readGuestU8(0x10263a00u))) {
        botw::GuestLocal<std::array<u8, 140>> infoBuf{};
        u8* b = infoBuf.ptr()->data();

        const u32 cDef = readGuestU32(0x102fcae8u);
        const u32 c1 = readGuestU32(0x102fcaecu);
        const u32 c2 = readGuestU32(0x102fcaf0u);
        const u32 c3 = readGuestU32(0x102fcaf4u);
        const u32 c4 = readGuestU32(0x102fcaf8u);
        const u32 c5 = readGuestU32(0x102fcafcu);
        const u32 c6 = readGuestU32(0x102fcb00u);
        const u32 c7 = readGuestU32(0x102fcb04u);

        writeU32(b + 0x00u, 0u);
        writeU32(b + 0x04u, 3u);
        writeU32(b + 0x08u, 0x10263a00u);
        writeU32(b + 0x0cu, 0x10263910u);
        writeU32(b + 0x10u, c1);
        writeU32(b + 0x14u, 1u);
        writeU32(b + 0x18u, c4);
        writeU32(b + 0x1cu, c4);
        writeU32(b + 0x20u, c1);
        writeU32(b + 0x24u, c1);
        writeU32(b + 0x28u, cDef);
        writeU32(b + 0x2cu, cDef);
        writeU32(b + 0x30u, cDef);
        writeU32(b + 0x34u, c1);
        writeU32(b + 0x38u, c7);
        writeU32(b + 0x3cu, cDef);
        writeU32(b + 0x40u, c5);
        writeU32(b + 0x44u, c6);
        writeU32(b + 0x48u, cDef);
        writeU32(b + 0x4cu, cDef);
        writeU32(b + 0x50u, cDef);
        writeU32(b + 0x54u, c4);
        writeU32(b + 0x58u, c1);
        writeU32(b + 0x5cu, c2);
        writeU32(b + 0x60u, c3);
        writeU32(b + 0x64u, cDef);
        writeU32(b + 0x68u, cDef);
        writeU32(b + 0x6cu, cDef);
        writeU32(b + 0x70u, cDef);
        writeU32(b + 0x74u, cDef);
        writeU32(b + 0x78u, cDef);
        writeU32(b + 0x7cu, cDef);
        writeU32(b + 0x80u, cDef);
        writeU32(b + 0x84u, cDef);
        writeU32(b + 0x88u, cDef);

        callVoid(readGuestU32(readU32(owner + 0x54u) + 0x1cu), owner + 0x50u);
        botw::GuestLocal<std::array<u8, 140>> tmpStr{};
        u8* formatted = callPtr(0x03622470u, tmpStr.ptr()->data(), guestPtr(0x102fcb08u),
                                readPtr(owner + 0x50u));
        callVoid(0x030b0cb8u, b + 0x08u, formatted);
    }

    callVoid(0x030bb69cu, mutex);
}

void emitDebugMarker038db4e4(u8* owner, u8* arg) {
    botw::GuestLocal<std::array<u8, 52>> desc{};
    u8* d = desc.ptr()->data();

    writeU32(d + 0x00u, readGuestU32(0x10333690u));
    writeU32(d + 0x04u, readGuestU32(0x10333694u));
    writeU32(d + 0x08u, readGuestU32(0x10333698u));
    writeU32(d + 0x0cu, readGuestU32(0x1033369cu));
    writeU32(d + 0x10u, readGuestU32(0x10549dd0u));
    writeU32(d + 0x14u, readGuestU32(0x10549dd4u));
    writeU32(d + 0x18u, readGuestU32(0x10549dd8u));
    writeU32(d + 0x1cu, 0u);

    callVoid(readGuestU32(readGuestU32(0x10549ff0u) + 0x1cu), guestPtr(0x10549fecu));

    writeU32(d + 0x00u, readU32(owner + 0x08u));
    writeU32(d + 0x04u, readU32(owner + 0x0cu));
    writeU32(d + 0x08u, readU32(owner + 0x10u));
    writeU32(d + 0x0cu, readU32(owner + 0x14u));
    writeU32(d + 0x10u, readU32(owner + 0x18u));
    writeU32(d + 0x14u, readU32(owner + 0x1cu));
    writeU32(d + 0x18u, readU32(owner + 0x20u));
    writeU32(d + 0x20u, readGuestU32(0x10549fecu));
    writeU32(d + 0x24u, 0u);
    writeU32(d + 0x28u, 0u);
    writeU8(d + 0x2cu, 0u);

    writeU32(d + 0x1cu, readU32(callPtr(0x038db4d8u, owner)) & 0x3fu);
    u8* valPtr = callPtr(0x038db4d8u, owner);
    writeU32(d + 0x20u, callU32(0x0333bd50u, valPtr));
    writeU32(d + 0x24u, (readU32(callPtr(0x038db4d8u, owner)) >> 10) & 0x1fu);
    writeU32(d + 0x28u, (readU32(callPtr(0x038db4d8u, owner)) >> 15) & 0x1fu);
    const u32 bitField = readU32(callPtr(0x038db4d8u, owner));
    writeU32(d + 0x30u, 0u);
    writeU8(d + 0x2cu, ((bitField & 0x00800000u) != 0u) ? 1u : 0u);

    callVoid(0x038dae70u, d, arg);
}

void createGameSystem03405b04(u8* owner) {
    u8* sub = readPtr(owner + 0x08u);
    u8* heap = readPtr(readPtr(owner + 0x00u));

    botw::GuestLocal<std::array<u8, 140>> cfg{};
    u8* c = cfg.ptr()->data();
    callVoid(0x03a14b00u, c);

    u8* infoA = callPtr(0x03405a9cu);
    u8* infoB = callPtr(0x03405ad0u);
    u8* infoC = callPtr(0x03405ad0u);

    writePtr(c + 0x04u, heap);
    writePtr(c + 0x08u, readPtr(sub + 0x08u));
    writeU32(c + 0x0cu, readU32(infoB + 0x00u));
    writeU32(c + 0x10u, readU32(infoB + 0x04u));
    writeU32(c + 0x14u, readU32(infoC + 0x00u));
    writeU32(c + 0x18u, readU32(infoC + 0x04u));
    writeU32(c + 0x1cu, readU32(infoA + 0x00u));
    writeU32(c + 0x20u, readU32(infoA + 0x04u));
    writeU32(c + 0x24u, 0x356u);
    writeU32(c + 0x28u, 0x1e0u);
    writeU32(c + 0x2cu, 0x500000u);
    writeU32(c + 0x30u, 0x2c00000u);
    writeU32(c + 0x34u, 0x5800000u);
    writeU32(c + 0x3cu, 0x220000u);
    writeU32(c + 0x44u, 0x4000u);
    writeU8(c + 0x4au, 1u);
    writeU8(c + 0x4bu, readPtr(sub + 0x08u) != nullptr ? 1u : 0u);
    writeU8(c + 0x4du, readU8(sub + 0x0cu));
    writeU32(c + 0x50u, 0x10553108u);
    writeU8(c + 0x54u, 1u);
    writeU32(c + 0x5cu, 0x500000u);
    writeU32(c + 0x60u, 0x100000u);
    writeU8(c + 0x68u, 1u);
    writeU32(c + 0x78u, 0x60000u);

    writeGuestU32(0x10553110u, 0x400u);
    writeGuestU32(0x10553114u, 0x100u);
    writeGuestU32(0x10553118u, 0x100u);
    writeGuestU32(0x1055311cu, 0x40u);
    writeGuestU32(0x10553120u, 0x100u);
    writeGuestU32(0x10553124u, 0xc0000u);
    writeGuestU32(0x10553128u, 0xc0000u);
    writeGuestU32(0x1055312cu, 0xc0000u);
    writeGuestU32(0x1055315cu, 0x100u);

    u8* sysMem = callPtr(0x0308e5a0u, 0x3f0u, heap, 4u);
    if (sysMem != nullptr) {
        callVoid(0x03a10dd0u, sysMem, c, owner);
    }
}

void initSamplerSlotA038b0764(u8* owner, u8* arg) {
    static constexpr std::array<u32, 5> kSlotNames = {
        0x10330f50u, 0x10330f80u, 0x10330f5cu, 0x10330f94u, 0x10330fa4u,
    };
    initSamplerSlots(owner, arg, 0x10330f70u, kSlotNames, 0x10330fb8u);
}

void initSamplerSlotB038b410c(u8* owner, u8* arg) {
    static constexpr std::array<u32, 5> kSlotNames = {
        0x103318c4u, 0x103318d0u, 0x103318a8u, 0x103318e0u, 0x103318ecu,
    };
    initSamplerSlots(owner, arg, 0x103318b4u, kSlotNames, 0x103318f8u);
}

void bindActorBones0379d748(u8* owner) {
    botw::GuestLocal<std::array<u8, 128>> boneTable{};
    u8* t = boneTable.ptr()->data();

    const u32 ok = callU32(0x0379d530u, owner, t);
    if (ok == 0u) {
        writeU32(t + 0x00u, 0u);
        writeU32(t + 0x18u, 0u);
        writeU32(t + 0x28u, 0u);
        writeU32(t + 0x38u, 0u);
        writeU32(t + 0x48u, 0u);
        writeU32(t + 0x5cu, 0u);
        writeU32(t + 0x6cu, 0u);
    }

    auto bindSlot = [&](u32 slotOff, u8* boneName, u32 tagAddr) {
        writeU16(owner + slotOff + 2u, 0xffffu);
        writeU16(owner + slotOff, 0xffffu);
        callVoid(0x0379d6acu, owner, owner + slotOff, boneName, guestPtr(tagAddr));
    };

    bindSlot(0x2f4u, ok != 0u ? readPtr(t + 0x00u) : nullptr, 0x1031a880u);
    bindSlot(0x2f8u, readPtr(t + 0x6cu), 0x1031a880u);
    bindSlot(0x2fcu, readPtr(t + 0x18u), 0x1031a880u);
    bindSlot(0x300u, readPtr(t + 0x28u), 0u);
    bindSlot(0x304u, readPtr(t + 0x38u), 0u);
    bindSlot(0x30cu, readPtr(t + 0x5cu), 0x1031a880u);
    bindSlot(0x308u, readPtr(t + 0x48u), 0u);
}

u8* ctor038cfe30(u8* self, u32 tag, u8* heap) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x15cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, tag);
    callVoid(0x030bb49cu, self + 0x04u);
    callVoid(0x030bb49cu, self + 0x40u);
    callVoid(0x030bb49cu, self + 0x7cu);
    callVoid(0x030bb49cu, self + 0xb8u);
    callVoid(0x038d0cf8u, self + 0xf4u);
    callVoid(0x038d0cf8u, self + 0x104u);
    callVoid(0x038d0d40u, self + 0x114u);
    callVoid(0x038d0d88u, self + 0x124u);
    callVoid(0x038d0dd0u, self + 0x134u);
    callVoid(0x038d0e18u, self + 0x144u);
    writeU32(self + 0x154u, 0u);

    botw::GuestLocal<GuestSafeString> heapName;
    heapName->cstr = 0x103327f8u;
    heapName->vtbl = 0x10263910u;
    u8* subHeap = callPtr(0x030a5fa0u, 0x10000u, heapName.ptr(), heap, 4u, 1u, 1u);
    writePtr(self + 0x158u, subHeap);

    callVoid(0x038d0e60u, self + 0x104u, 8u, heap, 4u);
    callVoid(0x038d0e60u, self + 0xf4u, 0x20u, heap, 4u);
    callVoid(0x038d0f24u, self + 0x114u, 0x100u, heap, 4u);
    callVoid(0x038d0fe8u, self + 0x124u, 0x100u, heap, 4u);
    callVoid(0x038d10acu, self + 0x134u, 0x40u, heap, 4u);
    callVoid(0x038d1170u, self + 0x144u, 0x100u, heap, 4u);
    return self;
}

void updateRibbonTrail037bbe8c(u32 unusedArg, u8* owner, u8* targetHolder, u8* elem) {
    (void)unusedArg;
    u8* entry = readPtr(owner + 0x11cu) + 0x2d0u;
    const u16 idx = readU16(elem + 0x04u);
    if (idx < 6000u) {
        entry += static_cast<u32>(idx) * 0x124u;
    }

    u8* target = readPtr(targetHolder);

    botw::GuestLocal<std::array<be<f32>, 3>> basisVec{};
    callVoid(0x031380f0u, basisVec.ptr()->data(), elem);

    botw::GuestLocal<std::array<be<f32>, 3>> posVec{};
    (*posVec)[0] = readF32(elem + 0x38u);
    (*posVec)[1] = readF32(elem + 0x3cu);
    (*posVec)[2] = readF32(elem + 0x40u);

    botw::GuestLocal<std::array<u8, 48>> mtxBuf{};
    callVoid(0x02000afcu, mtxBuf.ptr()->data(), basisVec.ptr()->data(), posVec.ptr()->data());
    callVoid(0x03c6fe5cu, mtxBuf.ptr()->data(), target + 0x30u);
    writeU8(target + 0x02u, static_cast<u8>(readU8(target + 0x02u) | 2u));

    botw::GuestLocal<std::array<be<f32>, 3>> vecX{};
    botw::GuestLocal<std::array<be<f32>, 3>> vecY{};
    botw::GuestLocal<std::array<be<f32>, 3>> vecZ{};
    callVoid(0x0313813cu, vecX.ptr()->data(), elem);
    callVoid(0x0313813cu, vecY.ptr()->data(), elem);
    callVoid(0x0313813cu, vecZ.ptr()->data(), elem);

    const f32 sy = static_cast<f32>((*vecY)[1]) * readF32(entry + 0x84u);
    const f32 sx = static_cast<f32>((*vecX)[0]) * readF32(entry + 0x80u);
    const f32 sz = static_cast<f32>((*vecZ)[2]) * readF32(entry + 0x88u);

    writeF32(target + 0x60u, sx);
    writeF32(target + 0x64u, sy);
    writeU8(target + 0x02u, static_cast<u8>(readU8(target + 0x02u) | 2u));
    writeF32(target + 0x68u, sz);
    writeU16(target + 0x08u, static_cast<u16>(readU16(target + 0x08u) | 2u));

    const u32 rawCount = readU32(elem + 0x34u);
    const f64 d = std::bit_cast<f64>(0x4330000000000000ull | static_cast<u64>(rawCount));
    const f32 norm = static_cast<f32>((d - readGuestF64(0x1031bbf8u)) / readGuestF64(0x1031bc00u));
    callVoid(0x03992590u, target, norm);
}

u32 submitEffectShape039b1574(u8* owner, u8* drawCtx, u8* desc) {
    if (callU32(0x039b1548u, owner, desc) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 60>> drawInfo{};
    u8* info = drawInfo.ptr()->data();
    botw::GuestLocal<GuestSafeString> labelStr;

    if (readU8(readPtr(owner + 0x04u) + 0xad4u) != 0u) {
        labelStr->cstr = 0x1034c67cu;
        labelStr->vtbl = 0x10263910u;
        botw::GuestLocal<be<u32>> flagVal(0x400040u);
        u8* elemPtr = callPtr(0x039bd5ccu, desc, 0u);
        callVoid(0x0399c408u, info, labelStr.ptr(), elemPtr, flagVal.ptr(), 1u, 0u, 1u, 0xffffu);
        writeU32(info + 0x34u, 2u);
        writeU32(info + 0x38u, 3u);
        callVoid(0x0399be9cu, desc, drawCtx, info);
        return 0u;
    }

    labelStr->cstr = 0x1034c66cu;
    labelStr->vtbl = 0x10263910u;
    botw::GuestLocal<be<u32>> flagVal(0x10u);
    u8* elemPtr = callPtr(0x039bd5ccu, desc, 0u);
    callVoid(0x0399c408u, info, labelStr.ptr(), elemPtr, flagVal.ptr(), 1u, 0u, 0x21u, 0xffffu);
    writeU32(info + 0x34u, 3u);
    writeU32(info + 0x38u, 3u);
    callVoid(0x0399be9cu, desc, drawCtx, info);
    return 1u;
}

void initStaticActorTable033aba40() {
    writeGuestU32(0x1054f7dcu, 0u);
    writeGuestU32(0x1054f7e4u, readGuestU32(0x102b9eacu));
    writeGuestU32(0x1054f77cu, 0x1eu);
    writeGuestU32(0x1054f784u, 0x1eu);
    writeGuestU32(0x1054f78cu, 0x1du);
    writeGuestU32(0x1054f790u, 0x1046e3acu);
    writeGuestU32(0x1054f7a4u, 0x1du);
    writeGuestU32(0x1054f7a8u, 0x1046e664u);
    writeGuestU32(0x1054f794u, 0x1du);
    writeGuestU32(0x1054f7b4u, 0x1du);
    writeGuestU32(0x1054f788u, 0x1046e2bcu);
    writeGuestU32(0x1054f7e0u, readGuestU32(0x102ba17cu));
    writeGuestU32(0x1054f7bcu, 0x1du);
    writeGuestU32(0x1054f7acu, 0x1du);
    writeGuestU32(0x1054f7b0u, 0x1046e74cu);
    writeGuestU32(0x1054f79cu, 0x1du);
    writeGuestU32(0x1054f7a0u, 0x1046e57cu);
    writeGuestU32(0x1054f7d4u, 0x1du);
    writeGuestU32(0x1054f7ccu, 0x1du);
    writeGuestU32(0x1054f7b8u, 0x1046e834u);
    writeGuestU32(0x1054f7c4u, 0x1du);
    writeGuestU32(0x1054f7e8u, 0x8004efu);
    writeGuestU32(0x1054f7d0u, 0x1046eaecu);
    writeGuestU32(0x1054f798u, 0x1046e494u);
    writeGuestU32(0x1054f7c0u, 0x1046e91cu);
    writeGuestU32(0x1054f780u, 0x1046e244u);
    writeGuestU32(0x1054f7d8u, 0x1046ebd4u);
    writeGuestU32(0x1054f7c8u, 0x1046ea04u);
}

u8* ctor03452b14(u8* self, u32 param) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x84u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x04u, param);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x00u, 0x102c7fccu);
    writeU32(self + 0x08u, 0u);
    callVoid(0x0333b900u, self + 0x10u, 0u);
    callVoid(0x0333b900u, self + 0x1cu, 0u);

    const u32 z0 = readGuestU32(0x10549dd0u);
    const u32 z1 = readGuestU32(0x10549dd4u);
    const u32 z2 = readGuestU32(0x10549dd8u);
    const u32 s0 = readGuestU32(0x102c7f5cu);

    writeU32(self + 0x28u, z0);
    writeU32(self + 0x2cu, z1);
    writeU32(self + 0x30u, z2);
    writeU32(self + 0x34u, z0);
    writeU32(self + 0x38u, z1);
    writeU32(self + 0x3cu, z2);
    writeU32(self + 0x40u, s0);
    writeU8(self + 0x4au, 0u);
    writeU8(self + 0x48u, 0u);
    writeU8(self + 0x4fu, 0u);
    writeU8(self + 0x4eu, 0u);
    writeU32(self + 0x44u, 0x1fu);
    writeU8(self + 0x50u, 0u);
    writeU8(self + 0x4du, 0u);
    writeU8(self + 0x4bu, 0u);
    writeU8(self + 0x49u, 0u);
    writeU8(self + 0x4cu, 0u);

    writeU32(self + 0x54u, z0);
    writeU32(self + 0x58u, z1);
    writeU32(self + 0x5cu, z2);
    writeU32(self + 0x60u, readGuestU32(0x10549de8u));
    writeU32(self + 0x64u, readGuestU32(0x10549decu));
    writeU32(self + 0x68u, readGuestU32(0x10549df0u));
    writeU32(self + 0x6cu, readGuestU32(0x10549df4u));
    writeU32(self + 0x70u, readGuestU32(0x10549df8u));
    writeU32(self + 0x74u, readGuestU32(0x10549dfcu));
    writeU32(self + 0x78u, z0);
    writeU32(self + 0x7cu, z1);
    writeU32(self + 0x80u, z2);
    return self;
}

BOTW_EXPORT(0x036cb380, &dispatchEffectSpawn036cb380);
BOTW_EXPORT(0x033501f4, &releaseBuffersAndDestroy033501f4);
BOTW_EXPORT(0x037fa950, &requestAsyncArchiveLoad037fa950);
BOTW_EXPORT(0x0343ffb0, &ctor0343ffb0);
BOTW_EXPORT(0x038814ec, &loadActorAnimInfo038814ec);
BOTW_EXPORT(0x034f8ae0, &submitArchiveMount034f8ae0);
BOTW_EXPORT(0x0360d2b4, &resolveMessageText0360d2b4);
BOTW_EXPORT(0x036f1a98, &dispatchQuadBatchB036f1a98);
BOTW_EXPORT(0x03940a78, &initRenderTarget03940a78);
BOTW_EXPORT(0x0392cc8c, &initParamList0392cc8c);
BOTW_EXPORT(0x036222e8, &formatLockedStatus036222e8);
BOTW_EXPORT(0x038db4e4, &emitDebugMarker038db4e4);
BOTW_EXPORT(0x03405b04, &createGameSystem03405b04);
BOTW_EXPORT(0x038b0764, &initSamplerSlotA038b0764);
BOTW_EXPORT(0x038b410c, &initSamplerSlotB038b410c);
BOTW_EXPORT(0x0379d748, &bindActorBones0379d748);
BOTW_EXPORT(0x038cfe30, &ctor038cfe30);
BOTW_EXPORT(0x037bbe8c, &updateRibbonTrail037bbe8c);
BOTW_EXPORT(0x039b1574, &submitEffectShape039b1574);
BOTW_EXPORT(0x033aba40, &initStaticActorTable033aba40);
BOTW_EXPORT(0x03452b14, &ctor03452b14);

} // namespace ksys
