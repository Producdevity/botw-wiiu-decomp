#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace {

struct [[maybe_unused]] GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;

[[maybe_unused]] constexpr u32 kGx2DrawIndexedEx2Addr = 0x040045f0u;
[[maybe_unused]] constexpr u32 kGx2InitDepthBufferHiZEnableAddr = 0x04004678u;
[[maybe_unused]] constexpr u32 kAxSetVoiceBiquadAddr = 0x04004ab0u;
[[maybe_unused]] constexpr u32 kAxSetVoiceBiquadCoefsAddr = 0x04004ab8u;
[[maybe_unused]] constexpr u32 kMemAllocFromAllocatorAddr = 0x04004f60u;
[[maybe_unused]] constexpr u32 kMemFreeToAllocatorAddr = 0x04004f98u;
[[maybe_unused]] constexpr u32 kOsBlockSetAddr = 0x04004fd8u;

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

[[maybe_unused]] inline u64 readU64(const u8* p) {
    return static_cast<u64>(*reinterpret_cast<const botw::be<u64>*>(p));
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

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeS16(u8* p, s16 v) { *reinterpret_cast<botw::be<s16>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<botw::gptr<u8>*>(p) = v; }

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

} // namespace

namespace ksys {

u32 bindResourceEntry038d5818(u8* self, u32 unused, u32 modeArg, const u8* params) {
    (void)unused;
    u8* mgr = readPtr(params + 0x00u);
    if (mgr == nullptr) {
        return 0u;
    }

    const u32 firstNameAddr = readU32(params + 0x04u);
    if (firstNameAddr == 0u) {
        return 0u;
    }

    botw::GuestLocal<GuestSafeString> nameStr{};
    nameStr->cstr = firstNameAddr;
    nameStr->vtbl = kSafeStringVtblAddr;

    u8* firstObj = callPtr(0x034c3984u, mgr, nameStr.ptr());
    writePtr(self + 0x14u, firstObj);
    if (firstObj == nullptr) {
        return 0u;
    }

    const u32 secondNameAddr = readU32(params + 0x08u);
    if (secondNameAddr == 0u) {
        return 0u;
    }

    nameStr->cstr = secondNameAddr;
    nameStr->vtbl = kSafeStringVtblAddr;

    u8* secondObj = callPtr(0x034c3984u, mgr, nameStr.ptr());
    writePtr(self + 0x18u, secondObj);
    if (secondObj == nullptr) {
        return 0u;
    }

    const s32 handle = callS32(0x034c4af4u, mgr, self, modeArg);
    writeS32(self + 0x1cu, handle);
    return (handle >= 0) ? 1u : 0u;
}

void syncActorPosition03321de4(u8* self) {
    if ((readU32(self + 0x364u) & 0x10u) != 0u) {
        return;
    }

    if (readPtr(self + 0x3b8u) == nullptr) {
        u8* target = readPtr(self + 0xf4u);
        if (target != nullptr) {
            botw::GuestLocal<std::array<u8, 0x30u>> matBuf{};
            callVoid(0x03488a30u, target, matBuf.ptr()->data());
            callVoid(0x03c6fe5cu, matBuf.ptr()->data(), self + 0x1f8u);
            callVoid(0x037b4ddcu, self);
        }
        return;
    }

    callVoid(0x037985e0u, self, self + 0x1f8u);
    callVoid(0x037b4ddcu, self);

    u8* target = readPtr(self + 0xf4u);
    if (target != nullptr && callS32(0x03485c18u, target) == 0) {
        botw::GuestLocal<std::array<u8, 0x30u>> matBuf{};
        callVoid(0x03488a30u, target, matBuf.ptr()->data());
        if (callS32(0x02b25648u, matBuf.ptr()->data(), self + 0x1f8u, readGuestF32(0x102af494u)) ==
            0) {
            callVoid(0x03486cd4u, target, self + 0x1f8u, 0u);
        }
    }
}

void unlinkLockedNode0379024c(u8* self, u8* node) {
    if (readU8(node + 0xdcu) == 0u) {
        return;
    }

    u8* lock = self + 0x18u;
    callVoid(0x030bb668u, lock);

    u8* prev = readPtr(node + 0xd4u);
    u8* next = readPtr(node + 0xd8u);
    if (prev == nullptr) {
        if (next != nullptr) {
            u8* head = callPtr(0x03791268u, self + 0x6cu, readPtr(self + 0x6cu), next);
            writePtr(self + 0x6cu, head);
            writeU32(head + 0x08u, 1u);
            callVoid(0x030bb69cu, lock);
            return;
        }

        u8* head = callPtr(0x03791514u, self + 0x6cu, readPtr(self + 0x6cu), node + 0xc0u);
        writePtr(self + 0x6cu, head);
        if (head != nullptr) {
            writeU32(head + 0x08u, 1u);
        }
        callVoid(0x030bb69cu, lock);
        return;
    }

    writePtr(prev + 0x24u, next);
    if (next != nullptr) {
        writePtr(next + 0x20u, prev);
    }
    writeU8(node + 0xdcu, 0u);
    writePtr(node + 0xd4u, nullptr);
    writePtr(node + 0xb8u, nullptr);
    writePtr(node + 0xd8u, nullptr);
    writePtr(node + 0xb4u, nullptr);
    callVoid(0x030bb69cu, lock);
}

void updateAudioFade037ff9c0(u8* self) {
    if (readU8(self + 0x41u) != 0u) {
        return;
    }

    f32 cur = readF32(self + 0x50u);
    const f32 target = readF32(self + 0x44u);
    if (cur < target) {
        cur = std::fmaf(cur, readGuestF32(0x1047c3e4u), cur);
        writeF32(self + 0x50u, cur);
        if (cur > target) {
            cur = target;
        }
        writeF32(self + 0x50u, cur);
    } else if (cur > target) {
        cur = -std::fmaf(cur, readGuestF32(0x1047c3e4u), -cur);
        writeF32(self + 0x50u, cur);
        if (cur < target) {
            cur = target;
        }
        writeF32(self + 0x50u, cur);
    }

    if (readU8(self + 0x40u) == 0u) {
        u8* subObj = readPtr(self + 0xf0u);
        if (subObj != nullptr) {
            callVoid(0x034d4058u, subObj);
        }
        writeU32(self + 0x48u, readU32(self + 0x44u));
        callVoid(0x034b72dcu, readPtr(self + 0xe8u));
        callVoid(0x038cd078u, readPtr(self + 0xecu));
    }

    writeU8(self + 0x42u, 1u);
    callVoid(0x034a5174u, readPtr(self + 0xf4u), 0u, readU8(self + 0x40u));
    callVoid(0x038d4a88u, readPtr(self + 0xf8u));
    writeU8(self + 0x42u, 0u);
}

void advanceFrameCounter03894a54(u8* self) {
    const s32 nextFrame = readS32(self + 0xe0u) + readS32(self + 0xe4u);
    writeS32(self + 0xe0u, nextFrame);

    u8* track = readPtr(self + 0xe8u);
    const s32 frameCount = callS32(0x0314dae8u, track);
    if (nextFrame < frameCount) {
        if (readS32(self + 0xe0u) < 0) {
            if (callS32(0x0314dbe4u, track) == 0 && readU8(readPtr(self + 0x28u)) != 0u) {
                writeS32(self + 0xe0u, 1);
                writeS32(self + 0xe4u, -readS32(self + 0xe4u));
            } else {
                writeS32(self + 0xe0u, callS32(0x0314dae8u, track) - 1);
            }
        }
        return;
    }

    if (callS32(0x0314dbe4u, track) == 0 && readU8(readPtr(self + 0x28u)) != 0u) {
        writeS32(self + 0xe4u, -readS32(self + 0xe4u));
        writeS32(self + 0xe0u, callS32(0x0314dae8u, track) - 1);
    } else {
        writeS32(self + 0xe0u, 0);
    }
}

u8* allocOverlayNode0392e510(u16 id, const u8* cfg) {
    u8* node = callPtr(0x0308e5a0u, 0x58u, readU32(cfg + 0x04u), 4u);
    if (node == nullptr) {
        return nullptr;
    }

    writeU16(node + 0x02u, static_cast<u16>(readU32(cfg + 0x0cu)));
    writeU16(node + 0x00u, id);
    writeU32(node + 0x54u, 0x1033ac54u);
    callVoid(0x03ad417cu, node + 0x04u);

    u8* sub = node + 0x28u;
    writeU32(node + 0x24u, 0x1033ac0cu);
    callVoid(0x03ad417cu, sub);

    writeU32(sub + 0x20u, 0x1033ac0cu);
    u8* pair = sub + 0x24u;
    writeU32(pair + 0x04u, 0u);
    writeU32(pair + 0x00u, 0u);
    return node;
}

u8* constructRenderStage0394b8e0(u8* self, u8* val_1, u8* val_2) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x34u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x1033fed0u);
    callVoid(0x0394b47cu, self + 0x04u, val_1, val_2);
    writeU32(self + 0x00u, 0x1033ff10u);
    writeU32(self + 0x10u, 0x1033ff38u);

    writeU32(self + 0x30u, 0u);
    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x2cu, 0u);
    writeU32(self + 0x28u, 0u);
    writeU32(self + 0x20u, readGuestU32(0x1033fee8u));
    writeU32(self + 0x14u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x18u, readGuestU32(0x10549dd4u));
    writeU32(self + 0x1cu, readGuestU32(0x10549dd8u));
    return self;
}

