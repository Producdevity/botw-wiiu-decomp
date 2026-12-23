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

[[maybe_unused]] constexpr u32 kGx2DrawIndexedEx2Addr = 0x040045f0u;
[[maybe_unused]] constexpr u32 kGx2SetGeometryUniformBlockAddr = 0x04004818u;
[[maybe_unused]] constexpr u32 kGx2SetPixelUniformBlockAddr = 0x04004848u;
[[maybe_unused]] constexpr u32 kGx2SetVertexUniformBlockAddr = 0x04004918u;
[[maybe_unused]] constexpr u32 kOsBlockMoveAddr = 0x04004fd0u;
[[maybe_unused]] constexpr u32 kMemsetAddr = 0x040052a8u;

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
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

[[maybe_unused]] inline s8 readS8(const u8* p) { return static_cast<s8>(*p); }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeS16(u8* p, s16 v) { *reinterpret_cast<botw::be<s16>*>(p) = v; }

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

[[maybe_unused]] inline void initSafeString(u8* buf, u32 cstrAddr) {
    writeU32(buf + 0x00u, cstrAddr);
    writeU32(buf + 0x04u, kSafeStringVtblAddr);
}

[[maybe_unused]] inline void initBufferedSafeString(u8* hdr, u8* storage, u32 capacity) {
    writePtr(hdr + 0x00u, storage);
    writeU32(hdr + 0x04u, kBufferedSafeStringVtblAddr);
    writeU32(hdr + 0x08u, capacity);
    callVoid(0x030b0fbcu, hdr);
}

[[maybe_unused]] inline void initEmptyListHead(u8* head) {
    writeU32(head + 0x00u, 0u);
    writeU32(head + 0x04u, 0u);
    writeU32(head + 0x08u, 0u);
}

[[maybe_unused]] inline u8* resolveRelPtr(const u8* fieldPtr) {
    const s32 rel = readS32(fieldPtr);
    if (rel == 0) {
        return nullptr;
    }
    return const_cast<u8*>(fieldPtr) + rel;
}

[[maybe_unused]] inline const u8* findSoundTableEntry(const u8* self, const u8* soundId) {
    const s32 packed = readS32(soundId);
    const s32 groupIdx = packed >> 16;
    u32 itemIdx = static_cast<u32>(static_cast<s32>(static_cast<s16>(packed)));
    if (groupIdx != 0) {
        itemIdx += readU16(self + groupIdx * 2 + 0x46);
    }
    u8* entry = readPtr(self + 0x44u);
    if (itemIdx < readU32(self + 0x40u)) {
        entry += itemIdx * 12u;
    }
    return entry;
}

template <u32 TargetFn>
[[maybe_unused]] inline s32 dispatchSlotAction(u8* self, u32 slotValue, u32 targetId,
                                               bool checkIdFirst) {
    const u32 flags = readU32(self + 0x730u);
    if (((flags >> 18u) & 1u) != 0u) {
        return 0;
    }

    const bool directMode = checkIdFirst ? (targetId != 0xffffffffu && ((flags >> 15u) & 1u) != 1u)
                                         : (((flags >> 15u) & 1u) != 1u && targetId != 0xffffffffu);

    u32 resolvedId = targetId;
    if (!directMode) {
        if ((targetId >> 24u) != readU32(self + 0x740u)) {
            return 0;
        }
        resolvedId = targetId & 0xffffffu;
    }

    if (readU8(self + 0x716u) != 0u) {
        return 0;
    }
    const s32 res = callS32(TargetFn, readPtr(readPtr(self + 0x70cu)), slotValue, resolvedId,
                            readU8(self + 0x714u), 0u);
    if (res != 0 && readU8(self + 0x715u) != 0u) {
        callVoid(TargetFn, readPtr(readPtr(self + 0x710u)), slotValue, resolvedId,
                 readU8(self + 0x714u), 0u);
    }
    return res;
}

