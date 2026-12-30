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

struct [[maybe_unused]] GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};

[[maybe_unused]] constexpr u32 kOSTlsGetValueAddr = 0x04005288u;
[[maybe_unused]] constexpr u32 kMemsetAddr = 0x040052a8u;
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

[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u64>(*botw::guest_to_host<botw::be<u64>>(addr));
#else
    (void)addr;
    return 0u;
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

[[maybe_unused]] inline void writeGuestU64(u32 addr, u64 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u64>>(addr) = val;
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

[[maybe_unused]] inline u32 assignValidatedResCommon(u8* self, u8* res, u32 guardAddr,
                                                     u32 typeNamePtrAddr, u32 typeNameVal) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(typeNamePtrAddr, typeNameVal);
    }
    if (res == nullptr ||
        callS32(readGuestU32(readU32(res) + 0x0cu), res, guestPtr(typeNamePtrAddr)) == 0 ||
        res == nullptr) {
        return 0u;
    }
    writeU32(self + 0x08u, readU32(res + 0x04u));
    return 1u;
}

[[maybe_unused]] inline s32 splitGridQuadCommon(u8* self, u32 evalFn) {
    const u32 width = readU32(self + 0x24u);
    const u32 height = readU32(self + 0x28u);
    const u32 halfW = width >> 1u;
    const u32 halfH = height >> 1u;
    const s32 q0 = callS32(evalFn, halfW + 1u, halfH + 1u);
    writeS32(self + 0x30u, q0);
    const u32 remH = height - halfH;
    const s32 q1 = callS32(evalFn, halfW + 1u, remH + 1u);
    const u32 remW = width - halfW;
    writeS32(self + 0x38u, q1);
    const s32 q2 = callS32(evalFn, remW + 1u, halfH + 1u);
    writeS32(self + 0x40u, q2);
    const s32 q3 = callS32(evalFn, remW + 1u, remH + 1u);
    const s32 sum01 = readS32(self + 0x30u) + readS32(self + 0x38u);
    writeS32(self + 0x34u, readS32(self + 0x30u));
    const s32 sum012 = sum01 + readS32(self + 0x40u);
    writeS32(self + 0x2cu, 0);
    writeS32(self + 0x3cu, sum01);
    writeS32(self + 0x48u, q3);
    writeS32(self + 0x44u, sum012);
    return sum012 + q3;
}

[[maybe_unused]] inline u8* initAglParamCommon(u8* self, const u8* valPtr, u8* nameStr, u8* parent,
                                               u32 vtblAddr, u32 typeStrAddr, bool isByte) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x10u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03acfe58u, self);
    writeU32(self + 0x08u, vtblAddr);
    botw::GuestLocal<GuestSafeString> typeStr{};
    typeStr.ptr()->cstr = typeStrAddr;
    typeStr.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x03acfdfcu, self, nameStr, nameStr, typeStr.ptr(), parent);
    if (isByte) {
        writeU8(self + 0x0cu, readU8(valPtr));
    } else {
        writeU32(self + 0x0cu, readU32(valPtr));
    }
    return self;
}

} // namespace

