#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtable = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
[[maybe_unused]] constexpr u32 kEmptyStringAddr = 0x10263a00u;
[[maybe_unused]] constexpr u32 kVec3ZeroAddr = 0x10549dd0u;
[[maybe_unused]] constexpr u32 kRngGlobalAddr = 0x1046c948u;

[[maybe_unused]] inline u8 readU8(const u8* ptr) { return *ptr; }
[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}
[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}
[[maybe_unused]] inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}
[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}
[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(ptr));
}

[[maybe_unused]] inline void writeU8(u8* ptr, u8 val) { *ptr = val; }
[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(ptr) = val;
}
[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
}
[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(ptr) = val;
}
[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
}
[[maybe_unused]] inline void writePtr(u8* ptr, u8* val) {
    *reinterpret_cast<botw::gptr<u8>*>(ptr) = val;
}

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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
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

[[maybe_unused]] inline const u8* getRttiSlot(u32 guardAddr, u32 slotAddr, u32 vtblAddr) {
#if BOTW_GUEST_LAYOUT
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(slotAddr, vtblAddr);
    }
    return guestPtr(slotAddr);
#else
    (void)guardAddr;
    (void)slotAddr;
    (void)vtblAddr;
    static const u8 nativeSlot = 0u;
    return &nativeSlot;
#endif
}

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr + 0x00u, cstrAddr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
}

[[maybe_unused]] inline void initFixedSafeString(u8* ptr, u32 capacity, u32 vtblAddr) {
    writePtr(ptr + 0x00u, ptr + 0x0cu);
    writeU32(ptr + 0x04u, kBufferedSafeStringVtable);
    writeU32(ptr + 0x08u, capacity);
    callVoid(0x030b0fbcu, ptr);
    writeU32(ptr + 0x04u, vtblAddr);
    writeU8(readPtr(ptr + 0x00u), readGuestU8(kEmptyStringAddr));
}

[[maybe_unused]] inline void copyVec3(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
}

[[maybe_unused]] inline void copyGuestVec3(u8* dst, u32 srcAddr) {
    writeU32(dst + 0x00u, readGuestU32(srcAddr + 0x00u));
    writeU32(dst + 0x04u, readGuestU32(srcAddr + 0x04u));
    writeU32(dst + 0x08u, readGuestU32(srcAddr + 0x08u));
}

[[maybe_unused]] inline void copyActorPos(u8* dst, const u8* actor) {
    writeU32(dst + 0x00u, readU32(actor + 0x204u));
    writeU32(dst + 0x04u, readU32(actor + 0x214u));
    writeU32(dst + 0x08u, readU32(actor + 0x224u));
}

[[maybe_unused]] inline f32 ppcS32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline f32 rsqrtFast(f32 x, u32 threeAddr, u32 halfAddr) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 halfEst = est * readGuestF32(halfAddr);
    const f32 sq = est * est;
    const f32 nr = std::fmaf(-sq, x, readGuestF32(threeAddr));
    return nr * halfEst;
}

