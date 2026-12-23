#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kCafeOsGx2CalcFetchShaderSizeExAddr = 0x04004568u;
[[maybe_unused]] constexpr u32 kCafeOsGx2InitFetchShaderExAddr = 0x04004688u;
[[maybe_unused]] constexpr u32 kCafeOsDcFlushRangeAddr = 0x04004e50u;
[[maybe_unused]] constexpr u32 kCafeOsBlockMoveAddr = 0x04004fd0u;
[[maybe_unused]] constexpr u32 kCafeOsFastMutexInitAddr = 0x04005040u;
[[maybe_unused]] constexpr u32 kCafeOsFastMutexLockAddr = 0x04005048u;
[[maybe_unused]] constexpr u32 kCafeOsFastMutexUnlockAddr = 0x04005058u;
[[maybe_unused]] constexpr u32 kCafeOsTlsGetAddr = 0x04005288u;
[[maybe_unused]] constexpr u32 kHkTlsKeyAddr = 0x1045cc14u;

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readGuestS32(u32 addr) { return static_cast<s32>(readGuestU32(addr)); }

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    be<u16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) { return static_cast<s16>(readU16(ptr)); }

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
    const be<u16> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    const be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) { writeU32(ptr, static_cast<u32>(val)); }

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    const u32 addr = readU32(ptr);
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    u8* val = nullptr;
    std::memcpy(&val, ptr, sizeof(val));
    return val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* ptr, const u8* val) {
#if BOTW_GUEST_LAYOUT
    writeU32(ptr, val != nullptr ? botw::host_to_guest(val) : 0u);
#else
    std::memcpy(ptr, &val, sizeof(val));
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
    return 0ull;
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

[[maybe_unused]] inline u8* allocFromHkTlsHeap(u32 size) {
    const u32 tls = callU32(kCafeOsTlsGetAddr, kHkTlsKeyAddr);
    u8* router = readPtr(guestPtr(tls));
    u8* heap = readPtr(router + 0x2cu);
    return callPtr(readU32(readPtr(heap) + 0x14u), heap, size);
}

[[maybe_unused]] inline void initHkObjectHeader(u8* obj) {
    writeU32(obj + 0x00u, 0x103fe8a4u);
    writeU32(obj + 0x04u, 0xffff0001u);
}

[[maybe_unused]] inline void dispatchTransformedBodyPair(u8* bodyToXform, u8* otherBody,
                                                         u8* collisionTable, u32 fnOffset,
                                                         u8* outArg) {
    botw::GuestLocal<std::array<u8, 64>> xformBuf{};
    botw::GuestLocal<std::array<u8, 16>> cdBodyBuf{};
    u8* xform = xformBuf.ptr()->data();
    u8* cdBody = cdBodyBuf.ptr()->data();

    u8* node = readPtr(bodyToXform);
    callVoid(0x03f9f7a8u, xform, readPtr(bodyToXform + 0x08u), node + 0x30u);

    u8* shape = readPtr(node + 0x14u);
    writePtr(cdBody + 0x00u, shape);
    writeU32(cdBody + 0x04u, 0u);
    writePtr(cdBody + 0x08u, xform);
    writePtr(cdBody + 0x0cu, bodyToXform);

    u8* otherNode = readPtr(otherBody);
    u8* tbl = readPtr(collisionTable);
    const u32 agentIdx =
        tbl[static_cast<u32>(shape[0x08]) * 0x23u + static_cast<u32>(otherNode[0x08]) + 0x1a0u];
    const u32 fnAddr = readU32(tbl + agentIdx * 0x14u + fnOffset);
    callVoid(fnAddr, cdBody, otherBody, collisionTable, outArg);
}

[[maybe_unused]] inline void dispatchCollisionBounds(u8* self, u8* body, u8* vecA, u8* vecB,
                                                     u8* target, u8* extraA, u8* extraB,
                                                     u32 bodyOffB, u32 bodyOffA) {
    callVoid(0x0405f55cu, self + 0xc0u, target);
    callVoid(0x0405c160u, self, vecA, vecB);
    callVoid(0x03fa2df4u, self + 0x50u, vecB, body + bodyOffB);
    callVoid(0x03fa2df4u, self + 0x40u, vecA, body + bodyOffA);
    callVoid(0x0405be60u, self, extraA, extraB);
    callVoid(0x0405bef8u, self, extraA, extraB);
    callVoid(readU32(readPtr(target) + 0x9cu), target, self + 0x40u, self + 0x50u,
             readGuestU32(0x103fca6cu), extraA, extraB);
}

[[maybe_unused]] inline u8* createCollisionDispatcher(u8* bodyA, u8* bodyB, u8* input, u32 initFn,
                                                      u32 vtblAddr) {
    if (input == nullptr) {
        return callPtr(0x040320d8u, nullptr, bodyA, bodyB, nullptr);
    }
    u8* obj = allocFromHkTlsHeap(0x80u);
    if (obj != nullptr) {
        callVoid(initFn, obj, bodyA, bodyB, input);
        writeU32(obj + 0x00u, vtblAddr);
    }
    return obj;
}

[[maybe_unused]] inline u8* createReflectedBridge(u8* paramObj, u32 extraArgAddr, u32 vtbl0,
                                                  u32 vtbl7, u32 vtbl8, u32 vtbl10) {
    u8* obj = allocFromHkTlsHeap(0x34u);
    if (obj != nullptr) {
        callVoid(0x041a190cu, obj, paramObj, readGuestU32(extraArgAddr));
        writeU32(obj + 0x00u, vtbl0);
        writeU32(obj + 0x1cu, vtbl7);
        writeU32(obj + 0x20u, vtbl8);
        writeU32(obj + 0x28u, vtbl10);
        return obj + 0x08u;
    }
    return nullptr;
}

} // namespace

