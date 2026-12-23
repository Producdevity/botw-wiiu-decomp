#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtable = 0x10263910u;
[[maybe_unused]] constexpr u32 kOSGetCoreIdAddr = 0x04005070u;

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
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(p));
}

[[maybe_unused]] inline void writeU16(u8* p, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(p) = val;
}
[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(p) = val;
}
[[maybe_unused]] inline void writeS32(u8* p, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(p) = val;
}
[[maybe_unused]] inline void writeF32(u8* p, f32 val) {
    *reinterpret_cast<botw::be<f32>*>(p) = val;
}
[[maybe_unused]] inline void writePtr(u8* p, u8* val) {
    *reinterpret_cast<botw::gptr<u8>*>(p) = val;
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

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr, cstrAddr);
    writeU32(ptr + 4u, kSafeStringVtable);
}

[[maybe_unused]] inline void copyVec3(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
}

[[maybe_unused]] inline void copyActorPos(u8* dst, const u8* actor) {
    writeU32(dst + 0x00u, readU32(actor + 0x204u));
    writeU32(dst + 0x04u, readU32(actor + 0x214u));
    writeU32(dst + 0x08u, readU32(actor + 0x224u));
}

[[maybe_unused]] inline f32 ppcS32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline s32 ppcFctiwz(f32 val) {
    if (std::isnan(val) || val <= -2147483648.0f) {
        return std::numeric_limits<s32>::min();
    }
    if (val >= 2147483648.0f) {
        return std::numeric_limits<s32>::max();
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline f32 clampRangeF32(f32 val, f32 minVal, f32 maxVal) {
    if (val < minVal) {
        return minVal;
    }
    if (maxVal < val) {
        return maxVal;
    }
    return val;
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

[[maybe_unused]] inline void releaseTrackedHandle(u8* handleSlot, u32 tagAddr, bool withSentinel) {
    u8* handle = readPtr(handleSlot);
    if (handle != nullptr && readU32(handle + 0x0cu) == readU32(handleSlot + 0x04u)) {
        u8* owner = readPtr(handle + 0x10u);
        callVoid(0x03b9f470u, owner, guestPtr(tagAddr), readU32(readPtr(handle + 0x14u)));
        u8* cur = readPtr(handleSlot);
        callVoid(0x03ba12a8u, owner, cur, guestPtr(tagAddr), readU32(readPtr(cur + 0x14u)));
        if (withSentinel) {
            callVoid(0x03b95ad8u, readPtr(handleSlot), 0xffffffffu);
        } else {
            callVoid(0x03b95524u, readPtr(handleSlot));
        }
    }
}

[[maybe_unused]] inline void resetHandleSlotRange(u8* slotBase) {
    writeU32(slotBase + 0x14u, 0u);
    writeU32(slotBase + 0x18u, 0u);
    writeU32(slotBase + 0x10u, 0xffffffffu);
    writeU32(slotBase + 0x0cu, 0xffffffffu);
    callVoid(0x0378da14u, slotBase);
}

[[maybe_unused]] inline f32 readIndexedMgrParam(const u8* self, u32 fieldOffset) {
    u8* mgr = readPtr(readPtr(readPtr(self + 0x28u) + 0x39cu) + 0x78u);
    u8* arr = readPtr(mgr + 0x244u);
    if (readU32(mgr + 0x240u) > 0x4eu) {
        arr += 0x4eu * 4u;
    }
    return readF32(readPtr(arr) + fieldOffset);
}

} // namespace

namespace uking {

u8 checkSystemFlagsAndStateBit_029e5ebc(const u8* self) {
    u8* mgr = readGuestPtr(0x1046d5b0u);
    if (mgr != nullptr) {
        static constexpr std::array<u32, 7> kFlagKeys = {
            0x10184a24u, 0x10184a38u, 0x10184a4cu, 0x10184a60u,
            0x10184a74u, 0x10184a88u, 0x10184a9cu,
        };
        botw::GuestLocal<std::array<u8, 12u>> workBuf;
        u8* flagOut = workBuf.ptr()->data() + 0x00u;
        u8* keyStr = workBuf.ptr()->data() + 0x04u;
        *flagOut = 0u;
        for (const u32 keyAddr : kFlagKeys) {
            writeSafeString(keyStr, keyAddr);
            callVoid(0x0320fa14u, readPtr(readPtr(mgr + 0x710u)), flagOut, keyStr,
                     readU8(mgr + 0x714u), 1u);
            if (*flagOut != 0u) {
                return 0u;
            }
        }
    }
    return (readU8(self + 0xc8u) >> 6u) & 1u;
}

void releaseFourHandles_02700138(u8* self) {
    releaseTrackedHandle(self + 0xbcu, 0x1011a350u, false);
    releaseTrackedHandle(self + 0xccu, 0x1011a350u, false);
    releaseTrackedHandle(self + 0xc4u, 0x1011a368u, true);
    releaseTrackedHandle(self + 0xd4u, 0x1011a368u, true);
}

u32 triggerAudioSlot_024155ec(s32 slot) {
    u8* mgrA = readGuestPtr(0x10469978u);
    u8* mgrB = readGuestPtr(0x10463708u);
    if (slot == 2 || slot >= 7 || mgrA == nullptr) {
        return 0u;
    }

    if (slot < 4) {
        u8* sub = callPtr(0x02d497c4u, readGuestPtr(0x10463f38u));
        if (sub == nullptr) {
            return 0u;
        }
        callVoid(0x02eb5db0u, mgrA, slot);
        botw::GuestLocal<std::array<u8, 8u>> zeroBuf;
        writeU32(zeroBuf.ptr()->data() + 0x00u, 0u);
        writeU32(zeroBuf.ptr()->data() + 0x04u, 0u);
        const u32 slotVal = callU32(0x02eb68e4u, mgrA, slot);
        callVoid(0x02d35b58u, sub, slotVal, 0x1eu, 0xffffffffu, zeroBuf.ptr()->data());
        return 1u;
    }

    if (mgrB == nullptr) {
        return 0u;
    }
    callVoid(0x02eb5db0u, mgrA, slot);
    u32 code = 3u;
    if (slot == 5) {
        code = 4u;
    } else if (slot == 6) {
        code = 5u;
    }
    botw::GuestLocal<std::array<u8, 8u>> strBuf;
    writeSafeString(strBuf.ptr()->data(), 0x100ae3f8u);
    callVoid(0x02a164c4u, mgrB, code, strBuf.ptr()->data());
    return 1u;
}

void stepClampValue_028464f8(u8* self) {
    f32 cur = readF32(self + 0x3cu);
    const f32 curRounded = ppcS32BiasToF32(static_cast<u32>(ppcFctiwz(cur)), 0x101442c8u);
    const f32 minVal = readGuestF32(0x101442c0u);
    if (!(minVal < std::fabs(cur - curRounded))) {
        f32 next = readF32(self + 0x40u);
        cur = next;
        writeF32(self + 0x3cu, cur);
        const s8 dir = static_cast<s8>(readU8(self + 0x44u));
        const f32 step = readGuestF32(0x101442c4u);
        if (dir == 0) {
            next += step;
            writeF32(self + 0x40u, next);
        } else if (dir == 1) {
            next -= step;
            writeF32(self + 0x40u, next);
        }
        const f32 maxVal = ppcS32BiasToF32(readU32(self + 0x38u) - 1u, 0x101442c8u);
        writeF32(self + 0x3cu, clampRangeF32(cur, minVal, maxVal));
        writeF32(self + 0x40u, clampRangeF32(next, minVal, maxVal));
    }
    callVoid(0x028463b8u, self);
}

void updateSubComponents_02a2a75c(u8* self) {
    callVoid(0x02a059dcu, self + 0x14u);
    callVoid(0x02a182ccu, self + 0x674u);
    callVoid(0x02a067bcu, self + 0x338u);
    callVoid(0x02a27fe8u, self + 0x988u);
    callVoid(0x02a2617cu, self + 0x3d0u);
    callVoid(0x02a26d94u, self + 0x4bcu);
    callVoid(0x02a27628u, self + 0x5c0u);
    callVoid(0x02a28d14u, self + 0x99cu);
    callVoid(0x02a14624u, self + 0xaecu);
    callVoid(0x02a29338u, self + 0xda0u);
    callVoid(0x02a2a728u, self);

    if (readU8(self + 0xd91u) != 0u && readS32(self + 0x980u) <= 0) {
        *(self + 0xd92u) = 1u;
    }
    *(self + 0xd91u) = 0u;

    u8* mgr = callPtr(0x03662994u);
    if (mgr != nullptr) {
        if (callU32(0x0366b708u, mgr) != 0u) {
            *(self + 0xd90u) |= 1u;
        } else {
            *(self + 0xd90u) &= 0xfeu;
        }
        if (callU32(0x0366b778u, mgr) != 0u) {
            *(self + 0xd90u) |= 2u;
        } else {
            *(self + 0xd90u) &= 0xfdu;
        }
    }

    *(self + 0xd98u) = 0u;
    const f32 dist = callF32(0x02a21974u, self + 0x888u, 0u);
    *(self + 0xd98u) = (dist < readF32(self + 0xd94u)) ? 1u : 0u;
}

u8* constructObj_02479430(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x924u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x020027a4u, self, arg);
    writeU32(self + 0xe8u, 0x100bffa4u);
    writeU32(self + 0xf0u, 0x100bff74u);
    writeU32(self + 0x00u, 0x100bff64u);
    writeU32(self + 0xecu, 0x100bff8cu);

    u8* subA = self + 0x884u;
    callVoid(0x030bb49cu, subA);
    copyVec3(subA + 0x3cu, guestPtr(0x10549df4u));

    writeU32(self + 0x8ccu, 0u);
    writeU32(self + 0x8d0u, 0u);
    writeU32(self + 0x8d4u, 0u);
    writeU32(self + 0x8d8u, 0u);
    callVoid(0x0333b888u, self + 0x8dcu);
    writeU32(self + 0x8e8u, readGuestU32(0x100bff20u));
    writeU32(self + 0x8ecu, readGuestU32(0x100bff24u));
    writeU32(self + 0x8f0u, 0xffffffffu);
    writeU32(self + 0x900u, 0u);
    *(self + 0x904u) = 0u;
    writeU32(self + 0x914u, 0xffffffffu);
    callVoid(0x0378dca0u, self + 0x918u);
    return self;
}

u8* constructObj_02036adc(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xefcu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x02017870u, self, arg);
    writeU32(self + 0xe8u, 0x10007324u);
    writeU32(self + 0x00u, 0x100078ccu);
    writeU32(self + 0xf0u, 0x100078dcu);
    writeU32(self + 0xecu, 0x100078f4u);
    callVoid(0x02036a74u, self + 0xe8cu, self);

    u8* sub = self + 0xec0u;
    writeU32(sub + 0x0cu, 0u);
    writeU32(sub + 0x04u, 0u);
    writeU32(sub + 0x08u, 0u);
    writeU32(sub + 0x00u, 0u);
    writeU32(sub + 0x10u, 0x1000790cu);
    callVoid(0x0333b888u, sub + 0x14u);
    *(sub + 0x20u) = 0u;

    writeU32(self + 0xee8u, 0u);
    *(self + 0xeecu) = 0u;
    writeU32(self + 0xee4u, 0u);

    u8* tail = self + 0xef0u;
    writeU32(tail + 0x04u, 0u);
    writePtr(tail + 0x00u, self);
    writeU32(tail + 0x08u, 0x10007274u);
    return self;
}

void updateDistanceFlag_0201da00(u8* self) {
    if (((readU32(self + 0xa0cu) >> 17u) & 1u) != 0u) {
        writeU16(self + 0xa0au, readU16(self + 0xa0au) | 0x10u);
        return;
    }

    botw::GuestLocal<std::array<u8, 12u>> posBuf;
    callVoid(0x03191eb0u, posBuf.ptr()->data());
    f32 maxDist = readGuestF32(0x10004288u);
    u8* g = readGuestPtr(0x1046d6d8u);
    if (g != nullptr && readPtr(g + 0x14u) != nullptr) {
        maxDist = readF32(readPtr(g + 0x14u) + 0x2cu);
    }

    const f32 dz = readF32(posBuf.ptr()->data() + 0x08u) - readF32(self + 0x224u);
    const f32 dx = readF32(posBuf.ptr()->data() + 0x00u) - readF32(self + 0x204u);
    const f32 lenSq = std::fma(dx, dx, dz * dz);

    const f32 threshold = readGuestF32(0x100040f4u);
    f32 invLen = threshold;
    if (threshold < lenSq) {
        const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(lenSq)));
        const f32 estSq = est * est;
        const f32 halfEst = est * readGuestF32(0x10004100u);
        const f32 corr = -std::fma(estSq, lenSq, -readGuestF32(0x10004110u));
        invLen = corr * halfEst;
    }
    const f32 dist = invLen * lenSq;

    if (((readU16(self + 0xa0au) >> 4u) & 1u) != 0u) {
        if (maxDist + readGuestF32(0x1000428cu) < dist) {
            writeU16(self + 0xa0au, readU16(self + 0xa0au) & static_cast<u16>(~0x10u));
        }
        return;
    }

    if (!(maxDist < dist)) {
        writeU16(self + 0xa0au, readU16(self + 0xa0au) | 0x10u);
    }
}