template <u32 InitFn>
[[maybe_unused]] inline s32 startWaveTrackImpl(u8* self, const u8* soundId, u32 trackIdx,
                                               u32 itemIdx) {
    u8* track = readPtr(self + 0x34u);
    if (trackIdx < readU32(self + 0x30u)) {
        track += trackIdx * 0x1cu;
    }

    const u8* tableEntry = findSoundTableEntry(self, soundId);
    const u32 subCount = readU32(tableEntry + 0x04u);
    if (subCount == 0u) {
        writeS16(track + 0x0cu, -1);
        return -1;
    }

    const u8* indexList = readPtr(tableEntry + 0x08u);
    if (itemIdx < subCount) {
        indexList += itemIdx * 2u;
    }
    writeS16(track + 0x0cu, readS16(indexList));

    const u32 streamAddr = readU32(track + 0x04u) + readU32(self + 0x68u);
    u8* streamObj = nullptr;
    if (streamAddr == 0u) {
        writeU32(track + 0x08u, 0u);
    } else {
        streamObj = guestPtr(streamAddr);
        callVoid(0x03bf6d10u, streamObj);
        writeU32(streamObj + 0x44u, 0u);
        writeU32(streamObj + 0x34u, 0x103d1e7cu);
        writePtr(track + 0x08u, streamObj);
    }

    u8* info = readPtr(readPtr(tableEntry));

    botw::GuestLocal<std::array<u8, 0x48>> params{};
    u8* p = params.ptr()->data();
    writeS32(p + 0x00u, -1);
    writeU32(p + 0x04u, readU16(info + 0x14u));
    const s32 v18 = readS32(info + 0x18u);
    writeS32(p + 0x08u, v18 >= 0 ? v18 : -1);
    const s32 v1c = readS32(info + 0x1cu);
    writeS32(p + 0x0cu, v1c >= 0 ? v1c : -1);
    writeU8(p + 0x10u, 1u);
    writeU8(p + 0x11u, static_cast<u8>((readU32(info + 0x0cu) & 1u) ^ 1u));
    writeU32(p + 0x14u, 0u);
    writeU32(p + 0x18u, 0u);
    writeU32(p + 0x3cu, 0u);
    writeU8(p + 0x40u, 0u);

    callVoid(InitFn, self, p);
    writeU32(p + 0x3cu, callU32(0x03bf95c0u, p));
    writeU8(p + 0x40u, 1u);
    callVoid(0x03bf948cu, streamObj, p, readU32(track + 0x04u), readU32(self + 0x68u));
    callVoid(0x03bf9ca8u, streamObj, info);

    writeU16(track + 0x0eu, static_cast<u16>(readU16(track + 0x0eu) | 1u));
    return (static_cast<s32>(itemIdx) < static_cast<s32>(subCount) - 1)
               ? static_cast<s32>(itemIdx + 1u)
               : -1;
}

template <u32 AcquireFn, u32 ReleaseFn, u32 GlobalPairAddr>
[[maybe_unused]] inline void resetHandleSlotPair(u8* self, u32 baseOff) {
    auto releaseOnce = [&]() {
        botw::GuestLocal<std::array<u8, 8>> pairBuf{};
        writeU32(pairBuf.ptr()->data() + 0x00u, readGuestU32(GlobalPairAddr));
        writeU32(pairBuf.ptr()->data() + 0x04u, readGuestU32(GlobalPairAddr + 4u));
        botw::GuestLocal<std::array<u8, 16>> lockBuf{};
        callVoid(AcquireFn, lockBuf.ptr()->data(), self + baseOff, pairBuf.ptr()->data());
        u8* obj = readPtr(self + baseOff);
        if (obj != nullptr) {
            callVoid(ReleaseFn, obj, lockBuf.ptr()->data());
        }
        writeU32(self + baseOff + 0x0cu, 0u);
        writeU32(self + baseOff, 0u);
    };

    releaseOnce();
    if (readPtr(self + baseOff + 0x08u) != nullptr) {
        releaseOnce();
        callVoid(0x0308e6d4u, readPtr(self + baseOff + 0x08u));
        writeU32(self + baseOff + 0x10u, 0u);
        writeU32(self + baseOff + 0x08u, 0u);
        writeU32(self + baseOff + 0x04u, 0u);
    }
}

