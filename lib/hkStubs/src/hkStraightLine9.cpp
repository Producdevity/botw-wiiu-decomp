#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kCafeOsBlockSetAddr = 0x04004fd8u;
[[maybe_unused]] constexpr u32 kCafeOsFastMutexInitAddr = 0x04005040u;
[[maybe_unused]] constexpr u32 kCafeOsFastMutexLockAddr = 0x04005048u;
[[maybe_unused]] constexpr u32 kCafeOsFastMutexUnlockAddr = 0x04005058u;
[[maybe_unused]] constexpr u32 kCafeOsCoreIdAddr = 0x04005070u;

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kDefaultVec3Addr = 0x10549dd0u;
[[maybe_unused]] constexpr u32 kCoreIndexTableAddr = 0x1054aba0u;

struct [[maybe_unused]] GuestVaList {
    u8 gpr;
    u8 fpr;
    std::array<u8, 2> pad;
    botw::be<u32> overflowArgArea;
    botw::be<u32> regSaveArea;
};

struct [[maybe_unused]] GuestRegSaveArea {
    std::array<botw::be<u32>, 8> gprs;
    std::array<botw::be<f64>, 8> fprs;
};

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 toGuestAddr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    (void)ptr;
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

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
    return std::bit_cast<f32>(readGuestU32(addr));
}

[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u64>(*botw::guest_to_host<botw::be<u64>>(addr));
#else
    (void)addr;
    return 0ull;
#endif
}

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
    return std::bit_cast<f64>(readGuestU64(addr));
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestPtr(u32 addr, const u8* val) {
    writeGuestU32(addr, toGuestAddr(val));
}

[[maybe_unused]] inline s8 readS8(const u8* ptr) { return static_cast<s8>(*ptr); }

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    botw::be<u16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
    const botw::be<u16> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    const botw::be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) { writeU32(ptr, std::bit_cast<u32>(val)); }

[[maybe_unused]] inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

[[maybe_unused]] inline void writePtr(u8* ptr, const u8* val) { writeU32(ptr, toGuestAddr(val)); }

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
    return static_cast<s32>(callU32(target, std::forward<Args>(args)...));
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

