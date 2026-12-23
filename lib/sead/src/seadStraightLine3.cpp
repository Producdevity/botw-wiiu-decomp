#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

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

[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u64>(*botw::guest_to_host<botw::be<u64>>(addr));
#else
    (void)addr;
    return 0ull;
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

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeS8(u8* p, s8 v) { *p = static_cast<u8>(v); }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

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

} // namespace

namespace sead {

void destroyRenderNode03a54c34(u8* self, u32 deleteFlag) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x00u, 0x1035f02cu);
    if (readU32(self + 0x64u) != 0u) {
        callVoid(0x0308e6d4u, readPtr(self + 0x64u));
        writeU32(self + 0x64u, 0u);
    }
    if (readU32(self + 0x6cu) != 0u) {
        callVoid(0x0308e6d4u, readPtr(self + 0x6cu));
        writeU32(self + 0x6cu, 0u);
    }
    callVoid(0x030bb614u, self + 0x74u, 2u);
    callVoid(0x0420cd64u, self + 0x1cu, 4u, 0x10u, 0x03a790d8u, 0u, 0u);
    callVoid(0x03a54940u, self, 0u);
    if ((deleteFlag & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u8* initShaderPairObj03a75a54(u8* self, const u8* srcHeader, const u8* srcBody) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x40u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x18u, 0x103624f8u);
    writeU32(self + 0x00u, readU32(srcHeader + 0x00u));
    writeU32(self + 0x04u, readU32(srcHeader + 0x04u));
    writeU32(self + 0x08u, readU32(srcBody + 0x00u));
    writeU32(self + 0x0cu, readU32(srcBody + 0x04u));
    writeU32(self + 0x10u, readU32(srcBody + 0x08u));
    writeU32(self + 0x14u, readU32(srcBody + 0x0cu));
    writeU32(self + 0x18u, 0x10362570u);
    callVoid(0x03a7593cu, self);
    return self;
}

void execDisplayListOrCmd03a7ad10(u8* self, u8* dispList, u32 execFlag) {
    callVoid(0x03a7acecu);
    const u32 targetId = readU32(readPtr(self) + 0x24u);
    if (static_cast<u32>(readU8(dispList + 0x0du)) != targetId || readU8(dispList + 0x0eu) != 0u) {
        callVoid(0x03a4d630u, dispList, targetId, 0u);
    }
    if (execFlag != 0u && (readU8(self + 0x18u) & 1u) != 0u) {
        const u32 dlAddr = readU32(self + 0x08u) + readU32(self + 0x0cu);
        callVoid(0x04004590u, guestPtr(dlAddr), readU32(self + 0x1cu));
        return;
    }
    callVoid(0x03a7a704u, self, dispList);
}

void dispatchNodeUpdate039d7680(u8* self, u32 param, u8* entry) {
    if (callU32(0x039d3d60u) != 0u && (readU16(self + 0x390u) & 8u) == 0u &&
        (readU32(entry + 0x228u) & 0x4000u) != 0u) {
        callVoid(0x03a7118cu, readPtr(self + 0x38cu), param, static_cast<u32>(readU8(entry)));
        callVoid(0x0399c200u, entry, param, 0u);
        return;
    }
    callVoid(0x039d7610u, self, entry);
    callVoid(0x039d7648u, self, entry);
}

void applyNodeRangeParams039da544(u8* self, u32 param, u8* entry, u32 flag) {
    if (callU32(0x039d98e8u, self, static_cast<u32>(readU8(entry))) == 0u) {
        return;
    }
    if (flag != 0u) {
        u8* const sub = readPtr(entry + 0x0cu);
        callVoid(0x03aab290u, readPtr(self + 0x21cu), param, readF32(sub + 0x140u),
                 readF32(sub + 0x144u));
        return;
    }
    if (readU32(readPtr(entry + 0x1b0u) + 0x3cu) != 0u) {
        u8* const sub = readPtr(entry + 0x0cu);
        callVoid(0x03aab430u, readPtr(self + 0x21cu), param, readF32(sub + 0x140u),
                 readF32(sub + 0x144u));
    }
}