namespace ksys {

u32 assignValidatedRes_032f1028(u8* self, u8* res) {
    return assignValidatedResCommon(self, res, 0x10492db8u, 0x10492db4u, 0x102ab820u);
}

u32 updateAndTriggerTimer_0334311c(u8* self, u8* obj) {
    if (readU8(self + 0x1adu) == 0u) {
        const u32 flags = readU32(readPtr(obj + 0x08u) + 0x34u);
        if (((flags >> 25u) & 1u) != 0u) {
            writeU8(self + 0x1adu, 1u);
        }
    } else {
        if (!(readF32(self + 0x1b0u) < readGuestF32(0x1046d8a4u))) {
            callVoid(0x03342168u, self, obj, 2u);
            u8* target = readPtr(obj);
            callVoid(readGuestU32(readU32(target) + 0x20cu), target);
            return 1u;
        }
        callVoid(0x0379241cu, readGuestF32(0x102b3fd8u), self + 0x1b0u);
    }
    return 0u;
}

u8* allocAndInitWrapper_034552d4(u8* self) {
    if (self == nullptr) {
        u8* tls = callPtr(kOSTlsGetValueAddr, guestPtr(0x1045cc14u));
        u8* heap = readPtr(readPtr(tls) + 0x2cu);
        self = callPtr(readGuestU32(readU32(heap) + 0x14u), heap, 0x0cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x04211384u, self, 8u);
    u8* sub = self;
    if (sub == nullptr) {
        sub = callPtr(0x03f922f0u, 8u);
    }
    if (sub != nullptr) {
        writeU32(sub + 0x00u, 0x103fe8a4u);
        writeU32(sub + 0x04u, 0xffff0001u);
    }
    writeU32(self + 0x00u, 0x102c81dcu);
    writeU32(self + 0x08u, readGuestU32(0x102c812cu));
    return self;
}

void updateZoneCount_035569a8(u8* self) {
    bool hasPositive = false;
    u8* mgr = readPtr(readGuestPtr(0x1046cd00u) + 0x90u);
    if (mgr != nullptr) {
        u8* obj = callPtr(readGuestU32(readU32(mgr) + 0x29cu), mgr);
        if (obj != nullptr) {
            botw::GuestLocal<std::array<botw::be<u32>, 3>> pos{};
            (*pos.ptr())[0] = readU32(obj + 0x204u);
            (*pos.ptr())[1] = readU32(obj + 0x214u);
            (*pos.ptr())[2] = readU32(obj + 0x224u);
            const s32 count = callS32(0x03677250u, readGuestPtr(0x1047be88u), pos.ptr());
            hasPositive = count > 0;
            writeS32(self + 0x68u, count);
        }
    }
    writeU8(self + 0x28u, hasPositive ? 1u : 0u);
}

void updateDistanceOrDefault_0355cd5c(u8* self) {
    botw::GuestLocal<std::array<botw::be<u32>, 3>> vec{};
    (*vec.ptr())[0] = readGuestU32(0x10549dd0u);
    (*vec.ptr())[1] = readGuestU32(0x10549dd4u);
    (*vec.ptr())[2] = readGuestU32(0x10549dd8u);
    if (callS32(0x0314fc14u, readGuestPtr(0x1046cd00u), vec.ptr()) != 0 &&
        callS32(0x03150fe0u, readGuestPtr(0x1046cd00u)) != 0) {
        u8* sub = readPtr(readGuestPtr(0x1046cd00u) + 0x90u);
        if (callS32(readGuestU32(readU32(sub) + 0xacu), sub) != 0) {
            const f32 dist = callF32(0x0355ccb8u, self, vec.ptr());
            writeF32(self + 0xd8u, dist);
            return;
        }
    }
    writeU32(self + 0xd8u, readGuestU32(0x102e29c8u));
}

void destroyInnerHandle_0359f58c(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    u8* inner = readPtr(self);
    writeU32(self + 0x98u, 0x102e903cu);
    if (inner != nullptr) {
        if (readU32(inner + 0x04u) != 0u) {
            u8* ctx = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u), readU32(inner + 0x04u));
            callVoid(readGuestU32(readU32(ctx + 0x0cu) + 0x3cu), ctx, readPtr(inner + 0x04u));
            writeU32(inner + 0x04u, 0u);
            writeU32(inner + 0x00u, 0u);
            inner = readPtr(self);
        }
        callVoid(0x0308e6d0u, inner);
    }
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u32 assignValidatedResB_03621c8c(u8* self, u8* res) {
    return assignValidatedResCommon(self, res, 0x10486df8u, 0x10495c28u, 0x102fc868u);
}

void applySubResValue_0362ab0c(u8* self, u8* src) {
    callVoid(0x03c6fe5cu, src, self + 0x10u);
    u8* target = readPtr(self + 0x04u);
    if (target != nullptr) {
        if (readGuestU32(0x10486ce0u) == 0u) {
            writeGuestU32(0x10486ce0u, 1u);
            writeGuestU32(0x10486cdcu, 0x102fd4dcu);
        }
        if (callS32(readGuestU32(readU32(target + 0x0cu) + 0x14u), target, guestPtr(0x10486cdcu)) !=
                0 &&
            target != nullptr) {
            callVoid(0x03489a80u, readGuestF32(0x102fd5e8u), target, self + 0x10u);
        }
    }
    callVoid(0x0362a86cu, self);
}

u8* createAndRegisterChild_03897dfc(u8* self, u8* heap) {
    u8* mem = callPtr(0x0308e5a0u, 0x10u, heap, 4u);
    u8* obj = nullptr;
    if (mem != nullptr) {
        obj = callPtr(0x03453ee0u, mem, readF32(self + 0x2f4u));
    }
    if (callS32(0x034545ccu, obj, self + 0x24u, heap) != 0) {
        return obj;
    }
    if (obj != nullptr) {
        callVoid(readGuestU32(readU32(obj + 0x0cu) + 0x1cu), obj, 3u);
    }
    return nullptr;
}

void destroyTaskObject_0396b634(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x08u, 0x10346450u);
    writeU32(self + 0x0cu, 0x10346470u);
    writeU32(self + 0x10u, 0x10346490u);
    callVoid(0x040688ccu, self, 0u);
    if ((flags & 1u) != 0u) {
        u8* tls = callPtr(kOSTlsGetValueAddr, guestPtr(0x1045cc14u));
        u8* heap = readPtr(readPtr(tls) + 0x2cu);
        const u32 szField = readU32(self + 0x04u) >> 16u;
        const u32 freeSize = (szField != 0xffffu) ? szField : 0x48u;
        callVoid(readGuestU32(readU32(heap) + 0x1cu), heap, self, freeSize);
    }
}

void initDebugEntry_0336ee84(u8* self, u8* heap) {
    callVoid(0x0383ed1cu, readPtr(self + 0x04u), guestPtr(0x1046de74u), 0x0fu);
    callVoid(0x0383ed1cu, readPtr(self + 0x08u), guestPtr(0x1046de74u), 0x0fu);
    u8* mem = callPtr(0x0308e5a0u, 0x17cu, heap, 4u);
    u8* sub = nullptr;
    if (mem != nullptr) {
        sub = callPtr(0x03378b2cu, mem);
    }
    writePtr(self + 0xa0u, sub);
    callVoid(0x03378c78u, sub, heap);
    botw::GuestLocal<GuestSafeString> str{};
    str.ptr()->cstr = 0x102b69e0u;
    str.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x038a0f9cu, self + 0x18u, heap, str.ptr());
}