[[maybe_unused]] inline s32 ppcFctiwz(f64 val) {
    if (std::isnan(val)) {
        return static_cast<s32>(0x80000000u);
    }
    if (val >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (val <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline u8* initSingletonWrapper(u32 primaryGlobalAddr, u32 mirrorGlobalAddr,
                                                 u32 vtblAddr, u8* heap) {
    if (readGuestU32(primaryGlobalAddr) == 0u) {
        u8* obj = callPtr(0x0308e5b4u, 0x10u, heap, 4u);
        if (obj != nullptr) {
            callVoid(0x030a59d4u, obj, heap, 3u);
            writeU32(obj + 0x0cu, vtblAddr);
        }
        writeGuestPtr(primaryGlobalAddr, obj);
        writeGuestPtr(mirrorGlobalAddr, obj);
    }
    return readGuestPtr(primaryGlobalAddr);
}

[[maybe_unused]] inline u32 queryMappedRangeValue(u32 targetKey, u8* outValue, bool swapOrder) {
    botw::GuestLocal<std::array<u8, 24>> rangePair{};
    u8* const pairBuf = rangePair.ptr()->data();
    const u32 x = readGuestU32(kDefaultVec3Addr + 0x00u);
    const u32 y = readGuestU32(kDefaultVec3Addr + 0x04u);
    const u32 z = readGuestU32(kDefaultVec3Addr + 0x08u);
    writeU32(pairBuf + 0x00u, x);
    writeU32(pairBuf + 0x04u, y);
    writeU32(pairBuf + 0x08u, z);
    writeU32(pairBuf + 0x0cu, x);
    writeU32(pairBuf + 0x10u, y);
    writeU32(pairBuf + 0x14u, z);

    const s32 found = swapOrder ? callS32(0x030e1e64u, targetKey, pairBuf + 0x0cu, pairBuf + 0x00u)
                                : callS32(0x030e1e64u, targetKey, pairBuf + 0x00u, pairBuf + 0x0cu);
    if (found == 0) {
        return 0u;
    }
    writeU32(outValue, readU32(pairBuf + 0x04u));
    return 1u;
}

} // namespace

namespace hk {

u8* initMemorySystemRegistry_03f7ce84(u8* self) {
    writeU32(self + 0x00u, 0x103fd7e0u);
    writeU32(self + 0x04u, 0x103fd898u);
    callVoid(kCafeOsFastMutexInitAddr, self + 0x08u, guestPtr(0x103fd760u));
    writeU32(self + 0x3cu, 0u);
    writeU32(self + 0x40u, 0u);
    writeU32(self + 0x44u, 0x103ff110u);
    callVoid(0x03f7bfe4u, self + 0x48u);
    writeU32(self + 0x1c8u, 0u);
    callVoid(0x0420cbd8u, self + 0x1d4u, 0x29u, 0x38u, 0x03f7bfe4u);
    return self;
}

void setMemoryStreamBuffer_03f98ec8(u8* self, u8* buffer, u32 byteSize) {
    callVoid(kCafeOsFastMutexLockAddr, self + 0x224u);
    writePtr(self + 0x18u, self + 0x24u);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x20u, 0x80000040u);
    if (buffer == nullptr) {
        byteSize = 0u;
    }
    writeU32(self + 0x10u, 0u);
    writePtr(self + 0x04u, buffer);
    writeU32(self + 0x08u, toGuestAddr(buffer) + byteSize);
    writePtr(self + 0x0cu, buffer);
    callVoid(kCafeOsFastMutexUnlockAddr, self + 0x224u);
}

void dispatchCollisionSetup_04011824(u8* self) {
    botw::GuestLocal<std::array<u8, 48>> workBuf{};
    u8* const work = workBuf.ptr()->data();
    writeU32(work + 0x1cu, 0u);
    writeU32(work + 0x20u, 0u);
    writeU32(work + 0x24u, 0u);
    work[0x2cu] = 0u;
    work[0x2eu] = 0u;
    work[0x2du] = 0u;
    writeU32(work + 0x18u, 0u);
    callVoid(0x04035054u, work);
    writeU32(work + 0x28u, 0x040115c0u);
    callVoid(0x0401a800u, self, work, 0x17u, 0x12u);
}

void updatePairwiseSolverStep_0405be60(u8* self, u32 solverInput, u32 solverFlags) {
    const f32 stepA = readF32(self + 0x1cu) * readF32(self + 0x08u);
    callVoid(0x0405f564u, self + 0xc0u, self + 0x40u, self + 0x60u, readGuestU32(0x103fca6cu),
             solverInput, solverFlags, stepA);
    const f32 stepB = readF32(self + 0x1cu) * readF32(self + 0x08u);
    callVoid(0x0405f564u, self + 0xc0u, self + 0x50u, self + 0x90u, readGuestU32(0x103fcaacu),
             solverInput, solverFlags, stepB);
}

void appendTripletEntry_0406e1e0(u8* self, u32 firstWord, u32 secondWord, u32 thirdWord) {
    if (readU32(self + 0x30u) == (readU32(self + 0x34u) & 0x3fffffffu)) {
        callVoid(0x03f76650u, guestPtr(0x105baf54u), self + 0x2cu, 0x0cu);
    }
    const u32 index = readU32(self + 0x30u);
    writeU32(self + 0x30u, index + 1u);
    u8* const slot = guestPtr(readU32(self + 0x2cu) + index * 0x0cu);
    writeU32(slot + 0x00u, firstWord);
    writeU32(slot + 0x04u, secondWord);
    writeU32(slot + 0x08u, thirdWord);
}

void appendQuadWordEntry_042075b4(u8* array, const u8* element) {
    u32 count = readU32(array + 0x04u);
    if (count == (readU32(array + 0x08u) & 0x3fffffffu)) {
        callVoid(0x03f76650u, guestPtr(0x105baf54u), array, 0x10u);
        count = readU32(array + 0x04u);
    }
    u8* const slot = guestPtr(readU32(array + 0x00u) + count * 0x10u);
    writeU32(slot + 0x00u, readU32(element + 0x00u));
    writeU32(slot + 0x04u, readU32(element + 0x04u));
    writeU32(slot + 0x08u, readU32(element + 0x08u));
    writeU32(slot + 0x0cu, readU32(element + 0x0cu));
    writeU32(array + 0x04u, readU32(array + 0x04u) + 1u);
}

u8* formatStreamMessage_04217ed4(u8* self, const u8* fmt, u32 gpr2, u32 gpr3, u32 gpr4, u32 gpr5,
                                 u32 gpr6, u32 gpr7, f64 fpr0, f64 fpr1, f64 fpr2, f64 fpr3,
                                 f64 fpr4, f64 fpr5, f64 fpr6, f64 fpr7) {
    botw::GuestLocal<GuestRegSaveArea> regSave{};
    regSave.ptr()->gprs[0] = toGuestAddr(self);
    regSave.ptr()->gprs[1] = toGuestAddr(fmt);
    regSave.ptr()->gprs[2] = gpr2;
    regSave.ptr()->gprs[3] = gpr3;
    regSave.ptr()->gprs[4] = gpr4;
    regSave.ptr()->gprs[5] = gpr5;
    regSave.ptr()->gprs[6] = gpr6;
    regSave.ptr()->gprs[7] = gpr7;
    regSave.ptr()->fprs[0] = fpr0;
    regSave.ptr()->fprs[1] = fpr1;
    regSave.ptr()->fprs[2] = fpr2;
    regSave.ptr()->fprs[3] = fpr3;
    regSave.ptr()->fprs[4] = fpr4;
    regSave.ptr()->fprs[5] = fpr5;
    regSave.ptr()->fprs[6] = fpr6;
    regSave.ptr()->fprs[7] = fpr7;

    botw::GuestLocal<std::array<botw::be<u32>, 8>> overflowArea{};
    botw::GuestLocal<GuestVaList> vaList{};
    vaList.ptr()->gpr = 2u;
    vaList.ptr()->fpr = 0u;
    vaList.ptr()->pad = {0u, 0u};
    vaList.ptr()->overflowArgArea = toGuestAddr(reinterpret_cast<const u8*>(overflowArea.ptr()));
    vaList.ptr()->regSaveArea = toGuestAddr(reinterpret_cast<const u8*>(regSave.ptr()));

    callVoid(0x04217ebcu, self, fmt, vaList.ptr());
    return self;
}

void notifyBodyPairCollision_040c9a44(u8* self, u32 eventFlags, u32 userPayload) {
    u8* const bodyA = readPtr(self + 0x10u);
    u8* const bodyB = readPtr(self + 0x14u);

    botw::GuestLocal<std::array<u8, 32>> eventBuf{};
    u8* const event = eventBuf.ptr()->data();
    writeU16(event + 0x00u, 0xffffu);
    writeU32(event + 0x04u, userPayload);
    writePtr(event + 0x08u, bodyA);
    writePtr(event + 0x0cu, bodyB);
    writePtr(event + 0x14u, self);
    writeU32(event + 0x18u, eventFlags);

    callVoid(0x040a2c28u, readPtr(bodyA + 0x08u), event);
    if (readU16(bodyA + 0x204u) != 0u) {
        callVoid(0x040763a8u, bodyA, event);
    }
    if (readU16(bodyB + 0x204u) != 0u) {
        callVoid(0x040763a8u, bodyB, event);
    }
}

f64 convertU64ToF64_042113f0(u64 value) { return static_cast<f64>(value); }

u32 allocateAlignedRegion_0421784c(u8* self, u32 byteSize, u32 alignment) {
    const u32 curOffset = readU32(self + 0x28u);
    const u32 alignMask = alignment - 1u;
    const u32 alignedOffset = (curOffset + alignMask) & ~alignMask;
    const u32 nextOffset = alignedOffset + byteSize;
    if (readU32(self + 0x2cu) < nextOffset) {
        return 0u;
    }
    callVoid(0x04217d68u, self, curOffset, nextOffset - curOffset);
    writeU32(self + 0x28u, nextOffset);
    return alignedOffset;
}

void updateLockedTrackerEntry_03f7b4c8(u8* self, u32 entryId, const u8* activeFlag) {
    const u8 isActive = *activeFlag;
    u8* const mutex = self + 0x2cu;
    callVoid(kCafeOsFastMutexLockAddr, mutex);
    if (isActive == 0u) {
        callVoid(0x03e5b960u, self + 0x08u, guestPtr(0x105baf54u), entryId, 1u);
    } else {
        callVoid(0x03e72e88u, self + 0x08u, entryId);
    }
    callVoid(kCafeOsFastMutexUnlockAddr, mutex);
}

void releaseThreadSlotSignal_03f80b18(u8* self, u32 token) {
    callVoid(kCafeOsFastMutexLockAddr, self);
    u8* const state = readPtr(self + 0x2cu);
    writeU32(state + 0x20u, token);
    const s32 slotIdx = static_cast<s32>(readS8(self + 0x112u));
    u8* const counterPtr = state + 0x2au + slotIdx * 2;
    const u16 count = readU16(counterPtr);
    if (count != 0u) {
        writeU16(counterPtr, static_cast<u16>(count - 1u));
        const s32 activeIdx = static_cast<s32>(readS8(self + 0x112u));
        callVoid(0x03fa391cu, readPtr(self + activeIdx * 4 + 0x8cu), 1u);
    }
    callVoid(kCafeOsFastMutexUnlockAddr, self);
}

void notifyBodyPairTag_040c9758(u8* self, u16 tagValue, u32 eventFlags) {
    u8* const bodyA = readPtr(self + 0x10u);
    u8* const bodyB = readPtr(self + 0x14u);

    botw::GuestLocal<std::array<u8, 32>> eventBuf{};
    u8* const event = eventBuf.ptr()->data();
    writeU16(event + 0x00u, tagValue);
    writeU32(event + 0x04u, 0u);
    writePtr(event + 0x08u, bodyA);
    writePtr(event + 0x0cu, bodyB);
    writePtr(event + 0x14u, self);
    writeU32(event + 0x18u, eventFlags);

    callVoid(0x040a2c28u, readPtr(self + 0x0cu), event);
    if (readU16(bodyA + 0x204u) != 0u) {
        callVoid(0x040763a8u, bodyA, event);
    }
    if (readU16(bodyB + 0x204u) != 0u) {
        callVoid(0x040763a8u, bodyB, event);
    }
}

void bindTextureSamplerUnit_039da824(u8* self, u32 cmdList, const u8* unitInfo, u32 shaderStage) {
    if (callS32(0x039d9954u, self, cmdList, unitInfo, shaderStage) != 0) {
        const u8 unitIdx = unitInfo[0];
        if (callS32(0x039d99d8u, self, static_cast<u32>(unitIdx)) != 0) {
            callVoid(0x03ab5d58u, readPtr(self + 0x22cu), cmdList, static_cast<u32>(unitIdx),
                     shaderStage, 2u, 2u);
        } else {
            callVoid(0x03ab6770u, readPtr(self + 0x22cu), cmdList, static_cast<u32>(unitIdx),
                     readU32(unitInfo + 0x1b0u), readU32(unitInfo + 0x1b4u), shaderStage, 2u, 2u);
        }
    }
}

u8* writeQuantizedSamplePacket_03a39e40(f64 sampleVal, u8* outPacket, u16 channelTag) {
    writeU16(outPacket + 0x08u, channelTag);
    const f32 scale = readGuestF32(0x1035d2b0u);
    writeU16(outPacket + 0x02u, 0u);
    writeU16(outPacket + 0x04u, 0x83u);
    const f32 scaled = static_cast<f32>(sampleVal * static_cast<f64>(scale));
    const f32 threshold = readGuestF32(0x1035d2a8u);
    const f32 bias = readGuestF32(0x1035d2b4u);
    writeU16(outPacket + 0x00u, 0x0eu);
    writeU16(outPacket + 0x06u, 4u);
    const f32 adjusted = (scaled < threshold)
                             ? static_cast<f32>(static_cast<f64>(scaled) - static_cast<f64>(bias))
                             : static_cast<f32>(static_cast<f64>(scaled) + static_cast<f64>(bias));
    writeU16(outPacket + 0x0au, static_cast<u16>(ppcFctiwz(static_cast<f64>(adjusted))));
    return outPacket + 0x0cu;
}

void initVertexBufferDesc_03a7588c(u8* self, const u8* extents, u32 formatType, u32 vertexCount) {
    callVoid(0x03a7579cu, self, extents, formatType, vertexCount);
    writeU32(self + 0x08u, readU32(extents + 0x00u));
    writeU32(self + 0x0cu, readU32(extents + 0x04u));
    writeU32(self + 0x10u, readU32(extents + 0x08u));
    writeU32(self + 0x14u, vertexCount);
    writeU32(self + 0x00u, formatType);
    writeU32(self + 0x18u, (formatType == 4u) ? 2u : 4u);
    callVoid(0x03a75840u, self, 0u, vertexCount);
}

void createRenderBufferTargets_03a8f3dc(u8* self, u8* heap, u32 targetMode, const u8* vecA,
                                        u32 flagsB8, const u8* blockInfo, u32 flagsC8) {
    botw::GuestLocal<std::array<u8, 24>> copyBuf{};
    u8* const localVecA = copyBuf.ptr()->data();
    u8* const localBlockInfo = copyBuf.ptr()->data() + 0x0cu;
    writeU32(localVecA + 0x00u, readU32(vecA + 0x00u));
    writeU32(localVecA + 0x04u, readU32(vecA + 0x04u));
    writeU32(localVecA + 0x08u, readU32(vecA + 0x08u));
    writeU32(localBlockInfo + 0x00u, readU32(blockInfo + 0x00u));
    writeU32(localBlockInfo + 0x04u, readU32(blockInfo + 0x04u));
    writeU32(localBlockInfo + 0x08u, readU32(blockInfo + 0x08u));

    callVoid(0x03a8f120u, self, heap, targetMode, localVecA, flagsB8, localBlockInfo, flagsC8);
    callVoid(0x03aa4378u, self + 0x1ccu, 1u, heap, 1u);
    self[0x384] = 0u;
    callVoid(0x03a884a8u, self);
}

void bindUniformBlockSlot_039cf948(u8* self, u32 cmdList, u8* unitInfo) {
    if (callS32(0x039cf8c0u, self, cmdList, unitInfo) != 0) {
        callVoid(0x03a5b498u, readPtr(self + 0x230u), cmdList, static_cast<u32>(unitInfo[0]),
                 readU32(unitInfo + 0x1b0u), 0u);
    }
    u8* const uboMgr = readPtr(self + 0x230u);
    if (uboMgr[0x4a4] != 0u) {
        callVoid(0x03a5add8u, uboMgr, cmdList, static_cast<u32>(unitInfo[0]));
        callVoid(0x0399c200u, unitInfo, cmdList, 0u);
    }
}

void configureDepthStencilState_039d8200(u32 unusedCtx, const u8* drawState) {
    (void)unusedCtx;
    botw::GuestLocal<std::array<u8, 152>> stateBuf{};
    u8* const state = stateBuf.ptr()->data();
    callVoid(0x030c0928u, state);
    writeU32(state + 0x18u, readU32(state + 0x18u) | 0x0100u);
    writeU32(state + 0x04u, (readU32(state + 0x04u) & 0xffffff8bu) | 0x42u);
    writeU32(state + 0x20u, (readU32(state + 0x20u) & 0xffffe0e0u) | 0x101u);
    writeU32(state + 0x00u, (readU32(state + 0x00u) & 0xfffffffdu) | 1u);
    callVoid(0x030c0a80u, state, readU32(drawState + 0x20u));
}

void registerNamedDebugPass_03a145f0(u32 passId, u32 passMode) {
    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    writeU32(nameStr.ptr()->data() + 0x00u, 0x10358238u);
    writeU32(nameStr.ptr()->data() + 0x04u, kSafeStringVtblAddr);

    callVoid(0x03a049b4u, readGuestPtr(0x1047e3f8u), nameStr.ptr()->data(), 3u);
    callVoid(0x03ae9c6cu, readGuestPtr(0x1047ec78u), passMode, 1u);
    callVoid(0x03a13f24u, passId, 1u);
    callVoid(0x03a04a50u, readGuestPtr(0x1047e3f8u));
}

void destroyRenderGraphNode_03a2dc48(u8* self, u32 deleteFlags) {
    if (self != nullptr) {
        writeU32(self + 0x10u, 0x1035c314u);
        u8* const owner = readPtr(readPtr(self + 0x0cu) + 0x4cu);
        u8* const mgr = readPtr(owner + 0x14u);
        const u32 key = callU32(0x03a3e7f0u, owner);
        botw::GuestLocal<std::array<u8, 8>> keyPair{};
        writeU32(keyPair.ptr()->data() + 0x00u, key);
        writeU32(keyPair.ptr()->data() + 0x04u, key);
        callVoid(0x03a2f224u, readPtr(mgr + 0x320u), keyPair.ptr()->data(), 0u);
        callVoid(0x03a28f80u, self, 0u);
        if ((deleteFlags & 1u) != 0u) {
            callVoid(0x0308e6d0u, self);
        }
    }
}

u8* initTextureParameterNode_03a93dac(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x30u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03ad417cu, self);
    writeU32(self + 0x2cu, 0u);
    writeU32(self + 0x24u, 0x10364088u);
    writeU32(self + 0x28u, 0u);
    writeU32(self + 0x20u, 0x10364148u);

    botw::GuestLocal<std::array<u8, 8>> typeName{};
    writeU32(typeName.ptr()->data() + 0x00u, 0x103641b8u);
    writeU32(typeName.ptr()->data() + 0x04u, kSafeStringVtblAddr);
    callVoid(0x03b3f408u, self + 0x24u, typeName.ptr()->data());
    return self;
}

u8* createShaderProgramState_039e4518(u8* self, u32 shaderDesc, u8* heap) {
    const u32 globalTag = readU32(readGuestPtr(0x1047ed30u) + 0x3cu);
    u8* obj = callPtr(0x0308e5a0u, 0x6cu, heap, 4u);
    if (obj != nullptr) {
        obj = callPtr(0x039f2c20u, obj);
    }
    writePtr(self + 0x1cu, obj);
    callVoid(0x039f2f08u, obj, self, shaderDesc, heap, globalTag);
    return readPtr(self + 0x1cu);
}

void copyFrameTimingFields_03a39714(u8* dst, const u8* src) {
    const u8* const srcDataA = readPtr(src + 0x00u);
    writeU32(dst + 0x04u, readU32(srcDataA + 0x00u));
    const u8* const srcDataB = readPtr(src + 0x00u);
    writeU32(dst + 0x08u, readU32(srcDataB + 0x04u));
    const u8 b7 = dst[0x07];
    const u8* const srcDataC = readPtr(src + 0x00u);
    const u8 b11 = dst[0x0b];
    const u32 stamp = readU32(srcDataC + 0x28u);
    dst[0x35] = 0xffu;
    writeU32(dst + 0x10u, stamp);
    u32 count = readU32(dst + 0x28u);
    dst[0x36] = b7;
    writeU32(dst + 0x0cu, stamp);
    dst[0x37] = b11;
    if (count == 0u) {
        writeF32(dst + 0x20u, readF32(src + 0x14u));
        writeF32(dst + 0x24u, readF32(src + 0x18u));
        count = readU32(dst + 0x28u);
    }
    writeU32(dst + 0x28u, count + 1u);
}

u32 queryPrimaryAssetHandle_0354ee30(u8* self) {
    u8* const accessorArg = readPtr(self + 0x50u);
    if (accessorArg == nullptr) {
        return 0u;
    }
    u8* const accessor = callPtr(0x03b91418u, accessorArg);
    if (readPtr(readPtr(accessor) + 0x08u) == nullptr) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 12>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    handle[0x04] = 0u;
    writeU32(handle + 0x00u, 0u);
    writeU32(handle + 0x08u, 0x102e0730u);
    writePtr(handle + 0x00u, callPtr(0x03b978f8u, accessor, 0u));
    return callU32(0x0354ec9cu, self, handle);
}

void bindActorAudioState_035580f0(u8* self, const u8* sourceInfo) {
    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    u8* const str = nameStr.ptr()->data();
    writeU32(str + 0x00u, readGuestU32(0x104701fcu));
    writeU32(str + 0x04u, kSafeStringVtblAddr);
    callVoid(0x03548710u, self + 0x0cu, readU32(sourceInfo + 0x08u), str, 0u);
    u8* const table = callPtr(0x03519568u);
    writeU32(self + 0x134u, readU32(table + 0x5cu));
}

u8* initActorEffectParam_03559ed4(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x8cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x0357fedcu, self);
    writeU32(self + 0x70u, 0u);
    writeU32(self + 0x6cu, 0x102e236cu);
    writeU32(self + 0x74u, readGuestU32(kDefaultVec3Addr + 0x00u));
    writeU32(self + 0x78u, readGuestU32(kDefaultVec3Addr + 0x04u));
    writeU32(self + 0x7cu, readGuestU32(kDefaultVec3Addr + 0x08u));
    const u32 defaultScalar = readGuestU32(0x102e233cu);
    writeU32(self + 0x88u, 0u);
    writeU32(self + 0x80u, defaultScalar);
    writeU32(self + 0x84u, 0u);
    return self;
}

