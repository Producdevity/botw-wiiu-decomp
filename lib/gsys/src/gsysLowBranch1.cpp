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

[[maybe_unused]] constexpr u32 kCafeOsGx2SetGeometryUniformBlockAddr = 0x04004818u;
[[maybe_unused]] constexpr u32 kCafeOsGx2SetPixelUniformBlockAddr = 0x04004848u;
[[maybe_unused]] constexpr u32 kCafeOsGx2SetVertexUniformBlockAddr = 0x04004918u;
[[maybe_unused]] constexpr u32 kCafeOsSetErrnoAddr = 0x04005238u;

template <typename T> [[maybe_unused]] inline T readBe(const u8* base, u32 offset = 0u) {
    return static_cast<T>(*reinterpret_cast<const botw::be<T>*>(base + offset));
}

template <> [[maybe_unused]] inline u8 readBe<u8>(const u8* base, u32 offset) {
    return *(base + offset);
}

template <typename T> [[maybe_unused]] inline void writeBe(u8* base, u32 offset, T value) {
    *reinterpret_cast<botw::be<T>*>(base + offset) = value;
}

template <> [[maybe_unused]] inline void writeBe<u8>(u8* base, u32 offset, u8 value) {
    *(base + offset) = value;
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*botw::guest_to_host<botw::be<u16>>(addr));
#else
    (void)addr;
    return 0u;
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