u8* buildHingeDesc_0345cf7c(u8* heap) {
    botw::GuestLocal<std::array<u8, 0x48u>> descBuf{};
    u8* desc = descBuf.ptr()->data();
    writeU32(desc + 0x00u, 0u);
    writeU32(desc + 0x04u, 0u);
    writeU32(desc + 0x08u, 0u);
    writeU8(desc + 0x0cu, 1u);
    writeU8(desc + 0x0du, 0u);
    writeU32(desc + 0x10u, readGuestU32(0x102c86d8u));
    writeU8(desc + 0x14u, 1u);
    writeU32(desc + 0x18u, readGuestU32(0x10549dd0u));
    writeU32(desc + 0x1cu, readGuestU32(0x10549dd4u));
    writeU32(desc + 0x20u, readGuestU32(0x10549dd8u));
    writeU32(desc + 0x24u, readGuestU32(0x10549dd0u));
    writeU32(desc + 0x28u, readGuestU32(0x10549dd4u));
    writeU32(desc + 0x2cu, readGuestU32(0x10549dd8u));
    writeU32(desc + 0x30u, readGuestU32(0x10549df4u));
    writeU32(desc + 0x34u, readGuestU32(0x10549df8u));
    writeU32(desc + 0x38u, readGuestU32(0x10549dfcu));
    writeU32(desc + 0x3cu, readGuestU32(0x10549df4u));
    writeU32(desc + 0x40u, readGuestU32(0x10549df8u));
    writeU32(desc + 0x44u, readGuestU32(0x10549dfcu));
    return callPtr(0x0345cde4u, desc, heap);
}

u32 testHashedFlag_034c9ce4(u8* self, const u8* keyPtr) {
    const u32 keyVal = readU32(keyPtr);
    botw::GuestLocal<botw::be<u32>> keyBufA{};
    *keyBufA.ptr() = keyVal;
    const u32 hash = callU32(0x0332ebe4u, keyBufA.ptr());
    botw::GuestLocal<botw::be<u32>> keyBufB{};
    *keyBufB.ptr() = keyVal;
    const u64 foundPair = callU64(0x034c9b08u, self, hash, keyBufB.ptr());
    if (static_cast<u32>(foundPair >> 32u) == 0u) {
        return 0u;
    }
    const u32 idx = static_cast<u32>(foundPair);
    u8* bitWords = self + 0x48u;
    if (idx < 2u) {
        bitWords += idx * 4u;
    }
    botw::GuestLocal<botw::be<u32>> keyBufC{};
    *keyBufC.ptr() = keyVal;
    const u32 bit = callU32(0x0332ec60u, keyBufC.ptr());
    const u32 mask = static_cast<u32>(u64{1u} << (bit & 0x3fu));
    return (readU32(bitWords) & mask) != 0u ? 1u : 0u;
}

u32 waitOrFlushQueue_034eff00(u8* self, u32 timeoutMs) {
    if (timeoutMs == 0u) {
        callVoid(0x03626f68u, readPtr(self));
    } else {
        const u64 prod = static_cast<u64>(timeoutMs) * readGuestU64(0x1054ab18u);
        botw::GuestLocal<botw::be<u64>> ticksBuf{};
        *ticksBuf.ptr() = callU64(0x04211df0u, prod, u64{1000u});
        if ((callU32(0x03626f88u, readPtr(self), ticksBuf.ptr()) & 0xffu) != 1u) {
            return 0u;
        }
    }
    return 1u;
}