void releasePairHandles_0226ee8c(u8* self) {
    releaseTrackedHandle(self + 0x48u, 0x100684bcu, false);
    releaseTrackedHandle(self + 0x50u, 0x100684d4u, true);
}

u8* constructObj_0202eac4(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x888u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03379e1cu, self, arg);
    writeU32(self + 0xe8u, 0x10005e80u);
    writeU32(self + 0x00u, 0x10005e40u);
    writeU32(self + 0xf0u, 0x10005e50u);
    writeU32(self + 0xecu, 0x10005e68u);
    callVoid(0x02ae51ccu, self + 0x68cu, self);
    callVoid(0x02c1285cu, self + 0x828u, self);
    writeU32(self + 0x868u, 1u);
    callVoid(0x0378dca0u, self + 0x86cu);

    u8* tail = self + 0x878u;
    writePtr(tail + 0x00u, self + 0x3d4u);
    writeU32(tail + 0x04u, 0x0800002au);
    *(tail + 0x08u) = 0u;
    writeU32(tail + 0x0cu, 0x10005df8u);
    return self;
}

bool evaluateBoundsRange_0216c790(u8* /*unused*/, u8* outBound, u8* outHighFlag, u8* outLowFlag,
                                  const u8* ctx) {
    const f32 initVal = readGuestF32(0x10034570u);
    botw::GuestLocal<std::array<u8, 8u>> valsBuf;
    u8* minBuf = valsBuf.ptr()->data() + 0x00u;
    u8* maxBuf = valsBuf.ptr()->data() + 0x04u;

    writeF32(minBuf, initVal);
    writeF32(maxBuf, initVal);
    writeF32(outBound, initVal);
    *outHighFlag = 0u;
    *outLowFlag = 0u;

    bool valid = callU32(0x02b636b4u, minBuf, ctx) != 0u;
    if (callU32(0x02b639bcu, maxBuf, ctx) == 0u) {
        return false;
    }
    if (!valid) {
        return false;
    }

    const f32 minVal = readF32(minBuf);
    const f32 maxVal = readF32(maxBuf);
    const f32 bound = (maxVal - minVal >= 0.0f) ? maxVal : minVal;
    const bool maxGtMin = maxVal > minVal;
    writeF32(outBound, bound);

    const f32 delta = readF32(ctx + 0x04u) - bound;
    const f32 upperBound = readGuestF32(0x10034578u);
    if (maxGtMin) {
        const f32 lowerBound = readGuestF32(0x1003457cu);
        *outHighFlag = (lowerBound < delta && delta < upperBound) ? 1u : 0u;
    } else {
        const f32 lowerBound = readGuestF32(0x100344ecu);
        *outLowFlag = (lowerBound < delta && delta < upperBound) ? 1u : 0u;
    }
    return true;
}

