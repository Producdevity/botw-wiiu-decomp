#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

[[maybe_unused]] constexpr u32 kOsBlockSetAddr = 0x04004fd8u;
[[maybe_unused]] constexpr u32 kOsGetCoreIdAddr = 0x04005070u;

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readGuestS32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*botw::guest_to_host<botw::be<s32>>(addr));
#else
    (void)addr;
    return 0;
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

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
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
    const u32 target = static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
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

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<botw::gptr<u8>*>(p) = v; }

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

[[maybe_unused]] inline void initSafeString(u8* buf, u32 cstrAddr) {
    writeU32(buf + 0x00u, cstrAddr);
    writeU32(buf + 0x04u, kSafeStringVtblAddr);
}

[[maybe_unused]] inline void initFixedSafeString(u8* buf, u32 cap, u32 baseVtblAddr,
                                                 u32 derivedVtblAddr) {
    writeU32(buf + 0x00u, toGuestAddr(buf + 0x0cu));
    writeU32(buf + 0x04u, kSafeStringVtblAddr);
    writeU32(buf + 0x08u, cap);
    writeU32(buf + 0x04u, kBufferedSafeStringVtblAddr);
    callVoid(0x030b0fbcu, buf);
    writeU32(buf + 0x04u, baseVtblAddr);
    writeU8(readPtr(buf + 0x00u), readGuestU8(kNullCharAddr));
    writeU32(buf + 0x04u, derivedVtblAddr);
}

[[maybe_unused]] inline void initEmptyPair(u8* pair) {
    writeU32(pair + 0x04u, 0u);
    writeU32(pair + 0x00u, 0u);
}

[[maybe_unused]] inline void initEmptyListHead(u8* head) {
    writeU32(head + 0x00u, 0u);
    writeU32(head + 0x04u, 0u);
    writeU32(head + 0x08u, 0u);
}

[[maybe_unused]] inline void initParamWithLabels(u8* paramPtr, u32 nameAddr, u32 labelAddr,
                                                 u32 vtblAddr, u8* owner) {
    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    botw::GuestLocal<std::array<u8, 8>> labelStr{};
    initSafeString(nameStr.ptr()->data(), nameAddr);
    initSafeString(labelStr.ptr()->data(), labelAddr);
    callVoid(0x03acfe58u, paramPtr);
    writeU32(paramPtr + 0x08u, vtblAddr);
    callVoid(0x03acfdfcu, paramPtr, nameStr.ptr()->data(), nameStr.ptr()->data(),
             labelStr.ptr()->data(), owner);
    writeU32(paramPtr + 0x0cu, 0u);
}

[[maybe_unused]] inline u32 ppcSlw1(u32 shift) {
    const u32 s = shift & 0x3fu;
    return s < 32u ? (1u << s) : 0u;
}

[[maybe_unused]] inline u32 evalSoundChannelWindow(f32& outThresh, u8*& outHolder, u8* self) {
    if (callS32(0x03556b44u) != 0) {
        return 0u;
    }
    u8* const mgr = readGuestPtr(0x1047be88u);
    if (readGuestU8(0x104701edu) == 0u) {
        u8* arg = nullptr;
        if (readU32(mgr + 0x45cu) > 3u) {
            arg = readPtr(readPtr(mgr + 0x464u) + 0x0cu);
        }
        const u32 state = callU32(0x0366ad14u, arg);
        if (state > 1u) {
            if (state < 4u) {
                return 0u;
            }
            if (state > 5u && state < 8u) {
                return 0u;
            }
        }
    }
    u8* slot = nullptr;
    if (readU32(mgr + 0x45cu) > 4u) {
        slot = readPtr(readPtr(mgr + 0x464u) + 0x10u);
    }
    f32 thresh = readF32(slot + 0x2cu);
    if (readGuestU8(0x104701eeu) != 0u) {
        thresh = readGuestF32(0x104701e8u);
    }
    outThresh = thresh;
    outHolder = readPtr(self + 0x0cu);
    return 1u;
}