[[maybe_unused]] inline void initListParamEntry(u8* owner, u32 offset, u32 nameAddr,
                                                u32 categoryAddr, u32 xAddr, u32 yAddr, u32 zAddr,
                                                bool uniformValue) {
    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    initSafeString(nameStr.ptr()->data(), nameAddr);
    u8* entry = owner + offset;
    callVoid(0x03acfe58u, entry);
    writeU32(entry + 0x08u, 0x10348b94u);
    botw::GuestLocal<std::array<u8, 8>> categoryStr{};
    initSafeString(categoryStr.ptr()->data(), categoryAddr);
    callVoid(0x03acfdfcu, entry, nameStr.ptr()->data(), nameStr.ptr()->data(),
             categoryStr.ptr()->data(), owner);
    if (uniformValue) {
        const u32 val = readGuestU32(xAddr);
        writeU32(entry + 0x0cu, val);
        writeU32(entry + 0x10u, val);
        writeU32(entry + 0x14u, val);
    } else {
        writeU32(entry + 0x0cu, readGuestU32(xAddr));
        writeU32(entry + 0x10u, readGuestU32(yAddr));
        writeU32(entry + 0x14u, readGuestU32(zAddr));
    }
}

[[maybe_unused]] inline void recordExtraLock(u8* self, u8* extraObj) {
    if (extraObj != nullptr && callS32(0x04213b8cu, extraObj) == 0) {
        callVoid(0x0308e7e8u, self + 0x18u, extraObj + readS32(self + 0x24u));
        writeS32(self + 0x20u, readS32(self + 0x20u) + 1);
        writeU8(self + 0x08u, static_cast<u8>(readU8(self + 0x08u) | 6u));
    } else {
        writeU8(self + 0x08u, static_cast<u8>(readU8(self + 0x08u) | 4u));
    }
}

} // namespace

namespace ksys {

u8* constructParameterHolder034c8450(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x38u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03acfe58u, self);
    u8* strNode = self + 0x0cu;
    writeU32(self + 0x08u, 0x102cc85cu);
    initBufferedSafeString(strNode, strNode + 0x0cu, 0x20u);
    writeU32(strNode + 0x04u, 0x102cc72cu);
    writeU8(readPtr(strNode), readGuestU8(kNullCharAddr));
    writeU32(self + 0x10u, 0x102cc75cu);
    return self;
}

void handleStateMessage03514b34(u8* self, const u8* msg) {
    const u32 msgId = readU32(msg + 0x08u);
    if (msgId < 0x10u) {
        if (msgId == 0x0bu) {
            u8* target = readPtr(self + 0x64u);
            if (target != nullptr) {
                botw::GuestLocal<std::array<u8, 4>> arg{};
                writeU32(arg.ptr()->data(), 1u);
                callVoid(0x035300d0u, target, arg.ptr()->data(), 0u);
            }
        } else if (msgId == 0x0cu) {
            u8* target = readPtr(self + 0x64u);
            if (target != nullptr) {
                botw::GuestLocal<std::array<u8, 4>> arg{};
                writeU32(arg.ptr()->data(), 2u);
                callVoid(0x035300d0u, target, arg.ptr()->data(), 0u);
            }
        }
        return;
    }

    if (msgId < 0x11u) {
        writeU32(self + 0x68u, 0u);
    } else if (msgId == 0x11u) {
        writeU32(self + 0x6cu, 0u);
    } else if (msgId == 0x14u) {
        writeU32(self + 0x78u, 0u);
    }
}

u8* constructWatcherA03514e08(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x78u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x102d4d18u);
    callVoid(0x03511b58u, self + 0x04u);
    writeU8(self + 0x64u, 0u);
    writeU8(self + 0x66u, 1u);
    writeU8(self + 0x65u, 0u);
    u8* delegate = self + 0x68u;
    writeU32(self + 0x00u, 0x102d4d8cu);
    writePtr(delegate + 0x04u, self);
    writeU32(delegate + 0x00u, 0x102d4ce8u);
    writeU32(delegate + 0x08u, 0xffffu);
    writeU32(delegate + 0x0cu, 0x035154bcu);
    writeU32(delegate + 0x00u, 0x102d4d00u);
    return self;
}

u8* constructModelNode03596fdc(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x2cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x28u, 0x102e8020u);
    callVoid(0x03ba9bc4u, self + 0x04u);
    callVoid(0x03bb5748u, readGuestF32(0x102e7ed8u), self + 0x0cu);
    writeU8(self + 0x20u, 0u);
    writeU8(self + 0x21u, 0u);
    writeU32(self + 0x24u, readGuestU32(0x102e7edcu));
    u8* mgr = callPtr(0x03bb14f0u);
    if (mgr != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> nameStr{};
        initSafeString(nameStr.ptr()->data(), 0x102e7ee0u);
        u8* sub = callPtr(0x03ba868cu, mgr, 0u, nameStr.ptr()->data());
        writePtr(self + 0x00u, sub);
        if (sub != nullptr) {
            callVoid(0x03bd6eccu, sub + 0x8cu, 0u);
        }
    }
    return self;
}