u8* initChunkHeader03a4d844(u8* self, u8* parent, u32 offset) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x0cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x04u, offset);
    writePtr(self + 0x08u, parent);
    writeU32(self + 0x00u, 0u);
    if (parent != nullptr) {
        u8* const parentRef = readPtr(parent + 0x08u);
        if (parentRef == nullptr) {
            writeU32(self + 0x00u, 0u);
        } else {
            writeU32(self + 0x00u, readU32(parentRef));
        }
        offset += callU32(0x03a4d8f8u, parent);
    }
    writeU32(self + 0x04u, offset);
    callVoid(0x03a4d764u, self);
    return self;
}

u8* constructRenderQueue03a54254(u8* self, u32 arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x5cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x1035edf0u);
    callVoid(0x030a59d4u, self + 0x04u, arg, 0u);
    writeU32(self + 0x00u, 0x1035ef0cu);
    writeU32(self + 0x10u, 0x1035ef24u);
    writeU32(self + 0x14u, 1u);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x1cu, 0u);
    callVoid(0x030bb49cu, self + 0x20u);
    return self;
}

void updateAudioVoice03b4e954(u8* self, u8* voiceParam) {
    u8* const sub = readPtr(self + 0x08u);
    u32 flags = readU32(self + 0x800u);
    if (readU32(sub + 0x3cu) == 0u) {
        flags &= 0xfffffffdu;
    }
    if ((readU32(self + 0x7e8u) & 0x80u) == 0u) {
        callVoid(0x030c44ccu, self + 0x7d0u, voiceParam);
    } else {
        callVoid(0x030c078cu, sub);
        callVoid(0x03a76b2cu, readPtr(self + 0x08u), voiceParam, 0u, flags, self + 0x804u,
                 readU32(self + 0x818u), self + 0x7d0u, 1u, readF32(self + 0x814u));
    }
    if (readU8(self + 0x81cu) != 0u) {
        writeU8(self + 0x81cu, 0u);
    }
}

u8* constructDirLightObj03b1dfa8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x74u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    if (toGuestAddr(self) == 0xffffffd0u) {
        callVoid(0x0308e578u, 0x40u);
    }
    writeU8(self + 0x70u, 1u);

    botw::GuestLocal<std::array<u8, 12>> negVec;
    writeF32(negVec.ptr()->data() + 0x00u, -readGuestF32(0x10549de8u));
    writeF32(negVec.ptr()->data() + 0x04u, -readGuestF32(0x10549decu));
    writeF32(negVec.ptr()->data() + 0x08u, -readGuestF32(0x10549df0u));
    callVoid(0x03b1d944u, self, negVec.ptr()->data());
    return self;
}

void releaseSoundHandles03b4d92c(u8* self) {
    if ((readU32(self + 0x7e8u) & 4u) != 0u) {
        u8* const pool = readGuestPtr(0x1047eb9cu);
        if (readU32(self + 0x0cu) != 0u) {
            callVoid(0x03ac4e2cu, pool, readPtr(self + 0x0cu));
            writeU32(self + 0x0cu, 0u);
        }
        if (readU32(self + 0x10u) != 0u) {
            callVoid(0x03ac4e2cu, pool, readPtr(self + 0x10u));
            writeU32(self + 0x10u, 0u);
        }
        if (readU32(self + 0x5acu) != 0u) {
            callVoid(0x03ac4e2cu, pool, readPtr(self + 0x5acu));
            writeU32(self + 0x5acu, 0u);
        }
        writeU32(self + 0x7e8u, readU32(self + 0x7e8u) & 0xfffffffbu);
    }
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x10u, 0u);
}

u32 checkCoreOwnerAndSubmit03bb34f4(u8* self) {
    const u32 valA = callU32(0x03bb33f4u);
    const u32 valB = callU32(0x03bb3418u, self);
    u8* const mgr = callPtr(0x03bb1598u);
    u8* const owner = readPtr(mgr + 0x44u);
    if (owner != nullptr) {
        const u32 ownerId = readU32(owner + 0x38u);
        const u32 coreId = callU32(0x04005070u);
        if (readGuestU32(0x1054aba0u + coreId * 4u) != ownerId) {
            u8* const statusPtr = readPtr(self + 0x64u);
            if (statusPtr != nullptr) {
                writeU32(statusPtr + 0x04u, 4u);
            }
            return 0u;
        }
    }
    callVoid(0x03c24a60u, valA, 0u, valB);
    return 1u;
}