u8* constructObj_028153c8(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x6cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x037b7cf0u, self, arg);
    writeU32(self + 0x0cu, 0x1013d4b8u);
    for (u32 off = 0x20u; off < 0x48u; off += 4u) {
        writeU32(self + off, 0u);
    }
    callVoid(0x0378dca0u, self + 0x48u);
    writeSafeString(self + 0x54u, 0x10263a00u);
    *(self + 0x5cu) = 1u;
    copyVec3(self + 0x60u, guestPtr(0x10549dd0u));
    return self;
}

u32 findSlotFlag_024b8510(u8* self, u32 key, u8* outIsSpecial, u8* outIndex) {
    botw::GuestLocal<std::array<u8, 4u>> keyBuf;
    writeU32(keyBuf.ptr()->data(), key);
    const u32 idx = callU32(0x024b844cu, self, keyBuf.ptr()->data());
    if (idx == 0xffffffffu) {
        return 0u;
    }

    if (outIsSpecial != nullptr) {
        if (outIndex != nullptr) {
            writeU32(outIndex, idx);
        }
        if (idx < readU32(self + 0xfb0u)) {
            u8* entry = readPtr(self + 0xfb4u) + idx * 0x24u;
            if (entry != nullptr) {
                const u32 kind = readU32(entry + 0x1cu);
                *outIsSpecial = (kind == 2u || kind == 4u || kind == 7u) ? 1u : 0u;
            }
        }
    }
    return 1u;
}