[[maybe_unused]] inline void bindCoreSlotPointersCommon(u8* self, u32 arrBase0, u32 arrBase1,
                                                        u32 arrBase2, u32 arrBase3, u32 ptrBase0,
                                                        u32 ptrBase1) {
    const u32 coreId = callU32(kOsGetCoreIdAddr);
    const u32 slot = readGuestU32(0x1054aba0u + coreId * 4u);
    const u32 off = (slot < 3u) ? (slot * 4u) : 0u;
    writePtr(self + 0xb4u + off, self + arrBase0 + off);
    writePtr(self + 0xc0u + off, self + arrBase1 + off);
    writePtr(self + 0xccu + off, self + arrBase2 + off);
    writePtr(self + 0xd8u + off, self + arrBase3 + off);
    writePtr(self + 0x30u + off, self + ptrBase0);
    writePtr(self + 0x3cu + off, self + ptrBase1);
}

[[maybe_unused]] inline void initParamObjCommon(u8* self, u32 nameAddr, u32 vtblA, u32 vtblB,
                                                u32 vtblC, u32 vtblD, u32 vtblE, u32 vtblF,
                                                u32 vtblG, u32 vtblH) {
    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    initSafeString(nameStr.ptr()->data(), nameAddr);
    callVoid(0x03ad3140u, self, nameStr.ptr()->data(), 0u);
    writeU32(self + 0x190u, 0x1cu);
    writeU32(self + 0x020u, vtblA);
    writeU32(self + 0x18cu, vtblB);
    initFixedSafeString(self + 0x194u, 0x80u, vtblC, vtblD);
    callVoid(0x037e591cu, self + 0x220u);
    writeU32(self + 0x020u, vtblE);
    writeU32(self + 0x238u, vtblF);
    writeU32(self + 0x18cu, vtblG);
    writeU32(self + 0x220u, vtblH);
}

[[maybe_unused]] inline u32 allocBufferBlock(u8* heap, u32 size, u32 align, u32 flags,
                                             u8* outBlock) {
    u8* const handle = callPtr(0x0308e5a0u, 0x1cu, heap, 4u);
    if (handle == nullptr) {
        callVoid(0x03a4db98u, nullptr, size, heap, align, flags);
        callVoid(0x03a4d844u, outBlock, nullptr, 0u);
    } else {
        callVoid(0x03a4d9f4u, handle);
        writeU32(handle + 0x18u, 0x103058c0u);
        callVoid(0x03a4db98u, handle, size, heap, align, flags);
        callVoid(0x03a4d844u, outBlock, handle, 0u);
    }
    return readU32(outBlock + 0x00u);
}

} // namespace

namespace ksys {

void clearResourceSlots_0336b828(u8* self) {
    writeU8(self + 0x58u, 0u);
    for (u32 i = 0u; i < 5u; ++i) {
        u8* const handle = self + 0x28u + i * 8u;
        const u32 ptrOff = 0x14u + i * 4u;
        if (callS32(0x0378c788u, handle) == 0) {
            callVoid(0x0378c734u, handle);
        }
        u8* const obj = readPtr(self + ptrOff);
        if (obj != nullptr) {
            callVoid(0x037970d4u, obj, 0u);
            writeU32(self + ptrOff, 0u);
        }
    }
    callVoid(0x0336acc8u, self);
}

u8* constructMessageBuffer_0361e914(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x128u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU8(self + 0x14u, 0u);
    writeU8(self + 0x15u, 1u);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x00u, 0x102fc548u);
    initFixedSafeString(self + 0x1cu, 0x100u, 0x102fc558u, 0x102fc588u);
    return self;
}

u8* constructDebugString_03889e4c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x120u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x11cu, 0x1032cfe8u);
    initFixedSafeString(self, 0x100u, 0x1032cf80u, 0x1032cfb0u);
    writeU32(self + 0x118u, 0u);
    writeU32(self + 0x10cu, 0u);
    writeU32(self + 0x114u, 0u);
    writeU32(self + 0x110u, 0u);
    return self;
}