s32 bindMaterialPassB0398d914(u8* self, const u8* idPtr, u32 slotIdx, u32 stepIdx) {
    u8* slot = readPtr(self + 0x34u);
    if (slotIdx < readU32(self + 0x30u)) {
        slot += static_cast<ptrdiff_t>(slotIdx) * 0x1c;
    }

    const u32 packedId = readU32(idPtr);
    const s32 bankIdx = static_cast<s32>(packedId) >> 16;
    u32 entryIdx = static_cast<u32>(static_cast<s32>(static_cast<s16>(packedId)));
    if (bankIdx != 0) {
        entryIdx += readU16(self + static_cast<ptrdiff_t>(bankIdx) * 2 + 0x46);
    }

    u8* entry = readPtr(self + 0x44u);
    if (entryIdx < readU32(self + 0x40u)) {
        entry += static_cast<ptrdiff_t>(entryIdx) * 0x0c;
    }

    const u32 stepCount = readU32(entry + 0x04u);
    if (stepCount == 0u) {
        writeU16(slot + 0x0cu, 0xffffu);
        return -1;
    }

    u8* stepTable = readPtr(entry + 0x08u);
    if (stepIdx < stepCount) {
        stepTable += static_cast<ptrdiff_t>(stepIdx) * 2;
    }
    writeU16(slot + 0x0cu, readU16(stepTable));

    const u32 objAddr = readU32(slot + 0x04u) + readU32(self + 0x68u);
    u8* obj = (objAddr != 0u) ? guestPtr(objAddr) : nullptr;
    if (obj != nullptr) {
        callVoid(0x03bf6d10u, obj);
        writeU32(obj + 0x44u, 0u);
        writeU32(obj + 0x34u, 0x103d1e7cu);
        writePtr(slot + 0x08u, obj);
    } else {
        writePtr(slot + 0x08u, nullptr);
    }

    u8* resData = readPtr(readPtr(entry + 0x00u));

    botw::GuestLocal<std::array<u8, 0x48u>> descBuf{};
    u8* desc = descBuf.ptr()->data();
    writeU32(desc + 0x14u, 0u);
    writeU32(desc + 0x18u, 0u);
    writeU32(desc + 0x08u, 0xffffffffu);
    writeU32(desc + 0x00u, 0xffffffffu);
    writeU8(desc + 0x10u, 1u);
    writeU32(desc + 0x3cu, 0u);
    writeU8(desc + 0x40u, 0u);
    writeU32(desc + 0x04u, 0xffffffffu);
    writeU8(desc + 0x11u, 0u);
    writeU32(desc + 0x0cu, 0xffffffffu);

    const u32 val14 = readU16(resData + 0x14u);
    writeU32(desc + 0x04u, val14);

    const s32 val18 = readS32(resData + 0x18u);
    writeU32(desc + 0x08u, (val18 >= 0) ? static_cast<u32>(val18) : 0xffffffffu);

    const s32 val1c = readS32(resData + 0x1cu);
    writeU32(desc + 0x0cu, (val1c >= 0) ? static_cast<u32>(val1c) : 0xffffffffu);

    writeU32(desc + 0x14u, 0u);
    writeU32(desc + 0x18u, 0u);
    writeU8(desc + 0x11u, static_cast<u8>((readU32(resData + 0x0cu) & 1u) ^ 1u));

    callVoid(0x0398bae4u, self, desc);
    writeU32(desc + 0x3cu, callU32(0x03bf95c0u, desc));
    writeU8(desc + 0x40u, 1u);
    callVoid(0x03bf948cu, obj, desc, readPtr(slot + 0x04u), readU32(self + 0x68u));
    callVoid(0x03bf9ca8u, obj, resData);

    writeU16(slot + 0x0eu, readU16(slot + 0x0eu) | 1u);
    return (static_cast<s32>(stepIdx) < static_cast<s32>(readU32(entry + 0x04u)) - 1)
               ? static_cast<s32>(stepIdx + 1u)
               : -1;
}