void logAndFinishResource_035807a8(u8* self, u32 mode) {
    u8* node = readPtr(self + 0x5cu);
    if (node != nullptr && readU32(node + 0x0cu) == readU32(self + 0x60u)) {
        u8* target = readPtr(node + 0x10u);
        callVoid(0x03b9f470u, target, guestPtr(0x102e52e0u), readU32(readPtr(node + 0x14u)));
        u8* nodeCur = readPtr(self + 0x5cu);
        callVoid(0x03ba12a8u, target, nodeCur, guestPtr(0x102e52e0u),
                 readU32(readPtr(nodeCur + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(self + 0x5cu), mode);
    }
    callVoid(0x03580474u, self);
}

void calcMatrix2D_035d385c(u8* outMat, const u8* scaleVec, const u8* rotVec, const u8* transVec) {
    const f32 sx = readF32(scaleVec + 0x00u);
    const f32 sy = readF32(scaleVec + 0x04u);
    const f32 rx = readF32(rotVec + 0x00u);
    const f32 ry = readF32(rotVec + 0x04u);
    const f32 c14 = readGuestF32(0x102eca14u);
    const f32 c10 = readGuestF32(0x102eca10u);
    const f32 c0c = readGuestF32(0x102eca0cu);

    const f32 m11 = rx * sy;
    const f32 m00 = rx * sx;
    const f32 m10Pos = ry * sx;
    const f32 m01 = ry * sy;

    const f32 t0 = m00 * c14;
    const f32 t1 = std::fmaf(m01, c14, -t0);
    const f32 t2 = m10Pos * c14;
    const f32 t3 = std::fmaf(sx, c14, t1);
    const f32 negT2 = -t2;
    const f32 m10 = -m10Pos;
    const f32 t4 = -std::fmaf(m11, c14, -negT2);
    const f32 diffY = m11 - m10;
    const f32 t5 = std::fmaf(sy, c14, t4);

    const f32 tx = readF32(transVec + 0x00u);
    const f32 ty = readF32(transVec + 0x04u);
    const f32 sumX = t3 + tx;
    const f32 sumY = t5 + ty;

    writeF32(outMat + 0x04u, m01);
    const f32 diffX = m00 - m01;
    const f32 dblY = sumY + sumY;
    writeF32(outMat + 0x00u, m00);
    const f32 dblX = sumX + sumX;
    const f32 offY = diffY + dblY;
    writeF32(outMat + 0x0cu, c10);
    const f32 offX = diffX + dblX;
    writeF32(outMat + 0x1cu, c10);
    const f32 finalY = offY - c0c;
    writeF32(outMat + 0x14u, m11);
    const f32 finalX = offX - c0c;
    writeF32(outMat + 0x10u, m10);
    writeF32(outMat + 0x08u, finalX);
    writeF32(outMat + 0x18u, -finalY);
}

u32 initParamGroup_035d6a68(u8* self) {
    callVoid(0x035e0ed8u, self + 0x4cu, self + 0x08u, guestPtr(0x102edaf4u), guestPtr(0x102edafcu),
             guestPtr(0x102edb04u), guestPtr(0x102edb1cu));
    botw::GuestLocal<GuestSafeString> strA{};
    strA.ptr()->cstr = readGuestU32(0x1047ae7cu);
    strA.ptr()->vtbl = kSafeStringVtblAddr;
    botw::GuestLocal<GuestSafeString> strB{};
    strB.ptr()->cstr = 0x102edb0cu;
    strB.ptr()->vtbl = kSafeStringVtblAddr;
    botw::GuestLocal<GuestSafeString> strC{};
    strC.ptr()->cstr = 0x102edaf0u;
    strC.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x03acfdfcu, self + 0xa0u, strA.ptr(), strB.ptr(), strC.ptr(), self + 0x08u);
    writeU8(self + 0xacu, 0u);
    return 1u;
}

void loadConfigSections_0360173c(u8* self) {
    u8* nodeA = callPtr(0x03a3fd94u, self, guestPtr(0x102f7f04u));
    callVoid(0x0360021cu, self + 0x1ccu, nodeA);
    u8* nodeB = callPtr(0x03a3fd94u, self, guestPtr(0x102f7f10u));
    u8* subB = callPtr(0x03a2fe80u, readPtr(self + 0x18u), guestPtr(0x102f7ef0u), 0u);
    callVoid(0x03600450u, self + 0x1ccu, nodeB, subB);
    u8* nodeC = callPtr(0x03a3fd94u, self, guestPtr(0x102f7f24u));
    writePtr(self + 0x1c0u, nodeC);
    if (nodeC != nullptr) {
        writePtr(self + 0x1c4u, callPtr(0x03a2f84cu, nodeC, guestPtr(0x102f7ef8u), 1u));
    }
}

void deactivateNode_036d7b20(u8* self, u8* node) {
    u8* lock = self + 0x50u;
    callVoid(0x030bb668u, lock);
    if (readU32(node + 0x0cu) != 0u || readU32(node + 0x08u) != 0u) {
        callVoid(0x0308e808u, node + readS32(self + 0x21a4u));
        writeS32(self + 0x21a0u, readS32(self + 0x21a0u) - 1);
        callVoid(0x036de330u, self + 0x1198u, node);
        writeU32(node + 0x2cu, readU32(node + 0x2cu) & 0xbfffffffu);
    }
    callVoid(0x036de378u, self + 0x198u, node);
    writeU32(node + 0x2cu, readU32(node + 0x2cu) | 0x80000000u);
    callVoid(0x030bb69cu, lock);
}

s32 splitGridQuadA_036f1918(u8* self) { return splitGridQuadCommon(self, 0x039282c0u); }

s32 splitGridQuadB_036f1c24(u8* self) { return splitGridQuadCommon(self, 0x03927140u); }

u8* findParamValuePtr_0371b920(u32 unused, u8* paramList, const u8* name, u8* fallback) {
    (void)unused;
    botw::GuestLocal<GuestSafeString> str{};
    str.ptr()->cstr = toGuestAddr(name);
    str.ptr()->vtbl = kSafeStringVtblAddr;
    const u32 hash = callU32(0x03acfdbcu, str.ptr());
    const s32 idx = callS32(0x03adea7cu, paramList, hash);
    if (idx == -1) {
        return fallback;
    }
    u8* root = readPtr(paramList);
    u8* entry = root + static_cast<u32>(readU16(root + 0x06u)) * 4u + idx * 8;
    if (entry != nullptr) {
        fallback = entry + (readU32(entry + 0x04u) & 0x00ffffffu) * 4u;
    }
    return fallback;
}

void finalizeState_037dc574(u8* self) {
    if (readU8(self + 0x14u) != 0u) {
        callVoid(0x037dc2f8u, self);
        callVoid(0x037dbd24u, self, 0u);
        callVoid(0x037dc16cu, self);
        callVoid(0x037dc3e8u, self);
        callVoid(0x03586a74u, readPtr(self + 0x48u));
        const f32 result = callF32(0x03573a28u, readPtr(self + 0x4cu));
        callVoid(0x0355dc88u, readPtr(self + 0x1cu), result);
        callVoid(0x0359a6b0u, readPtr(self + 0x20u));
        callVoid(0x0358896cu, readPtr(self + 0x28u));
        callVoid(0x0358e04cu, readPtr(self + 0x2cu));
        callVoid(0x03590964u, readPtr(self + 0x3cu));
        callVoid(0x03581900u, readPtr(self + 0x54u));
        callVoid(0x038fa124u, readPtr(self + 0x58u));
        callVoid(0x03906160u, readPtr(self + 0x5cu));
        writeU8(self + 0x14du, 1u);
    }
}

void initGlobalCacheTimer_037e415c(const u8* params) {
    u8* mem = callPtr(0x0308e5a0u, 0x50u, readPtr(params + 0x04u), 4u);
    u8* obj = nullptr;
    if (mem != nullptr) {
        obj = callPtr(0x038e4d08u, mem);
    }
    botw::GuestLocal<std::array<botw::be<u32>, 2>> argsBuf{};
    (*argsBuf.ptr())[0] = readU32(params + 0x00u);
    (*argsBuf.ptr())[1] = readU32(params + 0x04u);
    writeGuestU32(0x1047c3b0u, toGuestAddr(obj));
    callVoid(0x038e4d90u, obj, argsBuf.ptr());
    const u64 sec = callU64(0x04211df0u, readGuestU64(0x1054ab18u), u64{1000u});
    const u64 ms = callU64(0x04211df0u, sec, u64{1000u});
    writeGuestU64(0x10580628u, ms);
    callVoid(0x03626f5cu, guestPtr(0x10580630u), 1u);
    callVoid(0x03627028u, guestPtr(0x10580630u));
}

void updateParamScale_038642e0(u8* ctx, u8* mgr, const u8* src, u8* key) {
    callVoid(0x03861704u, ctx, mgr, src, key);
    if (readGuestF32(0x103287c0u) < readF32(src + 0x2cu)) {
        const u32 idx = callU32(0x03718e6cu, ctx, key);
        const u32 handle = callU32(0x0385de60u, mgr, idx);
        u8* entry = callPtr(0x0385f664u, mgr, handle, 0u);
        const f32 factor = callF32(0x039450d4u, entry, 1u);
        writeF32(entry + 0x0cu, readF32(src + 0x2cu) * factor);
        callVoid(0x03945554u, entry, 0u);
    }
}

u8* initBoolParam_03898e58(u8* self, const u8* valPtr, u8* nameStr, u8* parent) {
    return initAglParamCommon(self, valPtr, nameStr, parent, 0x1032e440u, 0x1032e320u, true);
}

u8* initU32Param_03898f90(u8* self, const u8* valPtr, u8* nameStr, u8* parent) {
    return initAglParamCommon(self, valPtr, nameStr, parent, 0x1032e560u, 0x1032e322u, false);
}

u8* initF32Param_03899084(u8* self, const u8* valPtr, u8* nameStr, u8* parent) {
    return initAglParamCommon(self, valPtr, nameStr, parent, 0x1032e5f0u, 0x1032e323u, false);
}

void resetStreamChannel_038c595c(u32 channelIdx) {
    u8* ch = readGuestPtr(0x10553b80u + channelIdx * 4u);
    writeU32(ch + 0x17c8u, 0u);
    writeU32(ch + 0x17f0u, 0u);
    writeU32(ch + 0x17f4u, 0u);
    writeU32(ch + 0x17c0u, 0u);
    writeU32(ch + 0x17c4u, 0xffffffffu);
    if (readU32(ch + 0x17c8u) == 0u) {
        writeU32(ch + 0x17c8u, 1u);
        writeU16(ch + 0x17ccu, 10u);
        writeU32(ch + 0x17d0u, 0u);
        writeU32(ch + 0x17d4u, 0u);
        writeU32(ch + 0x17d4u, readU32(ch + 0x17e0u) & 0xffffffe0u);
        writeU32(ch + 0x17f8u, readU32(ch + 0x17dcu) >> 1u);
        writeU32(ch + 0x17fcu, 0u);
        writeU32(ch + 0x1800u, 0u);
        writeU32(ch + 0x17ecu, 0u);
    }
}

void updateBoneLookAt_038ca564(u8* self, u8* target) {
    botw::GuestLocal<GuestSafeString> str{};
    str.ptr()->cstr = 0x10332408u;
    str.ptr()->vtbl = kSafeStringVtblAddr;
    const s32 boneVal = callS32(0x0398a7bcu, target, 3u, str.ptr());
    if ((boneVal >> 16) == -1 || static_cast<s16>(boneVal & 0xffff) == -1) {
        writeU32(self + 0x0cu, 0xffffffffu);
        return;
    }
    botw::GuestLocal<botw::be<s32>> valBuf{};
    *valBuf.ptr() = boneVal;
    callVoid(0x03989f68u, target, readU32(self + 0x0cu), valBuf.ptr(), readGuestF32(0x10332400u));
}

void registerTrackedEntry_03148384(u8* self, u8* item) {
    if (((readU8(item + 0x08u) >> 3u) & 1u) != 0u) {
        u8* mem = callPtr(0x0308e5a0u, 0x50u, readPtr(self + 0x04u), 4u);
        u8* obj = nullptr;
        if (mem != nullptr) {
            obj = callPtr(0x0313c360u, mem, item, readPtr(self + 0x04u));
        }
        writePtr(item + 0x90u, obj);
        u8* lock = self + 0x1d4ef8u;
        callVoid(0x030bb7f0u, lock);
        callVoid(0x0308e7e8u, self + 0x1d4ee8u, readPtr(item + 0x90u) + readS32(self + 0x1d4ef4u));
        writeS32(self + 0x1d4ef0u, readS32(self + 0x1d4ef0u) + 1);
        callVoid(0x030bb7f8u, lock);
    }
}

void applyQueuedState_031754f0(u8* self) {
    if (callS32(0x03173ab4u, self + 0x80eu, 4u) != 0) {
        botw::GuestLocal<botw::be<u32>> valBuf{};
        *valBuf.ptr() = 0x01800000u;
        const u32 res = callU32(0x031754c4u, self, 0u, valBuf.ptr());
        callVoid(0x031753e8u, self, res, readU32(self + 0x7d8u));
    } else if (callS32(0x03173ab4u, self + 0x80eu, 8u) != 0) {
        botw::GuestLocal<botw::be<u32>> valBuf{};
        *valBuf.ptr() = readU32(self + 0x7d4u);
        const u32 res = callU32(0x031754c4u, self, 1u, valBuf.ptr());
        callVoid(0x031753e8u, self, res, readU32(self + 0x7d8u));
    }
    callVoid(0x0317434cu, self);
}

u32 readVec3FromConfig_0323f45c(u8* outVec, u8* src) {
    botw::GuestLocal<std::array<botw::be<u32>, 3>> tmp{};
    (*tmp.ptr())[0] = 0u;
    (*tmp.ptr())[1] = 0u;
    (*tmp.ptr())[2] = 0u;
    const u32 ok0 = callU32(0x0396c450u, src, &(*tmp.ptr())[0], guestPtr(0x10298b40u));
    const u32 ok1 = callU32(0x0396c450u, src, &(*tmp.ptr())[1], guestPtr(0x10298b4cu));
    const u32 ok2 = callU32(0x0396c450u, src, &(*tmp.ptr())[2], guestPtr(0x10298b58u));
    writeU32(outVec + 0x00u, static_cast<u32>((*tmp.ptr())[0]));
    writeU32(outVec + 0x04u, static_cast<u32>((*tmp.ptr())[1]));
    writeU32(outVec + 0x08u, static_cast<u32>((*tmp.ptr())[2]));
    return (ok0 & 1u) & ok1 & ok2;
}

void formatAndSubmitNamedArg_032949c4(u8* self, u32 keyA, u32 keyB, u32 extra) {
    botw::GuestLocal<std::array<u8, 0x20u>> strBuf{};
    u8* str = strBuf.ptr()->data();
    writeU32(str + 0x00u, toGuestAddr(str + 0x0cu));
    writeU32(str + 0x04u, 0x10263950u);
    writeU32(str + 0x08u, 0x10u);
    callVoid(0x030b0fbcu, str);
    writeU8(readPtr(str + 0x00u), readGuestU8(0x10263a00u));
    writeU32(str + 0x04u, 0x102a250cu);
    callVoid(0x0329480cu, str, keyA, keyB);
    callVoid(0x03294918u, self, str, extra);
}

u8* allocAndInitParamBlock_033018f4(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x58u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x34u, 0u);
    const u32 c08 = readGuestU32(0x102acb08u);
    const u32 c0c = readGuestU32(0x102acb0cu);
    const u32 c10 = readGuestU32(0x102acb10u);
    writeU32(self + 0x14u, c0c);
    writeU32(self + 0x28u, c0c);
    writeU32(self + 0x54u, 2u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x30u, c08);
    writeU32(self + 0x50u, c10);
    writeU32(self + 0x0cu, c08);
    writeU32(self + 0x3cu, c08);
    writeU32(self + 0x18u, c08);
    writeU32(self + 0x44u, c08);
    writeU32(self + 0x20u, c08);
    writeU32(self + 0x4cu, c08);
    writeU32(self + 0x2cu, c08);
    writeU32(self + 0x48u, c08);
    writeU32(self + 0x38u, c08);
    writeU32(self + 0x10u, c08);
    writeU32(self + 0x40u, c08);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x1cu, c08);
    writeU32(self + 0x24u, c08);
    writeU32(self + 0x00u, 0u);
    return self;
}