u8* constructAudioStreamNode_03517be0(u8* self, const u8* spec) {
    const u32 kind = readU32(spec);
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x7cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x102d52acu);
    callVoid(0x03511b58u, self + 0x04u);
    writeU8(self + 0x64u, 0u);
    writeU32(self + 0x00u, 0x102d532cu);
    writeU32(self + 0x68u, 0u);

    u8* const node = self + 0x6cu;
    writePtr(node + 0x04u, self);
    writeU32(node + 0x00u, 0x102d527cu);
    writeU16(node + 0x08u, 0u);
    writeU16(node + 0x0au, 0xffffu);
    writeU32(node + 0x0cu, 0x03517f10u);
    writeU32(node + 0x00u, 0x102d5294u);

    if (5u < kind && kind < 10u) {
        writeU32(self + 0x68u, static_cast<u32>(readGuestU8(0x102d530eu + kind)));
    }
    return self;
}

void bindCoreSlotPointersA_03793000(u8* self) {
    bindCoreSlotPointersCommon(self, 0x84u, 0x90u, 0x9cu, 0xa8u, 0x24u, 0x2cu);
}

void bindCoreSlotPointersB_03793128(u8* self) {
    bindCoreSlotPointersCommon(self, 0x54u, 0x60u, 0x6cu, 0x78u, 0x20u, 0x28u);
}

u8* constructNamedTag32_031ff930(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x50u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x1cu, 0u);
    initFixedSafeString(self + 0x24u, 0x20u, 0x10296648u, 0x10296678u);
    return self;
}

u32 isSoundChannelAboveMin_03556b64(u8* self) {
    f32 thresh = 0.0f;
    u8* holder = nullptr;
    if (evalSoundChannelWindow(thresh, holder, self) == 0u) {
        return 0u;
    }
    return (thresh < readF32(readPtr(holder + 0x1bcu) + 0x28u)) ? 1u : 0u;
}

u32 isSoundChannelBelowMax_03556c80(u8* self) {
    f32 thresh = 0.0f;
    u8* holder = nullptr;
    if (evalSoundChannelWindow(thresh, holder, self) == 0u) {
        return 0u;
    }
    u8* entry = readPtr(holder + 0x1bcu);
    if (readU32(holder + 0x1b8u) > 1u) {
        entry += 0x4cu;
    }
    return (readF32(entry + 0x28u) < thresh) ? 1u : 0u;
}

u8* constructNamedResource64_0332191c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x7cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initFixedSafeString(self, 0x40u, 0x102af3c8u, 0x102af3f8u);
    callVoid(0x037e5ec0u, self + 0x4cu);
    return self;
}

u8* constructNamedResource256_035a091c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x110u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initFixedSafeString(self, 0x100u, 0x102e8a90u, 0x102e8ac0u);
    writeU8(self + 0x10cu, 0u);
    return self;
}

u8* constructActorRefName_031120d8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x50u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initFixedSafeString(self, 0x40u, 0x102809b0u, 0x102809e0u);
    return self;
}

u8* constructTagWrapper32_03713d38(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x30u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initFixedSafeString(self + 0x04u, 0x20u, 0x1030ad70u, 0x1030ada0u);
    return self;
}

u8* constructPhysicsParamHolder_032ae99c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x13cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x102a41bcu);
    callVoid(0x0420cbd8u, self + 0x14u, 5u, 0x30u, 0x037e5ec0u);
    writeU32(self + 0x104u, 0u);
    writeU32(self + 0x108u, 0u);
    writeU32(self + 0x10cu, 0u);
    writeU32(self + 0x110u, 0u);
    initEmptyListHead(self + 0x114u);
    initEmptyListHead(self + 0x120u);
    initEmptyListHead(self + 0x12cu);
    writeU32(self + 0x138u, 0u);
    return self;
}

u8* constructModelAssetHandle_032da58c(u8* self, u8* initArg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x50u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x037b7cf0u, self, initArg);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x0cu, 0x102aa830u);
    writeU32(self + 0x30u, 0u);
    writeU32(self + 0x34u, 0u);
    writeU32(self + 0x2cu, 0xffffffffu);
    writeU32(self + 0x28u, 0xffffffffu);
    callVoid(0x0378dca0u, self + 0x38u);
    const u32 defaultVal = readGuestU32(0x102aa6e0u);
    writeU32(self + 0x44u, defaultVal);
    writeU32(self + 0x48u, defaultVal);
    writeU8(self + 0x4cu, 0u);
    return self;
}