void attachActorRigParts_0359413c(u8* self) {
    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    u8* const str = nameStr.ptr()->data();
    writeU32(str + 0x00u, 0x102e7108u);
    writeU32(str + 0x04u, kSafeStringVtblAddr);
    callVoid(0x03593430u, self, readPtr(self + 0x1cu), str, 1u, 0u);
    writeU32(str + 0x00u, 0x102e7114u);
    writeU32(str + 0x04u, kSafeStringVtblAddr);
    callVoid(0x03593430u, self, self + 0xdfcu, str, 1u, 0u);
    callVoid(0x038fda78u, self + 0x24u);
}

void appendFormattedLog_0359f3b4(u8* self, const u8* fmt, u32 gpr2, u32 gpr3, u32 gpr4, u32 gpr5,
                                 u32 gpr6, u32 gpr7, f64 fpr0, f64 fpr1, f64 fpr2, f64 fpr3,
                                 f64 fpr4, f64 fpr5, f64 fpr6, f64 fpr7) {
    botw::GuestLocal<GuestRegSaveArea> regSave{};
    regSave.ptr()->gprs[0] = toGuestAddr(self);
    regSave.ptr()->gprs[1] = toGuestAddr(fmt);
    regSave.ptr()->gprs[2] = gpr2;
    regSave.ptr()->gprs[3] = gpr3;
    regSave.ptr()->gprs[4] = gpr4;
    regSave.ptr()->gprs[5] = gpr5;
    regSave.ptr()->gprs[6] = gpr6;
    regSave.ptr()->gprs[7] = gpr7;
    regSave.ptr()->fprs[0] = fpr0;
    regSave.ptr()->fprs[1] = fpr1;
    regSave.ptr()->fprs[2] = fpr2;
    regSave.ptr()->fprs[3] = fpr3;
    regSave.ptr()->fprs[4] = fpr4;
    regSave.ptr()->fprs[5] = fpr5;
    regSave.ptr()->fprs[6] = fpr6;
    regSave.ptr()->fprs[7] = fpr7;

    botw::GuestLocal<std::array<botw::be<u32>, 8>> overflowArea{};
    botw::GuestLocal<GuestVaList> vaList{};
    vaList.ptr()->gpr = 2u;
    vaList.ptr()->fpr = 0u;
    vaList.ptr()->pad = {0u, 0u};
    vaList.ptr()->overflowArgArea = toGuestAddr(reinterpret_cast<const u8*>(overflowArea.ptr()));
    vaList.ptr()->regSaveArea = toGuestAddr(reinterpret_cast<const u8*>(regSave.ptr()));

    callVoid(0x030b0df8u, self + 0x04u, fmt, vaList.ptr());
}