void resetSystemCaches_03390f48(u8* self) {
    if (readU8(readGuestPtr(0x1047b3fcu) + 0x349u) == 0u) {
        callVoid(0x037e6ed4u, self + 0x100u);
        callVoid(0x037e6bb0u, self + 0x100u, 0u);
        callVoid(0x037e6ed4u, self + 0x130u);
        callVoid(0x037e6bb0u, self + 0x130u, 0u);
        u8* mgr = readGuestPtr(0x1046cd60u);
        if (mgr != nullptr) {
            callVoid(0x03165904u, mgr);
        }
        botw::GuestLocal<GuestSafeString> str{};
        str.ptr()->cstr = 0x102b8d8eu;
        str.ptr()->vtbl = kSafeStringVtblAddr;
        callVoid(0x037fbd08u, 0u, str.ptr());
        callVoid(0x037fbc1cu, self + 0x100u);
        callVoid(0x037fbd14u, 0u);
    }
}

void loadArchiveHandle_033c9c34(u8* outHandle, u32 archiveArg, u8* cfg) {
    botw::GuestLocal<std::array<u8, 8>> argBuf{};
    callVoid(0x03987f08u, argBuf.ptr());
    writeU32(argBuf.ptr()->data() + 0x04u, readU32(cfg + 0x98u));
    writeU32(argBuf.ptr()->data() + 0x00u, 0x20u);
    botw::GuestLocal<GuestSafeString> str{};
    str.ptr()->cstr = 0x102bc43cu;
    str.ptr()->vtbl = kSafeStringVtblAddr;
    u8* res = callPtr(0x03984674u, str.ptr(), argBuf.ptr(), archiveArg);
    u8* loaded = callPtr(0x03984d28u, res, 0u, archiveArg, 1u);
    writePtr(outHandle, loaded);
    if (loaded != nullptr) {
        callVoid(0x03985468u, loaded, cfg);
        writeU32(outHandle + 0x20u, 1u);
    }
}