u8* getRenderTypeInfo03a2c898() {
    if (readU32(guestPtr(0x10492178u)) != 0u) {
        return guestPtr(0x1049217cu);
    }

    writeU32(guestPtr(0x10492178u), 1u);
    if (readU32(guestPtr(0x10491728u)) == 0u) {
        writeU32(guestPtr(0x10491728u), 1u);
        if (readU32(guestPtr(0x10491714u)) == 0u) {
            writeU32(guestPtr(0x10491714u), 1u);
            if (readU32(guestPtr(0x104866e8u)) == 0u) {
                writeU32(guestPtr(0x104866e8u), 1u);
                if (readU32(guestPtr(0x104866d8u)) == 0u) {
                    writeU32(guestPtr(0x104866d8u), 1u);
                    if (readU32(guestPtr(0x104866c0u)) == 0u) {
                        writeU32(guestPtr(0x104866c0u), 1u);
                        writeU32(guestPtr(0x10491724u), 0u);
                    }
                    writeU32(guestPtr(0x10491720u), 0x10491724u);
                }
                writeU32(guestPtr(0x1049171cu), 0x10491720u);
            }
            writeU32(guestPtr(0x10491718u), 0x1049171cu);
        }
        writeU32(guestPtr(0x1049172cu), 0x10491718u);
    }
    writeU32(guestPtr(0x1049217cu), 0x1049172cu);
    return guestPtr(0x1049217cu);
}