u32 queryRangeMinValue_035d7738(u32 key, u8* outValue) {
    return queryMappedRangeValue(key, outValue, true);
}

u32 queryRangeMaxValue_035d783c(u32 key, u8* outValue) {
    return queryMappedRangeValue(key, outValue, false);
}

u8 queryGlobalFlagState_035dbca0() {
    const u8* const mgr = readGuestPtr(0x1046d5b0u);
    if (mgr != nullptr) {
        botw::GuestLocal<std::array<u8, 12>> queryBuf{};
        u8* const buf = queryBuf.ptr()->data();
        buf[0x00] = 0u;
        writeU32(buf + 0x04u, 0x102ee440u);
        writeU32(buf + 0x08u, kSafeStringVtblAddr);
        const s32 ok = callS32(0x0320fa78u, readPtr(readPtr(mgr + 0x710u)), buf, buf + 0x04u,
                               static_cast<u32>(mgr[0x714]), 1u);
        if (ok == 1) {
            return buf[0x00];
        }
    }
    return 1u;
}

void createSingletonHolderA_03619430(u8* heap) {
    initSingletonWrapper(0x1047b3ecu, 0x1047b3f0u, 0x102fbe78u, heap);
}

void createSingletonHolderB_0361deb0(u8* heap) {
    initSingletonWrapper(0x1047b430u, 0x1047b434u, 0x102fc414u, heap);
}