void copyScaledVec3_034421c0(u8* outVec, const u8* base, const u8* idxPtr) {
    const u32 idx = readU32(idxPtr);
    if (idx >= 5u) {
        writeU32(outVec + 0x00u, readGuestU32(0x10549dd0u));
        writeU32(outVec + 0x04u, readGuestU32(0x10549dd4u));
        writeU32(outVec + 0x08u, readGuestU32(0x10549dd8u));
        return;
    }
    const u8* entry = base + 0x4324u + idx * 0x18u;
    const f32 scale = readGuestF32(0x102c70b4u);
    const f32 vx = readF32(entry + 0x0cu) * scale;
    const f32 vy = readF32(entry + 0x10u) * scale;
    const f32 vz = readF32(entry + 0x14u) * scale;
    writeF32(outVec + 0x00u, vx);
    writeF32(outVec + 0x04u, vy);
    writeF32(outVec + 0x08u, vz);
}

void syncTargetBounds_0344b07c(u8* self, u8* target) {
    if ((callU32(0x0203d564u, target) & 0xffu) == 0u) {
        botw::GuestLocal<std::array<u8, 12>> vecA{};
        botw::GuestLocal<std::array<u8, 12>> vecB{};
        const u32 offset = ((readU32(self + 0xe8u) >> 16u) & 1u) == 0u ? 0x04u : 0x230u;
        callVoid(0x0348b00cu, readPtr(self + offset), vecA.ptr(), vecB.ptr(), target);
        callVoid(0x0344ae90u, self, vecA.ptr());
        callVoid(0x0344afc8u, self, vecB.ptr());
    }
}