void cleanupSubResources_0252d99c(u8* self) {
    releaseTrackedHandle(self + 0x34u, 0x100d6f2cu, true);

    u8* mgr = callPtr(0x0252bf5cu);
    if (mgr != nullptr) {
        u8* arg = readPtr(self + 0x30u);
        if (arg == nullptr) {
            arg = readPtr(self + 0x2cu);
        }
        if (arg != nullptr) {
            callVoid(0x0355967cu, mgr, arg);
        }
    }

    for (const u32 off : {0x20u, 0x24u, 0x28u}) {
        u8* ptr = readPtr(self + off);
        if (ptr != nullptr) {
            callVoid(0x03485f68u, ptr);
        }
    }
}

u8* constructObj_026d6500(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x4cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x037b7cf0u, self, arg);
    writeU32(self + 0x0cu, 0x10114708u);
    for (u32 off = 0x20u; off < 0x34u; off += 4u) {
        writeU32(self + off, 0u);
    }

    u8* sub = self + 0x34u;
    for (u32 off = 0x00u; off < 0x10u; off += 4u) {
        writeU32(sub + off, 0u);
    }
    writeU32(sub + 0x10u, 0x101b1d44u);
    *(sub + 0x15u) = 1u;
    *(sub + 0x14u) = 1u;
    return self;
}

u8* constructObj_0241b50c(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x7cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x0241bc08u, self, arg);
    writeU32(self + 0x0cu, 0x100af4b4u);
    writeSafeString(self + 0x5cu, 0x10263a00u);

    u8* sub = self + 0x64u;
    for (u32 off = 0x00u; off < 0x10u; off += 4u) {
        writeU32(sub + off, 0u);
    }
    writeU32(sub + 0x10u, 0x101b21bcu);
    *(sub + 0x14u) = 0u;
    return self;
}

u32 evaluatePriority_0247f3cc(u8* self) {
    u8 level = readU8(self + 0x0fu);
    if (level == 0u) {
        level = readU8(self + 0x0du);
    }
    const u8 mode = readU8(self + 0x0eu);
    if (level > 1u && callU32(0x033981d0u, readPtr(self + 0x04u)) != 0u) {
        return 3u;
    }
    if (mode == 4u || mode == 5u) {
        return 3u;
    }
    if (mode == 3u) {
        u8* target = readPtr(self + 0x04u);
        if (callU32(0x033981d0u, target) != 0u && callU32(0x033983e0u, target) == 0u) {
            return 3u;
        }
    }
    return callU32(0x033088a4u, self);
}

u8* constructObj_0254da84(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x4cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x037b7cf0u, self, arg);
    writeU32(self + 0x0cu, 0x100dca1cu);
    for (u32 off = 0x20u; off < 0x30u; off += 4u) {
        writeU32(self + off, 0u);
    }

    u8* sub = self + 0x30u;
    for (u32 off = 0x00u; off < 0x10u; off += 4u) {
        writeU32(sub + off, 0u);
    }
    writeU32(sub + 0x10u, 0x101b21bcu);
    *(sub + 0x14u) = 0u;
    *(self + 0x48u) = 0u;
    return self;
}