void updateChainSegmentState_03687080(u8* self, u32 chainParamA, u32 chainParamB, s32 index) {
    u8* const segment = guestPtr(readU32(self + 0x04u) + static_cast<u32>(index) * 0x460u);
    u8* const prevSegment = (index != 0) ? guestPtr(toGuestAddr(segment) - 0x460u) : nullptr;
    u8* const entry = guestPtr(readU32(self + 0x00u) + static_cast<u32>(index) * 0x1cu);
    callVoid(0x03683db4u, self, segment, entry);
    const s32 bias = static_cast<s32>(readU32(self + 0x14u) << 21u) >> 29;
    callVoid(0x03686088u, self, segment, prevSegment, chainParamA, chainParamB,
             static_cast<u32>(index + bias));
}

void unlinkLockedNode_036d2f94(u8* self, u8* node) {
    callVoid(0x030bb668u, self + 0x50u);
    callVoid(0x0308e808u, guestPtr(toGuestAddr(node) + readU32(self + 0x21a4u)));
    writeU32(self + 0x21a0u, readU32(self + 0x21a0u) - 1u);
    callVoid(0x036de330u, self + 0x1198u, node);
    writeU32(node + 0x2cu, readU32(node + 0x2cu) & 0xbfffffffu);
    callVoid(0x036d2f2cu, self, node);
    callVoid(0x030bb69cu, self + 0x50u);
}