void selectRandomPair_0351fa94(u8* self) {
    const u32 rnd = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const u32 bucket = static_cast<u32>((static_cast<u64>(rnd) * 3u) >> 32u);
    botw::GuestLocal<botw::be<u32>> first{};
    botw::GuestLocal<botw::be<u32>> second{};
    if (bucket == 0u) {
        *first.ptr() = 1u;
        *second.ptr() = 2u;
    } else if (bucket == 1u) {
        *first.ptr() = 0u;
        *second.ptr() = 2u;
    } else {
        *first.ptr() = 0u;
        *second.ptr() = 1u;
    }
    callVoid(0x0351f500u, self, first.ptr(), second.ptr());
}

void maybeAdvancePhase_0352d888(u8* self) {
    const u32 rndA = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const f32 unitRand =
        (std::bit_cast<f32>((rndA >> 9u) | 0x3f800000u) - readGuestF32(0x102d8afcu)) *
        readGuestF32(0x102d8b24u);
    if (!(unitRand < readF32(readPtr(self + 0x10u) + 0x0cu))) {
        u8* target = readPtr(self + 0x08u);
        const s32 phase = readS32(target + 0x1b8u);
        const u32 rndB = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
        s32 nextPhase = phase + (1 + static_cast<s32>(rndB >> 31u));
        if (nextPhase > 2) {
            nextPhase -= 3;
        }
        botw::GuestLocal<botw::be<s32>> phaseBuf{};
        *phaseBuf.ptr() = nextPhase;
        callVoid(0x0352cd9cu, readPtr(self + 0x08u), phaseBuf.ptr());
    }
}

void initStaticDescriptors_03539744() {
    writeGuestU32(0x105560acu, kSafeStringVtblAddr);
    writeGuestU32(0x105560b8u, readGuestU32(0x102daf38u));
    writeGuestU32(0x105560a8u, 0x102daf48u);
    writeGuestU32(0x10556090u, 0u);
    writeGuestU32(0x105560b4u, kSafeStringVtblAddr);
    writeGuestU32(0x1055609cu, 0x008004efu);
    writeGuestU32(0x105560b0u, 0x102daf40u);
    writeGuestU32(0x105560bcu, readGuestU32(0x102daf3cu));
    writeGuestU32(0x10556098u, readGuestU32(0x102daf34u));
    writeGuestU32(0x10556094u, readGuestU32(0x102daf30u));
    writeGuestU32(0x105560a4u, kSafeStringVtblAddr);
    writeGuestU32(0x105560a0u, 0x102daf50u);
}