[[maybe_unused]] inline void releaseTrackedHandle(u8* handleSlot, u32 tagAddr) {
    u8* handle = readPtr(handleSlot);
    if (handle != nullptr && readU32(handle + 0x0cu) == readU32(handleSlot + 0x04u)) {
        u8* owner = readPtr(handle + 0x10u);
        callVoid(0x03b9f470u, owner, guestPtr(tagAddr), readU32(readPtr(handle + 0x14u)));
        u8* cur = readPtr(handleSlot);
        callVoid(0x03ba12a8u, owner, cur, guestPtr(tagAddr), readU32(readPtr(cur + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(handleSlot), 0xffffffffu);
    }
}

[[maybe_unused]] inline void clearActionTargetState(u8* self) {
    writeU32(self + 0x248u, 0u);
    writeU32(self + 0x240u, 0xffffffffu);
    writeU32(self + 0x244u, 0u);
    writeU32(self + 0x23cu, 0xffffffffu);
    if (callU32(0x025b0598u, self) == 0u) {
        writeU8(self + 0x27cu, readU8(self + 0x27cu) & 0xfcu);
    } else {
        writeU8(self + 0x27cu, readU8(self + 0x27cu) & 0xfdu);
    }
}

[[maybe_unused]] inline u32 resolveActorRef(u8* refOut, const u8* linkSlot, u32 rttiVtblAddr) {
    u8* lock = callPtr(0x0378d87cu, readPtr(linkSlot + 0x00u));
    u8* actor = callPtr(0x0378d8dcu, readPtr(linkSlot + 0x00u), readU32(linkSlot + 0x04u),
                        readU8(linkSlot + 0x08u));
    u32 acquired = 0u;
    if (actor != nullptr) {
        const u8* rttiSlot = getRttiSlot(0x10485cd8u, 0x10485cdcu, rttiVtblAddr);
        if (callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) == 0u) {
            actor = nullptr;
        }
        acquired = callU32(0x031f9dc0u, refOut, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return acquired;
}

[[maybe_unused]] inline u8* getTargetAnimNameImpl(const u8* self, u32 boneOffset) {
    const u32 mode = readU32(self + 0x40u);
    if (mode < 6u) {
        if (mode < 2u) {
            return callPtr(0x037b4dd0u);
        }
        if (mode != 2u) {
            if (mode > 3u) {
                if (mode != 4u) {
                    return callPtr(0x037b4dd0u);
                }
                u8* fallback = readPtr(readPtr(self + 0x08u) + 0x488u);
                if (fallback == nullptr) {
                    fallback = callPtr(0x037b4dd0u);
                }
                return fallback;
            }
            if (callU32(0x02c19940u, readPtr(self + 0x08u)) != 0u) {
                u8* entry = callPtr(0x02c19904u, readPtr(self + 0x08u), 0u);
                if (entry != nullptr) {
                    return entry + 0x34u;
                }
            }
            return callPtr(0x037b4dd0u);
        }
    } else if (mode == 6u) {
        if (((readU16(self + 0x18eu) >> 8u) & 1u) != 0u && readS32(self + 0x6cu) >= 0) {
            u8* entry = callPtr(0x02c1974cu, readPtr(self + 0x08u));
            if (entry != nullptr) {
                return entry + boneOffset;
            }
        }
        return callPtr(0x037b4dd0u);
    } else if (mode != 10u) {
        if (mode != 11u) {
            return callPtr(0x037b4dd0u);
        }
        u8* fallback = readPtr(readPtr(self + 0x08u) + 0x488u);
        if (fallback == nullptr) {
            fallback = callPtr(0x037b4dd0u);
        }
        return fallback;
    }

    if (readS32(self + 0x50u) >= 0) {
        u8* entry = callPtr(0x02c1974cu, readPtr(self + 0x08u));
        if (entry != nullptr) {
            return entry + boneOffset;
        }
    }
    return callPtr(0x037b4dd0u);
}

[[maybe_unused]] inline void initStringVecPair(u8* self, u32 strSize, u32 strVtbl, u32 pairOffset,
                                               u32 pairVtbl) {
    initFixedSafeString(self, strSize, strVtbl);
    writeU32(self + 0x04u, pairVtbl);
    u8* second = self + pairOffset;
    initFixedSafeString(second, 0x40u, 0x10072c40u);
    writeU32(second + 0x04u, 0x10072c70u);
}

} // namespace

namespace uking {

u32 updateActionMode_025b08c0(u8* self) {
    if (((readU8(self + 0x27cu) >> 5u) & 1u) != 0u) {
        return 3u;
    }

    botw::GuestLocal<std::array<u8, 8u>> strBuf;
    u8* strPtr = strBuf.ptr()->data();
    u8* stateHandle = readPtr(self + 0x04u);

    writeSafeString(strPtr, 0x100eb744u);
    if (callU32(0x037b82e8u, stateHandle, strPtr) != 0u) {
        clearActionTargetState(self);
        return 2u;
    }

    writeSafeString(strPtr, 0x100eb768u);
    if (callU32(0x037b82e8u, stateHandle, strPtr) == 0u) {
        writeSafeString(strPtr, 0x100eb778u);
        if (callU32(0x037b82e8u, stateHandle, strPtr) != 0u) {
            callVoid(0x02b38984u, self + 0x11cu, self + 0x23cu, 1u);
            callVoid(0x025b06c8u, self);
            return 1u;
        }

        writeSafeString(strPtr, 0x100eb74cu);
        if (callU32(0x037b82e8u, stateHandle, strPtr) == 0u) {
            bool isResetMode = true;
            writeSafeString(strPtr, 0x100eb788u);
            if (callU32(0x037b82e8u, stateHandle, strPtr) == 0u) {
                writeSafeString(strPtr, 0x100eb754u);
                if (callU32(0x037b82e8u, stateHandle, strPtr) == 0u) {
                    isResetMode = false;
                }
            }
            if (isResetMode) {
                clearActionTargetState(self);
                callVoid(0x025b05e4u, self);
                callVoid(0x0378da14u, self + 0x24cu);
                return 2u;
            }

            writeSafeString(strPtr, 0x100eb75cu);
            if (callU32(0x037b82e8u, stateHandle, strPtr) == 0u) {
                return 3u;
            }
            clearActionTargetState(self);
            return 2u;
        }
    }

    callVoid(0x02b38984u, self + 0x11cu, self + 0x23cu, 1u);
    callVoid(0x025b0674u, self);
    return 1u;
}

u8* constructObj_02016128(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x84u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x1cu, 0x10003080u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x10u, 0u);
    writeU8(self + 0x18u, 0u);
    writeU32(self + 0x14u, 0u);

    writeU32(self + 0x1cu, 0x100037a8u);
    copyGuestVec3(self + 0x20u, kVec3ZeroAddr);
    copyGuestVec3(self + 0x2cu, kVec3ZeroAddr);
    copyGuestVec3(self + 0x38u, kVec3ZeroAddr);
    copyGuestVec3(self + 0x44u, kVec3ZeroAddr);

    initFixedSafeString(self + 0x50u, 0x20u, 0x10002f60u);
    writeU32(self + 0x54u, 0x10002f90u);

    const u32 initVal = readGuestU32(0x100030d4u);
    writeU32(self + 0x80u, initVal);
    writeU32(self + 0x7cu, initVal);
    return self;
}

void calcDecimalSlot_026e40c8(u8* self, u8* outLow, u8* outHigh, u8* outFrac) {
    const f32 rawTime = callF32(0x0204ee68u, self);
    const f32 scaled =
        static_cast<f32>(static_cast<f64>(readGuestF32(0x10116b6cu)) * static_cast<f64>(rawTime)) *
        readGuestF32(0x10116b18u);

    s32 truncIdx = static_cast<s32>(scaled);
    const f32 zero = readGuestF32(0x10116b1cu);
    const f32 one = readGuestF32(0x10116b70u);

    s32 lowIdx = truncIdx;
    if (ppcS32BiasToF32(static_cast<u32>(truncIdx), 0x10116b20u) != scaled && scaled < zero) {
        lowIdx -= 1;
    }
    s32 highIdx = truncIdx;
    if (ppcS32BiasToF32(static_cast<u32>(truncIdx), 0x10116b20u) != scaled && zero <= scaled) {
        highIdx += 1;
    }

    s32 modLow = lowIdx % 10;
    if (modLow < 0) {
        modLow += 10;
        if (modLow < 0) {
            modLow = 0;
        }
    }
    s32 modHigh = highIdx % 10;
    if (modHigh < 0) {
        modHigh += 10;
        if (modHigh < 0) {
            modHigh = 0;
        }
    }

    if (ppcS32BiasToF32(static_cast<u32>(truncIdx), 0x10116b20u) != scaled && scaled < zero) {
        truncIdx -= 1;
    }
    const f32 frac = one - (scaled - ppcS32BiasToF32(static_cast<u32>(truncIdx), 0x10116b20u));
    f32 clamped = zero;
    if (zero <= frac) {
        clamped = (one < frac) ? one : frac;
    }

    if (outLow != nullptr) {
        writeS32(outLow, modLow);
    }
    if (outHigh != nullptr) {
        writeS32(outHigh, modHigh);
    }
    if (outFrac != nullptr) {
        writeF32(outFrac, clamped);
    }
}

u8* constructObj_02a07750(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x550u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x04u, 0u);
    writePtr(self + 0x08u, self);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x0cu, 0u);

    writeU32(self + 0x54cu, 0x10186c00u);
    writeU32(self + 0x10u, 0x10186c10u);
    callVoid(0x030bb49cu, self + 0x14u);
    writeU32(self + 0x50u, 0u);
    writeU32(self + 0x54u, 0u);
    callVoid(0x0420cbd8u, self + 0x58u, 5u, 0xdcu, 0x02a0d8bcu);

    u8* listA = self + 0x4a4u;
    writeU32(listA + 0x04u, 0u);
    writeU32(listA + 0x00u, 0u);
    writeU32(listA + 0x08u, 0u);
    callVoid(0x0308ea24u, listA, 5u, listA + 0x0cu);

    u8* listB = self + 0x4c4u;
    writeU32(listB + 0x04u, 0u);
    writeU32(listB + 0x00u, 0u);
    writeU32(listB + 0x08u, 0u);
    callVoid(0x0308ea24u, listB, 5u, listB + 0x0cu);

    callVoid(0x0420cbd8u, self + 0x4ecu, 5u, 8u, 0x0378c550u);
    callVoid(0x0378dca0u, self + 0x514u);
    copyGuestVec3(self + 0x520u, kVec3ZeroAddr);
    callVoid(0x039886b4u, self + 0x52cu);
    callVoid(0x0378dce8u, self + 0x514u, arg, 0u);
    return self;
}