u8* constructEffectData0392a784(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x4cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    u8* inner = self + 0x04u;
    writeU32(self + 0x00u, 0x10339c38u);
    writeU32(inner + 0x00u, 0u);
    writeU32(inner + 0x28u, 0x10339bf8u);
    writeU32(inner + 0x04u, 0u);
    callVoid(0x04211384u, inner + 0x08u, 0x20u);
    writeU32(inner + 0x2cu, 0u);
    writeU32(inner + 0x28u, 0x10339c08u);
    writeU32(self + 0x44u, 2u);
    writeU32(self + 0x48u, 0u);
    writeU32(self + 0x40u, 0u);
    writeU32(self + 0x38u, 0u);
    writeU32(self + 0x48u, readU32(self + 0x48u) & 0xfffffffdu);
    writeU32(self + 0x34u, 0u);
    writeU32(self + 0x3cu, 0u);
    return self;
}

void resolveSoundName0398a0e0(const u8* self, u8* outStr, const u8* soundId) {
    const s32 packed = readS32(soundId);
    const s32 groupIdx = packed >> 16;
    const s16 itemShort = static_cast<s16>(packed);
    if (groupIdx == -1 || itemShort == -1) {
        if (outStr == nullptr) {
            outStr = callPtr(0x0308e578u, 8u);
            if (outStr == nullptr) {
                return;
            }
        }
        writeU32(outStr + 0x04u, kSafeStringVtblAddr);
        writeU32(outStr + 0x00u, readGuestU32(0x10549fecu));
        return;
    }

    const u8* entry = findSoundTableEntry(self, soundId);
    const u32 strPtr = readU32(readPtr(entry) + 0x08u);
    if (outStr == nullptr) {
        outStr = callPtr(0x0308e578u, 8u);
        if (outStr == nullptr) {
            return;
        }
    }
    writeU32(outStr + 0x00u, strPtr);
    writeU32(outStr + 0x04u, kSafeStringVtblAddr);
}

u8* constructBufferWrapper03999b10(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x178u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x0399e5d8u, self);
    writeU32(self + 0x10u, 0x1034b304u);
    writeU32(self + 0x128u, 0u);
    u8* strNode = self + 0x12cu;
    initBufferedSafeString(strNode, strNode + 0x0cu, 0x40u);
    writeU32(strNode + 0x04u, 0x1034b238u);
    writeU8(readPtr(strNode), readGuestU8(kNullCharAddr));
    writeU32(strNode + 0x04u, 0x1034b268u);
    return self;
}

u8* constructTrackNode031b08c4(u8* self, u32 param) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x3cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x38u, 0x1028e9e8u);
    initEmptyListHead(self);
    writeU8(self + 0x18u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x10u, param);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x14u, 0u);
    const u32 val0 = readGuestU32(0x10549db0u);
    const u32 val1 = readGuestU32(0x10549db4u);
    writeU32(self + 0x30u, val0);
    writeU32(self + 0x28u, val0);
    writeU32(self + 0x34u, val1);
    writeU32(self + 0x2cu, val1);
    return self;
}

void checkAndCleanupResource03475d08(u8* self) {
    u8* state = readPtr(self + 0x74u);
    if (state == nullptr) {
        return;
    }

    const bool hasLock = readU32(state + 0x08u) != 0u;
    if (hasLock) {
        callVoid(0x037fed84u, readGuestPtr(0x1047c3d8u), 0u, 0u, 0u, 0u);
        state = readPtr(self + 0x74u);
    }

    if (readU32(state + 0x08u) != 0u) {
        if (callS32(0x037fff78u, readGuestPtr(0x1047c3d8u)) == 0) {
            callVoid(0x03f6e710u, self);
        } else {
            u8* inner = readPtr(readPtr(self + 0x74u) + 0x0cu);
            if (inner == nullptr || callS32(0x034ba548u, inner) == 0) {
                callVoid(0x03f6e710u, self);
            }
        }
    }

    if (hasLock) {
        callVoid(0x037fef40u, readGuestPtr(0x1047c3d8u), 0u, 0u, 0u, 0u);
    }
}