void enqueueGridCell_0356274c(u8* self, u32 row, u32 col) {
    u8* cellPtr = self + 0x10u;
    if (row < 0x21u) {
        cellPtr += row * 0x84u;
    }
    if (col < 0x21u) {
        cellPtr += col * 4u;
    }
    u8* cell = readPtr(cellPtr);
    botw::GuestLocal<std::array<botw::be<u32>, 2>> coordBuf{};
    (*coordBuf.ptr())[0] = readU32(cell + 0x0cu);
    (*coordBuf.ptr())[1] = readU32(cell + 0x14u);
    const u32 idx = callU32(0x03561eb8u, self, coordBuf.ptr());
    botw::GuestLocal<botw::be<u32>> flagBuf{};
    *flagBuf.ptr() = 1u;
    writeS32(self + 0x1b64u, readS32(self + 0x1b64u) + 1);
    writeS32(self + 0x259cu, readS32(self + 0x259cu) + 1);
    callVoid(0x0356261cu, self, flagBuf.ptr(), idx, cell + 0x0cu);
}

} // namespace ksys

BOTW_EXPORT(0x032f1028, &ksys::assignValidatedRes_032f1028);
BOTW_EXPORT(0x0334311c, &ksys::updateAndTriggerTimer_0334311c);
BOTW_EXPORT(0x034552d4, &ksys::allocAndInitWrapper_034552d4);
BOTW_EXPORT(0x035569a8, &ksys::updateZoneCount_035569a8);
BOTW_EXPORT(0x0355cd5c, &ksys::updateDistanceOrDefault_0355cd5c);
BOTW_EXPORT(0x0359f58c, &ksys::destroyInnerHandle_0359f58c);
BOTW_EXPORT(0x03621c8c, &ksys::assignValidatedResB_03621c8c);
BOTW_EXPORT(0x0362ab0c, &ksys::applySubResValue_0362ab0c);
BOTW_EXPORT(0x03897dfc, &ksys::createAndRegisterChild_03897dfc);
BOTW_EXPORT(0x0396b634, &ksys::destroyTaskObject_0396b634);
BOTW_EXPORT(0x0336ee84, &ksys::initDebugEntry_0336ee84);
BOTW_EXPORT(0x0345cf7c, &ksys::buildHingeDesc_0345cf7c);
BOTW_EXPORT(0x034c9ce4, &ksys::testHashedFlag_034c9ce4);
BOTW_EXPORT(0x034eff00, &ksys::waitOrFlushQueue_034eff00);
BOTW_EXPORT(0x035807a8, &ksys::logAndFinishResource_035807a8);
BOTW_EXPORT(0x035d385c, &ksys::calcMatrix2D_035d385c);
BOTW_EXPORT(0x035d6a68, &ksys::initParamGroup_035d6a68);
BOTW_EXPORT(0x0360173c, &ksys::loadConfigSections_0360173c);
BOTW_EXPORT(0x036d7b20, &ksys::deactivateNode_036d7b20);
BOTW_EXPORT(0x036f1918, &ksys::splitGridQuadA_036f1918);
BOTW_EXPORT(0x036f1c24, &ksys::splitGridQuadB_036f1c24);
BOTW_EXPORT(0x0371b920, &ksys::findParamValuePtr_0371b920);
BOTW_EXPORT(0x037dc574, &ksys::finalizeState_037dc574);
BOTW_EXPORT(0x037e415c, &ksys::initGlobalCacheTimer_037e415c);
BOTW_EXPORT(0x038642e0, &ksys::updateParamScale_038642e0);
BOTW_EXPORT(0x03898e58, &ksys::initBoolParam_03898e58);
BOTW_EXPORT(0x03898f90, &ksys::initU32Param_03898f90);
BOTW_EXPORT(0x03899084, &ksys::initF32Param_03899084);
BOTW_EXPORT(0x038c595c, &ksys::resetStreamChannel_038c595c);
BOTW_EXPORT(0x038ca564, &ksys::updateBoneLookAt_038ca564);
BOTW_EXPORT(0x03148384, &ksys::registerTrackedEntry_03148384);
BOTW_EXPORT(0x031754f0, &ksys::applyQueuedState_031754f0);
BOTW_EXPORT(0x0323f45c, &ksys::readVec3FromConfig_0323f45c);
BOTW_EXPORT(0x032949c4, &ksys::formatAndSubmitNamedArg_032949c4);
BOTW_EXPORT(0x033018f4, &ksys::allocAndInitParamBlock_033018f4);
BOTW_EXPORT(0x03390f48, &ksys::resetSystemCaches_03390f48);
BOTW_EXPORT(0x033c9c34, &ksys::loadArchiveHandle_033c9c34);
BOTW_EXPORT(0x034421c0, &ksys::copyScaledVec3_034421c0);
BOTW_EXPORT(0x0344b07c, &ksys::syncTargetBounds_0344b07c);
BOTW_EXPORT(0x0351fa94, &ksys::selectRandomPair_0351fa94);
BOTW_EXPORT(0x0352d888, &ksys::maybeAdvancePhase_0352d888);
BOTW_EXPORT(0x03539744, &ksys::initStaticDescriptors_03539744);
BOTW_EXPORT(0x0356274c, &ksys::enqueueGridCell_0356274c);