u8* constructNamePairNode_034d6608(u8* self, const u8* tagPtr, const u8* namePtr) {
    const u32 tagVal = readU32(tagPtr);
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x2cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x04u, kSafeStringVtblAddr);
    writeU32(self + 0x00u, readU32(namePtr));
    writeU32(self + 0x08u, tagVal);
    writeU32(self + 0x28u, 0x102cd8ccu);
    initEmptyListHead(self + 0x0cu);
    initEmptyPair(self + 0x18u);
    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x20u, 0u);
    return self;
}

u8* constructAudioControlBlock_0313d09c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x38u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    initEmptyPair(self + 0x08u);
    initEmptyPair(self + 0x10u);
    initEmptyPair(self + 0x18u);
    initEmptyPair(self + 0x20u);
    writeU8(self + 0x2cu, 0u);
    writeU32(self + 0x34u, 0u);
    writeU32(self + 0x30u, 0u);
    writeU32(self + 0x28u, readGuestU32(0x10285910u));
    writeU8(self + 0x2fu, 0u);
    writeU8(self + 0x2du, 0u);
    writeU8(self + 0x2eu, 0u);
    return self;
}

u8* constructEventTaskNode_03502104(u8* self, u8* initArg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x34u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x0379468cu, self, initArg);
    writeU32(self + 0x0cu, 0x102d1c38u);
    initSafeString(self + 0x10u, kNullCharAddr);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x1cu, 0u);
    initSafeString(self + 0x20u, kNullCharAddr);
    initSafeString(self + 0x28u, kNullCharAddr);
    writeU32(self + 0x30u, 0u);
    return self;
}

u8* constructEffectCallbackPair_03999a04(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x24u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x20u, 0x1034b2f4u);
    writeU32(self + 0x00u, 0x1034b2b8u);
    writeU32(self + 0x04u, 1u);
    writeU32(self + 0x10u, 0x1034b2d0u);
    writeU32(self + 0x14u, 1u);
    return self;
}

u8* constructDualListEntry_031edac4(u8* self, u32 vtblAddr, u32 userData) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x30u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, vtblAddr);
    initEmptyListHead(self + 0x04u);
    initEmptyListHead(self + 0x10u);
    writeU8(self + 0x2cu, 0u);
    writeU32(self + 0x1cu, userData);
    writeU32(self + 0x28u, 0u);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x24u, 0u);
    return self;
}

u8* constructFourParams_0344363c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x48u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03acfe58u, self + 0x08u);
    writeU32(self + 0x10u, 0x102c6c2cu);
    callVoid(0x03acfe58u, self + 0x18u);
    writeU32(self + 0x20u, 0x102c6c2cu);
    callVoid(0x03acfe58u, self + 0x28u);
    writeU32(self + 0x30u, 0x102c6b9cu);
    callVoid(0x03acfe58u, self + 0x38u);
    writeU32(self + 0x40u, 0x102c6b9cu);
    return self;
}

u8* constructTerrainMaterialParam_0397c79c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x64u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03ad4ed0u, self);
    writeU32(self + 0x18u, 0x10349260u);

    initParamWithLabels(self + 0x1cu, 0x1034909cu, 0x103487d2u, 0x10348a74u, self);
    initParamWithLabels(self + 0x2cu, 0x103490b4u, 0x103487d2u, 0x10348a74u, self);
    initParamWithLabels(self + 0x3cu, 0x103490a4u, 0x103487d2u, 0x10348a74u, self);

    u8* const paramD = self + 0x4cu;
    initParamWithLabels(paramD, 0x103490c4u, 0x103487d8u, 0x10348dd4u, self);
    writeU8(paramD + 0x14u, 0u);
    writeU32(paramD + 0x10u, 0u);
    writeU32(paramD + 0x08u, 0x10348e64u);
    return self;
}