u8* constructObj_020237ec(u8* self, u8* owner) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x4cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writePtr(self + 0x00u, owner);
    writeU32(self + 0x04u, 1u);
    writeU32(self + 0x08u, 0u);
    writeSafeString(self + 0x0cu, kEmptyStringAddr);
    writeSafeString(self + 0x14u, kEmptyStringAddr);
    writeSafeString(self + 0x1cu, kEmptyStringAddr);

    u8* cbA = self + 0x24u;
    writePtr(cbA + 0x00u, owner + 0x3d4u);
    writeU32(cbA + 0x04u, 0x0800002fu);
    writeU8(cbA + 0x08u, 0u);
    writeU32(cbA + 0x0cu, 0x10004c44u);

    u8* cbB = self + 0x34u;
    writePtr(cbB + 0x00u, owner + 0x3d4u);
    writeU32(cbB + 0x04u, 0x08000030u);
    writeU8(cbB + 0x08u, 0u);
    writeU32(cbB + 0x0cu, 0x10004c5cu);

    writeU32(self + 0x48u, 0u);
    writeU32(self + 0x44u, 0u);
    return self;
}

u8* constructChuchuPreAttack_02144c90(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xe8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x02250154u, self, arg);
    writeU32(self + 0x0cu, 0x1002c604u);

    u8* subA = self + 0x8cu;
    writeU32(subA + 0x1cu, 0u);
    writeU32(subA + 0x00u, 0u);
    writeU32(subA + 0x08u, 0u);
    writeU32(subA + 0x0cu, 0u);
    writeU32(subA + 0x04u, 0u);
    writeU32(subA + 0x10u, 0u);
    writeU32(subA + 0x14u, 0u);
    writeU32(subA + 0x18u, 0u);
    writeSafeString(subA + 0x20u, kEmptyStringAddr);
    writeSafeString(subA + 0x28u, kEmptyStringAddr);
    writeSafeString(subA + 0x30u, kEmptyStringAddr);
    writeSafeString(subA + 0x38u, kEmptyStringAddr);

    u8* subB = self + 0xccu;
    writeU32(subB + 0x0cu, 0u);
    writeU32(subB + 0x04u, 0u);
    writeU32(subB + 0x08u, 0u);
    writeU32(subB + 0x00u, 0u);
    writeU8(subB + 0x14u, 0u);
    writeU32(subB + 0x10u, 0x101b21bcu);

    writeU8(self + 0xe4u, 0u);
    return self;
}