void bindClearedWorkSlot_036d3440(u8* self, u8* context) {
    const u32 slotGuestAddr = toGuestAddr(self) + 0x6cu;
    u8* const slot = guestPtr(slotGuestAddr);
    const u32 offset = readU32(self + 0x40u);
    callVoid(kCafeOsBlockSetAddr, slot, 0u, 0x0cu);
    if (slot == nullptr) {
        writeU32(self + 0x64u, 0u);
    } else {
        callVoid(0x03a4d844u, slot, context + 0x4260u,
                 (toGuestAddr(self) + offset) - readU32(context + 0x4258u));
        writePtr(self + 0x64u, slot);
    }
}

void accumulateCoreDelta_03794060(u8* outAccum, const u8* inDelta) {
    u8* const mgr = readGuestPtr(0x1047c258u);
    const u32 coreId = callU32(kCafeOsCoreIdAddr);
    const u32 slotIdx = readGuestU32(kCoreIndexTableAddr + coreId * 4u);
    u8* ptrSlot = mgr + 0xc0u;
    if (slotIdx < 3u) {
        ptrSlot += slotIdx * 4u;
    }
    const u8* const scalePtr = readPtr(ptrSlot);
    const f32 result = static_cast<f32>(std::fma(static_cast<f64>(readF32(inDelta)),
                                                 static_cast<f64>(readF32(scalePtr)),
                                                 static_cast<f64>(readF32(outAccum))));
    writeF32(outAccum, result);
}