void syncParticleState03bd3928(u8* self, u8* param) {
    u8* const target = callPtr(0x03baa330u, self + 0x04u);
    if (target != nullptr) {
        callVoid(0x03bab8ccu, target + 0x2cu, param + 0x2cu);
        callVoid(0x03bab8ccu, target + 0x68u, param + 0x68u);
        callVoid(0x03bad91cu, target, readF32(param + 0xb8u));
    }
    u8* const inner = readPtr(self);
    if (inner != nullptr) {
        f32 sum = readF32(param + 0x60u) + readF32(param + 0x9cu);
        u8* const extraA = readPtr(param + 0xd0u);
        if (extraA != nullptr) {
            sum += readF32(extraA + 0x3cu);
        }
        u8* const extraB = readPtr(param + 0xccu);
        if (extraB != nullptr) {
            sum += readF32(readPtr(extraB + 0xd8u) + 0x34u);
        }
        callVoid(0x03bd7900u, inner, sum);
    }
}

void updateParticleEmitter03bd3bec(u8* self, u8* param) {
    u8* const inner = readPtr(self);
    if (inner != nullptr) {
        u8* const sub = readPtr(param + 0x154u);
        if (sub != nullptr) {
            callVoid(0x03bd77f0u, inner, readU32(sub + 0x14u));
            writeU16(readPtr(self) + 0xb4u, readU16(sub + 0x26u));
            callVoid(0x03bd7878u, readPtr(self), static_cast<u32>(readU16(param + 0xacu)));
            callVoid(0x03bd7994u, readPtr(self),
                     (static_cast<u32>(readU16(sub + 0x24u)) >> 5) & 1u);
        }
    }
    const f32 dist = callF32(0x03badf1cu, param);
    if (!(dist < readGuestF32(0x103cec04u))) {
        callVoid(0x03ba9fa4u, self + 0x04u);
    }
    botw::GuestLocal<std::array<u8, 4>> localVal;
    writeU32(localVal.ptr()->data(), readU32(param + 0x28u));
    callVoid(0x03ba9f2cu, self + 0x04u, localVal.ptr()->data());
    syncParticleState03bd3928(self, param);
}

void initSamplerFilterAndClamp03b68268(u8* sampler, u32 linearFilter, u32 clampX, u32 clampY) {
    if (linearFilter == 0u) {
        callVoid(0x040046b8u, sampler, 1u, 1u, 0u);
    } else {
        callVoid(0x040046b8u, sampler, 0u, 0u, 0u);
    }
    const u32 wrapX = (clampX < 4u) ? static_cast<u32>(readGuestU8(0x103a68e0u + clampX)) : 1u;
    const u32 wrapY = (clampY < 4u) ? static_cast<u32>(readGuestU8(0x103a68e4u + clampY)) : 1u;
    callVoid(0x040046a0u, sampler, wrapX, wrapY, 0u);
}

u8* initRandTimerObj02b3a3f8(u8* self, u32 arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, arg);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x10u, readGuestU32(0x101ad96cu));
    writeU32(self + 0x08u, 0u);
    const u32 rnd = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    writeU8(self + 0x18u, 0u);
    writeU8(self + 0x1au, 1u);
    writeU8(self + 0x19u, 0u);
    writeU32(self + 0x14u, static_cast<u32>((static_cast<u64>(rnd) * 0xffffffffull) >> 32));
    return self;
}

u32 checkActorTagMatch02b70b7c(u8* unusedSelf, u8* actorInfo) {
    (void)unusedSelf;
    if (callU32(0x030e0790u, actorInfo, 0xf2e5b2f2u) == 0u) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 12>> localEntry;
    writeU8(localEntry.ptr()->data() + 0x00u, 0u);
    writeU32(localEntry.ptr()->data() + 0x04u, 0u);
    writeU8(localEntry.ptr()->data() + 0x08u, 0u);
    callVoid(0x030dffc0u, localEntry.ptr()->data(), actorInfo);

    u32 matched = 0u;
    if (callU32(0x030e46b0u, localEntry.ptr()->data()) == 0u &&
        callU32(0x02020c38u, localEntry.ptr()->data(), 0x100u) != 0u) {
        matched = 1u;
    }
    callVoid(0x031f9d70u, localEntry.ptr()->data(), 2u);
    return matched;
}