u8* constructObj_022b5610(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xd8u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initStringVecPair(self, 0x80u, 0x10072ca8u, 0x8cu, 0x10072cd8u);
    return self;
}

u8* constructObj_02a38af0(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xb8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x10188d9cu);
    callVoid(0x0420cbd8u, self + 0x04u, 3u, 0x1cu, 0x02a3a500u);

    u8* subBase = self + 0x58u;
    callVoid(0x037d6948u, subBase, self);

    u8* nodeA = self + 0x84u;
    writePtr(nodeA + 0x00u, subBase);
    writeU32(nodeA + 0x04u, 0x0800003cu);
    writeU8(nodeA + 0x08u, 0u);
    writeU32(nodeA + 0x0cu, 0x10188ce4u);
    writeU32(nodeA + 0x10u, 0u);

    u8* nodeB = self + 0x98u;
    writePtr(nodeB + 0x00u, subBase);
    writeU32(nodeB + 0x04u, 0x08000042u);
    writeU8(nodeB + 0x08u, 0u);
    writeU32(nodeB + 0x0cu, 0x10188cfcu);
    callVoid(0x0378dca0u, nodeB + 0x10u);
    writeU32(nodeB + 0x1cu, 0u);
    return self;
}

u32 collectActorFlags_024a03fc(u8* self, const u8* inFlags) {
    u32 flags = readU32(inFlags);
    if (callU32(0x0249f2d0u, self) != 0u || callU32(0x0249f368u, self) != 0u) {
        flags |= 0x200u;
    }
    if (callU32(0x0249f31cu, self) != 0u) {
        flags |= 0x400u;
    }

    const u8* ctx = readPtr(self + 0x39cu);
    auto getSlotNine = [ctx]() -> const u8* {
        const u8* mgr = readPtr(ctx + 0x78u);
        const u8* arr = readPtr(mgr + 0x244u);
        if (readU32(mgr + 0x240u) > 9u) {
            arr += 9u * 4u;
        }
        return readPtr(arr);
    };

    if (getSlotNine() != nullptr && readU8(getSlotNine() + 0x6cu) != 0u) {
        flags |= 0x1000u;
    }
    if (getSlotNine() != nullptr && readU8(getSlotNine() + 0xacu) != 0u) {
        flags |= 0x2000u;
    }
    if (getSlotNine() != nullptr && readU8(getSlotNine() + 0x9cu) != 0u) {
        flags |= 0x4000u;
    }
    if (callU32(0x03394870u, self, 0x2b533845u) != 0u) {
        flags |= 0x8000u;
    }
    return flags;
}

u8* constructObj_022b549c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x98u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initStringVecPair(self, 0x40u, 0x10072c40u, 0x4cu, 0x10072c70u);
    return self;
}

u8* getTargetAnimNameA_02ae74e0(const u8* self) { return getTargetAnimNameImpl(self, 0xb0u); }

u8* getTargetAnimNameB_02ae7630(const u8* self) { return getTargetAnimNameImpl(self, 0xbcu); }

u8* constructObj_029f4d10(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x70u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeSafeString(self + 0x00u, kEmptyStringAddr);
    writeU8(self + 0x17u, 0u);
    writeU16(self + 0x1au, 0u);
    writeU8(self + 0x1du, 0u);
    writeSafeString(self + 0x5cu, kEmptyStringAddr);
    writeU32(self + 0x6cu, 0u);
    return self;
}

void updateReactionFlags_02500ddc(u8* self) {
    u8* actor = readPtr(self + 0x00u);
    botw::GuestLocal<std::array<u8, 16u>> strBuf;
    u8* bufA = strBuf.ptr()->data() + 0x00u;
    u8* bufB = strBuf.ptr()->data() + 0x08u;

    bool useHold = true;
    writeSafeString(bufA, 0x100d1250u);
    if (callU32(0x037b82e8u, self, bufA) == 0u) {
        writeSafeString(bufB, 0x100d1278u);
        if (callU32(0x037b82e8u, self, bufB) == 0u) {
            useHold = false;
        }
    }
    if (useHold) {
        writeSafeString(bufA, 0x100d1258u);
        callVoid(0x0339bd38u, actor, bufA);
        writeSafeString(bufA, 0x100d1268u);
        callVoid(0x0339bd38u, actor, bufA);
        return;
    }

    u8* actorCheck = readPtr(self + 0x00u);
    const u8* rttiSlot = getRttiSlot(0x104867bcu, 0x104867b8u, 0x100d11ecu);
    if (actorCheck != nullptr &&
        callU32(readU32(readPtr(actorCheck + 0xe8u) + 0x0cu), actorCheck, rttiSlot) != 0u) {
        if (((readU32(actorCheck + 0xa0cu) >> 8u) & 1u) != 0u) {
            writeSafeString(bufA, 0x100d1258u);
            callVoid(0x0339bd18u, actor, bufA);
            writeSafeString(bufA, 0x100d1268u);
            callVoid(0x0339bd38u, actor, bufA);
            return;
        }

        writeSafeString(bufA, 0x100d1258u);
        callVoid(0x0339bd38u, actor, bufA);
        u8* targetHandle = callPtr(0x0294bf4cu, actor);
        if (readS32(readPtr(self + 0x70u)) < 1) {
            const u32 actorFlags = readU32(actor + 0x364u);
            if (((actorFlags >> 24u) & 1u) == 0u) {
                if (((actorFlags >> 25u) & 1u) == 0u ||
                    callU32(0x0378daccu, targetHandle, callPtr(0x02b62ba8u)) == 0u) {
                    writeSafeString(bufA, 0x100d1268u);
                    callVoid(0x0339bd18u, actor, bufA);
                    return;
                }
            }
        }
        writeSafeString(bufA, 0x100d1268u);
        callVoid(0x0339bd38u, actor, bufA);
    }
}