u8* constructBloomRenderer03a9e718(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x6acu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03aa2a24u, self);

    botw::GuestLocal<GuestSafeString> nameStr{};
    nameStr->cstr = 0x103669acu;
    nameStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x03ad3140u, self + 0x320u, nameStr.ptr(), 1u);

    writeU32(self + 0x1cu, 0x10366a4cu);
    writeU32(self + 0x4acu, 0x10366aecu);
    writeU32(self + 0x340u, 0x10366a84u);

    u8* paramObj = self + 0x4b0u;
    callVoid(0x03acfe58u, paramObj);
    writeU32(paramObj + 0x08u, 0x103663ccu);
    writeU16(self + 0x4c0u, 0x40u);

    callVoid(0x03abd324u, self + 0x4c4u);

    botw::GuestLocal<GuestSafeString> paramName{};
    paramName->cstr = 0x103669b4u;
    paramName->vtbl = kSafeStringVtblAddr;
    callVoid(0x03b3f408u, self + 0x4acu, paramName.ptr());
    return self;
}

void destroyUniformBlockSet03a79b00(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0xa8u, 0x10362790u);
    callVoid(0x03a7947cu, self);
    callVoid(0x03a7954cu, self);
    callVoid(0x03a7961cu, self);
    callVoid(0x03a796ecu, self);
    callVoid(0x03a797bcu, self);
    callVoid(0x03a7988cu, self);

    if (readU32(readPtr(self) + 0x34u) != 0u && readU32(self + 0x08u) != 0u) {
        botw::GuestLocal<std::array<u8, 0x0cu>> blockBuf{};
        u8* buf = blockBuf.ptr()->data();
        writeU32(buf + 0x00u, readU32(self + 0x08u));
        writeU32(buf + 0x04u, readU32(self + 0x0cu));
        writeU32(buf + 0x08u, readU32(self + 0x10u));
        callVoid(0x03a4d6dcu, buf);
    }

    if (readU16(self + 0x06u) == 0u) {
        u8* inner = readPtr(self);
        if (inner != nullptr) {
            callVoid(0x03a7995cu, inner + 0x08u, 2u);
            callVoid(0x0308e6d0u, inner);
        }
        writePtr(self, nullptr);
    }

    writeU8(self + 0x04u, readU8(self + 0x04u) & 0xfeu);
    callVoid(0x03a74748u, self + 0x08u, 2u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u8* constructRenderBuffer03a4a070(u8* self, const u8* src, u8* cfg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x2f4u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03c49888u, self, src);
    writeU32(self + 0x08u, 0x1035e75cu);
    writeU8(self + 0xa4u, 0u);
    writeU8(self + 0xa5u, 1u);
    writeU8(self + 0xa7u, 0u);
    writeU8(self + 0xa6u, readU8(src + 0xa6u));
    writeU32(self + 0xa8u, 0u);
    writeU32(self + 0xacu, 0u);

    u8* header = self + 0xb0u;
    writeU16(header + 0x04u, 0u);
    writeU32(header + 0x00u, 0u);
    writeU16(header + 0x06u, 0u);

    writeU32(self + 0x158u, 0u);
    callVoid(0x03a75964u, self + 0x15cu);
    callVoid(0x03a7732cu, self + 0x19cu);
    callVoid(0x03a49e54u, self, cfg);
    return self;
}

u8* constructDepthBuffer03a7789c(u8* self, u8* val_1, u8* val_2, u8* val_3) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x168u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03a78058u, self, val_2, val_3);
    writeU32(self + 0xa8u, 0u);
    writeU32(self + 0xacu, 0x800u);

    u8* bounds = self + 0xb0u;
    writeU32(bounds + 0x04u, 0u);
    writeU32(bounds + 0x00u, 0u);
    writeU32(bounds + 0x08u, 0u);

    callVoid(kOsBlockSetAddr, self + 0xbcu, 0u, 0xacu);
    writeU32(self + 0x13cu, 0u);
    callVoid(kGx2InitDepthBufferHiZEnableAddr, self + 0xbcu, 0u);
    callVoid(0x033ea154u, self, val_1, readU8(self + 0xa6u), readU16(self + 0xa4u));
    return self;
}