void resetPlayerStateFlags02d9960c(u8* self) {
    u8* const player = callPtr(0x0378af4cu);
    if (player == nullptr) {
        return;
    }
    callVoid(0x02951a88u, player);
    callVoid(0x03713060u, readPtr(self + 0x394u), 0x11u, 0u, readGuestF32(0x101e7e64u));
    callVoid(0x02d941e8u, self, readGuestF32(0x101e7f30u));
    writeU32(self + 0x844u, readU32(self + 0x844u) & 0xfffffbffu);

    u8* const sub = readPtr(readPtr(player + 0x39cu) + 0x78u);
    u8* slot = readPtr(sub + 0x244u);
    if (readU32(sub + 0x240u) > 0x1eu) {
        slot += 0x1eu * 4u;
    }
    callVoid(0x0370ee34u, readPtr(self + 0x394u), 0x31u, readPtr(slot) + 0x2cu, 0u);
}

u32 queryPadModeStatus02daa074() {
    if (callU32(0x031a8facu) == 1u && callU32(0x02dac17cu, readGuestPtr(0x1046c928u), 0u) != 0u) {
        return callU32(0x02dac324u);
    }
    if (callU32(0x031a8facu) == 2u && callU32(0x02dac250u, readGuestPtr(0x1046c928u), 0u) != 0u) {
        return callU32(0x02dac3ecu);
    }
    return 0u;
}

void clearTrackState02dbf240(u8* self) {
    writeU8(self + 0x5bu, 0u);
    writeU8(self + 0x60u, 0u);
    writeU8(self + 0x58u, 0u);
    writeU8(self + 0x5eu, 0u);
    writeU8(self + 0x5au, 0u);
    writeU8(self + 0x5fu, 0u);
    writeU8(self + 0x59u, 0u);
    if (callU32(0x02dbef38u) == 0u || readU8(self + 0x5cu) == 0u) {
        callVoid(0x030cad14u, self + 0x28u);
    }
    callVoid(0x030cad14u, self + 0x30u);
    callVoid(0x030cad14u, self + 0x38u);
    callVoid(0x030cad14u, self + 0x40u);
    writeU32(self + 0x20u, 0xfffffffeu);
    if (callU32(0x02dbeeb0u, self) != 0u) {
        u8* const globalObj = readGuestPtr(0x1047aff0u);
        if (globalObj != nullptr) {
            writeU32(globalObj + 0x7ccu, readU32(globalObj + 0x7ccu) | 0x40u);
        }
    }
}

void dispatchHudMode02ed1200(u8* self, u32 mode, u32 val, u32 val_4) {
    callVoid(0x02ed0e70u);
    if (mode < 4u) {
        callVoid(0x02ed0f24u, self, val);
        callVoid(0x02ed10b4u, self, val_4);
        return;
    }
    if (mode == 4u || mode == 5u) {
        const u32 flag = (val | (val - 1u)) >> 31;
        callVoid(0x02ed11d0u, self, flag);
    }
}

void resizeAndFillArray0402b288(u8* self, u8* vec) {
    const s32 sizeA = static_cast<s32>(readU32(self + 0x44u) << 2);
    const s32 capA = static_cast<s32>(readU32(vec + 0x08u) & 0x3fffffffu);
    if (capA < sizeA) {
        s32 newCap = capA << 1;
        if (newCap < sizeA) {
            newCap = sizeA;
        }
        callVoid(0x03f7657cu, guestPtr(0x105baf54u), vec, static_cast<u32>(newCap), 0x10u);
    }
    writeU32(vec + 0x04u, static_cast<u32>(sizeA));
    callVoid(0x0428d2b8u, readPtr(self + 0x40u), readU32(self + 0x4cu), readPtr(vec));

    const s32 sizeB = static_cast<s32>(readU32(self + 0x4cu));
    const s32 capB = static_cast<s32>(readU32(vec + 0x08u) & 0x3fffffffu);
    if (capB < sizeB) {
        s32 newCap = capB << 1;
        if (newCap < sizeB) {
            newCap = sizeB;
        }
        callVoid(0x03f7657cu, guestPtr(0x105baf54u), vec, static_cast<u32>(newCap), 0x10u);
    }
    writeU32(vec + 0x04u, static_cast<u32>(sizeB));
}