[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u64>(*botw::guest_to_host<botw::be<u64>>(addr));
#else
    (void)addr;
    return 0ull;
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

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8* toHostPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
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

[[maybe_unused]] inline s32 truncF32ToS32(f32 val) {
    if (!(val >= -2147483648.0f)) {
        return std::numeric_limits<s32>::min();
    }
    if (val >= 2147483648.0f) {
        return std::numeric_limits<s32>::max();
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline f32 uint32BiasToF32(u32 val, u32 biasDoubleAddr) {
    const f64 d = std::bit_cast<f64>(0x4330000000000000ull | static_cast<u64>(val));
    return static_cast<f32>(d - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline bool checkRttiLevel(u32 guardAddr, u32 slotAddr, u32 initVal,
                                            u32 typeInfoAddr) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(slotAddr, initVal);
    }
    return typeInfoAddr == slotAddr;
}

[[maybe_unused]] inline bool checkDerivedRtti4(const u8* typeInfo, u32 g0, u32 s0, u32 v0, u32 g1,
                                               u32 s1, u32 v1, u32 g2, u32 s2, u32 v2, u32 g3,
                                               u32 s3, u32 v3) {
    const u32 typeInfoAddr = toGuestAddr(typeInfo);
    if (checkRttiLevel(g0, s0, v0, typeInfoAddr)) {
        return true;
    }
    if (checkRttiLevel(g1, s1, v1, typeInfoAddr)) {
        return true;
    }
    if (checkRttiLevel(g2, s2, v2, typeInfoAddr)) {
        return true;
    }
    return checkRttiLevel(g3, s3, v3, typeInfoAddr);
}

[[maybe_unused]] inline void bindUniformBlockEntry(const u8* progRes, const u8* stateObj,
                                                   u32 paramIdx, u32 blockIdx, u32 arrayOff,
                                                   u32 countOff, u32 elemSize, u32 dataOff0,
                                                   u32 dataOff1) {
    u32 elemAddr = readBe<u32>(stateObj, arrayOff);
    const u32 slotIdx = readGuestU32(0x1036efb8u + paramIdx * 0xcu);
    if (blockIdx < readBe<u32>(stateObj, countOff)) {
        elemAddr += blockIdx * elemSize;
    }
    const u8* elemPtr = toHostPtr(elemAddr);

    u32 progSlotAddr = readBe<u32>(progRes, 0x3cu);
    if (slotIdx < readBe<u32>(progRes, 0x38u)) {
        progSlotAddr += slotIdx * 0xcu;
    }
    const u8* progSlot = toHostPtr(progSlotAddr);

    const u32 dataAddr = readBe<u32>(elemPtr, dataOff0);
    const u32 dataSize = readBe<u32>(elemPtr, dataOff1);
    if (readBe<s32>(progSlot, 0u) != -1) {
        const s8 psLoc = static_cast<s8>(readBe<u8>(progSlot, 1u));
        if (psLoc != -1) {
            callVoid(kCafeOsGx2SetPixelUniformBlockAddr, static_cast<s32>(psLoc), dataSize,
                     dataAddr);
        }
        const s8 vsLoc = static_cast<s8>(readBe<u8>(progSlot, 0u));
        if (vsLoc != -1) {
            callVoid(kCafeOsGx2SetVertexUniformBlockAddr, static_cast<s32>(vsLoc), dataSize,
                     dataAddr);
        }
        const s8 gsLoc = static_cast<s8>(readBe<u8>(progSlot, 2u));
        if (gsLoc != -1) {
            callVoid(kCafeOsGx2SetGeometryUniformBlockAddr, static_cast<s32>(gsLoc), dataSize,
                     dataAddr);
        }
    }
}

[[maybe_unused]] inline void flushAndCancelAudioNode(u8* actorCtrl) {
    u8* const node = toHostPtr(readBe<u32>(actorCtrl, 0x74u));
    if (node != nullptr && readBe<u32>(node, 0x0cu) == readBe<u32>(actorCtrl, 0x78u)) {
        const u32 handle = readBe<u32>(node, 0x10u);
        const u32 tag0 = readGuestU32(readBe<u32>(node, 0x14u));
        callVoid(0x03b9f470u, handle, 0x1008e82cu, tag0);
        u8* const reloadedNode = toHostPtr(readBe<u32>(actorCtrl, 0x74u));
        const u32 tag1 = readGuestU32(readBe<u32>(reloadedNode, 0x14u));
        callVoid(0x03ba12a8u, handle, reloadedNode, 0x1008e82cu, tag1);
        callVoid(0x03b95ad8u, toHostPtr(readBe<u32>(actorCtrl, 0x74u)), 0xffffffffu);
    }
}

} // namespace

namespace gsys {

u32 tryReleaseAudioResource_03bc1ff4(u8* mgr, u8* resource) {
    if (resource == nullptr) {
        return 0u;
    }
    const u16 flags = readBe<u16>(resource, 0x148u);
    u8* const lockPtr = mgr + 0x130u;
    if (((flags >> 1u) & 1u) == 0u && readBe<s32>(resource, 4u) < 3 &&
        callU32(0x03badaf8u, resource) == 0u) {
        if (callU32(0x03bbf7e4u, toHostPtr(readBe<u32>(mgr, 0xf4u)), resource) == 0u) {
            return 0u;
        }
        callVoid(0x030bb668u, lockPtr);
        const u32 released = callU32(0x03bbfb70u, toHostPtr(readBe<u32>(mgr, 0xf4u)), resource);
        callVoid(0x030bb69cu, lockPtr);
        if (released != 0u) {
            return 1u;
        }
        callVoid(0x030bb668u, lockPtr);
    } else {
        callVoid(0x030bb668u, lockPtr);
    }
    callVoid(0x03bc1fa8u, mgr, resource);
    callVoid(0x030bb69cu, lockPtr);
    return 1u;
}

u32 startSoundByName_03b663d4(u8* soundMgr, u8* handleOut, u32 soundId, u32 bankIdx, u32 param5,
                              u32 param6, u32 param7, u32 tagVal) {
    const u32 nameAddr = readGuestU32(readBe<u32>(soundMgr, 0x68u) + bankIdx * 4u);
    const u8* namePtr = toHostPtr(nameAddr);
    if (namePtr == nullptr || *namePtr == 0u) {
        return 0u;
    }
    if (callU32(0x03b610f8u, namePtr, soundId) != 0u) {
        callVoid(0x03b5b5acu, 0x103a6674u);
        return 0u;
    }
    const u32 result =
        callU32(0x03b66238u, soundMgr, handleOut, soundId, bankIdx, param5, param6, param7, 0u);
    u8* const inst = toHostPtr(readBe<u32>(handleOut, 0u));
    if (inst != nullptr && readBe<u32>(handleOut, 4u) == readBe<u32>(inst, 0x14u)) {
        writeBe<u8>(inst, 6u, 1u);
        writeBe<u32>(toHostPtr(readBe<u32>(handleOut, 0u)), 0x198u, tagVal);
    }
    return result;
}

u64 queryAudioSourcePosition_03bd74c0(u8* source, u32 param2, u32 param3, u8* outErr) {
    u8* const inner = toHostPtr(readBe<u32>(source, 0x60u));
    if (inner == nullptr) {
        if (outErr != nullptr) {
            writeBe<u32>(outErr, 0u, 8u);
        }
        return readGuestU64(0x10597f54u);
    }
    botw::GuestLocal<std::array<u8, 4>> errLocal{};
    u8* const errPtr = errLocal.ptr()->data();
    writeBe<u32>(errPtr, 0u, 0u);
    const u64 pos = callU64(0x03ba90e0u, inner, param2, param3, errPtr);
    const u32 errCode = readBe<u32>(errPtr, 0u);
    if (static_cast<s32>((errCode - 1u) | errCode) >= 0) {
        if (outErr != nullptr) {
            writeBe<u32>(outErr, 0u, errCode);
        }
        return readGuestU64(0x10597f54u);
    }
    botw::GuestLocal<std::array<u8, 8>> posLocal{};
    u8* const posPtr = posLocal.ptr()->data();
    writeBe<u64>(posPtr, 0u, pos);
    u8* const subObj = callPtr(0x03baa330u, posPtr);
    callVoid(0x03bad7fcu, subObj, source);
    if (outErr != nullptr) {
        writeBe<u32>(outErr, 0u, 0u);
    }
    return readBe<u64>(posPtr, 0u);
}

u8* constructAudioStreamBase_03bc69b8(u8* self, u8* nameArg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x38u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeBe<u32>(self, 4u, 0x10263910u);
    writeBe<u32>(self, 0u, 0x103cdb84u);
    writeBe<u32>(self, 8u, 0x103cdba8u);
    callVoid(0x030b0cb8u, self, nameArg);

    const f32 defA = readGuestF32(0x103cdb74u);
    const f32 defB = readGuestF32(0x103cdb70u);
    writeBe<f32>(self, 0x10u, defA);
    writeBe<f32>(self, 0x14u, defB);
    writeBe<f32>(self, 0x18u, defA);
    writeBe<u32>(self, 0x08u, 0x103cdbc0u);
    writeBe<u32>(self, 0x0cu, 0x103cdbf0u);
    callVoid(0x03bc69acu, self, 0x15555560u, 0x4e38e380u);
    return self;
}

void configureAudioOutputMode_03be6978(u32 unusedArg, const u8* modePtr, const u8* flagPtr) {
    (void)unusedArg;
    const u32 modeVal = readBe<u32>(modePtr, 0u);
    u8 mappedMode = 1u;
    if (modeVal < 3u) {
        mappedMode = readGuestU8(0x103cfb2cu + modeVal);
    }
    const u32 flagVal = readBe<u32>(flagPtr, 0u);
    u32 mappedFlag = 0u;
    if (flagVal == 0u) {
        mappedFlag = 0u;
    } else if (flagVal == 1u) {
        mappedFlag = 1u;
    }
    if (readGuestU32(0x1048a8dcu) == 0u) {
        writeGuestU32(0x1048a8dcu, 1u);
        callVoid(0x03c1d184u, 0x10485740u);
        callVoid(0x0420ce6cu, 0x1047f0e4u);
    }
    callVoid(0x03c20ff0u, 0x10485740u, mappedMode, mappedFlag);
}

u32 prepareAudioVoiceChannels_03bafcfc(u8* voice, u8* outStereoFlag) {
    if (readBe<u32>(voice, 0xd4u) != 0u) {
        writeBe<u8>(outStereoFlag, 0u, 0u);
        return 1u;
    }
    if (readBe<u8>(voice, 0x12cu) != 0u) {
        if (readBe<u32>(voice, 0x154u) == 0u) {
            u8* const mgr = callPtr(0x03bb14f0u);
            u8* const ch0 = callPtr(0x03bd6164u, toHostPtr(readBe<u32>(mgr, 0x40u)), voice + 0x130u,
                                    readBe<u8>(voice, 0x12eu));
            writeBe<u32>(voice, 0x154u, toGuestAddr(ch0));
            if (ch0 == nullptr) {
                return 0u;
            }
            if (readBe<u32>(voice, 0x158u) != 0u) {
                writeBe<u8>(outStereoFlag, 0u, 1u);
                return 1u;
            }
        } else if (readBe<u32>(voice, 0x158u) != 0u) {
            writeBe<u8>(outStereoFlag, 0u, 0u);
            return 1u;
        }
        u8* const mgr = callPtr(0x03bb14f0u);
        u8* const ch1 = callPtr(0x03bd6b6cu, toHostPtr(readBe<u32>(mgr, 0x44u)));
        writeBe<u32>(voice, 0x158u, toGuestAddr(ch1));
        if (ch1 != nullptr) {
            writeBe<u8>(outStereoFlag, 0u, 1u);
            return 1u;
        }
    }
    return 0u;
}

void setAudioDeviceHandler_03beb580(u8* device, const u8* typePtr, u32 allocArg) {
    const u32 devType = readBe<u32>(typePtr, 0u);
    writeBe<u32>(device, 0x64u, devType);
    u8* handler = nullptr;
    if (devType != 0u) {
        if (devType == 1u) {
            handler = callPtr(0x0308e5a0u, 4u, allocArg, 4u);
            if (handler != nullptr) {
                writeBe<u32>(handler, 0u, 0x103d0380u);
            }
            callVoid(0x03beb578u, device, handler);
            return;
        }
        if (devType < 3u) {
            handler = callPtr(0x0308e5a0u, 4u, allocArg, 4u);
            if (handler != nullptr) {
                writeBe<u32>(handler, 0u, 0x103d03b8u);
            }
            callVoid(0x03beb578u, device, handler);
            return;
        }
        if (devType != 3u) {
            callVoid(0x03beb578u, device, nullptr);
            return;
        }
        handler = callPtr(0x0308e5a0u, 4u, allocArg, 4u);
        if (handler != nullptr) {
            writeBe<u32>(handler, 0u, 0x103d03f0u);
        }
    }
    callVoid(0x03beb578u, device, handler);
}

void playAndSetSoundPitch_03b84a54(u8* soundEntry, u32 param2, u32 param3, u32 param4) {
    const s32 soundId = readBe<s32>(soundEntry, 0u);
    if (soundId != -1) {
        u8* const curInst = toHostPtr(readBe<u32>(soundEntry, 0x14u));
        if (curInst != nullptr && readBe<u32>(soundEntry, 0x18u) == readBe<u32>(curInst, 0x14u)) {
            if (readBe<u32>(curInst, 0x110u) != 0u && readBe<u8>(curInst, 4u) != 0u) {
                callVoid(0x03b598e8u, curInst, param2, param3, param4, 0u);
            }
            return;
        }
        const u32 bankIdx = readBe<u32>(soundEntry, 4u);
        u8* const soundMgr = toHostPtr(readGuestU32(readGuestU32(0x1047f018u) + 0x6d0u));
        u8* const lockPtr = soundMgr + 0x2758u;
        const u8 flagByte = readBe<u8>(soundEntry, 8u);
        callVoid(0x030bb668u, lockPtr);
        startSoundByName_03b663d4(soundMgr, soundEntry + 0x14u, static_cast<u32>(soundId), bankIdx,
                                  flagByte, 0x100u, 0u, 0u);
        callVoid(0x030bb69cu, lockPtr);
    }
    u8* const inst = toHostPtr(readBe<u32>(soundEntry, 0x14u));
    if (inst == nullptr) {
        return;
    }
    if (readBe<u32>(soundEntry, 0x18u) == readBe<u32>(inst, 0x14u) &&
        readBe<u32>(inst, 0x110u) != 0u && readBe<u8>(inst, 4u) != 0u) {
        callVoid(0x03b598e8u, inst, param2, param3, param4, 0u);
    }
}

u64 acquireSoundHandle_03b84c34(u8* soundSys, u32 soundKey) {
    u64 handle = callU64(0x03b84b44u, soundSys, soundKey);
    u32 objAddr = static_cast<u32>(handle >> 32u);
    u32 seqId = static_cast<u32>(handle);
    u8* objPtr = toHostPtr(objAddr);
    if (objPtr == nullptr || readBe<u32>(objPtr, 0x10u) != seqId) {
        u8* const newObj = callPtr(0x03b84becu, soundSys, soundKey);
        if (newObj == nullptr) {
            if (objPtr != nullptr && readBe<u32>(objPtr, 0x10u) == seqId) {
                writeBe<u32>(objPtr, 0x0cu, readBe<u32>(objPtr, 0x0cu) + 1u);
            }
            return handle;
        }
        u32 nextId = readBe<u32>(soundSys, 0x1700u);
        writeBe<u32>(soundSys, 0x1700u, nextId + 1u);
        writeBe<u32>(newObj, 0x10u, nextId);
        if ((readBe<u32>(soundSys, 0x1700u) & 0x80000000u) != 0u) {
            writeBe<u32>(soundSys, 0x1700u, 0u);
            nextId = readBe<u32>(newObj, 0x10u);
        }
        handle = (static_cast<u64>(toGuestAddr(newObj)) << 32u) | nextId;
        if (readBe<u32>(newObj, 0x10u) == nextId) {
            writeBe<u32>(newObj, 0x0cu, readBe<u32>(newObj, 0x0cu) + 1u);
        }
    } else if (readBe<u32>(objPtr, 0x10u) == seqId) {
        writeBe<u32>(objPtr, 0x0cu, readBe<u32>(objPtr, 0x0cu) + 1u);
    }
    return handle;
}

u8* constructSoundChannelPool_03b917b4(u8* self, u8* initInfo, u32 param3, u32 param4, u32 param5) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x88u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03ba09c0u, self, initInfo, param3, param4, param5);
    writeBe<u32>(self, 0x6cu, 0u);
    writeBe<u32>(self, 0x74u, 0u);
    writeBe<u32>(self, 0x78u, 0u);
    writeBe<u32>(self, 0x60u, 0x103c6330u);
    writeBe<u8>(self, 0x70u, 0u);
    callVoid(0x0420cbd8u, self + 0x7cu, 2u, 4u, 0x03b93c34u);
    if (readBe<u8>(initInfo, 0x20u) == 0u) {
        writeBe<u8>(self, 0x50u, readBe<u8>(self, 0x50u) & 0xbfu);
        writeBe<u32>(self, 0x68u, readBe<u32>(initInfo, 0x24u));
        const u32 channelRes = callU32(0x03b9143cu, self);
        writeBe<u32>(self, 0x6cu, channelRes);
    } else {
        writeBe<u8>(self, 0x50u, readBe<u8>(self, 0x50u) | 0x40u);
        writeBe<u32>(self, 0x68u, readBe<u32>(initInfo, 0x24u));
    }
    return self;
}

void stepAudioRingDecoder_03bb8d68(u8* decoder) {
    if (readBe<u8>(decoder, 0x1du) == 0u) {
        return;
    }
    callVoid(0x030deb2cu, toHostPtr(readBe<u32>(decoder, 0xfcu)));
    const s32 offsetSamples = readBe<s32>(decoder, 0x38u) * readBe<s32>(decoder, 0x44u);
    callVoid(0x03bb8318u, decoder, toHostPtr(readBe<u32>(decoder, 0x24u) + offsetSamples * 2),
             readBe<s32>(decoder, 0x20u) - offsetSamples);
    s32 curSample = readBe<s32>(decoder, 0x38u) + 0x90;
    writeBe<s32>(decoder, 0x38u, curSample);
    if (curSample % 0x1290 == 0) {
        const s32 blockIdx = readBe<s32>(decoder, 0x40u) + 1;
        writeBe<s32>(decoder, 0x40u, blockIdx);
        if (blockIdx > 3) {
            u8* const listener = toHostPtr(readBe<u32>(decoder, 0xf4u));
            if (listener != nullptr) {
                callVoid(0x03bb62b4u, listener, decoder);
                curSample = readBe<s32>(decoder, 0x38u);
                if (curSample > 0x947f) {
                    writeBe<s32>(decoder, 0x38u, 0);
                }
                callVoid(0x030deb24u, toHostPtr(readBe<u32>(decoder, 0xfcu)));
                return;
            }
            callVoid(0x03bb8488u, decoder);
        }
        curSample = readBe<s32>(decoder, 0x38u);
    }
    if (curSample > 0x947f) {
        writeBe<s32>(decoder, 0x38u, 0);
    }
    callVoid(0x030deb24u, toHostPtr(readBe<u32>(decoder, 0xfcu)));
}

u8* openOrReuseStreamFile_03bd27dc(u8* archiveMgr, u8* request) {
    if (readBe<u8>(archiveMgr, 4u) == 0u) {
        return nullptr;
    }
    u8* const lockPtr = archiveMgr + 0x38u;
    callVoid(0x030bb668u, lockPtr);
    if (readBe<s32>(archiveMgr, 0x10u) < readBe<s32>(archiveMgr, 0x1cu)) {
        u8* handle = toHostPtr(readBe<u32>(archiveMgr, 0x14u));
        if (handle == nullptr) {
            callVoid(0x0308e7e8u, archiveMgr + 8u, 0x34u);
            writeBe<s32>(archiveMgr, 0x10u, readBe<s32>(archiveMgr, 0x10u) + 1);
        } else {
            writeBe<u32>(archiveMgr, 0x14u, readBe<u32>(handle, 0u));
            callVoid(0x03bd3354u, handle);
            writeBe<u32>(handle, 0x34u, 0u);
            writeBe<u32>(handle, 0x38u, 0u);
            callVoid(0x0308e7e8u, archiveMgr + 8u, handle + 0x34u);
            writeBe<s32>(archiveMgr, 0x10u, readBe<s32>(archiveMgr, 0x10u) + 1);
        }
        if (handle != nullptr) {
            callVoid(0x03bd3524u, handle, request);

            botw::GuestLocal<std::array<u8, 0x54>> pathBuf{};
            u8* const pathPtr = pathBuf.ptr()->data();
            const u32 strBodyGuest = toGuestAddr(pathPtr + 0x0cu);
            writeBe<u32>(pathPtr, 0x00u, strBodyGuest);
            writeBe<u32>(pathPtr, 0x04u, 0x10263950u);
            writeBe<u32>(pathPtr, 0x08u, 0x40u);
            callVoid(0x030b0fbcu, pathPtr);

            const u8 nulByte = readGuestU8(0x10263a00u);
            writeGuestU8(readBe<u32>(pathPtr, 0u), nulByte);
            writeBe<u32>(pathPtr, 0x04u, 0x103ceabcu);
            writeGuestU8(readBe<u32>(pathPtr, 0u), nulByte);
            writeBe<u32>(pathPtr, 0x4cu, 0u);
            writeBe<u32>(pathPtr, 0x50u, 0u);

            callVoid(0x03bd24dcu, archiveMgr, pathPtr, request);
            u8* entry = callPtr(0x03bd23b0u, archiveMgr, pathPtr);
            if (entry != nullptr) {
                callVoid(0x03bd3af0u, entry, handle);
                writeBe<u32>(handle, 0x28u, toGuestAddr(entry));
                callVoid(0x030bb69cu, lockPtr);
                return handle;
            }
            entry = callPtr(0x03bd25f8u, archiveMgr, pathPtr);
            if (entry != nullptr) {
                botw::GuestLocal<std::array<u8, 0x0c>> openArgs{};
                u8* const openPtr = openArgs.ptr()->data();
                writeBe<u32>(openPtr, 0u, readBe<u32>(request, 0xccu));
                writeBe<u32>(openPtr, 4u, 0u);
                writeBe<u16>(openPtr, 8u, readBe<u16>(request, 0x0cu));
                const u32 fileName = callU32(0x03bad768u, request);
                const u32 status = callU32(0x03bd3a68u, entry, fileName, openPtr);
                if (static_cast<s32>(status | (status - 1u)) >= 0) {
                    callVoid(0x03bd26e4u, archiveMgr, entry);
                    callVoid(0x03bd274cu, archiveMgr, handle);
                    callVoid(0x030bb69cu, lockPtr);
                    return nullptr;
                }
                callVoid(0x03bd3becu, entry, request);
                callVoid(0x03bd3af0u, entry, handle);
                writeBe<u32>(handle, 0x28u, toGuestAddr(entry));
                callVoid(0x030bb69cu, lockPtr);
                return handle;
            }
            callVoid(0x03bd27b4u, archiveMgr);
        }
    }
    callVoid(0x030bb69cu, lockPtr);
    return nullptr;
}

void initFormatterDelegateSlots_042411a0(u8* self, u32 initVal) {
    if (self == nullptr) {
        return;
    }
    writeBe<u32>(self, 0u, 0x103fe8a4u);
    writeBe<u32>(self, 0u, 0x10426f08u);

    botw::GuestLocal<std::array<u8, 0x14>> slotArgs{};
    u8* const argsPtr = slotArgs.ptr()->data();

    writeBe<u32>(argsPtr, 0x00u, initVal);
    callVoid(0x03f9c1c4u, self + 0x08u, argsPtr + 0x00u);
    if (toGuestAddr(self) + 0x10u == 0u) {
        callVoid(0x0308e578u, 4u);
    }

    writeBe<u32>(argsPtr, 0x04u, initVal);
    callVoid(0x03f9c1c4u, self + 0x14u, argsPtr + 0x04u);
    if (toGuestAddr(self) + 0x18u == 0u) {
        callVoid(0x0308e578u, 4u);
    }

    writeBe<u32>(argsPtr, 0x08u, initVal);
    callVoid(0x03f9c1c4u, self + 0x20u, argsPtr + 0x08u);
    if (toGuestAddr(self) + 0x24u == 0u) {
        callVoid(0x0308e578u, 4u);
    }

    writeBe<u32>(argsPtr, 0x0cu, initVal);
    callVoid(0x03f9c1c4u, self + 0x28u, argsPtr + 0x0cu);
    if (toGuestAddr(self) + 0x2cu == 0u) {
        callVoid(0x0308e578u, 4u);
    }

    writeBe<u32>(argsPtr, 0x10u, initVal);
    callVoid(0x03f9c1c4u, self + 0x34u, argsPtr + 0x10u);
}

void normalizePacketFlags_0428c0ec(u8* packet) {
    u8 kind = readBe<u8>(packet, 0x0cu);
    if (kind == 0x13u) {
        writeBe<u8>(packet, 0x0cu, readBe<u8>(packet, 0x0du));
        writeBe<u8>(packet, 0x0du, 0u);
        kind = readBe<u8>(packet, 0x0cu);
        writeBe<u16>(packet, 0x10u, readBe<u16>(packet, 0x10u) | 0x400u);
    }
    if (kind == 0x18u || kind == 0x1fu) {
        u16 flags = readBe<u16>(packet, 0x10u);
        if ((flags & 8u) != 0u) {
            flags = static_cast<u16>(flags & 0xfff7u);
            writeBe<u16>(packet, 0x10u, flags);
            writeBe<u8>(packet, 0x0du, 4u);
        }
        if ((flags & 0x10u) != 0u) {
            flags = static_cast<u16>(flags & 0xffefu);
            writeBe<u16>(packet, 0x10u, flags);
            writeBe<u8>(packet, 0x0du, 6u);
        }
        if ((flags & 0x20u) != 0u) {
            writeBe<u16>(packet, 0x10u, static_cast<u16>(flags & 0xffdfu));
            writeBe<u8>(packet, 0x0du, 8u);
        }
    }
}

s64 signedMod64_04211d00(s64 lhs, s64 rhs) {
    const u32 lhsHi = static_cast<u32>(static_cast<u64>(lhs) >> 32u);
    const u32 lhsLo = static_cast<u32>(lhs);
    const u32 rhsHi = static_cast<u32>(static_cast<u64>(rhs) >> 32u);
    const u32 rhsLo = static_cast<u32>(rhs);

    if ((lhsHi & 0x80000000u) == (lhsLo & 0x80000000u) && (lhsHi == 0u || lhsHi == 0xffffffffu) &&
        (rhsHi & 0x80000000u) == (rhsLo & 0x80000000u) && (rhsHi == 0u || rhsHi == 0xffffffffu)) {
        const s32 a = static_cast<s32>(lhsLo);
        const s32 b = static_cast<s32>(rhsLo);
        const s32 rem = a - (a / b) * b;
        return static_cast<s64>(rem);
    }
    const u64 quot = callU64(0x04211df0u, lhsHi, lhsLo, rhsHi, rhsLo);
    return static_cast<s64>(static_cast<u64>(lhs) - quot * static_cast<u64>(rhs));
}

void bindUniformBlockA_03aff3dc(u32 unusedArg, const u8* progRes, const u8* stateObj, u32 paramIdx,
                                u32 blockIdx) {
    (void)unusedArg;
    bindUniformBlockEntry(progRes, stateObj, paramIdx, blockIdx, 0x48u, 0x44u, 0x30u, 0x08u, 0x0cu);
}

void bindUniformBlockB_03aff4cc(u32 unusedArg, const u8* progRes, const u8* stateObj, u32 paramIdx,
                                u32 blockIdx) {
    (void)unusedArg;
    bindUniformBlockEntry(progRes, stateObj, paramIdx, blockIdx, 0x60u, 0x5cu, 0x78u, 0x50u, 0x54u);
}

void bindUniformBlockC_03aff5bc(u32 unusedArg, const u8* progRes, const u8* stateObj, u32 paramIdx,
                                u32 blockIdx) {
    (void)unusedArg;
    bindUniformBlockEntry(progRes, stateObj, paramIdx, blockIdx, 0x228u, 0x224u, 0x78u, 0x50u,
                          0x54u);
}

bool checkDerivedRtti_0230463c(u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedRtti4(typeInfo, 0x10489b8cu, 0x10489b88u, 0x1007ed28u, 0x10489b84u,
                             0x10489b80u, 0x1007ed18u, 0x10485ed4u, 0x10486d3cu, 0x1007ed08u,
                             0x10485ed0u, 0x10486d38u, 0x1007ecf8u);
}

bool checkDerivedRtti_02370fb4(u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedRtti4(typeInfo, 0x1048a1f8u, 0x1048a1fcu, 0x10091eacu, 0x1048a1f0u,
                             0x1048a1f4u, 0x10091e9cu, 0x10485ed4u, 0x10486d3cu, 0x10091e8cu,
                             0x10485ed0u, 0x10486d38u, 0x10091e7cu);
}

bool checkDerivedRtti_0239ce1c(u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedRtti4(typeInfo, 0x1048a454u, 0x1048a458u, 0x10099420u, 0x1048a41cu,
                             0x1048a420u, 0x10099410u, 0x10485ed4u, 0x10486d3cu, 0x10099400u,
                             0x10485ed0u, 0x10486d38u, 0x100993f0u);
}

bool checkDerivedRtti_02411404(u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedRtti4(typeInfo, 0x10489f20u, 0x10489f1cu, 0x100ad400u, 0x104875b8u,
                             0x104875bcu, 0x100ad3f0u, 0x10485ed4u, 0x10486d3cu, 0x100ad3e0u,
                             0x10485ed0u, 0x10486d38u, 0x100ad3d0u);
}

bool checkDerivedRtti_02412de4(u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedRtti4(typeInfo, 0x1048aad8u, 0x1048aad4u, 0x100ad948u, 0x104875b8u,
                             0x104875bcu, 0x100ad938u, 0x10485ed4u, 0x10486d3cu, 0x100ad928u,
                             0x10485ed0u, 0x10486d38u, 0x100ad918u);
}

bool checkDerivedRtti_02418c70(u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedRtti4(typeInfo, 0x1048ab24u, 0x1048ab28u, 0x100ae908u, 0x1048ab1cu,
                             0x1048ab20u, 0x100ae8f8u, 0x10485ed4u, 0x10486d3cu, 0x100ae8e8u,
                             0x10485ed0u, 0x10486d38u, 0x100ae8d8u);
}

bool checkDerivedRtti_0241bb0c(u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedRtti4(typeInfo, 0x1048a3e8u, 0x1048a3e4u, 0x100af484u, 0x10489c30u,
                             0x10489c34u, 0x100af44cu, 0x10485ed4u, 0x10486d3cu, 0x100af43cu,
                             0x10485ed0u, 0x10486d38u, 0x100af42cu);
}

bool checkDerivedRtti_02438d00(u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedRtti4(typeInfo, 0x10489210u, 0x1048920cu, 0x100b4bacu, 0x10487130u,
                             0x10487158u, 0x100b4b9cu, 0x10485ed4u, 0x10486d3cu, 0x100b4b8cu,
                             0x10485ed0u, 0x10486d38u, 0x100b4b7cu);
}

bool checkDerivedRtti_02474d2c(u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedRtti4(typeInfo, 0x1048678cu, 0x10486790u, 0x100bee34u, 0x10485ce0u,
                             0x10485ce4u, 0x100bee14u, 0x10485cd8u, 0x10485cdcu, 0x100bede4u,
                             0x10485cd0u, 0x10485cd4u, 0x100bedd4u);
}

bool checkDerivedRtti_0247eff8(u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedRtti4(typeInfo, 0x10488eb8u, 0x10488eb4u, 0x100c0954u, 0x10485ce0u,
                             0x10485ce4u, 0x100c0944u, 0x10485cd8u, 0x10485cdcu, 0x100c0934u,
                             0x10485cd0u, 0x10485cd4u, 0x100c0924u);
}

bool checkDerivedRtti_02484cd0(u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedRtti4(typeInfo, 0x1048b0bcu, 0x1048b0c0u, 0x100c1ab0u, 0x1048643cu,
                             0x104864b0u, 0x100c1aa0u, 0x1048624cu, 0x104864acu, 0x100c1a80u,
                             0x1048623cu, 0x104864a8u, 0x100c1a60u);
}

bool checkDerivedRtti_024b6100(u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedRtti4(typeInfo, 0x10486440u, 0x104864a4u, 0x100c4c58u, 0x10486348u,
                             0x104864bcu, 0x100c4c08u, 0x10485cd8u, 0x10485cdcu, 0x100c4bf8u,
                             0x10485cd0u, 0x10485cd4u, 0x100c4aa0u);
}

bool checkDerivedRtti_024b7428(u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedRtti4(typeInfo, 0x104864b4u, 0x104864b8u, 0x100c5ce8u, 0x1048643cu,
                             0x104864b0u, 0x100c5cd8u, 0x1048624cu, 0x104864acu, 0x100c5cb8u,
                             0x1048623cu, 0x104864a8u, 0x100c5c98u);
}

bool checkDerivedRtti_0255f6f8(u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedRtti4(typeInfo, 0x1048b990u, 0x1048b994u, 0x100df7f0u, 0x1048a240u,
                             0x1048b98cu, 0x100df7e0u, 0x10485ed8u, 0x10486e88u, 0x100df7d0u,
                             0x10485ed0u, 0x10486d38u, 0x100df7c0u);
}

bool checkDerivedRtti_02653358(u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedRtti4(typeInfo, 0x1048c00cu, 0x1048c010u, 0x10100bb8u, 0x1048b5e0u,
                             0x1048b5e4u, 0x10100ba8u, 0x10485ed8u, 0x10486e88u, 0x10100b98u,
                             0x10485ed0u, 0x10486d38u, 0x10100b88u);
}

bool checkDerivedRtti_027599e4(u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedRtti4(typeInfo, 0x1048cbc8u, 0x1048cbccu, 0x10125730u, 0x1048cbc0u,
                             0x1048cbc4u, 0x10125720u, 0x10485ed8u, 0x10486e88u, 0x10125710u,
                             0x10485ed0u, 0x10486d38u, 0x10125700u);
}

bool checkDerivedRtti_0280c500(u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedRtti4(typeInfo, 0x1048d0e0u, 0x1048d0e4u, 0x1013b730u, 0x1048d0d8u,
                             0x1048d0dcu, 0x1013b720u, 0x10485ed8u, 0x10486e88u, 0x1013b710u,
                             0x10485ed0u, 0x10486d38u, 0x1013b700u);
}

bool checkDerivedRtti_0292c648(u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedRtti4(typeInfo, 0x1048df4cu, 0x1048df50u, 0x101686f0u, 0x1048cf60u,
                             0x1048cf5cu, 0x101686e0u, 0x10485ed8u, 0x10486e88u, 0x101686d0u,
                             0x10485ed0u, 0x10486d38u, 0x101686c0u);
}

u8* constructActorBehaviorStub_0247c0dc(u8* self, u8* ownerActor) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x68u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x02af9174u, self, ownerActor);
    writeBe<u32>(self, 0x1cu, 0x100c0708u);
    writeBe<u32>(self, 0x20u, 0x100c0898u);

    u8* sub = (toGuestAddr(self) + 0x4cu != 0u) ? (self + 0x4cu) : callPtr(0x0308e578u, 0x10u);
    if (sub != nullptr) {
        writeBe<u32>(sub, 0x0cu, 0x100c0678u);
        writeBe<u32>(sub, 0x00u, toGuestAddr(ownerActor) + 0x3d4u);
        writeBe<u32>(sub, 0x04u, 0x080000b5u);
        writeBe<u8>(sub, 0x08u, 0u);
        writeBe<u32>(sub, 0x0cu, 0x100c06a0u);
    }
    writeBe<u32>(self, 0x5cu, readGuestU32(0x10549dd0u));
    writeBe<u32>(self, 0x60u, readGuestU32(0x10549dd4u));
    writeBe<u32>(self, 0x64u, readGuestU32(0x10549dd8u));
    return self;
}