namespace hk {

void processBroadphaseAgent_04089b40(u32 unused0, u8* agent, u8* bodyInfo, u8* outList) {
    (void)unused0;
    writePtr(outList + 0x00u, outList + 0x10u);
    const u32 defaultFloatBits = readGuestU32(0x1040a46cu);
    writeU32(outList + 0x3080u, 0u);
    writeU32(outList + 0x3030u, defaultFloatBits);

    u8* tableBase = readPtr(bodyInfo);
    writePtr(bodyInfo + 0x60u, tableBase + 0x1f10u);
    const s32 slotOff = static_cast<s32>(static_cast<s8>(agent[0x0c])) * 64;
    writeU32(bodyInfo + 0x18u, readU32(tableBase + slotOff + 0x1ee0));

    u8* collector = readPtr(agent + 0x08u);
    callVoid(0x03ff4becu, agent, bodyInfo, outList, collector);

    if (readGuestS32(0x1047ff84u) != 1 && readPtr(outList) != outList + 0x10u) {
        u8* target = readPtr(agent + 0x08u);
        callVoid(readU32(readPtr(target) + 0x44u), target, readU32(agent + 0x10u),
                 readU32(agent + 0x14u), bodyInfo, outList);
    }
}

void dispatchShapePenetration_04050278(u8* bodyA, u8* bodyB, u8* collisionTable, u8* extra) {
    botw::GuestLocal<std::array<u8, 12>> outCfgBuf{};
    u8* outCfg = outCfgBuf.ptr()->data();
    writeU32(outCfg + 0x00u, readGuestU32(0x1040641cu));
    writeU32(outCfg + 0x04u, 0x1040630cu);
    writePtr(outCfg + 0x08u, extra);
    dispatchTransformedBodyPair(bodyB, bodyA, collisionTable, 0xb3cu, outCfg);
}

void dispatchShapeClosestPoints_040501a8(u8* bodyA, u8* bodyB, u8* collisionTable, u8* extra) {
    botw::GuestLocal<std::array<u8, 12>> outCfgBuf{};
    u8* outCfg = outCfgBuf.ptr()->data();
    outCfg[0x00] = 0u;
    writeU32(outCfg + 0x04u, 0x1040634cu);
    writePtr(outCfg + 0x08u, extra);
    dispatchTransformedBodyPair(bodyB, bodyA, collisionTable, 0xb38u, outCfg);
}

void freePooledBlock_03f7d748(u8* mgr, u8* ptr, s32 size) {
    if (ptr == nullptr) {
        return;
    }
    callVoid(kCafeOsFastMutexLockAddr, mgr + 0x08u);
    if (size < 0x281) {
        const s32 bucketIdx = (size + 15) >> 4;
        u8* bucket = readPtr(mgr + static_cast<s32>(static_cast<u32>(bucketIdx) << 2u) + 0x80);
        const s32 prevCount = readS32(bucket + 0x34u);
        writeS32(bucket + 0x34u, prevCount + 1);
        writeU32(ptr, readU32(bucket));
        writePtr(bucket, ptr);
        const s32 newCount = readS32(bucket + 0x34u);
        const s32 elemSize = readS32(bucket + 0x04u);
        writeS32(mgr + 0x34u, readS32(mgr + 0x34u) + (newCount - prevCount) * elemSize);
        callVoid(kCafeOsFastMutexUnlockAddr, mgr + 0x08u);
    } else {
        u8* fallback = readPtr(mgr + 0x3cu);
        callVoid(readU32(readPtr(fallback) + 0x1cu), fallback, ptr, size);
        callVoid(kCafeOsFastMutexUnlockAddr, mgr + 0x08u);
    }
}

void dispatchShapeLinearCast_0404f888(u8* bodyA, u8* bodyB, u8* collisionTable, u8* param3,
                                      u8* param4) {
    botw::GuestLocal<std::array<u8, 64>> xformBuf{};
    botw::GuestLocal<std::array<u8, 16>> cdBodyBuf{};
    u8* xform = xformBuf.ptr()->data();
    u8* cdBody = cdBodyBuf.ptr()->data();

    u8* nodeA = readPtr(bodyA);
    callVoid(0x03f9f7a8u, xform, readPtr(bodyA + 0x08u), nodeA + 0x30u);

    u8* shapeA = readPtr(nodeA + 0x14u);
    writePtr(cdBody + 0x00u, shapeA);
    writeU32(cdBody + 0x04u, 0u);
    writePtr(cdBody + 0x08u, xform);
    writePtr(cdBody + 0x0cu, bodyA);

    u8* nodeB = readPtr(bodyB);
    u8* tbl = readPtr(collisionTable);
    const u32 agentIdx =
        tbl[static_cast<u32>(shapeA[0x08]) * 0x23u + static_cast<u32>(nodeB[0x08]) + 0x1a0u];
    callVoid(readU32(tbl + agentIdx * 0x14u + 0xb40u), cdBody, bodyB, collisionTable, param3,
             param4);
}

void dispatchBodyBoundsA_0405a5f0(u8* self, u8* body, u8* vecA, u8* vecB, u8* target, u8* extraA,
                                  u8* extraB) {
    dispatchCollisionBounds(self, body, vecA, vecB, target, extraA, extraB, 0x30u, 0x20u);
}

void dispatchBodyBoundsB_0405c1e4(u8* self, u8* body, u8* vecA, u8* vecB, u8* target, u8* extraA,
                                  u8* extraB) {
    dispatchCollisionBounds(self, body, vecA, vecB, target, extraA, extraB, 0x90u, 0x50u);
}

void dispatchBodyBoundsC_0405ca48(u8* self, u8* body, u8* vecA, u8* vecB, u8* target, u8* extraA,
                                  u8* extraB) {
    dispatchCollisionBounds(self, body, vecA, vecB, target, extraA, extraB, 0x90u, 0x50u);
}

u8* initReflectedFieldBase_041a190c(u8* self, u8* paramObj, u32 fieldDesc) {
    if (self == nullptr) {
        self = allocFromHkTlsHeap(0x34u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x0419d40cu, self, paramObj);
    const u32 extra = readGuestU32(0x10410668u);
    writeU32(self + 0x00u, 0x10410744u);
    writeU32(self + 0x30u, fieldDesc);
    writeU32(self + 0x20u, 0x104107f4u);
    writeU32(self + 0x2cu, extra);
    writeU32(self + 0x28u, 0x10410814u);
    writeU32(self + 0x1cu, 0x104107acu);
    return self;
}

u8* createCollisionDispatcherA_04032518(u8* bodyA, u8* bodyB, u32 unused2, u8* input) {
    (void)unused2;
    if (input == nullptr) {
        return callPtr(0x040320d8u, nullptr, bodyA, bodyB, nullptr);
    }
    u8* obj = allocFromHkTlsHeap(0x80u);
    if (obj != nullptr) {
        callVoid(0x040320d8u, obj, bodyA, bodyB, input);
        writeU32(obj + 0x30u, 0u);
        writeU32(obj + 0x00u, 0x10403b3cu);
    }
    return obj;
}

void dispatchShapePairA_0404f708(u8* bodyA, u8* bodyB, u8* collisionTable, u8* extra) {
    dispatchTransformedBodyPair(bodyA, bodyB, collisionTable, 0xb38u, extra);
}

void dispatchShapePairB_0404f7c8(u8* bodyA, u8* bodyB, u8* collisionTable, u8* extra) {
    dispatchTransformedBodyPair(bodyA, bodyB, collisionTable, 0xb3cu, extra);
}

u32 setupMemoryBudgetInfo_0410d9cc(u8* self, u32 unused1, u32 unused2, u8* outInfo) {
    (void)unused1;
    (void)unused2;
    const u32 initialVal = readU32(self + 0x0cu);
    writeU32(outInfo + 0x1cu, initialVal);
    writeU32(self + 0x08u, initialVal);

    const u32 tls = callU32(kCafeOsTlsGetAddr, kHkTlsKeyAddr);
    u8* router = readPtr(guestPtr(tls));
    u8* allocator = readPtr(router + 0x34u);

    botw::GuestLocal<std::array<u8, 4>> valBuf{};
    u8* localVal = valBuf.ptr()->data();
    writeU32(localVal, initialVal);
    const u32 res = callU32(readU32(readPtr(allocator) + 0x24u), allocator, localVal);

    writeU32(self + 0x08u, readU32(localVal));
    writeU32(outInfo + 0x18u, res);
    writeU32(outInfo + 0x0cu, 1000u);
    writeU32(outInfo + 0x14u, 4u);
    writeU32(outInfo + 0x04u, 1000u);
    writeU32(outInfo + 0x24u, 0x1040d488u);
    writeU32(outInfo + 0x20u, 0x1040d470u);
    writeU32(outInfo + 0x00u, 3u);
    writeU32(outInfo + 0x10u, 3u);
    writeU32(outInfo + 0x08u, 1000u);
    return 0u;
}

u8* initThreadSafeLogBuffer_03f98e10(u8* self) {
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x00u, 0x103fe93cu);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x0cu, 0u);