u8* constructWatcherB03518130(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x78u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x102d5414u);
    callVoid(0x03511b58u, self + 0x04u);
    writeU32(self + 0x00u, 0x102d5488u);
    writeU8(self + 0x64u, 0u);
    u8* delegate = self + 0x68u;
    writePtr(delegate + 0x04u, self);
    writeU32(delegate + 0x00u, 0x102d53e4u);
    writeU32(delegate + 0x08u, 0xffffu);
    writeU32(delegate + 0x0cu, 0x035187a4u);
    writeU32(delegate + 0x00u, 0x102d53fcu);
    return self;
}

u8* constructEventState033045ec(u8* self, u32 arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x560u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03795650u, self, arg);
    writeU32(self + 0xe8u, 0x102ad1e8u);
    writeU32(self + 0xf0u, 0x102ad698u);
    writeU32(self + 0x00u, 0x102ad688u);
    writeU32(self + 0xecu, 0x102ad6b0u);
    callVoid(0x0378dca0u, self + 0x53cu);
    callVoid(0x0378dca0u, self + 0x548u);
    writeU32(self + 0x554u, 0u);
    writeU32(self + 0x558u, readGuestU32(0x102ad1ccu));
    writeU8(self + 0x55cu, 3u);
    return self;
}

u32 canTriggerActorState031523ac(u8* self, u8* actor) {
    (void)self;
    u8* slot = readPtr(actor + 0x4fcu);
    if (slot == nullptr) {
        return 0u;
    }
    if (callS32(0x03797790u, actor, 0x33u) == 0) {
        if (callS32(0x0313b6a8u, slot) == 0 && readU8(actor + 0x54u) == 2u &&
            readU32(actor + 0x64u) == 0u) {
            return 1u;
        }
        return 0u;
    }
    if (callS32(0x0313b628u, slot) == 0 && readU8(actor + 0x54u) == 2u &&
        readU32(actor + 0x64u) == 0u) {
        return 1u;
    }
    return 0u;
}

u32 isSceneActiveOrPending033a15d4(u32 checkPending) {
    u8* mgr = readGuestPtr(0x1047be88u);
    if (mgr == nullptr) {
        return 0u;
    }

    auto readSlot3 = [&]() -> u32 {
        return (readU32(mgr + 0x45cu) > 3u) ? readU32(readPtr(mgr + 0x464u) + 0x0cu) : 0u;
    };

    if (callS32(0x0366ad14u, readSlot3()) == 6) {
        return 1u;
    }
    if (callS32(0x0366b708u, readSlot3()) != 0) {
        return 1u;
    }
    if (checkPending != 0u && callS32(0x0366b778u, readSlot3()) != 0) {
        return 1u;
    }
    return 0u;
}

s32 startWaveTrackA0398db2c(u8* self, const u8* soundId, u32 trackIdx, u32 itemIdx) {
    return startWaveTrackImpl<0x0398bf8cu>(self, soundId, trackIdx, itemIdx);
}

s32 startWaveTrackB0398dd44(u8* self, const u8* soundId, u32 trackIdx, u32 itemIdx) {
    return startWaveTrackImpl<0x0398c434u>(self, soundId, trackIdx, itemIdx);
}

void releaseHandleSlots03178c24(u8* self) {
    resetHandleSlotPair<0x0317af94u, 0x0317b03cu, 0x1028b0ecu>(self, 0x84u);
    resetHandleSlotPair<0x0317b0fcu, 0x0317b1a4u, 0x1028b0f4u>(self, 0x98u);
    resetHandleSlotPair<0x0317b264u, 0x0317b30cu, 0x1028b0fcu>(self, 0xacu);
}