u32 tryRequestRouteEvent_02a10074(u8* self, u32 eventArg) {
    u8* const lockPtr = self + 0x1cu;
    callVoid(0x030bb668u, lockPtr);
    if (callU32(0x02a10068u, self) != 0u) {
        callVoid(0x030bb69cu, lockPtr);
        return 0u;
    }
    u32 result = 0u;
    if (callU32(0x0378da88u, self + 0x284u) != 0u) {
        u8* const subObj = toHostPtr(readBe<u32>(self, 0x290u));
        if (subObj != nullptr) {
            result = callU32(0x02a0af94u, subObj, eventArg, 1u);
            if (result != 0u) {
                u8* const globalMgr = toHostPtr(readGuestU32(0x10469978u));
                if (globalMgr != nullptr) {
                    callVoid(0x02eb7030u, globalMgr, eventArg);
                }
                callVoid(0x02a0af94u, self + 0x294u, eventArg, 0u);
            }
        }
    }
    callVoid(0x030bb69cu, lockPtr);
    return result;
}

u32 checkActorMountCondition_026fb7ec(u8* self, u32 argA, u32 argB) {
    if (callU32(0x026fb6e0u, self, argA, argB) == 0u &&
        callU32(0x025ca994u, self, argA, argB) != 0u) {
        return 1u;
    }
    const u8* const actorPtr0 = toHostPtr(readGuestU32(readBe<u32>(self, 0u) + 0x39cu));
    const u8* const sub0 = toHostPtr(readBe<u32>(actorPtr0, 0x78u));
    u32 slotAddr0 = readBe<u32>(sub0, 0x244u);
    if (readBe<u32>(sub0, 0x240u) > 3u) {
        slotAddr0 += 0x0cu;
    }
    if (readGuestU32(slotAddr0) != 0u) {
        const u8* const actorPtr1 = toHostPtr(readGuestU32(readBe<u32>(self, 0u) + 0x39cu));
        const u8* const sub1 = toHostPtr(readBe<u32>(actorPtr1, 0x78u));
        u32 slotAddr1 = readBe<u32>(sub1, 0x244u);
        if (readBe<u32>(sub1, 0x240u) > 3u) {
            slotAddr1 += 0x0cu;
        }
        const u8* const target = toHostPtr(readGuestU32(slotAddr1));
        if (readBe<u8>(target, 0x8cu) != 0u && callU32(0x026fb1d0u, self, argA) != 0u) {
            return 1u;
        }
    }
    return 0u;
}