void dispatchCollisionPair_038dc0b4(u8* self, u32 unusedParam, u8* objA, u8* objB) {
    (void)unusedParam;
    callVoid(0x0406bfd8u);
    const s32 idA = callS32(0x03487148u, objA);
    const s32 idB = callS32(0x03487148u, objB);
    const s32 baseId = readS32(self + 0x10u);
    const u32 bitB = static_cast<u32>(idB - baseId);
    const u32 bitA = static_cast<u32>(idA - baseId);

    if ((ppcSlw1(bitB) & ~readU32(objA + 0x58u)) == 0u ||
        (~readU32(objB + 0x58u) & ppcSlw1(bitA)) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 4>> localId{};
    u8* maskA = readPtr(objA + 0x68u);
    if (maskA != nullptr) {
        writeS32(localId.ptr()->data(), idB);
        const u32 wordIdx = callU32(0x0332ebe4u, localId.ptr()->data());
        const u8* const wordPtr = (wordIdx < 2u) ? (maskA + wordIdx * 4u) : maskA;
        writeS32(localId.ptr()->data(), idB);
        const u32 bitIdx = callU32(0x0332ec60u, localId.ptr()->data());
        if ((readU32(wordPtr) & ppcSlw1(bitIdx)) != 0u) {
            callVoid(0x034b6f14u, readPtr(self + 0x08u), readPtr(objA + 0x68u), objA, objB);
        }
    }

    u8* maskB = readPtr(objB + 0x68u);
    if (maskB != nullptr) {
        writeS32(localId.ptr()->data(), idA);
        const u32 wordIdx = callU32(0x0332ebe4u, localId.ptr()->data());
        const u8* const wordPtr = (wordIdx < 2u) ? (maskB + wordIdx * 4u) : maskB;
        writeS32(localId.ptr()->data(), idA);
        const u32 bitIdx = callU32(0x0332ec60u, localId.ptr()->data());
        if ((readU32(wordPtr) & ppcSlw1(bitIdx)) != 0u) {
            callVoid(0x034b6f14u, readPtr(self + 0x08u), readPtr(objB + 0x68u), objB, objA);
        }
    }

    if (callS32(0x034d824cu, self, bitA, bitB) != 0) {
        u8* const entry = callPtr(0x034d7044u, self, bitA, bitB);
        if (callS32(0x03485c18u, objA) != 0 && callS32(0x03485c18u, objB) != 0) {
            u8* first = objA;
            u8* second = objB;
            if (idA != readS32(entry + 0x48u)) {
                first = objB;
                second = objA;
            }
            callVoid(0x034b6fa8u, readPtr(self + 0x08u), entry, first, second);
        }
    }
}

u8* constructClothRootParam_0393b1d8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x2ccu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initParamObjCommon(self, 0x1033d8d0u, 0x1033d840u, 0x1033d798u, 0x1033d7a8u, 0x1033d7d8u,
                       0x1033d8dcu, 0x1033d984u, 0x1033d974u, 0x1033d994u);
    callVoid(0x032aa15cu, self + 0x240u);
    botw::GuestLocal<std::array<u8, 8>> childNameStr{};
    initSafeString(childNameStr.ptr()->data(), 0x1033d8c0u);
    callVoid(0x03ad41f4u, self, self + 0x240u, childNameStr.ptr()->data());
    return self;
}

u32 isPosNearActiveCell_0348367c(u8* self, const u8* pos) {
    if (readU8(self + 0x174u) != 0u) {
        return 0u;
    }
    u8* const lock = self + 0x118u;
    callVoid(0x030bb668u, lock);
    if (readU32(self + 0x08u) == 0u) {
        callVoid(0x030bb69cu, lock);
        return 0u;
    }
    const s32 stepX = readS32(self + 0x15cu);
    const s32 stepZ = readS32(self + 0x160u);
    if (stepX == 0 && stepZ == 0) {
        callVoid(0x030bb69cu, lock);
        return 1u;
    }

    s32 idxX = (static_cast<s32>(readF32(pos + 0x00u)) - readS32(self + 0x154u)) / stepX;
    const s32 maxX = readS32(self + 0x164u) - 1;
    if (idxX < 0) {
        idxX = 0;
    } else if (maxX < idxX) {
        idxX = maxX;
    }

    s32 idxZ = (static_cast<s32>(readF32(pos + 0x08u)) - readS32(self + 0x158u)) / stepZ;
    const s32 maxZ = readS32(self + 0x168u) - 1;
    if (idxZ < 0) {
        idxZ = 0;
    } else if (maxZ < idxZ) {
        idxZ = maxZ;
    }

    const s32 dx = idxX - readS32(self + 0x16cu);
    const u32 maskX = static_cast<u32>(dx >> 31);
    const s32 absDx = static_cast<s32>((static_cast<u32>(dx) ^ maskX) - maskX);
    if (absDx < 2) {
        const s32 dz = idxZ - readS32(self + 0x170u);
        const u32 maskZ = static_cast<u32>(dz >> 31);
        const s32 absDz = static_cast<s32>((static_cast<u32>(dz) ^ maskZ) - maskZ);
        if (absDz < 2) {
            callVoid(0x030bb69cu, lock);
            return 1u;
        }
    }

    callVoid(0x030bb69cu, lock);
    return 0u;
}