void updateTimedState_024e3c64(u8* self) {
    if (callU32(0x0307cf5cu) != 0u) {
        return;
    }

    if (readF32(self + 0x2cu) < readF32(readPtr(self + 0x24u))) {
        const u32 coreId = callU32(kOSGetCoreIdAddr);
        const u32 idx = readGuestU32(0x1054aba0u + coreId * 4u);
        u8* slot = readGuestPtr(0x1047c258u) + 0xd8u + (idx < 3u ? idx * 4u : 0u);
        const f32 rate = readF32(readPtr(slot));
        const f32 step = readGuestF32(0x100cc584u);
        writeF32(self + 0x2cu, std::fma(rate, step, readF32(self + 0x2cu)));
    } else {
        *(self + 0x28u) = 0u;
        writeU32(self + 0x2cu, readGuestU32(0x100cc4f8u));
        if (callU32(0x031ca674u, readGuestPtr(0x1046d3acu)) == 0u) {
            callVoid(0x024e3410u, self);
        }
    }

    botw::GuestLocal<std::array<u8, 16u>> localBuf;
    u8* strBuf = localBuf.ptr()->data() + 0x00u;
    u8* pairBuf = localBuf.ptr()->data() + 0x08u;
    writeSafeString(strBuf, 0x100cc588u);

    if (callU32(0x037b82e8u, self, strBuf) == 0u) {
        if (readU8(self + 0x28u) != 0u) {
            writeU32(pairBuf + 0x00u, readGuestU32(0x100cc224u));
            writeU32(pairBuf + 0x04u, readGuestU32(0x100cc228u));
            if (callU32(0x03712d8cu, readPtr(readPtr(self) + 0x394u), 0u, 0u, pairBuf) != 0u) {
                callVoid(0x037b8284u, self, guestPtr(0x100cc588u), 0u);
            }
        }
    } else if (readU8(self + 0x28u) == 0u) {
        writeU32(pairBuf + 0x00u, readGuestU32(0x100cc21cu));
        writeU32(pairBuf + 0x04u, readGuestU32(0x100cc220u));
        if (callU32(0x03712d8cu, readPtr(readPtr(self) + 0x394u), 0u, 0u, pairBuf) != 0u) {
            if (readU8(self + 0x29u) == 0u) {
                callVoid(0x037b8284u, self, guestPtr(0x100cc590u), 0u);
            } else {
                *(self + 0x29u) = 0u;
            }
        }
    }
}

void checkGridBoundary_026fe390(u8* self) {
    if (readU32(self + 0x10cu) == 0u) {
        return;
    }
    u8* mgr = readGuestPtr(0x10463f38u);
    if (mgr == nullptr || callU32(0x02d497c4u, mgr) == 0u) {
        return;
    }

    u8* actor = readPtr(self);
    s32 gridX = (ppcFctiwz(readF32(actor + 0x204u)) + 5000) / 1000;
    if (gridX < 0) {
        gridX = 0;
    } else if (gridX > 9) {
        gridX = 9;
    }

    s32 gridZ = (ppcFctiwz(readF32(actor + 0x224u)) + 4000) / 1000;
    if (gridZ < 0) {
        gridZ = 0;
    } else if (gridZ > 7) {
        gridZ = 7;
    }

    const f32 dx =
        std::fabs(ppcS32BiasToF32(readU32(self + 0x134u) - static_cast<u32>(gridX), 0x1011a400u));
    const f32 dz =
        std::fabs(ppcS32BiasToF32(readU32(self + 0x138u) - static_cast<u32>(gridZ), 0x1011a400u));
    const f32 limit = readGuestF32(0x1011a524u);
    if (!(dx < limit) || !(dz < limit)) {
        writeU32(self + 0x10cu, 0u);
    }
}

u32 mapFlagBitToIndex_0247ca9c(u8* /*unused*/, u32 flags) {
    struct FlagEntry {
        u32 mask;
        u32 index;
    };
    static constexpr std::array<FlagEntry, 10> kEntries = {{
        {0x00001u, 0u},
        {0x00002u, 1u},
        {0x00004u, 2u},
        {0x00008u, 3u},
        {0x02000u, 5u},
        {0x00010u, 4u},
        {0x00400u, 14u},
        {0x01000u, 16u},
        {0x08000u, 7u},
        {0x10000u, 17u},
    }};
    for (const auto& entry : kEntries) {
        if (callU32(0x02c17e84u, flags, entry.mask) != 0u) {
            return entry.index;
        }
    }
    return 0xffffffffu;
}

u8* createActorAttachment_02af2e7c(u8* actor, u8* heap) {
    botw::GuestLocal<std::array<u8, 16u>> localBuf;
    u8* nameRef = localBuf.ptr()->data() + 0x00u;
    u8* keyStr = localBuf.ptr()->data() + 0x08u;

    writeSafeString(nameRef, 0x10263a00u);
    writeSafeString(keyStr, 0x101a8dd4u);
    const u32 ok = callU32(0x02af23a8u, nameRef, actor, keyStr);
    if ((ok == 0u || readU8(readPtr(nameRef)) == readGuestU8(0x10263a00u)) &&
        callU32(0x03743a58u, readPtr(actor + 0x39cu), 0x11u) != 0u) {
        return nullptr;
    }

    if (readGuestU8(0x10463ed1u) != 0u && callU32(0x0339695cu, actor) != 0u) {
        return nullptr;
    }

    u8* obj = callPtr(0x0308e5a0u, 0x54cu, heap, 4u);
    if (obj == nullptr) {
        return nullptr;
    }

    writeU32(obj + 0x00u, 0u);
    writeU32(obj + 0x04u, 0x101a8dfcu);
    writeU16(obj + 0x08u, 0u);
    writeU16(obj + 0x0au, 0u);
    callVoid(0x04211384u, obj + 0x0cu, 0x540u);
    callVoid(0x0420cbd8u, obj + 0x0cu, 7u, 0xc0u, 0x02af379cu);
    callVoid(0x02af2b48u, obj, actor, nameRef);
    return obj;
}