u8* assignTaggedStringRef03f9c384(u8* dst, const u8* src) {
    const u32 oldVal = readU32(dst);
    const u32 srcAligned = readU32(src) & 0xfffffffeu;
    if ((oldVal & 0xfffffffeu) != srcAligned) {
        u8* const tls = callPtr(0x04005288u, 0x1045cc14u);
        if ((oldVal & 1u) != 0u) {
            callVoid(0x03f922c8u, readPtr(readPtr(tls) + 0x2cu), guestPtr(oldVal - 1u));
        }
        if (srcAligned == 0u) {
            writeU32(dst, 0u);
        } else {
            const u32 len = callU32(0x03f9a194u, guestPtr(srcAligned));
            u8* const buf = callPtr(0x03f92268u, readPtr(readPtr(tls) + 0x2cu), len + 1u);
            callVoid(0x03f9a018u, buf, guestPtr(srcAligned));
            writeU32(dst, toGuestAddr(buf) + 1u);
        }
    }
    return dst;
}

void initSingleElementPair03eda7f4(u8* self, u32 val) {
    if ((readU32(self + 0x08u) & 0x3fffffffu) == 0u) {
        callVoid(0x03f7657cu, guestPtr(0x105baf54u), self, 1u, 4u);
    }
    writeU32(self + 0x04u, 1u);
    writeU32(readPtr(self), val);
    if ((readU32(self + 0x14u) & 0x3fffffffu) == 0u) {
        callVoid(0x03f7657cu, guestPtr(0x105baf54u), self + 0x0cu, 1u, 4u);
    }
    const u32 gval = readGuestU32(0x103f88e8u);
    writeU32(self + 0x10u, 1u);
    writeU32(readPtr(self + 0x0cu), gval);
}

u8* assignTaggedStringPtr03f9c2c4(u8* dst, u32 srcAligned) {
    const u32 oldVal = readU32(dst);
    if ((oldVal & 0xfffffffeu) != srcAligned) {
        u8* const tls = callPtr(0x04005288u, 0x1045cc14u);
        if ((oldVal & 1u) != 0u) {
            callVoid(0x03f922c8u, readPtr(readPtr(tls) + 0x2cu), guestPtr(oldVal - 1u));
        }
        if (srcAligned == 0u) {
            writeU32(dst, 0u);
        } else {
            const u32 len = callU32(0x03f9a194u, guestPtr(srcAligned));
            u8* const buf = callPtr(0x03f92268u, readPtr(readPtr(tls) + 0x2cu), len + 1u);
            callVoid(0x03f9a018u, buf, guestPtr(srcAligned));
            writeU32(dst, toGuestAddr(buf) + 1u);
        }
    }
    return dst;
}

void adjustArrayCapacity040b9048(u8* vec, s32 addCount, u32 exactFlag) {
    const u32 capWord = readU32(vec + 0x08u);
    if ((capWord & 0x80000000u) != 0u) {
        return;
    }
    s32 newSize = static_cast<s32>(readU32(vec + 0x04u)) + addCount;
    if (exactFlag == 0u) {
        u32 v = static_cast<u32>(newSize) - 1u;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        newSize = static_cast<s32>(v + 1u);
    }
    if (newSize <= 0) {
        callVoid(0x03f7671cu, guestPtr(0x105baf54u), vec, 4u, vec + 0x0cu, 1u);
    } else if (newSize < static_cast<s32>(capWord & 0x3fffffffu)) {
        callVoid(0x03f7671cu, guestPtr(0x105baf54u), vec, 4u, 0u);
    }
}

void updateStepTimerState0433962c(f32 delta, u8* cfg, u32 unusedParam, u8* state) {
    (void)unusedParam;
    const f32 nextTimer = readF32(state + 0x10u) - delta;
    const u8 activeFlag = readU8(state + 0x0fu);
    const u8 lockFlag = readU8(state + 0x0du);
    writeF32(state + 0x10u, nextTimer);
    if (activeFlag != 0u && !(nextTimer > readGuestF32(0x10458a78u))) {
        writeU8(state + 0x0fu, 0u);
    }
    if (lockFlag != 0u) {
        return;
    }
    const f32 curVal = readF32(state);
    if (curVal < readF32(cfg + 0x08u)) {
        const s8 idx = readS8(state + 0x0eu);
        if (idx > 0) {
            writeS8(state + 0x0eu, static_cast<s8>(idx - 1));
            writeU8(state + 0x0fu, 1u);
            writeF32(state + 0x10u, readF32(cfg + 0x14u));
        }
    }
    if (!(curVal > readF32(cfg + 0x0cu))) {
        return;
    }
    const s32 nextIdx = static_cast<s32>(readS8(state + 0x0eu)) + 1;
    if (nextIdx < static_cast<s32>(readU32(cfg + 0x20u))) {
        writeS8(state + 0x0eu, static_cast<s8>(nextIdx));
        writeU8(state + 0x0fu, 1u);
        writeF32(state + 0x10u, readF32(cfg + 0x14u));
    }
}