void dispatchCoreMessage_0379760c(u8* self, u32 payloadA, u32 payloadB) {
    const u32 coreId = callU32(kCafeOsCoreIdAddr);
    botw::GuestLocal<std::array<u8, 20>> msgBuf{};
    u8* const msg = msgBuf.ptr()->data();
    writeU32(msg + 0x00u, 0u);
    writeU32(msg + 0x04u, readGuestU32(kCoreIndexTableAddr + coreId * 4u));
    writeU32(msg + 0x08u, 0u);
    writeU32(msg + 0x0cu, payloadA);
    writeU32(msg + 0x10u, payloadB);
    callVoid(0x03797200u, self, msg);
}

void applyStreamBlockDelta_038e2874(u8* self, const u8* blockInfo) {
    if (readU32(blockInfo + 0x00u) != 0xad000d1eu) {
        callVoid(0x038e0780u, self, self + 0x2ff4u);
        callVoid(0x038e0b44u, self, self + 0x2ff4u, 1u);
    }
    const u32 delta = readU32(blockInfo + 0x04u);
    writeU32(self + 0x2fecu, readU32(self + 0x2fecu) - delta);
    writeU32(self + 0x2ff0u, readU32(self + 0x2ff0u) + delta);
    callVoid(0x038e26a4u, self, blockInfo);
}

void initFixedStringEntry_038e873c(u8* self, const u8* srcId) {
    const u32 idVal = readU32(srcId + 0x00u);
    if (callS32(0x038e872cu, self, srcId) != 0) {
        writeU32(self + 0x00u, idVal);
        writeU32(self + 0x14u, 0u);
        botw::GuestLocal<std::array<u8, 48>> strBuf{};
        u8* const buf = strBuf.ptr()->data();
        buf[0x00] = 0u;
        writeU32(buf + 0x04u, 1u);
        writeU32(buf + 0x08u, 1u);
        writePtr(buf + 0x0cu, self + 0x04u);
        writeU32(buf + 0x28u, 0x10263a00u);
        writeU32(buf + 0x2cu, kSafeStringVtblAddr);
        callVoid(0x031fb278u, buf);
    }
}

void wrapPeriodicTimer_039451dc(u8* self) {
    const f32 period = readF32(self + 0x14u);
    const f32 zero = readGuestF32(0x1033f4a8u);
    if (!(period > zero)) {
        writeF32(self + 0x04u, zero);
        return;
    }
    const f32 cur = readF32(self + 0x04u);
    const f32 twoPeriod = static_cast<f32>(static_cast<f64>(period) + static_cast<f64>(period));
    if (cur < twoPeriod) {
        writeF32(self + 0x04u, static_cast<f32>(static_cast<f64>(cur) - static_cast<f64>(period)));
        return;
    }
    const f32 ratio = static_cast<f32>(static_cast<f64>(cur) / static_cast<f64>(period));
    const s32 countInt = ppcFctiwz(static_cast<f64>(ratio));
    const u64 rawBits = (0x43300000ull << 32) | (static_cast<u32>(countInt) ^ 0x80000000u);
    const f64 countDouble = std::bit_cast<f64>(rawBits) - readGuestF64(0x1033f4b8u);
    const f32 countFloat = static_cast<f32>(countDouble);
    const f32 wrapped = static_cast<f32>(
        -std::fma(static_cast<f64>(countFloat), static_cast<f64>(period), -static_cast<f64>(cur)));
    writeF32(self + 0x04u, wrapped);
}

void resetPendingResourceRequest_03978830(u8* self, u8* request) {
    botw::GuestLocal<std::array<u8, 8>> tagStr{};
    writeU32(tagStr.ptr()->data() + 0x00u, 0x1034825cu);
    writeU32(tagStr.ptr()->data() + 0x04u, kSafeStringVtblAddr);
    callVoid(0x039787c4u, self, request, tagStr.ptr()->data());
    const u32 pendingHandle = readU32(self + 0x1de8u);
    if (pendingHandle != 0u) {
        callVoid(0x03ac4e2cu, readGuestPtr(0x1047eb9cu), pendingHandle);
        writeU32(self + 0x1de8u, 0u);
        request[0x0d] = 4u;
    }
    callVoid(0x03976bacu, self, request, 0u);
}