u8 checkQuestFlagsOrActorBit_029e7308(const u8* actor) {
    const u32 mgrAddr = readGuestU32(0x1046d5b0u);
    if (mgrAddr != 0u) {
        const u8* const mgr = toHostPtr(mgrAddr);
        botw::GuestLocal<std::array<u8, 0x0c>> queryBuf{};
        u8* const bufPtr = queryBuf.ptr()->data();
        writeBe<u8>(bufPtr, 0x00u, 0u);

        static constexpr std::array<u32, 7> kFlagStrAddrs = {
            0x10184b00u, 0x10184b14u, 0x10184b28u, 0x10184b3cu,
            0x10184b50u, 0x10184b64u, 0x10184b78u,
        };
        for (size_t i = 0; i < kFlagStrAddrs.size(); ++i) {
            writeBe<u32>(bufPtr, 0x04u, kFlagStrAddrs[i]);
            writeBe<u32>(bufPtr, 0x08u, 0x10263910u);
            callVoid(0x0320fa14u, toHostPtr(readGuestU32(readBe<u32>(mgr, 0x710u))), bufPtr,
                     bufPtr + 0x04u, readBe<u8>(mgr, 0x714u), 1u);
            if (readBe<u8>(bufPtr, 0x00u) != 0u) {
                return (i == 0 || i == 6) ? 1u : 0u;
            }
        }
    }
    return static_cast<u8>((readBe<u8>(actor, 0xc8u) >> 6u) & 1u);
}