void updateTargetElevation_02991e34(u8* self) {
    botw::GuestLocal<std::array<u8, 0x58u>> localBuf;
    u8* base = localBuf.ptr()->data();
    u8* refOut = base + 0x00u;
    u8* relVec = base + 0x10u;
    u8* posVec = base + 0x1cu;
    u8* matInv = base + 0x28u;

    writeU8(refOut + 0x00u, 0u);
    writeU32(refOut + 0x04u, 0u);
    writeU8(refOut + 0x08u, 0u);

    const u8* linkSlot = readPtr(self + 0x64u);
    if (readS32(linkSlot + 0x04u) == -1) {
        callVoid(0x031f9dc0u, refOut, nullptr);
        callVoid(0x031f9d70u, refOut, 2u);
        return;
    }

    if (resolveActorRef(refOut, linkSlot, 0x10175688u) != 0u) {
        const u8* actor = readPtr(self + 0x8cu);
        copyActorPos(posVec, actor);
        callVoid(0x03c6ff74u, self + 0xccu, matInv);
        callVoid(0x03c6fdb4u, matInv, posVec, relVec);
        const u8* bbox = callPtr(0x030e1f70u, refOut);
        const f32 threshold = std::fmaf(readF32(bbox + 0x0cu) - readF32(bbox + 0x00u),
                                        readGuestF32(0x101756e4u), readGuestF32(0x1017578cu));
        const f32 relX = readF32(relVec + 0x00u);
        const s32 state = readS32(self + 0xfcu);
        if ((state != 0 && state != 2) || relX <= threshold) {
            if (relX < threshold) {
                writeS32(self + 0xfcu, 2);
            }
        } else {
            writeS32(self + 0xfcu, 1);
        }
    }
    callVoid(0x031f9d70u, refOut, 2u);
}

void handleMsg_02712ee8(u8* self, u32 msgType, u8* msgData) {
    if (msgType == 10u) {
        botw::GuestLocal<std::array<u8, 0x30u>> localBuf;
        u8* base = localBuf.ptr()->data();
        u8* refOut = base + 0x00u;
        u8* reqBuf = base + 0x10u;

        const u8* linkSlot = readPtr(msgData);
        writeU8(refOut + 0x00u, 0u);
        writeU32(refOut + 0x04u, 0u);
        writeU8(refOut + 0x08u, 0u);

        if (readS32(linkSlot + 0x04u) == -1) {
            callVoid(0x031f9dc0u, refOut, nullptr);
        } else {
            resolveActorRef(refOut, linkSlot, 0x1011b2f0u);
        }

        const s32 objId = callS32(0x030e825cu, refOut);
        if (objId != -1 && readPtr(readPtr(self + 0x00u) + 0x38cu) != nullptr) {
            writeU32(reqBuf + 0x00u, 0xffffffffu);
            writeU32(reqBuf + 0x04u, 0u);
            writeU32(reqBuf + 0x08u, 0u);
            writeU32(reqBuf + 0x0cu, 0u);
            writeU32(reqBuf + 0x10u, 0x101b18f4u);
            writeS32(reqBuf + 0x14u, objId);

            u8* found =
                callPtr(0x03180344u, readPtr(readPtr(self + 0x00u) + 0x38cu) + 0x04u, reqBuf);
            if (found != nullptr) {
                u8* target = callPtr(0x0294f338u, readPtr(self + 0x00u));
                if (target != nullptr) {
                    callVoid(0x02498cccu, target, found + 0x04u, 0x10u);
                }
            }
            callVoid(0x03180688u, reqBuf, 0u);
        }
        callVoid(0x031f9d70u, refOut, 2u);
    } else if (msgType == 11u) {
        copyActorPos(self + 0x2d8u, readPtr(self + 0x00u));
        callVoid(0x0271282cu, self, readPtr(msgData));
        return;
    }

    callVoid(0x026fbbd8u, self, msgType, msgData);
}