void resolveCachedVec4_0398749c(u8* self, u8* outVec) {
    const u8* src = readPtr(self + 0xa0u);
    if (src == nullptr) {
        callVoid(0x039871c4u, self);
        src = self + 0x90u;
    }
    writeF32(outVec + 0x00u, readF32(src + 0x00u));
    writeF32(outVec + 0x04u, readF32(src + 0x04u));
    writeF32(outVec + 0x08u, readF32(src + 0x08u));
    writeF32(outVec + 0x0cu, readF32(src + 0x0cu));
}

BOTW_EXPORT(0x03f7ce84, &hk::initMemorySystemRegistry_03f7ce84);
BOTW_EXPORT(0x03f98ec8, &hk::setMemoryStreamBuffer_03f98ec8);
BOTW_EXPORT(0x04011824, &hk::dispatchCollisionSetup_04011824);
BOTW_EXPORT(0x0405be60, &hk::updatePairwiseSolverStep_0405be60);
BOTW_EXPORT(0x0406e1e0, &hk::appendTripletEntry_0406e1e0);
BOTW_EXPORT(0x042075b4, &hk::appendQuadWordEntry_042075b4);
BOTW_EXPORT(0x04217ed4, &hk::formatStreamMessage_04217ed4);
BOTW_EXPORT(0x040c9a44, &hk::notifyBodyPairCollision_040c9a44);
BOTW_EXPORT(0x042113f0, &hk::convertU64ToF64_042113f0);
BOTW_EXPORT(0x0421784c, &hk::allocateAlignedRegion_0421784c);
BOTW_EXPORT(0x03f7b4c8, &hk::updateLockedTrackerEntry_03f7b4c8);
BOTW_EXPORT(0x03f80b18, &hk::releaseThreadSlotSignal_03f80b18);
BOTW_EXPORT(0x040c9758, &hk::notifyBodyPairTag_040c9758);
BOTW_EXPORT(0x039da824, &hk::bindTextureSamplerUnit_039da824);
BOTW_EXPORT(0x03a39e40, &hk::writeQuantizedSamplePacket_03a39e40);
BOTW_EXPORT(0x03a7588c, &hk::initVertexBufferDesc_03a7588c);
BOTW_EXPORT(0x03a8f3dc, &hk::createRenderBufferTargets_03a8f3dc);
BOTW_EXPORT(0x039cf948, &hk::bindUniformBlockSlot_039cf948);
BOTW_EXPORT(0x039d8200, &hk::configureDepthStencilState_039d8200);
BOTW_EXPORT(0x03a145f0, &hk::registerNamedDebugPass_03a145f0);
BOTW_EXPORT(0x03a2dc48, &hk::destroyRenderGraphNode_03a2dc48);
BOTW_EXPORT(0x03a93dac, &hk::initTextureParameterNode_03a93dac);
BOTW_EXPORT(0x039e4518, &hk::createShaderProgramState_039e4518);
BOTW_EXPORT(0x03a39714, &hk::copyFrameTimingFields_03a39714);
BOTW_EXPORT(0x0354ee30, &hk::queryPrimaryAssetHandle_0354ee30);
BOTW_EXPORT(0x035580f0, &hk::bindActorAudioState_035580f0);
BOTW_EXPORT(0x03559ed4, &hk::initActorEffectParam_03559ed4);
BOTW_EXPORT(0x0359413c, &hk::attachActorRigParts_0359413c);
BOTW_EXPORT(0x0359f3b4, &hk::appendFormattedLog_0359f3b4);
BOTW_EXPORT(0x035d7738, &hk::queryRangeMinValue_035d7738);
BOTW_EXPORT(0x035d783c, &hk::queryRangeMaxValue_035d783c);
BOTW_EXPORT(0x035dbca0, &hk::queryGlobalFlagState_035dbca0);
BOTW_EXPORT(0x03619430, &hk::createSingletonHolderA_03619430);
BOTW_EXPORT(0x0361deb0, &hk::createSingletonHolderB_0361deb0);
BOTW_EXPORT(0x03687080, &hk::updateChainSegmentState_03687080);
BOTW_EXPORT(0x036d2f94, &hk::unlinkLockedNode_036d2f94);
BOTW_EXPORT(0x036d3440, &hk::bindClearedWorkSlot_036d3440);
BOTW_EXPORT(0x03794060, &hk::accumulateCoreDelta_03794060);
BOTW_EXPORT(0x0379760c, &hk::dispatchCoreMessage_0379760c);
BOTW_EXPORT(0x038e2874, &hk::applyStreamBlockDelta_038e2874);
BOTW_EXPORT(0x038e873c, &hk::initFixedStringEntry_038e873c);
BOTW_EXPORT(0x039451dc, &hk::wrapPeriodicTimer_039451dc);
BOTW_EXPORT(0x03978830, &hk::resetPendingResourceRequest_03978830);
BOTW_EXPORT(0x0398749c, &hk::resolveCachedVec4_0398749c);

} // namespace hk