void attachEmitterRes039bcca8(u8* self, u32 activate, u32 unused, u8* param) {
    (void)unused;
    writeU8(self + 0x204u, (readU8(self + 0x204u) & 0xfau) | 2u);

    if (readPtr(self + 0x208u) == nullptr) {
        return;
    }

    callVoid(0x0399b8d8u, self);
    u8* res = readPtr(self + 0x208u);
    writeU32(self + 0x214u, 0u);
    writeU8(self + 0x206u, 0xffu);
    writeU32(self + 0x22cu, readU32(res + 0x30u));
    writeU32(self + 0x230u, readU32(res + 0x34u));
    writeU32(self + 0x234u, readU32(res + 0x38u));
    writeU32(self + 0x238u, readU32(res + 0x3cu));
    writePtr(self + 0x1b4u, self + 0x22cu);
    writeU32(self + 0x23cu, readU32(res + 0x40u));

    if (readU8(res + 0x5au) != 0u &&
        (((readU16(res + 0x998u) & 0x20u) == 0u) || readPtr(res + 0x1b8u) == nullptr) &&
        activate != 0u) {
        callVoid(0x03a0a5a0u, readPtr(self + 0x1a8u), readU8(self), param);
        writeU8(self + 0x204u, readU8(self + 0x204u) | 9u);
    }
}

s32 initCodecInstance03c98ae4(u8* self, u8* allocator) {
    const u32 flags = (readU8(readPtr(self + 0x18u) + 0x439u) == 0u) ? 1000u : 0u;

    u8* codec = readPtr(self + 0x08u);
    if (codec == nullptr) {
        u8* mem = callPtr(kMemAllocFromAllocatorAddr, allocator, 0x30u);
        if (mem == nullptr) {
            return static_cast<s32>(0xff676981u);
        }

        u8* raw = callPtr(0x03c9a80cu, 0x30u, mem);
        if (raw != nullptr) {
            codec = callPtr(0x03c9f4fcu, raw);
        }
        writePtr(self + 0x08u, codec);
        if (codec == nullptr) {
            callVoid(kMemFreeToAllocatorAddr, allocator, mem);
            return static_cast<s32>(0xff676981u);
        }
    }

    return callS32(0x03c9f804u, codec, readS32(self + 0x30u) + 2, flags, allocator);
}

void releaseAudioSlot03c1e848(u8* self) {
    u8* queue = nullptr;
    if (readU8(self + 0x194u) == 0u) {
        queue = callPtr(0x03c1e3a8u);
    } else {
        queue = callPtr(0x03c1e350u);
    }

    u8* item = callPtr(0x03c14f18u, queue, 0x14u);
    if (item == nullptr) {
        callVoid(0x03c1e400u, self);
        return;
    }

    writeU32(item + 0x04u, 1u);
    writeU32(item + 0x10u, readU32(self + 0x190u));
    callVoid(0x03c15034u, queue, item);
    callVoid(0x03c1e400u, self);

    if (readS32(self + 0x190u) != -1) {
        u8* mgr = callPtr(0x03c1e808u);
        callVoid(0x03c1e780u, mgr, readU32(self + 0x190u));
        writeU32(self + 0x190u, 0xffffffffu);
    }
    writeU32(self + 0x198u, 0u);
}

s32 getStreamTrackPtr03cb97e0(u8* self, u32 index, u8* outPtr) {
    if (outPtr == nullptr) {
        return static_cast<s32>(0xff676984u);
    }

    if (callS32(0x03c936bcu, index, 0u, readU32(self + 0x38u)) == 0) {
        const u32 fixedVal = readU32(self + 0x58u);
        if (fixedVal != 0u) {
            writeU32(outPtr, fixedVal);
            return 0;
        }

        if (index < readU32(self + 0x38u)) {
            u8* table = readPtr(self + 0x5cu);
            if (table != nullptr) {
                const u32 relIdx = index - readU32(self + 0x40u) * readU32(self + 0x3cu);
                writeU32(outPtr,
                         readU32(table + static_cast<ptrdiff_t>(static_cast<s32>(relIdx << 2))));
                return 0;
            }
        }
    }
    return static_cast<s32>(0xff676988u);
}

void seekVideoStream03c9431c(u8* self, u32 mode, u8* outPos, u32 val_3, u8* val_4) {
    if (outPos == nullptr || val_4 == nullptr) {
        return;
    }

    u8* stream = readPtr(self + 0x34u);
    if (callS32(0x03ca2d78u, stream) != 0) {
        botw::GuestLocal<std::array<u8, 3>> flags{};
        u8* f = flags.ptr()->data();
        writeU8(f + 0x00u, 0u);
        writeU8(f + 0x01u, 0u);
        writeU8(f + 0x02u, 0u);

        callVoid(0x03ca2468u, stream, f + 0x00u, f + 0x01u, f + 0x02u);
        if (readU8(f + 0x00u) != 0u) {
            mode = 1u;
            writeU64(outPos, callU64(0x03ca2e58u, stream, 1u));
        } else if (readU8(f + 0x01u) != 0u) {
            mode = 2u;
            writeU64(outPos, callU64(0x03ca2e58u, stream, 2u));
        } else {
            if (readU8(f + 0x02u) != 0u) {
                mode = 3u;
            }
            writeU64(outPos, callU64(0x03ca2e58u, stream, mode));
        }
    }

    callVoid(0x03c94228u, self, mode, readU32(outPos + 0x00u), readU32(outPos + 0x04u), val_3,
             val_4);
}