void calcFlightPitch_023f0bec(u8* self) {
    if (readU8(self + 0xd5u) != 0u) {
        return;
    }

    u8* actorCheck = readPtr(self + 0x00u);
    const u8* rttiSlot = getRttiSlot(0x10485ce0u, 0x10485ce4u, 0x100a80a0u);
    if (actorCheck == nullptr ||
        callU32(readU32(readPtr(actorCheck + 0xe8u) + 0x0cu), actorCheck, rttiSlot) == 0u) {
        return;
    }

    u8* res = callPtr(0x03798d08u, actorCheck);
    if (res == nullptr) {
        return;
    }

    const u8* actor = readPtr(self + 0x00u);
    const f32 vx = readF32(actor + 0x200u);
    const f32 vz = readF32(actor + 0x220u);
    const f32 xzSq = std::fmaf(vx, vx, vz * vz);
    f32 scale = readGuestF32(0x100a80b0u);
    if (scale < xzSq) {
        scale = rsqrtFast(xzSq, 0x100a80c4u, 0x100a80c0u);
    }

    const f32 pitchDeg =
        callF32(0x04210e90u, readF32(actor + 0x210u), scale * xzSq) * readGuestF32(0x100a8128u);
    writeF32(self + 0xccu, pitchDeg);
    callVoid(0x03713060u, readPtr(readPtr(self + 0x00u) + 0x394u), 9u, 0u, pitchDeg);

    u8* effectMgr = callPtr(0x037966a8u, readPtr(self + 0x00u));
    if (effectMgr == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x40u>> localBuf;
    u8* vecTmp = localBuf.ptr()->data() + 0x00u;
    u8* mtx = localBuf.ptr()->data() + 0x0cu;
    callVoid(0x0344e6a0u, effectMgr, mtx);

    const s32 slotIdx = readS32(self + 0xc8u);
    if (slotIdx >= 0) {
        const u8* arr = readPtr(res + 0x18u);
        if (static_cast<u32>(slotIdx) < readU32(res + 0x14u)) {
            arr += static_cast<u32>(slotIdx) * 4u;
        }
        u8* entry = readPtr(arr);
        if (entry != nullptr) {
            callVoid(0x03489980u, vecTmp, entry);
            writeU32(mtx + 0x0cu, readU32(vecTmp + 0x00u));
            writeU32(mtx + 0x1cu, readU32(vecTmp + 0x04u));
            writeU32(mtx + 0x2cu, readU32(vecTmp + 0x08u));
            callVoid(0x0344b07cu, effectMgr, mtx);
            return;
        }
    }

    u8* subObj = readPtr(actorCheck + 0x550u);
    if (subObj != nullptr) {
        callVoid(0x02b0ca9cu, subObj, self + 0x38u);
        callVoid(0x02b0cdfcu, subObj, mtx, self + 0x38u);
    }
    callVoid(0x0344b07cu, effectMgr, mtx);
}

void registerLinkEntry_02075120(u8* self, u8* handleSlot) {
    if (callU32(0x0378c788u, handleSlot) == 0u) {
        if (callU32(0x0378c7b0u, self + 0x670u) != 0u) {
            callVoid(0x0378c840u, self + 0x670u);
        }
        return;
    }

    u8* targetActor = callPtr(0x0378c980u, handleSlot);
    const u8* rttiSlot = getRttiSlot(0x10485cd8u, 0x10485cdcu, 0x1000c8e8u);
    if (targetActor == nullptr ||
        callU32(readU32(readPtr(targetActor + 0xe8u) + 0x0cu), targetActor, rttiSlot) == 0u) {
        return;
    }

    u8* node = nullptr;
    if (readS32(self + 0x20u) < readS32(self + 0x24u)) {
        node = readPtr(self + 0x2cu);
        if (node != nullptr) {
            writePtr(self + 0x2cu, readPtr(node));
            callVoid(0x0378dca0u, node);
        }
        const s32 count = readS32(self + 0x20u);
        if (count < readS32(self + 0x24u)) {
            writePtr(readPtr(self + 0x28u) + count * 4u, node);
            writeS32(self + 0x20u, count + 1);
        }
    }

    callVoid(0x0378dce8u, node, targetActor, 0u);
    const u32 argVal = callU32(0x033aafe8u, readPtr(self + 0x00u), 0u);
    u8* entry = callPtr(0x0207501cu, self, readPtr(targetActor + 0x390u));
    if (entry != nullptr) {
        callVoid(0x02772ef4u, entry, readPtr(self + 0x00u));
        callVoid(0x02772ee0u, entry, argVal);
    }
}

void activateSubSlots_0256fc08(u8* self, u32 param) {
    u8* actor = readPtr(self + 0x00u);
    const u8* rttiSlot = getRttiSlot(0x104867c4u, 0x104867c0u, 0x100e2c70u);
    if (actor == nullptr ||
        callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) == 0u) {
        return;
    }

    for (u32 slot = 0u; slot < 4u; ++slot) {
        callVoid(0x020137f8u, actor, slot);
    }
    for (u32 slot = 0u; slot < 4u; ++slot) {
        if (callU32(0x02013290u, actor, slot) != 0u && callU32(0x02013aecu, actor, slot) == 0u) {
            callVoid(0x020138ecu, actor, slot, param, 0u);
        }
    }
}