void destroyActorDerived_024b55c8(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x00u, 0x100c546cu);
    writeU32(self + 0xecu, 0x100c5494u);
    writeU32(self + 0xf0u, 0x100c547cu);
    callVoid(0x0378da14u, self + 0xafcu);
    callVoid(0x0378da14u, self + 0xabcu);
    resetHandleSlotRange(self + 0xa94u);
    resetHandleSlotRange(self + 0xa70u);
    resetHandleSlotRange(self + 0xa4cu);
    resetHandleSlotRange(self + 0xa28u);
    writeU32(self + 0x9c0u, 0x101c039cu);
    callVoid(0x0249c698u, self + 0x960u, 2u);
    callVoid(0x030bb614u, self + 0x8e8u, 2u);
    callVoid(0x030bb614u, self + 0x8a4u, 2u);
    callVoid(0x030bb614u, self + 0x838u, 2u);
    callVoid(0x030bb614u, self + 0x7f0u, 2u);
    callVoid(0x030bb614u, self + 0x7acu, 2u);
    callVoid(0x0378da14u, self + 0x788u);
    callVoid(0x030bb614u, self + 0x72cu, 2u);
    callVoid(0x033b015cu, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u32 checkFlagsActive_02a405d0() {
    u8* mgr = readGuestPtr(0x1046d3acu);
    if (mgr == nullptr) {
        return 0u;
    }
    if (callU32(0x031cb284u, mgr) != 0u) {
        return 1u;
    }
    if (callU32(0x031ca674u, mgr) == 0u) {
        return 0u;
    }

    static constexpr std::array<u32, 5> kFlagKeys = {
        0x10189534u, 0x10189540u, 0x1018954cu, 0x10189558u, 0x10189564u,
    };
    botw::GuestLocal<std::array<u8, 16u>> strPair;
    u8* keyStr = strPair.ptr()->data() + 0x00u;
    u8* subStr = strPair.ptr()->data() + 0x08u;
    for (const u32 keyAddr : kFlagKeys) {
        writeSafeString(keyStr, keyAddr);
        writeSafeString(subStr, 0x10189530u);
        if (callU32(0x031cb6fcu, mgr, keyStr, subStr) != 0u) {
            return 0u;
        }
    }
    return 1u;
}

void updateActiveReaction_020a8f10(u8* self) {
    const u32 kind = readU32(self + 0xc34u);
    if (kind == 0u) {
        return;
    }

    u8* handleSlot = self + 0xc38u;
    u8* handle = readPtr(handleSlot);
    if (handle != nullptr) {
        if (readU32(handle + 0x0cu) == readU32(self + 0xc3cu) &&
            readGuestF32(0x1001305cu + kind * 4u) < readF32(self + 0xc40u)) {
            writeU32(self + 0xc34u, 0u);
            return;
        }
        releaseTrackedHandle(handleSlot, 0x100131a8u, true);
    }

    botw::GuestLocal<std::array<u8, 16u>> reqBuf;
    for (u32 off = 0u; off < 16u; off += 4u) {
        writeU32(reqBuf.ptr()->data() + off, 0u);
    }
    callVoid(0x0383e968u, self, readGuestPtr(0x10462ef0u + kind * 4u), 2u, reqBuf.ptr()->data());
    if (callU32(0x0383f578u, reqBuf.ptr()->data(), 1u) != 0u) {
        writeU32(self + 0xc38u, readU32(reqBuf.ptr()->data() + 0x08u));
        writeU32(self + 0xc3cu, readU32(reqBuf.ptr()->data() + 0x0cu));
        writeU32(self + 0xc40u, readGuestU32(0x1001305cu + kind * 4u));
    }

    const u32 curKind = readU32(self + 0xc34u);
    if (curKind == 1u) {
        const f32 val = callF32(0x02095828u, self + 0x7fcu);
        if (readGuestF32(0x10013490u) < val) {
            callVoid(0x0209623cu, self + 0x7fcu);
            writeU32(self + 0xc34u, 0u);
            return;
        }
    } else if (curKind == 4u) {
        writeU32(self + 0xc34u, 0u);
        return;
    }

    callVoid(0x0209fafcu, readGuestF32(0x10013074u + curKind * 4u), self);
    writeU32(self + 0xc34u, 0u);
}

void syncActorEffectHandle_0215f3c4(u8* self) {
    u8* g = readGuestPtr(0x10463748u);
    if (g != nullptr && ((readU32(g + 0xa7cu) >> 3u) & 1u) == 0u) {
        return;
    }

    const u32 keyId = callU32(0x0217608cu, self);
    u8* mgr = readPtr(readGuestPtr(0x1047c390u) + 0x50u);
    u8* entry = callPtr(0x03596a28u, mgr, keyId);
    const u32 primaryAddr = readU8(self + 0x6cu) != 0u ? 0x100317f4u : 0x10031804u;
    constexpr u32 kFallbackAddr = 0x100317e8u;

    if (entry == nullptr) {
        botw::GuestLocal<std::array<u8, 8u>> handleBuf;
        u8* handle = handleBuf.ptr()->data();
        writeU32(handle + 0x00u, 0u);
        writeU32(handle + 0x04u, 0u);
        callVoid(0x0359bb54u, readPtr(self), guestPtr(primaryAddr), handle);
        u8* inner = readPtr(handle);
        if (inner == nullptr || readU32(inner + 0x0cu) != readU32(handle + 0x04u)) {
            callVoid(0x0359bb54u, readPtr(self), guestPtr(kFallbackAddr), handle);
        }
        return;
    }

    botw::GuestLocal<std::array<u8, 16u>> workBuf;
    u8* handle = workBuf.ptr()->data() + 0x00u;
    u8* strBuf = workBuf.ptr()->data() + 0x08u;
    writeU32(handle + 0x00u, 0u);
    writeU32(handle + 0x04u, 0u);
    writeSafeString(strBuf, primaryAddr);
    callVoid(0x03595f64u, entry, strBuf, handle);
    u8* inner = readPtr(handle);
    if (inner == nullptr || readU32(inner + 0x0cu) != readU32(handle + 0x04u)) {
        writeSafeString(strBuf, kFallbackAddr);
        callVoid(0x03595f64u, entry, strBuf, handle);
    }
}

u8* findValidSubTarget_028e8970(u8* self, u8* outSlot) {
    u8* holder = readPtr(readPtr(self) + 0x38cu);
    if (holder == nullptr || readPtr(holder + 0x238u) == nullptr ||
        callU32(0x028e8900u, self) != 0u) {
        return nullptr;
    }

    botw::GuestLocal<std::array<u8, 32u>> handleBuf;
    u8* handle = handleBuf.ptr()->data();
    writeU32(handle + 0x00u, 0xffffffffu);
    writeU32(handle + 0x04u, 0u);
    writeU32(handle + 0x08u, 0u);
    writeU32(handle + 0x0cu, 0u);
    writeU32(handle + 0x10u, 0x101b132cu);
    writePtr(handle + 0x14u, readPtr(self));
    *(handle + 0x18u) = 0u;
    writeU32(handle + 0x1cu, 0u);

    u8* slotObj = readPtr(holder + 0x1c8u);
    if (slotObj != nullptr) {
        u8* found = callPtr(0x03180344u, slotObj, handle);
        if (found != nullptr) {
            if (outSlot != nullptr) {
                writeU32(outSlot, 1u);
            }
            callVoid(0x03180688u, handle, 0u);
            return found;
        }
    }
    callVoid(0x03180688u, handle, 0u);

    u8* res = callPtr(0x028e8764u, self, holder, 0u);
    if (res != nullptr) {
        if (outSlot != nullptr) {
            writeU32(outSlot, 0u);
        }
        return res;
    }

    res = callPtr(0x028e8764u, self, holder, 3u);
    if (res != nullptr) {
        if (outSlot != nullptr) {
            writeU32(outSlot, 3u);
        }
        return res;
    }
    return nullptr;
}

u32 updateSearchTarget_025bde90(u8* self) {
    u8* mgr = callPtr(0x0295aac0u, readPtr(self));
    if (mgr == nullptr) {
        return 0u;
    }

    if (readGuestU32(0x10485d38u) == 0u) {
        writeGuestU32(0x10485d38u, 1u);
        writeGuestU32(0x10486b1cu, 0x7fc00000u);
    }

    botw::GuestLocal<std::array<u8, 12u>> posBuf;
    const u32 nanBits = readGuestU32(0x10486b1cu);
    writeU32(posBuf.ptr()->data() + 0x00u, nanBits);
    writeU32(posBuf.ptr()->data() + 0x04u, nanBits);
    writeU32(posBuf.ptr()->data() + 0x08u, nanBits);

    if (readU32(self + 0x2cu) == 2u && callU32(0x0294e318u, readPtr(self)) != 0u) {
        copyVec3(posBuf.ptr()->data(), callPtr(0x0294e940u, readPtr(self)));
        writeU32(self + 0x2cu, 0u);
    } else {
        writeU32(self + 0x2cu, 2u);
    }

    const u32 ok =
        callU32(0x029588b0u, readF32(readPtr(self + 0x28u)), readF32(readPtr(self + 0x24u)),
                self + 0x40u, readPtr(self), posBuf.ptr()->data());
    if (ok != 0u) {
        if (callU32(0x02b66eecu, readPtr(self), self + 0x40u, 0u, 0xffffffffu) != 0u) {
            return 1u;
        }
        writeU32(self + 0x2cu, readU32(self + 0x2cu) == 0u ? 1u : 3u);
        u8* inner = readPtr(mgr);
        if (inner != nullptr) {
            callVoid(0x034676b4u, inner, self + 0x40u);
            writeU32(mgr + 0x04u, 0u);
        }
    }
    return 0u;
}

void handleMessage_024fc060(u8* self, s32 msgType, u8* msgData) {
    if (msgType != 12 && msgType != 11) {
        callVoid(0x02673c0cu, self, msgType, msgData);
        return;
    }

    static constexpr std::array<u32, 5> kMsgKeys = {
        0x100d0514u, 0x100d04fcu, 0x100d0504u, 0x100d0524u, 0x100d0538u,
    };
    botw::GuestLocal<std::array<u8, 8u>> strBuf;
    bool allZero = true;
    for (const u32 keyAddr : kMsgKeys) {
        writeSafeString(strBuf.ptr()->data(), keyAddr);
        if (callU32(0x037b82e8u, self, strBuf.ptr()->data()) != 0u) {
            allZero = false;
            break;
        }
    }
    if (allZero) {
        callVoid(0x02673020u, self);
    }

    if (msgType == 11) {
        u8* sub = callPtr(0x0294f338u, readPtr(self));
        if (sub != nullptr) {
            callVoid(0x02498cccu, sub, readPtr(msgData), 0x80u);
        }
    }
    callVoid(0x0378dc60u, self + 0x2c0u, readPtr(msgData));
}

bool stepIndexTowardsTarget_029d0d0c(u8* self, u8* outIndex) {
    botw::GuestLocal<std::array<u8, 12u>> posBuf;
    copyActorPos(posBuf.ptr()->data(), readPtr(self));
    u8* mgr = callPtr(0x02b62a40u);
    const f32 dist = callF32(0x03c6fd44u, mgr, posBuf.ptr()->data());
    const f32 denom = readF32(readPtr(self + 0x14u));
    const f32 zeroConst = readGuestF32(0x1017fbf0u);

    const s32 cur = readS32(outIndex);
    const s32 minBound = (cur < 0 || cur > 2) ? 3 : 0;
    if (!(zeroConst < denom)) {
        writeS32(outIndex, minBound);
        return false;
    }

    const f32 ratio = dist / denom;
    s32 steps = ppcFctiwz(ratio);
    const f32 back = ppcS32BiasToF32(static_cast<u32>(steps), 0x1017fbf8u);
    if (back != ratio && ratio < zeroConst) {
        steps -= 1;
    }

    const s32 next = cur - steps;
    writeS32(outIndex, next < minBound ? minBound : next);
    return next >= minBound;
}

} // namespace uking