    u8* arr = self + 0x18u;
    writeU32(arr + 0x04u, 0u);
    writeU32(arr + 0x08u, 0x80000040u);
    writePtr(arr + 0x00u, self + 0x24u);

    callVoid(kCafeOsFastMutexInitAddr, self + 0x224u, guestPtr(0x103fe928u));
    return self;
}

u8* createCollisionDispatcherB_04040210(u8* bodyA, u8* bodyB, u32 unused2, u8* input) {
    (void)unused2;
    return createCollisionDispatcher(bodyA, bodyB, input, 0x0403246cu, 0x10404930u);
}

void dispatchNarrowphaseQuery_04050514(u8* self, u8* otherBody, u8* body, u8* collisionTable,
                                       u8* extra) {
    botw::GuestLocal<std::array<u8, 12>> outCfgBuf{};
    botw::GuestLocal<std::array<u8, 64>> xformBuf{};
    botw::GuestLocal<std::array<u8, 16>> cdBodyBuf{};

    u8* outCfg = outCfgBuf.ptr()->data();
    outCfg[0x00] = 0u;
    writeU32(outCfg + 0x04u, 0x1040634cu);
    writePtr(outCfg + 0x08u, extra);

    u8* node = readPtr(body);
    u8* xform = xformBuf.ptr()->data();
    callVoid(0x03f9f7a8u, xform, readPtr(body + 0x08u), node + 0x30u);

    u8* cdBody = cdBodyBuf.ptr()->data();
    writePtr(cdBody + 0x00u, readPtr(node + 0x14u));
    writeU32(cdBody + 0x04u, 0u);
    writePtr(cdBody + 0x08u, xform);
    writePtr(cdBody + 0x0cu, body);

    u8* target = readPtr(self + 0x0cu);
    callVoid(readU32(readPtr(target) + 0x2cu), target, cdBody, otherBody, collisionTable, outCfg);
}