s32 openMp4AtomStream03cb8eb4(u8* self, u8* stream, u32 a2) {
    if (stream == nullptr) {
        return -1;
    }

    const s32 rc = callS32(0x03c933c0u, self, stream, a2);
    if (rc != 0) {
        return rc;
    }

    if (readU8(self + 0x10u) == 0u) {
        botw::GuestLocal<std::array<u8, 4>> scratch{};
        s32 readRc = callS32(0x03cb8d18u, self, scratch.ptr()->data(), 4u, stream);
        if (readRc != 0) {
            return readRc;
        }
        readRc = callS32(0x03cb8d18u, self, self + 0x34u, 4u, stream);
        if (readRc != 0) {
            return readRc;
        }
        readRc = callS32(0x03cb8d18u, self, self + 0x30u, 4u, stream);
        if (readRc != 0) {
            return readRc;
        }

        writeU8(self + 0x10u, 1u);
        const u64 seekRes =
            callU64(0x03cb8ac8u, stream, readS32(self + 0x14u) + readS32(self + 0x08u), 1u);
        if (static_cast<u32>(seekRes & 0xffffffffu) == 0xffffffffu) {
            callU64(0x03cb8ac8u, stream, 0u, 3u);
        }
    }
    return 0;
}

s32 seekTrackIndex03c98f48(u8* self, u32 trackHandle, u8* outTime, u8* inOutIdx) {
    u8* table = readPtr(readPtr(readPtr(self)) + 0x48u);
    if (callS32(0x03cae5b8u, table) != 0) {
        const s32 foundIdx =
            callS32(0x03cae808u, table, trackHandle, readS32(table + 0x14u) - 1, -1);
        const s32 curIdx = readS32(inOutIdx);
        if (curIdx < 0 || foundIdx <= curIdx) {
            if (foundIdx >= 0) {
                callVoid(0x03ca28b4u, readPtr(self), 1u, foundIdx, trackHandle);
                u8* entry = callPtr(0x03cabca0u, table, trackHandle, foundIdx);
                u8* inner = readPtr(self);
                if (readU8(inner + 0x485u) == 1u) {
                    const u64 time = readU64(entry + 0x18u);
                    writeU64(outTime, time);
                    callVoid(0x03ca296cu, inner, time, trackHandle);
                }
            }
            writeS32(inOutIdx, foundIdx);
            return 0;
        }
    }
    return 0x1e8486;
}

s32 openMp4BoxHeader03cba75c(u8* self, u8* stream, u32 a2) {
    if (stream == nullptr) {
        return -1;
    }

    const s32 rc = callS32(0x03cb5c84u, self, stream, a2);
    if (rc != 0) {
        return rc;
    }

    if (readU8(self + 0x10u) == 0u) {
        const s32 readRc = callS32(0x03cba614u, self, self + 0x38u, 2u, stream);
        if (readRc != 0) {
            return readRc;
        }
        const u64 skipRes = callU64(0x03cba3c4u, stream, 2u, 2u);
        if (static_cast<u32>(skipRes & 0xffffffffu) == 0xffffffffu) {
            return -0x80;
        }
        writeU8(self + 0x10u, 1u);
        const u64 seekRes =
            callU64(0x03cba3c4u, stream, readS32(self + 0x14u) + readS32(self + 0x08u), 1u);
        if (static_cast<u32>(seekRes & 0xffffffffu) == 0xffffffffu) {
            callU64(0x03cba3c4u, stream, 0u, 3u);
        }
    }
    return 0;
}

s32 openMp4TableHeader03cc62f0(u8* self, u8* stream, u8* outArg) {
    if (stream == nullptr || outArg == nullptr) {
        return -0x98967c;
    }

    const s32 rc = callS32(0x03cb5c84u, self, stream, outArg);
    if (rc != 0) {
        return rc;
    }

    if (readU8(self + 0x10u) == 0u) {
        if (readU8(self + 0x30u) == 1u) {
            return -0x81;
        }
        const s32 readRc = callS32(0x03cc61acu, self, self + 0x38u, 4u, stream);
        if (readRc != 0) {
            return readRc;
        }
        writeU8(self + 0x10u, 1u);
        const u64 seekRes =
            callU64(0x03cc5f5cu, stream, readS32(self + 0x14u) + readS32(self + 0x08u), 1u);
        if (static_cast<u32>(seekRes & 0xffffffffu) == 0xffffffffu) {
            callU64(0x03cc5f5cu, stream, 0u, 3u);
        }
    }
    return 0;
}