BOTW_EXPORT(0x029e5ebc, &uking::checkSystemFlagsAndStateBit_029e5ebc);
BOTW_EXPORT(0x02700138, &uking::releaseFourHandles_02700138);
BOTW_EXPORT(0x024155ec, &uking::triggerAudioSlot_024155ec);
BOTW_EXPORT(0x028464f8, &uking::stepClampValue_028464f8);
BOTW_EXPORT(0x02a2a75c, &uking::updateSubComponents_02a2a75c);
BOTW_EXPORT(0x02479430, &uking::constructObj_02479430);
BOTW_EXPORT(0x02036adc, &uking::constructObj_02036adc);
BOTW_EXPORT(0x0201da00, &uking::updateDistanceFlag_0201da00);
BOTW_EXPORT(0x0226ee8c, &uking::releasePairHandles_0226ee8c);
BOTW_EXPORT(0x0202eac4, &uking::constructObj_0202eac4);
BOTW_EXPORT(0x0216c790, &uking::evaluateBoundsRange_0216c790);
BOTW_EXPORT(0x028153c8, &uking::constructObj_028153c8);
BOTW_EXPORT(0x024b8510, &uking::findSlotFlag_024b8510);
BOTW_EXPORT(0x0252d99c, &uking::cleanupSubResources_0252d99c);
BOTW_EXPORT(0x026d6500, &uking::constructObj_026d6500);
BOTW_EXPORT(0x0241b50c, &uking::constructObj_0241b50c);
BOTW_EXPORT(0x0247f3cc, &uking::evaluatePriority_0247f3cc);
BOTW_EXPORT(0x0254da84, &uking::constructObj_0254da84);
BOTW_EXPORT(0x024e3c64, &uking::updateTimedState_024e3c64);
BOTW_EXPORT(0x026fe390, &uking::checkGridBoundary_026fe390);
BOTW_EXPORT(0x0247ca9c, &uking::mapFlagBitToIndex_0247ca9c);
BOTW_EXPORT(0x02af2e7c, &uking::createActorAttachment_02af2e7c);
BOTW_EXPORT(0x024b55c8, &uking::destroyActorDerived_024b55c8);
BOTW_EXPORT(0x02a405d0, &uking::checkFlagsActive_02a405d0);
BOTW_EXPORT(0x020a8f10, &uking::updateActiveReaction_020a8f10);
BOTW_EXPORT(0x0215f3c4, &uking::syncActorEffectHandle_0215f3c4);
BOTW_EXPORT(0x028e8970, &uking::findValidSubTarget_028e8970);
BOTW_EXPORT(0x025bde90, &uking::updateSearchTarget_025bde90);
BOTW_EXPORT(0x024fc060, &uking::handleMessage_024fc060);
BOTW_EXPORT(0x029d0d0c, &uking::stepIndexTowardsTarget_029d0d0c);