u8* createReflectedBridgeA_0419d6d4(u8* paramObj) {
    return createReflectedBridge(paramObj, 0x103fca78u, 0x10410248u, 0x104102b8u, 0x10410300u,
                                 0x10410320u);
}

u8* createReflectedBridgeB_041a3f9c(u8* paramObj) {
    return createReflectedBridge(paramObj, 0x103fca84u, 0x10410bbcu, 0x10410c2cu, 0x10410c74u,
                                 0x10410c94u);
}

u8* createReflectedBridgeC_041a5014(u8* paramObj) {
    u8* obj = allocFromHkTlsHeap(0x30u);
    if (obj != nullptr) {
        callVoid(0x0419d40cu, obj, paramObj);
        writeU32(obj + 0x00u, 0x10410ea4u);
        writeU32(obj + 0x1cu, 0x10410f14u);
        writeU32(obj + 0x20u, 0x10410de4u);
        writeU32(obj + 0x28u, 0x10410e04u);
        writeU32(obj + 0x2cu, 0x10410e24u);
        return obj + 0x08u;
    }
    return nullptr;
}

u8* createReflectedBridgeD_041a632c(u8* paramObj) {
    u8* obj = allocFromHkTlsHeap(0x34u);
    if (obj != nullptr) {
        callVoid(0x0419d40cu, obj, paramObj);
        writeU32(obj + 0x1cu, 0x1041114cu);
        writeU32(obj + 0x30u, readGuestU32(0x104110e0u));
        writeU32(obj + 0x28u, 0u);
        writeU32(obj + 0x20u, 0x10411194u);
        writeU32(obj + 0x2cu, 0u);
        writeU32(obj + 0x00u, 0x104110f4u);
        return obj + 0x08u;
    }
    return nullptr;
}

void initDefaultArraySlot_040531a8(u8* arr) {
    u32 cap = readU32(arr + 0x08u) & 0x3fffffffu;
    writeU32(arr + 0x04u, 0u);
    u32 size = 0u;
    if (cap < 4u) {
        u32 newCap = cap << 1u;
        if (newCap < 4u) {
            newCap = 4u;
        }
        callVoid(0x03f7657cu, guestPtr(0x105baf54u), arr, newCap, 4u);
        size = readU32(arr + 0x04u);
        cap = readU32(arr + 0x08u) & 0x3fffffffu;
    }
    if (size == cap) {
        callVoid(0x03f76650u, guestPtr(0x105baf54u), arr, 4u);
    }
    writeU32(arr + 0x04u, readU32(arr + 0x04u) + 1u);

    u8* node = allocFromHkTlsHeap(0x200u);
    if (node != nullptr) {
        writeU32(node + 0x00u, 0u);
    }
    writePtr(readPtr(arr), node);
    writeU32(node + 0x18u, 0xffffffffu);
    writeU32(node + 0x00u, 0x10u);
    writeU32(node + 0x14u, 0xffffffffu);
    node[0x10] = 1u;
    node[0x13] = 0x10u;
}

u8* createCollisionCacheNode_04085084(u32 ownerVal) {
    writeGuestU8(0x105bd50cu, 1u);
    u8* obj = allocFromHkTlsHeap(0x2cu);
    if (obj == nullptr) {
        return nullptr;
    }
    initHkObjectHeader(obj);
    writeU32(obj + 0x0cu, ownerVal);
    writeU32(obj + 0x00u, 0x1040a5b8u);
    const u32 valA = readGuestU32(0x1040a470u);
    obj[0x10] = 1u;
    const u32 valB = readGuestU32(0x1040a45cu);
    writeU32(obj + 0x20u, valA);
    writeU32(obj + 0x18u, valB);
    writeU32(obj + 0x14u, valB);
    writeU32(obj + 0x08u, 0u);
    writeU32(obj + 0x24u, readGuestU32(0x1040a474u));
    writeU32(obj + 0x28u, 0u);
    return obj;
}