u8* constructColorParamObj0397bf44(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x88u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03ad4ed0u, self);
    writeU32(self + 0x18u, 0x103492f0u);

    initListParamEntry(self, 0x1cu, 0x10348fecu, 0x103487d5u, 0x10549dd0u, 0x10549dd4u, 0x10549dd8u,
                       false);
    initListParamEntry(self, 0x34u, 0x10348ffcu, 0x103487d5u, 0x10549dd0u, 0x10549dd4u, 0x10549dd8u,
                       false);
    initListParamEntry(self, 0x4cu, 0x1034900cu, 0x103487d5u, 0x10348fe0u, 0x10348fe0u, 0x10348fe0u,
                       true);

    writeU32(self + 0x64u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x68u, readGuestU32(0x10549dd4u));
    writeU32(self + 0x6cu, readGuestU32(0x10549dd8u));

    const u32 valA = readGuestU32(0x10348fe4u);
    const u32 valB = readGuestU32(0x10348fe8u);
    u8* box = self + 0x70u;
    writeU32(box + 0x04u, valA);
    writeU32(box + 0x0cu, valB);
    writeU32(box + 0x00u, valA);
    writeU32(box + 0x10u, valB);
    writeU32(box + 0x08u, valA);
    writeU32(box + 0x14u, valB);
    return self;
}

void initShaderUniformHandles036eae28(u8* self) {
    u8* baseObj = readPtr(self + 0x00u);
    const s32 progIdx = callS32(0x03c071b4u, resolveRelPtr(baseObj + 0x18u), guestPtr(0x10308834u));
    writeS32(self + 0x494u, progIdx);
    writeU32(self + 0x5f0u, 0x0bu);
    writeU32(self + 0x5f4u, 0x0cu);
    writeU32(self + 0x5f8u, 0x0du);
    writeU32(self + 0x5fcu, 5u);
    writeU32(self + 0x600u, 3u);

    u8* progTable = resolveRelPtr(readPtr(self + 0x00u) + 0x18u);
    u8* progEntry = progTable + 0x08u + progIdx * 0x10;
    u8* paramHeader = resolveRelPtr(progEntry + 0x1cu);
    u8* nameTableField = paramHeader + 0x30u;

    static constexpr std::array<u32, 7> kUniformNames = {
        0x1030883cu, 0x10308848u, 0x10308854u, 0x10308864u, 0x1030887cu, 0x1030882cu, 0x10308830u,
    };
    for (u32 i = 0u; i < 7u; ++i) {
        const s32 handle =
            callS32(0x03c071b4u, resolveRelPtr(nameTableField), guestPtr(kUniformNames[i]));
        writeS32(self + 0x5d4u + i * 4u, handle);
    }
}

void lookupShaderParamState0397164c(u8* self, u8* outState, u8* keyBuilder, u32 keyArg, u32 bitIdx,
                                    const u8* shaderInfo) {
    writeU32(outState + 0x0cu, 0u);
    writeU32(outState + 0x04u, 0u);
    writePtr(outState + 0x00u, self + 0x10u);
    writeU32(outState + 0x08u, 0u);

    if (readPtr(self + 0x14u) == nullptr) {
        return;
    }

    const u32 shift = bitIdx & 0x3fu;
    const u32 maskByte =
        static_cast<u32>(readU8(self + 0x6cu)) & ((shift < 8u) ? (1u << shift) : 0u);
    if (maskByte == 0u) {
        bitIdx = 0u;
    }

    u8* infoInner = readPtr(shaderInfo + 0x04u);
    const u32 keyA = callU32(0x039e3518u);
    callVoid(0x039e409cu, keyBuilder, keyA,
             readGuestU32(0x1047da64u + static_cast<u32>(readU8(infoInner + 0x16u)) * 4u));

    const u32 keyB = callU32(0x039e3500u);
    const u32 subKey = callU32(0x039e2e78u, readPtr(outState + 0x00u), keyArg);
    callVoid(0x039e409cu, keyBuilder, keyB, subKey);

    const u32 keyC = callU32(0x039e350cu);
    callVoid(0x039e409cu, keyBuilder, keyC, readGuestU32(0x1047da64u + bitIdx * 4u));

    u8* statePtr = readPtr(outState + 0x00u);
    u8* found = callPtr(0x039e40ccu, keyBuilder, statePtr + 0x40u);
    writePtr(outState + 0x08u, found);
    if (found == nullptr) {
        botw::GuestLocal<std::array<u8, 0x108>> fallbackBuilder{};
        callVoid(0x039e4054u, fallbackBuilder.ptr()->data());
        found =
            callPtr(0x039e40ccu, fallbackBuilder.ptr()->data(), readPtr(outState + 0x00u) + 0x40u);
        writePtr(outState + 0x08u, found);
        if (found == nullptr) {
            return;
        }
    }

    u8* programRes = readPtr(readPtr(outState + 0x00u) + 0x04u);
    writePtr(outState + 0x04u, programRes);
    u8* entriesBase = resolveRelPtr(programRes + 0x58u);
    const s32 entryIdx = static_cast<s32>(toGuestAddr(found) - toGuestAddr(entriesBase)) / 0x4c;

    u8* cacheHolder = readPtr(programRes + 0x64u);
    u8* cached = nullptr;
    if (cacheHolder != nullptr) {
        cached = readPtr(readPtr(cacheHolder + 0x3cu) + entryIdx * 4);
        writePtr(outState + 0x0cu, cached);
    }

    if (cached == nullptr) {
        u8* globalMgr = readGuestPtr(0x1047ed30u);
        u8* heap = readPtr(globalMgr + 0x3cu);
        if (heap != nullptr) {
            u8* mem = callPtr(0x0308e5a0u, 0xd4u, heap, 4u);
            u8* created = (mem != nullptr) ? callPtr(0x03973080u, mem) : nullptr;
            writePtr(outState + 0x0cu, created);
            callVoid(0x03973440u, created, readPtr(outState + 0x04u), readPtr(outState + 0x08u), 0u,
                     0u);
        }
    }
}