void updateTimerAndTarget_0274b118(u8* self, u32 keepMax) {
    const u8* linkSlot = callPtr(0x0294e3b8u, readPtr(self + 0x00u));
    if (linkSlot != nullptr) {
        botw::GuestLocal<std::array<u8, 12u>> refBuf;
        u8* refOut = refBuf.ptr()->data();
        writeU8(refOut + 0x00u, 0u);
        writeU32(refOut + 0x04u, 0u);
        writeU8(refOut + 0x08u, 0u);

        if (readS32(linkSlot + 0x04u) == -1) {
            callVoid(0x031f9dc0u, refOut, nullptr);
        } else {
            resolveActorRef(refOut, linkSlot, 0x101235a0u);
        }

        if (callU32(0x0274a8ecu, self) == 0u &&
            (readU8(self + 0x80u) != 0u || callU32(0x0274a5f8u, self, refOut) == 0u)) {
            callVoid(0x0274b08cu, self);
        }
        callVoid(0x031f9d70u, refOut, 2u);
    }

    s32 timerVal = callS32(0x0274adc4u, self);
    if (keepMax != 0u && timerVal < readS32(self + 0x7cu)) {
        timerVal = readS32(self + 0x7cu);
    }
    writeS32(self + 0x7cu, timerVal);
}

void updateDualAttachedActors_02002d24(u8* self) {
    const u8* handleA = readPtr(self + 0x85cu);
    const u32 seqA = readU32(self + 0x860u);
    if (handleA == nullptr || readU32(handleA + 0x0cu) != seqA ||
        ((readU32(handleA + 0x00u) >> 4u) & 1u) != 0u) {
        const u64 pair = callU64(0x031abb78u, self, guestPtr(0x10001258u));
        writeU32(self + 0x85cu, static_cast<u32>(pair >> 32u));
        writeU32(self + 0x860u, static_cast<u32>(pair & 0xffffffffu));
        u8* subA = readPtr(self + 0x85cu);
        if (subA != nullptr && readU32(subA + 0x0cu) == readU32(self + 0x860u)) {
            callVoid(0x03c6fe5cu, self + 0x1f8u, subA + 0x7cu);
            const u32 val = readGuestU32(0x10001254u);
            writeU32(subA + 0x78u, val);
            writeU32(subA + 0x74u, val);
            writeU32(subA + 0x138u, readU32(subA + 0x138u) | 8u);
            writeU32(subA + 0x70u, val);
        }
        copyActorPos(self + 0x86cu, self);
    }

    const u8* handleB = readPtr(self + 0x864u);
    const u32 seqB = readU32(self + 0x868u);
    if (handleB == nullptr || readU32(handleB + 0x0cu) != seqB ||
        ((readU32(handleB + 0x00u) >> 4u) & 1u) != 0u) {
        callVoid(0x0359bb54u, self, guestPtr(0x10001258u), self + 0x864u);
        u8* effectObj = readPtr(self + 0x878u);
        if (effectObj != nullptr) {
            botw::GuestLocal<std::array<u8, 12u>> posBuf;
            copyActorPos(posBuf.ptr()->data(), self);
            callVoid(0x03be18b8u, effectObj, posBuf.ptr()->data());
            callVoid(0x02002ca4u, self, self + 0x864u, effectObj);
        }
    }

    callVoid(readU32(readPtr(self + 0xe8u) + 0x534u), self);
}

void resolveTrackedIndex_02101f7c(u8* self, u32 enable) {
    u8* outSlot = readPtr(self + 0x4cu);
    if (outSlot == nullptr) {
        return;
    }

    if (enable != 0u && callU32(0x0378da88u, self + 0x6cu) != 0u) {
        botw::GuestLocal<std::array<u8, 12u>> refBuf;
        u8* refOut = refBuf.ptr()->data();
        writeU8(refOut + 0x00u, 0u);
        writeU32(refOut + 0x04u, 0u);
        writeU8(refOut + 0x08u, 0u);

        if (readS32(self + 0x70u) == -1) {
            callVoid(0x031f9dc0u, refOut, nullptr);
            callVoid(0x031f9d70u, refOut, 2u);
        } else {
            if (resolveActorRef(refOut, self + 0x6cu, 0x100213f4u) != 0u) {
                writeU32(readPtr(self + 0x4cu), callU32(0x030e08e8u, refOut));
                callVoid(0x031f9d70u, refOut, 2u);
                return;
            }
            callVoid(0x031f9d70u, refOut, 2u);
        }
        outSlot = readPtr(self + 0x4cu);
    }

    writeU32(outSlot, 0xffffffffu);
}