BOTW_EXPORT(0x03bc1ff4, &tryReleaseAudioResource_03bc1ff4);
BOTW_EXPORT(0x03b663d4, &startSoundByName_03b663d4);
BOTW_EXPORT(0x03bd74c0, &queryAudioSourcePosition_03bd74c0);
BOTW_EXPORT(0x03bc69b8, &constructAudioStreamBase_03bc69b8);
BOTW_EXPORT(0x03be6978, &configureAudioOutputMode_03be6978);
BOTW_EXPORT(0x03bafcfc, &prepareAudioVoiceChannels_03bafcfc);
BOTW_EXPORT(0x03beb580, &setAudioDeviceHandler_03beb580);
BOTW_EXPORT(0x03b84a54, &playAndSetSoundPitch_03b84a54);
BOTW_EXPORT(0x03b84c34, &acquireSoundHandle_03b84c34);
BOTW_EXPORT(0x03b917b4, &constructSoundChannelPool_03b917b4);
BOTW_EXPORT(0x03bb8d68, &stepAudioRingDecoder_03bb8d68);
BOTW_EXPORT(0x03bd27dc, &openOrReuseStreamFile_03bd27dc);
BOTW_EXPORT(0x042411a0, &initFormatterDelegateSlots_042411a0);
BOTW_EXPORT(0x0428c0ec, &normalizePacketFlags_0428c0ec);
BOTW_EXPORT(0x04211d00, &signedMod64_04211d00);
BOTW_EXPORT(0x03aff3dc, &bindUniformBlockA_03aff3dc);
BOTW_EXPORT(0x03aff4cc, &bindUniformBlockB_03aff4cc);
BOTW_EXPORT(0x03aff5bc, &bindUniformBlockC_03aff5bc);
BOTW_EXPORT(0x0230463c, &checkDerivedRtti_0230463c);
BOTW_EXPORT(0x02370fb4, &checkDerivedRtti_02370fb4);
BOTW_EXPORT(0x0239ce1c, &checkDerivedRtti_0239ce1c);
BOTW_EXPORT(0x02411404, &checkDerivedRtti_02411404);
BOTW_EXPORT(0x02412de4, &checkDerivedRtti_02412de4);
BOTW_EXPORT(0x02418c70, &checkDerivedRtti_02418c70);
BOTW_EXPORT(0x0241bb0c, &checkDerivedRtti_0241bb0c);
BOTW_EXPORT(0x02438d00, &checkDerivedRtti_02438d00);
BOTW_EXPORT(0x02474d2c, &checkDerivedRtti_02474d2c);
BOTW_EXPORT(0x0247eff8, &checkDerivedRtti_0247eff8);
BOTW_EXPORT(0x02484cd0, &checkDerivedRtti_02484cd0);
BOTW_EXPORT(0x024b6100, &checkDerivedRtti_024b6100);
BOTW_EXPORT(0x024b7428, &checkDerivedRtti_024b7428);
BOTW_EXPORT(0x0255f6f8, &checkDerivedRtti_0255f6f8);
BOTW_EXPORT(0x02653358, &checkDerivedRtti_02653358);
BOTW_EXPORT(0x027599e4, &checkDerivedRtti_027599e4);
BOTW_EXPORT(0x0280c500, &checkDerivedRtti_0280c500);
BOTW_EXPORT(0x0292c648, &checkDerivedRtti_0292c648);
BOTW_EXPORT(0x0247c0dc, &constructActorBehaviorStub_0247c0dc);
BOTW_EXPORT(0x02a10074, &tryRequestRouteEvent_02a10074);
BOTW_EXPORT(0x026fb7ec, &checkActorMountCondition_026fb7ec);
BOTW_EXPORT(0x029e7308, &checkQuestFlagsOrActorBit_029e7308);

} // namespace gsys