u8* constructActorSensor_0311f3c0(u8* self, u8* initArg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x144u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03789cb0u, self, initArg);
    writeU32(self + 0xe8u, 0x102839b8u);
    writeU32(self + 0x00u, 0x10283aa8u);

    u8* const sub = self + 0xecu;
    callVoid(0x0378bf64u, sub, self);
    writeU32(sub + 0x14u, 0x1028383cu);

    u8* const node = sub + 0x18u;
    writePtr(node + 0x04u, self);
    writeU32(node + 0x00u, 0x1028379cu);
    writeU16(node + 0x08u, 0u);
    writeU16(node + 0x0au, 0xffffu);
    writeU32(node + 0x0cu, 0x031222f8u);
    writeU32(sub + 0x18u, 0x1028385cu);

    callVoid(kOsBlockSetAddr, self + 0x114u, 0u, 0xcu);
    writeU8(self + 0x120u, 0u);
    writeU8(self + 0x121u, 0xffu);
    writeU8(self + 0x122u, 0u);
    writeU8(self + 0x123u, 0xffu);
    writeU16(self + 0x124u, 0u);
    writeU32(self + 0x12cu, 0u);
    writeU8(self + 0x127u, 0u);
    writeU32(self + 0x128u, 0u);
    writeU8(self + 0x126u, 0u);
    writeU32(self + 0x130u, 0u);
    writeU32(self + 0x134u, 0u);
    callVoid(0x03420860u, self + 0x138u);
    writeU32(self + 0x140u, 0u);
    writePtr(self + 0x84u, sub);
    return self;
}

u8* createMapObjectNode_03594f98(u8* unusedSelf, u8* nameArg, u32 align) {
    (void)unusedSelf;
    u8* const heap = callPtr(0x037d36f8u, nameArg);
    u32 prevHeapToken = 1u;
    if (heap != nullptr) {
        prevHeapToken = callU32(0x030aa420u, readGuestPtr(0x1046c8b0u), heap);
    }
    botw::GuestLocal<std::array<u8, 8>> allocInfo{};
    u8* const node = callPtr(0x0308e5f8u, 0x84u, heap, align, allocInfo.ptr()->data());
    if (node != nullptr) {
        callVoid(0x037e591cu, node);
        writeU32(node + 0x00u, 0x102e6ae4u);
        writeU32(node + 0x18u, 0x102e6b5cu);
        writeU32(node + 0x20u, 0x102e6b6cu);
        writeU32(node + 0x24u, 0u);
        initFixedSafeString(node + 0x28u, 0x50u, 0x102e6c7cu, 0x102e6cacu);
    }
    if (prevHeapToken != 1u) {
        callVoid(0x030aa420u, readGuestPtr(0x1046c8b0u), prevHeapToken);
    }
    return node;
}

u8* constructCameraOffset_031e6a68(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xf4u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initFixedSafeString(self, 0x40u, 0x10293c6cu, 0x10293c9cu);
    writeU32(self + 0xdcu, 0u);
    writeU32(self + 0x4cu, 0u);
    writeU32(self + 0xd0u, 0u);
    const u32 defaultX = readGuestU32(0x10549db0u);
    const u32 defaultY = readGuestU32(0x10549db4u);
    writeU32(self + 0xecu, defaultX);
    writeU32(self + 0xd8u, 0u);
    writeU32(self + 0xf0u, defaultY);
    writeU32(self + 0xe4u, defaultX);
    writeU32(self + 0xe8u, defaultY);
    writeU32(self + 0xd4u, 3u);
    writeU32(self + 0xe0u, readGuestU32(0x10293fe8u));
    return self;
}