u32 createAndResumeThread03fa3c14(u8* outObj, u32 val_1, u32 val_2, u32 unusedArg3, u32 stackSize) {
    (void)unusedArg3;
    u8* const tls = callPtr(0x04005288u, 0x1045cc14u);
    u8* const mgr = readPtr(readPtr(tls) + 0x2cu);
    u8* const thread = callPtr(readGuestU32(readU32(mgr) + 0x14u), mgr, 0x6b0u);
    writeU32(thread + 0x6a0u, val_1);
    writeU32(thread + 0x6a4u, val_2);
    const u32 actualStackSize = (stackSize == 0u) ? 0x40000u : stackSize;
    writeU32(thread + 0x6acu, actualStackSize);

    u8* const stackBase = callPtr(0x03f92268u, readPtr(readPtr(tls) + 0x2cu), actualStackSize);
    writePtr(thread + 0x6a8u, stackBase);
    writePtr(outObj, thread);

    const u32 counter = readGuestU32(0x10480004u);
    writeGuestU32(0x10480004u, counter + 1u);
    const u32 attr = ((counter & 1u) != 0u) ? 1u : 4u;
    callVoid(0x04005008u, thread, 0x03fa39f0u, 0u, thread, toGuestAddr(stackBase) + actualStackSize,
             actualStackSize, 0x10u, attr);
    writePtr(outObj + 0x0cu, thread);
    writeU32(outObj + 0x08u, 0u);
    callVoid(0x04005170u, thread);
    return 0u;
}

BOTW_EXPORT(0x03a54c34, &sead::destroyRenderNode03a54c34);
BOTW_EXPORT(0x03a75a54, &sead::initShaderPairObj03a75a54);
BOTW_EXPORT(0x03a7ad10, &sead::execDisplayListOrCmd03a7ad10);
BOTW_EXPORT(0x039d7680, &sead::dispatchNodeUpdate039d7680);
BOTW_EXPORT(0x039da544, &sead::applyNodeRangeParams039da544);
BOTW_EXPORT(0x03a4d844, &sead::initChunkHeader03a4d844);
BOTW_EXPORT(0x03a54254, &sead::constructRenderQueue03a54254);
BOTW_EXPORT(0x03b4e954, &sead::updateAudioVoice03b4e954);
BOTW_EXPORT(0x03b1dfa8, &sead::constructDirLightObj03b1dfa8);
BOTW_EXPORT(0x03b4d92c, &sead::releaseSoundHandles03b4d92c);
BOTW_EXPORT(0x03bb34f4, &sead::checkCoreOwnerAndSubmit03bb34f4);
BOTW_EXPORT(0x03bd3bec, &sead::updateParticleEmitter03bd3bec);
BOTW_EXPORT(0x03b68268, &sead::initSamplerFilterAndClamp03b68268);
BOTW_EXPORT(0x03bd3928, &sead::syncParticleState03bd3928);
BOTW_EXPORT(0x02b3a3f8, &sead::initRandTimerObj02b3a3f8);
BOTW_EXPORT(0x02b70b7c, &sead::checkActorTagMatch02b70b7c);
BOTW_EXPORT(0x02d9960c, &sead::resetPlayerStateFlags02d9960c);
BOTW_EXPORT(0x02daa074, &sead::queryPadModeStatus02daa074);
BOTW_EXPORT(0x02dbf240, &sead::clearTrackState02dbf240);
BOTW_EXPORT(0x02ed1200, &sead::dispatchHudMode02ed1200);
BOTW_EXPORT(0x0402b288, &sead::resizeAndFillArray0402b288);
BOTW_EXPORT(0x03f9c384, &sead::assignTaggedStringRef03f9c384);
BOTW_EXPORT(0x03eda7f4, &sead::initSingleElementPair03eda7f4);
BOTW_EXPORT(0x03f9c2c4, &sead::assignTaggedStringPtr03f9c2c4);
BOTW_EXPORT(0x040b9048, &sead::adjustArrayCapacity040b9048);
BOTW_EXPORT(0x0433962c, &sead::updateStepTimerState0433962c);
BOTW_EXPORT(0x03fa3c14, &sead::createAndResumeThread03fa3c14);

} // namespace sead