u8* allocateLockedResource037dea6c(u8* self, u32 keyA, u32 keyB, u32 allocFlags, u8* extraObj) {
    if (callS32(0x037dddccu, self) == 0) {
        return nullptr;
    }
    const u32 allocCtx = callU32(0x037fc010u);
    u8* mutex = self + 0x38u;
    callVoid(0x030bb668u, mutex);

    u8* res = callPtr(0x03624facu, keyA, keyB, readU32(self + 0x0cu), readU32(self + 0x14u),
                      allocCtx, allocFlags, 0u);
    if (res != nullptr) {
        recordExtraLock(self, extraObj);
        callVoid(0x030bb69cu, mutex);
        return res;
    }

    if (callS32(0x037fbcf8u) != 0) {
        callVoid(0x037fbff0u);
    }
    if (callS32(0x037de974u, self, keyA) != 0) {
        res = callPtr(0x03624facu, keyA, keyB, readU32(self + 0x0cu), readU32(self + 0x14u),
                      allocCtx, allocFlags, 0u);
        if (res != nullptr) {
            recordExtraLock(self, extraObj);
            callVoid(0x030bb69cu, mutex);
            return res;
        }
    }

    callVoid(0x030bb69cu, mutex);
    return nullptr;
}

void resetCameraMasks03783bfc(const u8* self, u32 resetPrimary) {
    auto getCamSlot0 = [&]() -> u8* {
        u8* mgr = readGuestPtr(0x1046f428u);
        return (readU32(mgr + 0xbcu) != 0u) ? readPtr(readPtr(mgr + 0xc4u)) : nullptr;
    };
    auto getCamSlot1 = [&]() -> u8* {
        u8* mgr = readGuestPtr(0x1046f428u);
        return (readU32(mgr + 0xbcu) > 1u) ? readPtr(readPtr(mgr + 0xc4u) + 0x04u) : nullptr;
    };

    callVoid(0x039a87c8u, getCamSlot0(), 0xffffffffu);
    if (resetPrimary != 0u) {
        callVoid(0x039a8878u, getCamSlot0(), 0u, 0xffffffffu);
        callVoid(0x039a8878u, getCamSlot0(), 1u, 0xffffffffu);
        callVoid(0x039a8878u, getCamSlot0(), 2u, 0xffffffffu);
        callVoid(0x039a8878u, getCamSlot0(), 0x3eu, 0xffffffffu);
        if (readU8(self + 0x6fa8u) == 0u) {
            callVoid(0x039a8878u, getCamSlot0(), 3u, 0xffffffffu);
        }
    }

    u8* globalCtx = readGuestPtr(0x1047e3f0u);
    writeU32(globalCtx + 0x3cu, readU32(globalCtx + 0x3cu) | 4u);

    callVoid(0x039a87c8u, getCamSlot1(), 0xffffffffu);
    callVoid(0x039a8878u, getCamSlot1(), 0x3eu, 0xffffffffu);
}