u8* constructTaskQueueNode_03151ac4(u8* self, const u8* spec) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x88u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x102873bcu);
    u8* const listNode = self + 0x04u;
    writePtr(listNode + 0x04u, listNode);
    writeU32(listNode + 0x08u, 0u);
    writePtr(listNode + 0x00u, listNode);
    writeU32(listNode + 0x0cu, 0xffffffffu);
    initEmptyPair(self + 0x14u);
    callVoid(0x030bb49cu, self + 0x1cu);
    writeU32(self + 0x58u, readU32(spec + 0x00u));
    writeU32(self + 0x5cu, readU32(spec + 0x04u));
    writeU32(self + 0x64u, readGuestU32(0x10287314u));
    writeU32(self + 0x60u, readU32(spec + 0x08u));
    writeU8(self + 0x68u, 0u);

    u8* const queue = self + 0x6cu;
    writeU32(queue + 0x10u, 0x10287090u);
    callVoid(0x04211384u, queue, 0x10u);
    callVoid(0x0420cbd8u, queue, 2u, 8u, 0x03156a3cu);
    writeU32(self + 0x80u, 0u);
    writeU32(self + 0x84u, 0u);
    writeU32(self + 0x10u, 0x1f0u);
    return self;
}

} // namespace ksys

BOTW_EXPORT(0x0336b828, &ksys::clearResourceSlots_0336b828);
BOTW_EXPORT(0x0361e914, &ksys::constructMessageBuffer_0361e914);
BOTW_EXPORT(0x03889e4c, &ksys::constructDebugString_03889e4c);
BOTW_EXPORT(0x03517be0, &ksys::constructAudioStreamNode_03517be0);
BOTW_EXPORT(0x03793000, &ksys::bindCoreSlotPointersA_03793000);
BOTW_EXPORT(0x03793128, &ksys::bindCoreSlotPointersB_03793128);
BOTW_EXPORT(0x031ff930, &ksys::constructNamedTag32_031ff930);
BOTW_EXPORT(0x03556b64, &ksys::isSoundChannelAboveMin_03556b64);
BOTW_EXPORT(0x03556c80, &ksys::isSoundChannelBelowMax_03556c80);
BOTW_EXPORT(0x0332191c, &ksys::constructNamedResource64_0332191c);
BOTW_EXPORT(0x035a091c, &ksys::constructNamedResource256_035a091c);
BOTW_EXPORT(0x031120d8, &ksys::constructActorRefName_031120d8);
BOTW_EXPORT(0x03713d38, &ksys::constructTagWrapper32_03713d38);
BOTW_EXPORT(0x032ae99c, &ksys::constructPhysicsParamHolder_032ae99c);
BOTW_EXPORT(0x032da58c, &ksys::constructModelAssetHandle_032da58c);
BOTW_EXPORT(0x034d6608, &ksys::constructNamePairNode_034d6608);
BOTW_EXPORT(0x0313d09c, &ksys::constructAudioControlBlock_0313d09c);
BOTW_EXPORT(0x03502104, &ksys::constructEventTaskNode_03502104);
BOTW_EXPORT(0x03999a04, &ksys::constructEffectCallbackPair_03999a04);
BOTW_EXPORT(0x031edac4, &ksys::constructDualListEntry_031edac4);
BOTW_EXPORT(0x0344363c, &ksys::constructFourParams_0344363c);
BOTW_EXPORT(0x0397c79c, &ksys::constructTerrainMaterialParam_0397c79c);
BOTW_EXPORT(0x038dc0b4, &ksys::dispatchCollisionPair_038dc0b4);
BOTW_EXPORT(0x0393b1d8, &ksys::constructClothRootParam_0393b1d8);
BOTW_EXPORT(0x0348367c, &ksys::isPosNearActiveCell_0348367c);
BOTW_EXPORT(0x0311f3c0, &ksys::constructActorSensor_0311f3c0);
BOTW_EXPORT(0x03594f98, &ksys::createMapObjectNode_03594f98);
BOTW_EXPORT(0x031e6a68, &ksys::constructCameraOffset_031e6a68);
BOTW_EXPORT(0x03151ac4, &ksys::constructTaskQueueNode_03151ac4);