void updateVoiceBiquad03c22acc(u8* self, const u8* params, s32 force) {
    const u16 mode = (readU8(params + 0x14du) != 0u) ? 2u : 0u;
    if (force == 0 && mode == readU16(self + 0x140u)) {
        if (mode == 2u) {
            callVoid(kAxSetVoiceBiquadCoefsAddr, readU32(self + 0x08u), readU16(params + 0x150u),
                     readU16(params + 0x152u), readU16(params + 0x154u), readU16(params + 0x156u),
                     readU16(params + 0x158u));
        }
        return;
    }

    botw::GuestLocal<std::array<u8, 0x14u>> coefsBuf{};
    u8* coefs = coefsBuf.ptr()->data();
    if (mode == 2u) {
        writeS16(coefs + 0x02u, 0);
        writeS16(coefs + 0x04u, 0);
        writeS16(coefs + 0x06u, 0);
        writeS16(coefs + 0x08u, 0);
        writeS16(coefs + 0x0au, readS16(params + 0x150u));
        writeS16(coefs + 0x0cu, readS16(params + 0x152u));
        writeS16(coefs + 0x0eu, readS16(params + 0x154u));
        writeS16(coefs + 0x10u, readS16(params + 0x156u));
        writeS16(coefs + 0x12u, readS16(params + 0x158u));
    }
    writeU16(coefs + 0x00u, mode);
    callVoid(kAxSetVoiceBiquadAddr, readU32(self + 0x08u), coefs);
    writeU16(self + 0x140u, mode);
}

s32 readDemuxSample03c96ac8(u8* self, u8* buf, u8* inOutPos, u32 size, u8* outRead) {
    u8* table = readPtr(readPtr(readPtr(self + 0x18u)) + 0x48u);
    const u32 streamId = readU32(table + 0x18u);

    botw::GuestLocal<std::array<u8, 1>> flagBuf{};
    writeU8(flagBuf.ptr()->data(), 0u);
    u8* extraPtr = callPtr(0x03ca90e4u, table, streamId);

    if (buf == nullptr || inOutPos == nullptr || size == 0u || outRead == nullptr) {
        return -0x98967c;
    }

    if (streamId == 0u) {
        return callS32(0x03cb1894u, readPtr(self + 0x0cu), buf, inOutPos, size, outRead);
    }

    const s32 rc = callS32(0x03cb22b8u, readPtr(self + 0x0cu), buf, inOutPos, size, outRead,
                           flagBuf.ptr()->data());
    if (rc == 0 && readU8(flagBuf.ptr()->data()) != 0u) {
        writeU64(inOutPos, readU64(inOutPos) + static_cast<u64>(readU32(extraPtr)));
    }
    return rc;
}