void handlePhysicsOverlap034d826c(u8* self, u32 overlapCtx, u8* bodyA, u8* bodyB) {
    callVoid(0x0406bfd8u, self, overlapCtx, bodyA, bodyB);
    const u32 idA = callU32(0x03487148u, bodyA);
    const u32 idB = callU32(0x03487148u, bodyB);

    auto notifyIfMasked = [&](u8* srcBody, u8* otherBody, u32 otherId) {
        u8* maskWords = readPtr(srcBody + 0x68u);
        if (maskWords == nullptr) {
            return;
        }
        botw::GuestLocal<std::array<u8, 4>> idBufA{};
        writeU32(idBufA.ptr()->data(), otherId);
        const u32 wordIdx = callU32(0x0332ebe4u, idBufA.ptr()->data());
        u8* wordPtr = (wordIdx < 2u) ? (maskWords + wordIdx * 4u) : maskWords;
        botw::GuestLocal<std::array<u8, 4>> idBufB{};
        writeU32(idBufB.ptr()->data(), otherId);
        const u32 bitIdx = callU32(0x0332ec60u, idBufB.ptr()->data());
        const u32 bitShift = bitIdx & 0x3fu;
        const u32 bitMask = (bitShift < 32u) ? (1u << bitShift) : 0u;
        if ((readU32(wordPtr) & bitMask) != 0u) {
            callVoid(0x034b6f14u, readPtr(self + 0x08u), readPtr(srcBody + 0x68u), srcBody,
                     otherBody);
        }
    };

    notifyIfMasked(bodyA, bodyB, idB);
    notifyIfMasked(bodyB, bodyA, idA);

    const u32 baseId = readU32(self + 0x10u);
    if (callS32(0x034d824cu, self, idA - baseId, idB - baseId) != 0) {
        u8* hitObj = callPtr(0x034d7044u, self);
        if (callS32(0x03485c18u, bodyA) != 0 && callS32(0x03485c18u, bodyB) != 0) {
            const bool aIsFirst = (idA == readU32(hitObj + 0x48u));
            u8* first = aIsFirst ? bodyA : bodyB;
            u8* second = aIsFirst ? bodyB : bodyA;
            callVoid(0x034b6fa8u, readPtr(self + 0x08u), hitObj, first, second);
        }
    }
}

} // namespace ksys

BOTW_EXPORT(0x034c8450, &ksys::constructParameterHolder034c8450);
BOTW_EXPORT(0x03514b34, &ksys::handleStateMessage03514b34);
BOTW_EXPORT(0x03514e08, &ksys::constructWatcherA03514e08);
BOTW_EXPORT(0x03596fdc, &ksys::constructModelNode03596fdc);
BOTW_EXPORT(0x0392a784, &ksys::constructEffectData0392a784);
BOTW_EXPORT(0x0398a0e0, &ksys::resolveSoundName0398a0e0);
BOTW_EXPORT(0x03999b10, &ksys::constructBufferWrapper03999b10);
BOTW_EXPORT(0x031b08c4, &ksys::constructTrackNode031b08c4);
BOTW_EXPORT(0x03475d08, &ksys::checkAndCleanupResource03475d08);
BOTW_EXPORT(0x03518130, &ksys::constructWatcherB03518130);
BOTW_EXPORT(0x033045ec, &ksys::constructEventState033045ec);
BOTW_EXPORT(0x031523ac, &ksys::canTriggerActorState031523ac);
BOTW_EXPORT(0x033a15d4, &ksys::isSceneActiveOrPending033a15d4);
BOTW_EXPORT(0x0398db2c, &ksys::startWaveTrackA0398db2c);
BOTW_EXPORT(0x0398dd44, &ksys::startWaveTrackB0398dd44);
BOTW_EXPORT(0x03178c24, &ksys::releaseHandleSlots03178c24);
BOTW_EXPORT(0x0397bf44, &ksys::constructColorParamObj0397bf44);
BOTW_EXPORT(0x036eae28, &ksys::initShaderUniformHandles036eae28);
BOTW_EXPORT(0x0397164c, &ksys::lookupShaderParamState0397164c);
BOTW_EXPORT(0x037dea6c, &ksys::allocateLockedResource037dea6c);
BOTW_EXPORT(0x03783bfc, &ksys::resetCameraMasks03783bfc);
BOTW_EXPORT(0x034d826c, &ksys::handlePhysicsOverlap034d826c);