u32 getTargetOrSelfPos_028ad468(u8* self, u8* outPos) {
    if (callU32(0x0378da88u, self + 0x54u) == 0u) {
        copyActorPos(outPos, readPtr(self + 0x00u));
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 12u>> refBuf;
    u8* refOut = refBuf.ptr()->data();
    writeU8(refOut + 0x00u, 0u);
    writeU32(refOut + 0x04u, 0u);
    writeU8(refOut + 0x08u, 0u);

    if (readS32(self + 0x58u) == -1) {
        callVoid(0x031f9dc0u, refOut, nullptr);
    } else {
        resolveActorRef(refOut, self + 0x54u, 0x101550acu);
    }

    const u8* mtx = callPtr(0x030e3a9cu, refOut);
    writeU32(outPos + 0x00u, readU32(mtx + 0x0cu));
    writeU32(outPos + 0x04u, readU32(mtx + 0x1cu));
    writeU32(outPos + 0x08u, readU32(mtx + 0x2cu));
    callVoid(0x031f9d70u, refOut, 2u);
    return 1u;
}

u32 checkActorTargetState_02754b38(u8* self) {
    if (callU32(0x0294e454u, readPtr(self + 0x00u)) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12u>> refBuf;
    u8* refOut = refBuf.ptr()->data();
    writeU8(refOut + 0x00u, 0u);
    writeU32(refOut + 0x04u, 0u);
    writeU8(refOut + 0x08u, 0u);

    const u8* linkSlot = callPtr(0x0294bf4cu, readPtr(self + 0x00u));
    if (readS32(linkSlot + 0x04u) == -1) {
        callVoid(0x031f9dc0u, refOut, nullptr);
    } else {
        resolveActorRef(refOut, linkSlot, 0x1012471cu);
    }

    const u32 res = callU32(0x02d3ec34u, refOut);
    callVoid(0x031f9d70u, refOut, 2u);
    return res;
}

void sendActionSignalAndReset_02a240a0(u8* self) {
    botw::GuestLocal<std::array<u8, 16u>> localBuf;
    u8* refOut = localBuf.ptr()->data() + 0x00u;
    u8* msgBuf = localBuf.ptr()->data() + 0x0cu;

    writeU8(refOut + 0x00u, 0u);
    writeU32(refOut + 0x04u, 0u);
    writeU8(refOut + 0x08u, 0u);

    if (readS32(self + 0xf0u) == -1) {
        callVoid(0x031f9dc0u, refOut, nullptr);
        callVoid(0x031f9d70u, refOut, 2u);
        return;
    }

    if (resolveActorRef(refOut, self + 0xecu, 0x10187a54u) != 0u) {
        writeU32(msgBuf, 0x080000b7u);
        const u32 handle = callU32(0x030e0414u, refOut);
        callVoid(0x03626870u, self + 0x58u, handle, msgBuf, 0u, 1u);
        callVoid(0x0378da14u, self + 0xecu);
    }
    callVoid(0x031f9d70u, refOut, 2u);
}

bool checkTargetDistOrFlag_025e4700(u8* self) {
    u8* actor = readPtr(self + 0x00u);
    const u8* rttiSlot = getRttiSlot(0x104867bcu, 0x104867b8u, 0x100f0f90u);
    if (actor == nullptr ||
        callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) == 0u) {
        actor = nullptr;
    }

    if (callU32(0x0294f4f4u, readPtr(self + 0x00u)) == 0u) {
        if (actor == nullptr || ((readU32(actor + 0xa0cu) >> 23u) & 1u) == 0u) {
            botw::GuestLocal<std::array<u8, 12u>> posBuf;
            copyActorPos(posBuf.ptr()->data(), readPtr(self + 0x00u));
            const f32 dist = callF32(0x03c6fd44u, posBuf.ptr()->data(), readPtr(self + 0x28u));
            return readF32(readPtr(self + 0x24u)) < dist;
        }
        return false;
    }

    return callU32(0x030ea2f4u, self) == 0u &&
           callU32(0x02b64ed8u, readPtr(self + 0x00u), readGuestF32(0x100f0fa4u)) == 0u;
}

} // namespace uking

BOTW_EXPORT(0x025b08c0, &uking::updateActionMode_025b08c0);
BOTW_EXPORT(0x02016128, &uking::constructObj_02016128);
BOTW_EXPORT(0x026e40c8, &uking::calcDecimalSlot_026e40c8);
BOTW_EXPORT(0x02a07750, &uking::constructObj_02a07750);
BOTW_EXPORT(0x020237ec, &uking::constructObj_020237ec);
BOTW_EXPORT(0x02144c90, &uking::constructChuchuPreAttack_02144c90);
BOTW_EXPORT(0x022b5610, &uking::constructObj_022b5610);
BOTW_EXPORT(0x02a38af0, &uking::constructObj_02a38af0);
BOTW_EXPORT(0x024a03fc, &uking::collectActorFlags_024a03fc);
BOTW_EXPORT(0x022b549c, &uking::constructObj_022b549c);
BOTW_EXPORT(0x02ae74e0, &uking::getTargetAnimNameA_02ae74e0);
BOTW_EXPORT(0x02ae7630, &uking::getTargetAnimNameB_02ae7630);
BOTW_EXPORT(0x029f4d10, &uking::constructObj_029f4d10);
BOTW_EXPORT(0x02500ddc, &uking::updateReactionFlags_02500ddc);
BOTW_EXPORT(0x02991e34, &uking::updateTargetElevation_02991e34);
BOTW_EXPORT(0x02712ee8, &uking::handleMsg_02712ee8);
BOTW_EXPORT(0x023f0bec, &uking::calcFlightPitch_023f0bec);
BOTW_EXPORT(0x02075120, &uking::registerLinkEntry_02075120);
BOTW_EXPORT(0x0256fc08, &uking::activateSubSlots_0256fc08);
BOTW_EXPORT(0x0274b118, &uking::updateTimerAndTarget_0274b118);
BOTW_EXPORT(0x02002d24, &uking::updateDualAttachedActors_02002d24);
BOTW_EXPORT(0x02101f7c, &uking::resolveTrackedIndex_02101f7c);
BOTW_EXPORT(0x028ad468, &uking::getTargetOrSelfPos_028ad468);
BOTW_EXPORT(0x02754b38, &uking::checkActorTargetState_02754b38);
BOTW_EXPORT(0x02a240a0, &uking::sendActionSignalAndReset_02a240a0);
BOTW_EXPORT(0x025e4700, &uking::checkTargetDistOrFlag_025e4700);