u8* createVariantPairObj_04201e6c(u8* self, const u8* srcA, const u8* srcB, const u8* srcC) {
    const u32 valC = readU32(srcC);
    if (self == nullptr) {
        self = allocFromHkTlsHeap(0x18u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initHkObjectHeader(self);
    writeU32(self + 0x00u, 0x10416adcu);
    writeU32(self + 0x08u, readU32(srcA));
    writeU32(self + 0x0cu, readU32(srcB));
    writeU32(self + 0x10u, valC);
    self[0x14] = static_cast<u8>(self[0x09] != self[0x0d]);
    return self;
}

u8* initTaggedResourceNode_042d85b0(u8* self, u16 tagA, u16 tagB, u32 payload) {
    if (self == nullptr) {
        self = allocFromHkTlsHeap(0x20u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initHkObjectHeader(self);
    writeU16(self + 0x08u, tagA);
    writeU16(self + 0x0au, tagB);
    writeU32(self + 0x00u, 0x1043d67cu);
    writeU16(self + 0x18u, 0x8000u);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x10u, 0xfffffff1u);
    writeU32(self + 0x0cu, payload);
    callVoid(0x03fa5530u, self + 0x10u);
    return self;
}

u8* initSolverDefaults_03ed3690(u8* self) {
    if (self == nullptr) {
        self = allocFromHkTlsHeap(0x24u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initHkObjectHeader(self);
    const u32 val14 = readGuestU32(0x103f8814u);
    self[0x21] = 0u;
    writeU32(self + 0x18u, val14);
    self[0x20] = 1u;
    self[0x22] = 1u;
    writeU32(self + 0x08u, readGuestU32(0x103f8808u));
    writeU32(self + 0x0cu, 8u);
    writeU32(self + 0x10u, readGuestU32(0x103f880cu));
    writeU32(self + 0x1cu, val14);
    writeU32(self + 0x00u, 0x103f8838u);
    writeU32(self + 0x14u, readGuestU32(0x103f8810u));
    return self;
}

bool checkCollisionGroupFilter_0403141c(const u8* filter, const u8* bodyA, u8* bodyB, u32 key) {
    const u32 infoB = callU32(readU32(readPtr(bodyB) + 0x2cu), bodyB, key);
    const u32 infoA = readU32(bodyA + 0x20u);
    if (((infoA ^ infoB) & 0xffff0000u) == 0u && (infoA & 0xffff0000u) != 0u) {
        if (((infoA >> 5u) & 0x1fu) == ((infoB >> 10u) & 0x1fu)) {
            return false;
        }
        if (((infoB >> 5u) & 0x1fu) == ((infoA >> 10u) & 0x1fu)) {
            return false;
        }
        return true;
    }
    const u32 mask = readU32(filter + (infoA & 0x1fu) * 4u + 0x34u);
    return (mask & (1u << (infoB & 0x1fu))) != 0u;
}

u8* initStreamDescriptor_041d01c0(u8* self, u32 kind, u32 target, u32 flags) {
    if (self == nullptr) {
        self = allocFromHkTlsHeap(0x18u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x04211384u, self, 8u);
    initHkObjectHeader(self);
    writeU32(self + 0x10u, target);
    writeU32(self + 0x08u, flags);
    writeU32(self + 0x0cu, kind);
    writeU32(self + 0x14u, 1u);
    writeU32(self + 0x00u, 0x10415070u);
    return self;
}

u8* initJobDescriptor_03f78708(u8* self, u32 word0, u32 word1, u32 word2, u32 word3, u32 word4,
                               u32 word5, u32 word6, u32 word7, u32 word8, u32 word9, u32 word10,
                               u32 word11, u32 word12) {
    if (self == nullptr) {
        self = allocFromHkTlsHeap(0x30u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x24u, word10);
    writeU32(self + 0x10u, word5);
    writeU32(self + 0x1cu, word8);
    writeU32(self + 0x00u, word0);
    writeU32(self + 0x04u, word1);
    writeU32(self + 0x0cu, word4);
    writeU32(self + 0x18u, word7);
    writeU32(self + 0x14u, word6);
    writeU32(self + 0x20u, word9);
    writeU32(self + 0x08u, word2);
    writeU32(self + 0x28u, word11);
    writeU32(self + 0x2cu, word12);
    return self;
}

u8* initBasicConfigObj_0415bcc4(u8* self) {
    if (self == nullptr) {
        self = allocFromHkTlsHeap(0x18u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initHkObjectHeader(self);
    self[0x15] = 0u;
    self[0x14] = 1u;
    writeU32(self + 0x10u, readGuestU32(0x1040e184u));
    writeU32(self + 0x00u, 0x1040e19cu);
    writeU32(self + 0x08u, readGuestU32(0x1040e17cu));
    writeU32(self + 0x0cu, readGuestU32(0x1040e180u));
    self[0x16] = 0u;
    return self;
}

void logLabeledStringEntry_03a1bc78(u32 unused0, s32 idx, u8* strArg, s32 enabled) {
    (void)unused0;
    if (enabled == 0) {
        return;
    }
    botw::GuestLocal<std::array<u8, 1036>> fixedStrBuf{};
    botw::GuestLocal<std::array<u8, 1036>> tmpStrBuf{};
    u8* fixedStr = fixedStrBuf.ptr()->data();
    writePtr(fixedStr + 0x00u, fixedStr + 0x0cu);
    writeU32(fixedStr + 0x04u, 0x10263950u);
    writeU32(fixedStr + 0x08u, 0x400u);
    callVoid(0x030b0fbcu, fixedStr);
    *readPtr(fixedStr + 0x00u) = readGuestU8(0x10263a00u);
    writeU32(fixedStr + 0x04u, 0x10359538u);

    callVoid(readU32(readPtr(strArg + 0x04u) + 0x1cu), strArg);
    u8* tmp = tmpStrBuf.ptr()->data();
    callVoid(0x03a1c10cu, tmp, guestPtr(0x1035991cu),
             readGuestU32(0x1047e444u + (static_cast<u32>(idx) << 2u)), readU32(strArg));
    callVoid(0x03a1bb74u, fixedStr, tmp);
}

s32 readCheckedChannelState_03c9839c(u8* ctx, u32 mode, u32 channelIdx, u32 outPtr) {
    botw::GuestLocal<std::array<u8, 8>> tmpBuf{};
    u8* tmp = tmpBuf.ptr()->data();
    writeU32(tmp + 0x00u, 0u);
    writeU32(tmp + 0x04u, 0u);
    u8* sub = callPtr(0x03c96bbcu, ctx, mode);
    const s32 res = static_cast<s32>(callU32(0x03c98020u, ctx, 2u, tmp));
    if (res == 0 && static_cast<s32>(callU32(readU32(readPtr(sub + 0x18u) + 0x3cu), sub, channelIdx,
                                             outPtr)) != 0) {
        return static_cast<s32>(0xff676988u);
    }
    return res;
}

u32 seekStreamPosition_03c2c1e0(u8* self, s32 offset, u32 origin) {
    if (callU32(0x03c2be5cu, self, offset, origin) == 0u) {
        return callU32(0x03c163dcu, self, offset);
    }
    if (origin == 0u) {
        writeS32(self + 0x9cu, offset);
        return 1u;
    }
    if (origin == 1u) {
        writeS32(self + 0x9cu, readS32(self + 0x9cu) + offset);
        return 1u;
    }
    if (origin == 2u) {
        const s32 length = static_cast<s32>(callU32(readU32(readPtr(self + 0x0cu) + 0x8cu), self));
        writeS32(self + 0x9cu, length - offset);
        return 1u;
    }
    return 0u;
}

u32 advanceStreamCursor_03c3d570(u8* self) {
    u8* header = readPtr(self + 0x18u);
    if (header[0x08] != 0u) {
        const u32 val = readU32(header + 0x0cu);
        writeU32(self + 0x300u, val);
        writeU32(self + 0x2fcu, val);
        writeU32(self + 0x304u, readU32(header + 0x10u));
        return 1u;
    }
    const u32 cb = readU32(self + 0x38u);
    if (self[0x2f6] != 0u && cb != 0u) {
        botw::GuestLocal<std::array<u8, 4>> localValBuf{};
        u8* localVal = localValBuf.ptr()->data();
        writeU32(localVal, readU32(self + 0x2f8u));
        if (callU32(cb, localVal, readU32(self + 0x3cu)) != 0u) {
            writeU32(self + 0x2f8u, readU32(localVal));
            callVoid(0x03c3ce60u, self);
            writeU32(self + 0x2fcu, readU32(self + 0x300u));
            return 1u;
        }
    }
    writeU32(self + 0x2fcu, readU32(self + 0x304u));
    return 0u;
}

void buildDescriptorBlock_03c5f490(u8* self, u8* outSlot, const u8* desc) {
    callVoid(0x03c5f418u, self, outSlot, desc);
    const u32 basePtr = readU32(desc + 0x10u);
    const u32 endPtr = basePtr + static_cast<u32>(readU16(desc + 0x1au)) * 0x10u;
    if (basePtr != endPtr) {
        u8* obj = callPtr(readU32(readPtr(self) + 0x14u), self, 0x20u, 4u);
        if (obj != nullptr) {
            callVoid(0x03c5c3a8u, obj);
        }
        botw::GuestLocal<std::array<u8, 16>> argsBuf{};
        u8* args = argsBuf.ptr()->data();
        writeU32(args + 0x00u, readU32(self + 0x04u));
        writeU32(args + 0x04u, readU32(self + 0x08u));
        writeU32(args + 0x08u, readU32(self + 0x0cu));
        writeU32(args + 0x0cu, readU32(self + 0x10u));
        callVoid(0x03c5cb4cu, obj, args, desc);
        writePtr(outSlot + 0x04u, obj);
        outSlot[0x13] = 1u;
    }
}

void configureDecoderMode_03c8b730(u8* self, u32 mode) {
    u8* state = readPtr(self + 0x1c4u);
    if (mode != 0u) {
        if (mode == 2u) {
            writeU32(state + 0x04u, 0x03c8b708u);
        } else {
            u8* errObj = readPtr(self);
            writeU32(errObj + 0x14u, 3u);
            callVoid(readU32(errObj), self);
        }
        return;
    }
    if (readU32(readPtr(self + 0x1e0u) + 0x08u) == 0u) {
        writeU32(state + 0x30u, 0u);
        writeU32(state + 0x34u, 0u);
        writeU32(state + 0x04u, 0x03c8b654u);
        return;
    }
    writeU32(state + 0x04u, 0x03c8b4a4u);
    callVoid(0x03c8b1d0u, self);
    writeU32(state + 0x30u, 0u);
    writeU32(state + 0x4cu, 0u);
    writeU32(state + 0x40u, 0u);
    writeU32(state + 0x44u, 0u);
    writeU32(state + 0x34u, 0u);
}

void resetShaderSlot_03b63330(u8* mgr, u8* entry) {
    botw::GuestLocal<std::array<u8, 80>> savedBuf{};
    callVoid(0x03b684d4u, entry + 0x34u);
    callVoid(0x03b684d4u, entry + 0x44u);
    callVoid(0x03b684d4u, entry + 0x54u);
    const u32 child = readU32(entry + 0x24u);
    if (child != 0u) {
        writeS32(mgr + 0x6c8u, readS32(mgr + 0x6c8u) - 1);
        u8* pool = readPtr(mgr + 0x6c0u);
        callVoid(readU32(readPtr(pool) + 0x1cu), pool, child);
    }
    u8* saved = savedBuf.ptr()->data();
    callVoid(kCafeOsBlockMoveAddr, saved, readPtr(entry + 0x04u), 0x50u, 0u);
    writeU32(entry + 0x0cu, 0x750u);
    writeU32(entry + 0x08u, readU32(entry + 0x04u));
    entry[0x10] = 0u;
    callVoid(0x03b68578u, entry + 0x08u);
    callVoid(kCafeOsBlockMoveAddr, readPtr(entry + 0x04u), saved, 0x50u, 0u);
}

void initFetchShaderMemory_03b65274(u8* self, u8* heap) {
    callVoid(kCafeOsGx2CalcFetchShaderSizeExAddr, readU32(self + 0x2cu), 0u, 0u);
    const u32 size = callU32(kCafeOsGx2CalcFetchShaderSizeExAddr, readU32(self + 0x2cu), 0u, 0u);
    u8* buf = callPtr(readU32(readPtr(heap) + 0x14u), heap, size, 0x100u);
    writePtr(self + 0x28u, buf);
    callVoid(kCafeOsGx2InitFetchShaderExAddr, self + 0x08u, buf, readU32(self + 0x2cu),
             self + 0x30u, 0u, 0u);
    const u32 flushSize =
        callU32(kCafeOsGx2CalcFetchShaderSizeExAddr, readU32(self + 0x2cu), 0u, 0u);
    callVoid(kCafeOsDcFlushRangeAddr, readPtr(self + 0x28u), flushSize);
    self[0x4b0] = 1u;
}

void createAudioPlayerBinding_03bb16d4(u8* self, const u8* desc, u8* heap) {
    writeU32(self + 0x10u, readU32(desc + 0x04u));
    u8* raw = callPtr(0x0308e5a0u, 0xb4u, heap, 4u);
    u8* player = nullptr;
    if (raw != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> argsBuf{};
        u8* args = argsBuf.ptr()->data();
        writeU32(args + 0x00u, readU32(desc + 0x04u));
        writeU32(args + 0x04u, readU32(desc + 0x08u));
        player = callPtr(0x03bb3138u, raw, args + 0x00u, args + 0x04u);
    }
    writePtr(self + 0x18u, player);
    writeU32(self + 0x14u, readU32(desc + 0x00u));
    callVoid(readU32(readPtr(self + 0x08u) + 0x14u), self, desc + 0x0cu);
    callVoid(0x03bb3278u, readPtr(self + 0x18u), desc + 0x14u, self, heap);
}

void unlinkAndRecycleNode_03bd2084(u8* mgr, u8* node) {
    if (readU32(mgr + 0x24u) != 0u) {
        callVoid(0x030bb668u, mgr + 0x2cu);
        const s32 idx = static_cast<s32>(callU32(0x0308e978u, mgr + 0x14u, node + 0x4cu));
        if (idx > -1) {
            callVoid(0x0308e808u, node + 0x4cu);
            writeS32(mgr + 0x1cu, readS32(mgr + 0x1cu) - 1);
            callVoid(readU32(readPtr(node + 0x48u) + 0x0cu), node, 2u);
            writeU32(node + 0x00u, readU32(mgr + 0x20u));
            writePtr(mgr + 0x20u, node);
        }
        callVoid(0x030bb69cu, mgr + 0x2cu);
    }
}

void resolveStringEntry_03bdf100(const u8* self, u8* dst, u32 key, u8* strArg) {
    const u8* entry = callPtr(0x03bdf0d8u, self, key);
    callVoid(readU32(readPtr(strArg + 0x04u) + 0x1cu), strArg);

    botw::GuestLocal<std::array<u8, 8>> tmpBuf{};
    u8* tmp = tmpBuf.ptr()->data();
    const u32 base = readU32(self + 0x04u);
    callVoid(0x03bde188u, tmp, base + readU32(entry + 0x00u), readU32(strArg));

    const s32 off = readS32(entry + 0x04u);
    if (off == -1) {
        callVoid(0x03bdd65cu, dst, 0u, tmp);
    } else {
        callVoid(0x03bdd65cu, dst, base + static_cast<u32>(off), tmp);
    }
}

void initAudioComponent_03bbeaac(u8* self, u32 unused1, u8* heap) {
    (void)unused1;
    if (self[0x54] == 0u) {
        callVoid(readU32(readPtr(self + 0x08u) + 0x14u), self);
        u8* buf0 = callPtr(0x0308e5b4u, 0x40u, heap, 0x20u);
        writePtr(self + 0xdcu, buf0);
        u8* sub0 = buf0 != nullptr ? callPtr(0x03bab888u, buf0) : nullptr;
        writePtr(self + 0xd8u, sub0);

        u8* buf1 = callPtr(0x0308e5a0u, 0x34u, heap, 4u);
        u8* sub1 = buf1 != nullptr ? callPtr(0x03bc26c4u, buf1, self + 0x38u) : nullptr;
        writePtr(self + 0x58u, sub1);

        u8* buf2 = callPtr(0x0308e5a0u, 0x58u, heap, 4u);
        u8* sub2 = buf2 != nullptr ? callPtr(0x03bbf658u, buf2) : nullptr;
        writePtr(self + 0xf4u, sub2);

        callVoid(0x03bbf7b8u, sub2, self, heap);
        callVoid(0x03bbe694u, self);
        self[0x54] = 1u;
    }
}

u32 validateOrBindSymbol_03b9a5cc(u8* entry, u32 arg) {
    if (arg == 0u) {
        u8* state = readPtr(entry + 0x04u);
        u8* owner = readPtr(state + 0x10u);
        u8* ctx = readPtr(readPtr(owner + 0x18u) + 0x0cu);
        u8* sub = callPtr(readU32(readPtr(ctx + 0x10u) + 0x14u), ctx);
        const u32 ok = callU32(0x03b97bacu, sub, readPtr(entry));
        if (((readU32(state) >> 3u) & 1u) != 0u || ok == 0u) {
            callVoid(0x03ba13b4u, owner, state, guestPtr(0x103c6b48u), readU32(readPtr(entry)));
            return 0u;
        }
    } else {
        if (callU32(0x03ba3900u, entry, arg, 0u) == 0u) {
            return 0u;
        }
    }
    return 1u;
}

u32 allocShaderSlot_03b66018(u8* self, u8* heap, u32 descData, s32 idx, u32 stageMask, u32 flags) {
    if (readU32(readPtr(self + 0x68u) + static_cast<s32>(static_cast<u32>(idx) << 2u)) != 0u) {
        botw::abi::call<void>(0x03b65f64, self, heap, idx);
        callVoid(0x03b5b5acu, guestPtr(0x103a6630u), idx);
    }
    u8* mem = callPtr(readU32(readPtr(heap) + 0x14u), heap, 0x6f0u, 0x80u);
    if (mem == nullptr) {
        return 0u;
    }
    u8* created = callPtr(0x03b63208u, mem, heap, descData, idx, self, stageMask, flags);
    writePtr(readPtr(self + 0x68u) + static_cast<s32>(static_cast<u32>(idx) << 2u), created);
    return 1u;
}

BOTW_EXPORT(0x04089b40, &hk::processBroadphaseAgent_04089b40);
BOTW_EXPORT(0x04050278, &hk::dispatchShapePenetration_04050278);
BOTW_EXPORT(0x040501a8, &hk::dispatchShapeClosestPoints_040501a8);
BOTW_EXPORT(0x03f7d748, &hk::freePooledBlock_03f7d748);
BOTW_EXPORT(0x0404f888, &hk::dispatchShapeLinearCast_0404f888);
BOTW_EXPORT(0x0405a5f0, &hk::dispatchBodyBoundsA_0405a5f0);
BOTW_EXPORT(0x0405c1e4, &hk::dispatchBodyBoundsB_0405c1e4);
BOTW_EXPORT(0x0405ca48, &hk::dispatchBodyBoundsC_0405ca48);
BOTW_EXPORT(0x041a190c, &hk::initReflectedFieldBase_041a190c);
BOTW_EXPORT(0x04032518, &hk::createCollisionDispatcherA_04032518);
BOTW_EXPORT(0x0404f708, &hk::dispatchShapePairA_0404f708);
BOTW_EXPORT(0x0404f7c8, &hk::dispatchShapePairB_0404f7c8);
BOTW_EXPORT(0x0410d9cc, &hk::setupMemoryBudgetInfo_0410d9cc);
BOTW_EXPORT(0x03f98e10, &hk::initThreadSafeLogBuffer_03f98e10);
BOTW_EXPORT(0x04040210, &hk::createCollisionDispatcherB_04040210);
BOTW_EXPORT(0x04050514, &hk::dispatchNarrowphaseQuery_04050514);
BOTW_EXPORT(0x0419d6d4, &hk::createReflectedBridgeA_0419d6d4);
BOTW_EXPORT(0x041a3f9c, &hk::createReflectedBridgeB_041a3f9c);
BOTW_EXPORT(0x041a5014, &hk::createReflectedBridgeC_041a5014);
BOTW_EXPORT(0x041a632c, &hk::createReflectedBridgeD_041a632c);
BOTW_EXPORT(0x040531a8, &hk::initDefaultArraySlot_040531a8);
BOTW_EXPORT(0x04085084, &hk::createCollisionCacheNode_04085084);
BOTW_EXPORT(0x04201e6c, &hk::createVariantPairObj_04201e6c);
BOTW_EXPORT(0x042d85b0, &hk::initTaggedResourceNode_042d85b0);
BOTW_EXPORT(0x03ed3690, &hk::initSolverDefaults_03ed3690);
BOTW_EXPORT(0x0403141c, &hk::checkCollisionGroupFilter_0403141c);
BOTW_EXPORT(0x041d01c0, &hk::initStreamDescriptor_041d01c0);
BOTW_EXPORT(0x03f78708, &hk::initJobDescriptor_03f78708);
BOTW_EXPORT(0x0415bcc4, &hk::initBasicConfigObj_0415bcc4);
BOTW_EXPORT(0x03a1bc78, &hk::logLabeledStringEntry_03a1bc78);
BOTW_EXPORT(0x03c9839c, &hk::readCheckedChannelState_03c9839c);
BOTW_EXPORT(0x03c2c1e0, &hk::seekStreamPosition_03c2c1e0);
BOTW_EXPORT(0x03c3d570, &hk::advanceStreamCursor_03c3d570);
BOTW_EXPORT(0x03c5f490, &hk::buildDescriptorBlock_03c5f490);
BOTW_EXPORT(0x03c8b730, &hk::configureDecoderMode_03c8b730);
BOTW_EXPORT(0x03b63330, &hk::resetShaderSlot_03b63330);
BOTW_EXPORT(0x03b65274, &hk::initFetchShaderMemory_03b65274);
BOTW_EXPORT(0x03bb16d4, &hk::createAudioPlayerBinding_03bb16d4);
BOTW_EXPORT(0x03bd2084, &hk::unlinkAndRecycleNode_03bd2084);
BOTW_EXPORT(0x03bdf100, &hk::resolveStringEntry_03bdf100);
BOTW_EXPORT(0x03bbeaac, &hk::initAudioComponent_03bbeaac);
BOTW_EXPORT(0x03b9a5cc, &hk::validateOrBindSymbol_03b9a5cc);
BOTW_EXPORT(0x03b66018, &hk::allocShaderSlot_03b66018);

} // namespace hk