void decodeAudioSubband03cd7a20(u8* self, u8* params, u8* ctxArg, s32 slotIdx) {
    botw::GuestLocal<std::array<u8, 8>> outPair{};
    u8* outPtr = outPair.ptr()->data();

    callVoid(0x03cdee4cu, self, ctxArg, readU32(params + 0x0cu), readU32(params + 0x10u),
             outPtr + 0x04u, outPtr + 0x00u);
    if (readU32(self + 0x124bcu) != 0u) {
        return;
    }

    u8* slotBuf = self + 0x17256u + static_cast<ptrdiff_t>(slotIdx) * 0x2f;
    u8* slotCount = self + 0x17370u + slotIdx;
    callVoid(0x03cdf0a0u, self, slotBuf, slotCount, readU32(outPtr + 0x04u),
             readU32(outPtr + 0x00u), readU32(params + 0x18u), readU32(params + 0x1cu), 0u);
    if (readU32(self + 0x124bcu) != 0u) {
        return;
    }

    u8* rangePtr = self + 0x17220u + static_cast<ptrdiff_t>(slotIdx) * 2;
    u8* workPtr = self + 0x16fecu + static_cast<ptrdiff_t>(slotIdx) * 0x5e;
    callVoid(0x03cdf554u, workPtr + 0x2fu, rangePtr + 1, slotBuf,
             static_cast<s32>(readS8(slotCount)), readU32(params + 0x14u));
    callVoid(0x03cdf584u, workPtr, rangePtr, workPtr + 0x2fu,
             static_cast<s32>(readS8(rangePtr + 1)));

    const s32 startIdx = static_cast<s32>(readS8(workPtr));
    const s32 endIdx = static_cast<s32>(readS8(workPtr + static_cast<s32>(readS8(rangePtr))));
    u8* stateSlot = self + 0x124c0u + static_cast<ptrdiff_t>(slotIdx) * 4;
    writeS32(stateSlot + 0x28u, startIdx);
    writeS32(stateSlot + 0x58u, endIdx);
    writeS32(stateSlot + 0x70u, endIdx - startIdx);

    s32 scale = readS32(params + 0x20u);
    s32 finalBand = 1;
    if (scale != 0) {
        u8* lut = readGuestPtr(0x1047f558u);
        const s32 lutEnd = readS32(lut + static_cast<ptrdiff_t>(endIdx) * 4 - 4);
        const s32 lutStart = readS32(lut + static_cast<ptrdiff_t>(startIdx) * 4 - 4);
        u32 uDiff = static_cast<u32>(lutEnd - lutStart);
        u32 uFactor = static_cast<u32>(scale) << 12;

        bool neg = static_cast<s32>(uFactor) < 0;
        if (neg) {
            uFactor = static_cast<u32>(-static_cast<s32>(uFactor));
        }
        if (static_cast<s32>(uDiff) < 0) {
            neg = !neg;
            uDiff = static_cast<u32>(-static_cast<s32>(uDiff));
        }

        const u32 fLo = uFactor & 0xffffu;
        const u32 fHi = uFactor >> 16;
        const u32 dLo = uDiff & 0xffffu;
        const u32 dHi = uDiff >> 16;

        const u32 loProd = fLo * dLo;
        const u32 midSum = fHi * dLo + fLo * dHi;
        const u32 lo32 = (midSum << 16) + loProd;
        u32 hi32 = fHi * dHi + ((midSum + (loProd >> 16)) >> 16);
        if (neg) {
            hi32 = (lo32 == 0u) ? static_cast<u32>(-static_cast<s32>(hi32)) : ~hi32;
        }

        const s8 rounded = static_cast<s8>(static_cast<s32>(hi32 + 1u) >> 1);
        writeU8(self + 0x17250u + slotIdx, static_cast<u8>(rounded));
        if (rounded != 0) {
            finalBand = static_cast<s32>(rounded);
        } else {
            writeU8(self + 0x17250u + slotIdx, 1u);
        }
    } else {
        writeU8(self + 0x17250u + slotIdx, 1u);
    }

    writeS32(params + 0x24u, finalBand);
    callVoid(0x03cdf618u, self, self + 0x1722cu + static_cast<ptrdiff_t>(slotIdx) * 6, finalBand,
             workPtr, static_cast<s32>(static_cast<s8>(readU8(self + 0x17220u + slotIdx * 2))));
}

} // namespace ksys

BOTW_EXPORT(0x038d5818, &ksys::bindResourceEntry038d5818);
BOTW_EXPORT(0x03321de4, &ksys::syncActorPosition03321de4);
BOTW_EXPORT(0x0379024c, &ksys::unlinkLockedNode0379024c);
BOTW_EXPORT(0x037ff9c0, &ksys::updateAudioFade037ff9c0);
BOTW_EXPORT(0x03894a54, &ksys::advanceFrameCounter03894a54);
BOTW_EXPORT(0x0392e510, &ksys::allocOverlayNode0392e510);
BOTW_EXPORT(0x0394b8e0, &ksys::constructRenderStage0394b8e0);
BOTW_EXPORT(0x0398d914, &ksys::bindMaterialPassB0398d914);
BOTW_EXPORT(0x03a2c898, &ksys::getRenderTypeInfo03a2c898);
BOTW_EXPORT(0x03a9e718, &ksys::constructBloomRenderer03a9e718);
BOTW_EXPORT(0x03a79b00, &ksys::destroyUniformBlockSet03a79b00);
BOTW_EXPORT(0x03a4a070, &ksys::constructRenderBuffer03a4a070);
BOTW_EXPORT(0x03a7789c, &ksys::constructDepthBuffer03a7789c);
BOTW_EXPORT(0x039bcca8, &ksys::attachEmitterRes039bcca8);
BOTW_EXPORT(0x03c98ae4, &ksys::initCodecInstance03c98ae4);
BOTW_EXPORT(0x03c1e848, &ksys::releaseAudioSlot03c1e848);
BOTW_EXPORT(0x03cb97e0, &ksys::getStreamTrackPtr03cb97e0);
BOTW_EXPORT(0x03c9431c, &ksys::seekVideoStream03c9431c);
BOTW_EXPORT(0x03cb8eb4, &ksys::openMp4AtomStream03cb8eb4);
BOTW_EXPORT(0x03c98f48, &ksys::seekTrackIndex03c98f48);
BOTW_EXPORT(0x03cba75c, &ksys::openMp4BoxHeader03cba75c);
BOTW_EXPORT(0x03cc62f0, &ksys::openMp4TableHeader03cc62f0);
BOTW_EXPORT(0x03c22acc, &ksys::updateVoiceBiquad03c22acc);
BOTW_EXPORT(0x03c96ac8, &ksys::readDemuxSample03c96ac8);
BOTW_EXPORT(0x03cd7a20, &ksys::decodeAudioSubband03cd7a20);
