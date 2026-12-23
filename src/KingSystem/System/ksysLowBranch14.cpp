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

[[maybe_unused]] constexpr u32 kGx2SetGeometryUniformBlockAddr = 0x04004818u;
[[maybe_unused]] constexpr u32 kGx2SetPixelUniformBlockAddr = 0x04004848u;
[[maybe_unused]] constexpr u32 kGx2SetVertexUniformBlockAddr = 0x04004918u;
[[maybe_unused]] constexpr u32 kMemsetAddr = 0x040052a8u;

struct GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};
BOTW_CHECK_SIZE(GuestSafeString, 0x08);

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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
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

template <typename R, typename... Args>
[[maybe_unused]] inline R vcallAt(const u8* obj, u32 vptrOff, u32 slotOff, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = readU32(obj + vptrOff);
    const u32 fnAddr = readGuestU32(vtbl + slotOff);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
#else
    (void)obj;
    (void)vptrOff;
    (void)slotOff;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>) {
        return R{};
    }
#endif
}

[[maybe_unused]] inline void initZeroPair(u8* pair) {
    writeU32(pair + 0x04u, 0u);
    writeU32(pair + 0x00u, 0u);
}

[[maybe_unused]] inline void initZeroTriple(u8* triple) {
    writeU32(triple + 0x04u, 0u);
    writeU32(triple + 0x00u, 0u);
    writeU32(triple + 0x08u, 0u);
}

[[maybe_unused]] inline void initListHead(u8* head) {
    writePtr(head + 0x04u, head);
    writeU32(head + 0x08u, 0u);
    writePtr(head + 0x00u, head);
}

[[maybe_unused]] inline void initFixedSafeString(u8* strObj, u32 bufSize, u32 innerVtbl,
                                                 u32 outerVtbl) {
    writePtr(strObj + 0x00u, strObj + 0x0cu);
    writeU32(strObj + 0x04u, kSafeStringVtblAddr);
    writeU32(strObj + 0x08u, bufSize);
    writeU32(strObj + 0x04u, kBufferedSafeStringVtblAddr);
    callVoid(0x030b0fbcu, strObj);
    writeU32(strObj + 0x04u, innerVtbl);
    writeU8(readPtr(strObj + 0x00u), readGuestU8(kNullCharAddr));
    writeU32(strObj + 0x04u, outerVtbl);
}

[[maybe_unused]] inline void bindShaderUniformBlock(const u8* bindings, u32 uniformBuf,
                                                    u32 uniformSize) {
    if (readS32(bindings) == -1) {
        return;
    }
    const s32 pixelLoc = static_cast<s8>(readU8(bindings + 0x01u));
    if (pixelLoc != -1) {
        callVoid(kGx2SetPixelUniformBlockAddr, pixelLoc, uniformBuf, uniformSize);
    }
    const s32 vertexLoc = static_cast<s8>(readU8(bindings + 0x00u));
    if (vertexLoc != -1) {
        callVoid(kGx2SetVertexUniformBlockAddr, vertexLoc, uniformBuf, uniformSize);
    }
    const s32 geomLoc = static_cast<s8>(readU8(bindings + 0x02u));
    if (geomLoc != -1) {
        callVoid(kGx2SetGeometryUniformBlockAddr, geomLoc, uniformBuf, uniformSize);
    }
}

[[maybe_unused]] inline u32 resolveActorHandle(const u8* handleSpec, u8* handleBuf, u32 rttiAddr) {
    const s32 id = readS32(handleSpec + 0x04u);
    if (id == -1) {
        callVoid(0x031f9dc0u, handleBuf, nullptr);
        return 0u;
    }

    u8* const lock = callPtr(0x0378d87cu, readPtr(handleSpec + 0x00u));
    u8* actor = callPtr(0x0378d8dcu, readPtr(handleSpec + 0x00u), id, readU8(handleSpec + 0x08u));
    u32 hasHandle = 0u;
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, rttiAddr);
        }
        if (vcallAt<u32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0u) {
            actor = nullptr;
        }
        hasHandle = callU32(0x031f9dc0u, handleBuf, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return hasHandle;
}

} // namespace

namespace ksys {

u8* constructDebugMenuEntry034eeb00(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x120u)) == nullptr) {
        return nullptr;
    }

    writeU8(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0u);
    callVoid(0x037e5ec0u, self + 0x0cu);

    u8* const sub = self + 0x3cu;
    writeU32(sub + 0x04u, 0u);
    writeU8(sub + 0x01u, 1u);
    writeU8(sub + 0x00u, 1u);
    callVoid(0x037e5bfcu, sub + 0x08u);

    initFixedSafeString(self + 0x94u, 0x80u, 0x102cfa54u, 0x102cfa84u);
    return self;
}

u8* constructNamedStringEntry0380b104(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0xb8u)) == nullptr) {
        return nullptr;
    }

    callVoid(0x030b70fcu, self);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x00u, 0x10321b28u);
    initZeroPair(self + 0x18u);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x24u, 0u);
    writeU8(self + 0x28u, 0u);

    initFixedSafeString(self + 0x2cu, 0x80u, 0x10321a08u, 0x10321a38u);
    return self;
}

u8* createParamNodeObj0392ec18(u16 id, const u8* spec) {
    u8* const obj = callPtr(0x0308e5a0u, 0x8cu, readU32(spec + 0x04u), 4u);
    if (obj == nullptr) {
        return nullptr;
    }

    const u16 paramVal = static_cast<u16>(readU32(spec + 0x0cu));
    writeU16(obj + 0x02u, paramVal);
    writeU16(obj + 0x00u, id);
    writeU32(obj + 0x54u, 0x1033ac54u);
    callVoid(0x03ad417cu, obj + 0x04u);

    u8* const inner = obj + 0x28u;
    writeU32(obj + 0x24u, 0x1033ac0cu);
    callVoid(0x03ad417cu, inner);
    writeU32(inner + 0x20u, 0x1033ac0cu);
    initZeroPair(inner + 0x24u);

    writeU32(obj + 0x54u, 0x1033ade0u);
    initZeroPair(obj + 0x58u);
    writeU32(obj + 0x54u, 0x1033ae30u);
    callVoid(0x03ad4ed0u, obj + 0x60u);

    u8* const param = obj + 0x7cu;
    writeU32(obj + 0x78u, 0x1033abc4u);
    callVoid(0x03acfe58u, param);
    writeU32(param + 0x08u, 0x1033a984u);
    return obj;
}

u8* constructBufferListHolder0394a438(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x4cu)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x30u, 0x1033fc08u);
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x14u, 0xffffffffu);

    u8* const listWrap = self + 0x18u;
    initListHead(listWrap);
    writeU32(listWrap + 0x10u, 0u);
    writeU32(listWrap + 0x0cu, 0u);
    writeU32(listWrap + 0x14u, 0u);

    writeU32(self + 0x38u, 0u);
    writeU32(self + 0x34u, 0u);
    writeU32(self + 0x30u, 0x1033fce0u);

    u8* const sub = self + 0x3cu;
    writeU32(sub + 0x0cu, 0u);
    writeU16(sub + 0x08u, 0u);
    writeU32(sub + 0x00u, 0x1033fc20u);
    writeU16(sub + 0x0au, 0u);
    writeU32(sub + 0x04u, 0u);
    writeU32(sub + 0x00u, 0x1033fc38u);
    return self;
}

void updateActorSubsystems037c1fcc(u8* self) {
    if (((readU32(self + 0x55cu) >> 8u) & 1u) == 0u) {
        const u32 flags55c = readU32(self + 0x55cu);
        const u32 flags568 = readU32(self + 0x568u);
        u8* const worldSub = readPtr(readGuestPtr(0x1046e110u) + 0x24u);

        const bool runSubA = (((flags568 >> 5u) & 1u) != 1u) &&
                             (readPtr(self + 0x640u) != nullptr) && (((flags55c >> 6u) & 1u) != 1u);
        const bool runSubB = (((flags568 >> 2u) & 1u) != 1u) &&
                             (readPtr(self + 0x63cu) != nullptr) &&
                             (readU8(readGuestPtr(0x1046f428u) + 0xc1au) != 7u);
        const bool runSubC = (((flags568 >> 7u) & 1u) != 1u) && (worldSub != nullptr) &&
                             (readU8(readGuestPtr(0x1046f428u) + 0xc1au) != 7u);

        if (runSubA) {
            callVoid(0x03844104u, readPtr(self + 0x640u));
        }
        if (runSubB) {
            callVoid(0x037bf074u, readPtr(self + 0x63cu), self,
                     ((readU32(self + 0x568u) >> 1u) & 1u) ^ 1u);
        }
        if (runSubC) {
            callVoid(0x033ca1d4u, worldSub);
        }
        callVoid(0x0384c49cu, readPtr(readPtr(self + 0x124u) + 0x70u));
    }
    writeU32(self + 0x568u, readU32(self + 0x568u) & 0xfffffffeu);
}

u8* constructMenuPanel034fc420(u8* self, u32 arg) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0xc4u)) == nullptr) {
        return nullptr;
    }

    callVoid(0x037d7818u, self, arg);
    writeU32(self + 0x70u, 0x102d0a6cu);

    u8* const panel = self + 0x80u;
    writeU32(panel + 0x00u, 0x102d0a2cu);

    u8* const inner = panel + 0x04u;
    writeU8(inner + 0x01u, 0u);
    writeU8(inner + 0x02u, 0u);
    writeU8(inner + 0x03u, 1u);
    writeU32(inner + 0x0cu, 0u);
    writeU8(inner + 0x00u, 1u);
    writeU32(inner + 0x08u, 0u);
    writeU8(inner + 0x04u, 0u);
    writeU32(inner + 0x10u, 0u);
    writeU32(inner + 0x14u, kNullCharAddr);
    writeU32(inner + 0x18u, kSafeStringVtblAddr);
    writeU32(inner + 0x1cu, 0u);
    writeU32(inner + 0x20u, kNullCharAddr);
    writeU32(inner + 0x24u, kSafeStringVtblAddr);
    writeU32(inner + 0x28u, 0u);

    writeU32(panel + 0x30u, 0u);
    u8* const tail = panel + 0x34u;
    writeU32(tail + 0x00u, 0u);
    writeU32(tail + 0x04u, 0u);
    writeU32(tail + 0x08u, kNullCharAddr);
    writeU32(tail + 0x0cu, kSafeStringVtblAddr);
    return self;
}

u8* constructStateTable03923c94(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x40u)) == nullptr) {
        return nullptr;
    }

    writeU8(self + 0x00u, 0u);
    writeU8(self + 0x01u, 0u);
    callVoid(0x0420cbd8u, self + 0x04u, 4u, 4u, 0x039238acu);

    u8* const sub = self + 0x14u;
    writeU8(sub + 0x00u, 0u);
    writeU8(sub + 0x01u, 0u);
    callVoid(0x0420cbd8u, sub + 0x02u, 5u, 1u, 0x03923c58u);
    callVoid(0x0420cbd8u, sub + 0x08u, 4u, 4u, 0x039238acu);
    callVoid(0x0420cbd8u, sub + 0x18u, 4u, 4u, 0x039238acu);

    writeU8(self + 0x3cu, 0u);
    return self;
}

u8* constructPhysParamGroup033f0df0(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x68u)) == nullptr) {
        return nullptr;
    }

    for (u32 off = 0u; off < 0x30u; off += 0x10u) {
        callVoid(0x03acfe58u, self + off);
        writeU32(self + off + 0x08u, 0x102beee8u);
    }

    u8* const paramVec = self + 0x44u;
    callVoid(0x03acfe58u, paramVec);
    writeU32(paramVec + 0x08u, 0x102bef78u);
    const u32 c0 = readGuestU32(0x1027b338u);
    writeU32(paramVec + 0x0cu, c0);
    writeU32(paramVec + 0x10u, c0);
    writeU32(paramVec + 0x14u, c0);
    writeU32(paramVec + 0x18u, readGuestU32(0x1027b334u));
    return self;
}

u8* constructNavEntry034cc7dc(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x70u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0x102ccea8u);
    callVoid(0x030bb49cu, self + 0x04u);
    initListHead(self + 0x40u);
    initListHead(self + 0x4cu);

    u8* const sub = self + 0x58u;
    writeU32(sub + 0x0cu, 0u);
    writeU16(sub + 0x08u, 0u);
    writeU32(sub + 0x00u, 0x102cce78u);
    writeU16(sub + 0x0au, 0u);
    writeU32(sub + 0x04u, 0u);
    writeU32(sub + 0x00u, 0x102cce90u);

    writeU32(self + 0x6cu, 0u);
    writeU32(self + 0x68u, 1u);
    return self;
}

u8* constructSixParamObj0365ca10(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x7cu)) == nullptr) {
        return nullptr;
    }

    for (u32 off = 0u; off < 0x60u; off += 0x10u) {
        callVoid(0x03acfe58u, self + off);
        writeU32(self + off + 0x08u, 0x10300be0u);
    }
    callVoid(0x03ad4ed0u, self + 0x60u);
    writeU32(self + 0x78u, 0x10300c70u);
    return self;
}

u8* constructDualListHolder038ccb44(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0xa8u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0xa4u, 0x103326d8u);
    initListHead(self + 0x00u);
    writeU32(self + 0x0cu, 0xffffffffu);
    initListHead(self + 0x10u);
    writeU32(self + 0x1cu, 0xffffffffu);
    initZeroPair(self + 0x20u);
    callVoid(0x030bb6a4u, self + 0x28u);
    callVoid(0x030bb6a4u, self + 0x64u);
    writeU32(self + 0xa0u, 0u);
    writeU32(self + 0x0cu, 4u);
    writeU32(self + 0x1cu, 0x10u);
    return self;
}

u8* constructQueueEntry03627140(u8* self, u32 arg) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x70u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x6cu, 0x102fd3a4u);
    writeU8(self + 0x00u, 0u);
    initListHead(self + 0x04u);
    writeU32(self + 0x10u, 0xffffffffu);
    initZeroPair(self + 0x14u);
    callVoid(0x03626cb0u, self + 0x1cu, arg);
    initZeroTriple(self + 0x5cu);
    writeU32(self + 0x68u, 0u);
    writeU32(self + 0x10u, 0x20u);
    return self;
}

void updateWorldManager03678c38(u8* self, u32 param) {
    if (readU32(self + 0x530u) == 0u) {
        return;
    }
    if ((readU32(readGuestPtr(0x1047e408u) + 0x330u) & 1u) != 0u) {
        return;
    }
    if (callS32(0x03677d04u, self) != 0) {
        return;
    }

    writeU32(self + 0x478u, 1u);
    callVoid(0x03677d58u, self, param);

    s32 timer = readS32(self + 0x604u);
    if (readU8(self + 0x64bu) == 0u) {
        if (timer != 0) {
            writeS32(self + 0x604u, timer - 1);
        }
    } else {
        if (timer > 1) {
            timer -= 1;
            writeS32(self + 0x604u, timer);
        }
        if (timer == 1) {
            const s32 wait = readS32(self + 0x640u) + 1;
            writeS32(self + 0x640u, wait);
            if (wait > 0x96) {
                writeS32(self + 0x604u, 0);
            }
        } else {
            writeS32(self + 0x640u, 0);
        }
    }

    const u8 countdown = readU8(self + 0x64au);
    if (countdown != 0u) {
        writeU8(self + 0x64au, static_cast<u8>(countdown - 1u));
    }

    if (callS32(0x031ca674u, readGuestU32(0x1046d3acu)) == 0 || readU32(self + 0x53cu) != 0u) {
        callVoid(0x03677ef0u, self);
    }
    callVoid(0x036781fcu, self);
    callVoid(0x036782d0u, self);
    callVoid(0x036783e0u);
}

u8* constructSixParamBase03443850(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x60u)) == nullptr) {
        return nullptr;
    }

    for (u32 off = 0u; off < 0x60u; off += 0x10u) {
        callVoid(0x03acfe58u, self + off);
        writeU32(self + off + 0x08u, 0x102c6c2cu);
    }
    return self;
}

u8* constructMessageNode033c9630(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x88u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x84u, 0x102bcd04u);
    writeU16(self + 0x04u, 0u);
    writeU16(self + 0x06u, 0u);
    writeU32(self + 0x08u, 0u);
    initZeroPair(self + 0x10u);
    initZeroTriple(self + 0x18u);
    writeU32(self + 0x24u, 0u);
    writeU16(self + 0x28u, 0u);
    callVoid(0x033c50e0u, self + 0x2au, 0u);
    writeU32(self + 0x30u, 0u);
    return self;
}

u8* constructLinkEntry0370a77c(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x5cu)) == nullptr) {
        return nullptr;
    }

    callVoid(0x039298f4u, self);
    writeU32(self + 0x20u, 0x1030ac04u);
    initZeroPair(self + 0x24u);
    initZeroTriple(self + 0x2cu);
    writeU32(self + 0x38u, 0u);
    writeU32(self + 0x3cu, 0u);
    initZeroPair(self + 0x40u);
    initZeroTriple(self + 0x48u);
    initZeroPair(self + 0x54u);
    return self;
}

u8* constructThreeVecParam0397c67c(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x2cu)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x28u, 0x10348934u);

    const u32 c0 = readGuestU32(0x10349094u);
    writeU32(self + 0x00u, c0);
    writeU32(self + 0x08u, c0);
    writeU32(self + 0x04u, c0);

    const u32 c1 = readGuestU32(0x10349098u);
    writeU32(self + 0x0cu, c1);
    writeU32(self + 0x14u, c1);
    writeU32(self + 0x10u, c1);

    const u32 c2 = readGuestU32(0x10348fe0u);
    writeU32(self + 0x18u, c2);
    writeU32(self + 0x20u, c2);
    writeU32(self + 0x1cu, c2);

    writeU32(self + 0x24u, 0x10u);
    return self;
}

u8* constructQuadParamBase033f0cd8(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x4cu)) == nullptr) {
        return nullptr;
    }

    callVoid(0x03acfe58u, self);
    writeU32(self + 0x08u, 0x102beee8u);
    for (u32 off = 0x1cu; off < 0x4cu; off += 0x10u) {
        callVoid(0x03acfe58u, self + off);
        writeU32(self + off + 0x08u, 0x102beee8u);
    }
    return self;
}

u8* constructFourPairEntry037bfee8(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x48u)) == nullptr) {
        return nullptr;
    }

    initZeroPair(self + 0x14u);
    initZeroPair(self + 0x1cu);
    initZeroPair(self + 0x24u);
    initZeroPair(self + 0x2cu);

    const u32 c0 = readGuestU32(0x1031bc18u);
    const u32 c1 = readGuestU32(0x1031bc14u);
    writeU32(self + 0x34u, c0);
    writeU32(self + 0x3cu, c1);
    writeU32(self + 0x38u, c0);
    writeU32(self + 0x40u, c1);
    return self;
}

void releasePendingWork031bae00(u8* unused, u8* work) {
    (void)unused;
    if (callS32(0x031b5cd0u, readPtr(work + 0x1cu), 1) != 0) {
        bool ready = false;
        if (readU8(work + 0x19u) == 0u) {
            if (readU32(work + 0x14u) != 0u && readU8(work + 0x18u) == 0u) {
                ready = true;
            }
        } else {
            if (readU32(work + 0x08u) != 0u && readS32(work + 0x0cu) >= 0 &&
                readU32(work + 0x14u) != 0u && readU8(work + 0x18u) == 0u) {
                ready = true;
            }
        }
        if (ready) {
            writeU8(work + 0x18u, 1u);
            if (readU8(work + 0x19u) != 0u) {
                callVoid(0x03c5b4d4u, work);
                if (callS32(0x031b8db8u, work) != 0) {
                    callVoid(0x031b59ccu, readPtr(work + 0x1cu));
                    writeU32(work + 0x1cu, 0u);
                }
                return;
            }
            callVoid(0x03c5be5cu, work);
        }
    }

    if (callS32(0x031b8db8u, work) != 0) {
        callVoid(0x031b59ccu, readPtr(work + 0x1cu));
        writeU32(work + 0x1cu, 0u);
    }
}

bool checkPortConstraint034b8e78(u32 unused, u32 flagsA, u32 flagsB, u32 valA, u32 valB) {
    (void)unused;
    if (((flagsA | flagsB) & 0x60u) != 0u) {
        const u32 modeA = (flagsA >> 5u) & 3u;
        if (modeA != 0u) {
            const bool outOfRange = (valB - 8u) > 2u;
            if (modeA == 1u) {
                if (outOfRange) {
                    return false;
                }
            } else if (modeA == 2u && !outOfRange) {
                return false;
            }
        }

        const u32 modeB = (flagsB >> 5u) & 3u;
        if (modeB != 0u) {
            const bool outOfRange = (valA - 8u) > 2u;
            if (modeB == 1u) {
                if (outOfRange) {
                    return false;
                }
            } else if (modeB == 2u && !outOfRange) {
                return false;
            }
        }
    }
    return true;
}

u32 resolveAndAttachActorA033153b4(u8* self, u8* handleSpec, u32 argC, u32 argD) {
    botw::GuestLocal<std::array<u8, 12>> handleBuf{};
    const u32 hasHandle = resolveActorHandle(handleSpec, handleBuf.ptr()->data(), 0x102ae000u);
    if (hasHandle != 0u && callS32(0x032eee7cu, handleBuf.ptr()->data()) != 0) {
        if (callS32(0x033153acu, self, handleSpec) != 0) {
            callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
            return 1u;
        }
        if (callS32(0x03314e40u, self, handleBuf.ptr()->data(), argC, argD) != 0) {
            callVoid(0x0378dc60u, self + 0x4cu, handleSpec);
            callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
            return 1u;
        }
    }

    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    return 0u;
}

void linkActors032f1c94(u8* actorA, u8* actorB, u8* handleSpec) {
    botw::GuestLocal<std::array<u8, 12>> handleBuf{};
    const u32 hasHandle = resolveActorHandle(handleSpec, handleBuf.ptr()->data(), 0x102ab6b0u);
    if (hasHandle != 0u) {
        callVoid(0x030e0984u, handleBuf.ptr()->data(), 0x1au);
    }

    callVoid(0x0378dce8u, handleSpec, actorB, 0u);
    callVoid(0x033047c0u, actorB, actorA);
    callVoid(0x0379770cu, actorB, actorA);
    callVoid(0x037aaa70u, actorA, readPtr(actorB + 0x330u));

    const u8* const sub = readPtr(actorA + 0x330u);
    const u8* const elem = (readU32(sub + 0x1cu) != 0u) ? readPtr(readPtr(sub + 0x24u)) : nullptr;
    const u16 val = readU16(readPtr(readPtr(elem) + 0x44u) + 0x04u);
    callVoid(0x03986e68u, readPtr(actorB + 0x330u), val);
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
}

u32 extractActorTransform0331e3fc(const u8* entry, u8* outVec3) {
    if ((readU32(entry) & 0xffu) != 3u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> handleBuf{};
    const u32 hasHandle = resolveActorHandle(entry + 0x10u, handleBuf.ptr()->data(), 0x102aeea0u);
    if (hasHandle != 0u) {
        const u8* const vec = callPtr(0x030e3c50u, handleBuf.ptr()->data());
        writeU32(outVec3 + 0x00u, readU32(vec + 0x00u));
        writeU32(outVec3 + 0x04u, readU32(vec + 0x04u));
        writeU32(outVec3 + 0x08u, readU32(vec + 0x08u));
        callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
        return 1u;
    }

    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    return 0u;
}

u32 updateMaterialSlotFlags03998530(u8* self, s32 idx) {
    const u8* const item = readPtr(readPtr(readPtr(self + 0xa4u) + idx * 0x40) + 0x48u);
    const u32 flags70 = readU32(item + 0x70u);
    const bool active = ((flags70 & 1u) != 0u) && (((flags70 >> 1u) & 1u) == 0u);
    const s32 slotOff = idx * 0x0c;

    u8* const slotFlagsPtr = readPtr(self + 0x44u) + slotOff + 0x06u;
    u16 slotFlags = readU16(slotFlagsPtr);
    if (active) {
        slotFlags = static_cast<u16>(slotFlags | 1u);
    } else {
        slotFlags = static_cast<u16>(slotFlags & 0xfffeu);
    }
    writeU16(slotFlagsPtr, slotFlags);
    writeU8(self + 0x00u, static_cast<u8>(readU8(self + 0x00u) | 1u));

    u8* const slotFlagsPtr2 = readPtr(self + 0x44u) + slotOff + 0x06u;
    writeU16(slotFlagsPtr2, static_cast<u16>(readU16(slotFlagsPtr2) | 2u));

    const u32 flags70Reload = readU32(item + 0x70u);
    u8* const slotFlagsPtr3 = readPtr(self + 0x44u) + slotOff + 0x06u;
    const u16 curFlags = readU16(slotFlagsPtr3);
    if (((flags70Reload >> 6u) & 1u) == 0u) {
        writeU16(slotFlagsPtr3, static_cast<u16>(curFlags & 0xffefu));
    } else {
        writeU16(slotFlagsPtr3, static_cast<u16>(curFlags | 0x10u));
    }
    writeU8(self + 0x00u, static_cast<u8>(readU8(self + 0x00u) | 1u));

    u8* const slotFlagsPtr4 = readPtr(self + 0x44u) + slotOff + 0x06u;
    writeU16(slotFlagsPtr4, static_cast<u16>(readU16(slotFlagsPtr4) | 2u));
    callVoid(0x039e4ca0u, self, idx, readU8(item + 0xbcu));

    const u8* const mgr = readPtr(readGuestPtr(0x1047dc04u) + 0x3cu);
    if (mgr != nullptr) {
        vcallAt<void>(mgr, 0x00u, 0x24u, self, idx);
    }
    return 1u;
}

void updateActorState03385170(u8* self) {
    if (readU8(self + 0x5ffu) != 0u) {
        callVoid(0x037924b4u, self + 0x658u);
        if (!(readF32(self + 0x658u) > readGuestF32(0x102b72f8u))) {
            callVoid(0x03797a04u, self, 4u, 0u, 0u);
            vcallAt<void>(self, 0xe8u, 0x4a4u, -1);
        }
    }

    callVoid(0x0338384cu, self);
    callVoid(0x033838fcu, self);
    callVoid(0x03383c88u, self);
    callVoid(0x03383dc0u, self);

    if (callS32(0x0339a0d0u, self) != 0 && readU8(self + 0x62du) != 0u) {
        callVoid(0x0337a4a8u, self, 0u);
    }
    if (readU8(self + 0x62eu) != 0u) {
        callVoid(0x03384004u, self);
    }

    callVoid(0x03384508u, self);
    callVoid(0x03384614u, self);
    callVoid(0x0338471cu, self);
    callVoid(0x03384f68u, self);

    botw::GuestLocal<std::array<u8, 12>> vecA{};
    botw::GuestLocal<std::array<u8, 12>> vecB{};
    const u32 initWord = readGuestU32(0x102b7278u);
    writeU32(vecA.ptr()->data() + 0x00u, initWord);
    writeU32(vecB.ptr()->data() + 0x00u, initWord);

    callVoid(0x0337b644u, self, readPtr(readPtr(self + 0x540u)), vecA.ptr()->data());
    const u32 nextIdx = readU32(self + 0x5d4u) + 1u;
    const u8* const arrPtr = readPtr(self + 0x540u);
    const u32 elemWord =
        (nextIdx < readU32(self + 0x53cu)) ? readU32(arrPtr + nextIdx * 4u) : readU32(arrPtr);
    callVoid(0x0337b644u, self, elemWord, vecB.ptr()->data());

    const u32 hit = callU32(0x0337bb64u, self, vecA.ptr()->data(), vecB.ptr()->data(), 0u, 0u);
    if (hit != 0u || readU8(self + 0x61eu) != 0u) {
        callVoid(0x0337bdc0u, self, vecA.ptr()->data(), vecB.ptr()->data());
        writeU8(self + 0x61eu, static_cast<u8>(hit));
    }
}

void handleActorLinkMessage03273468(u8* self) {
    botw::GuestLocal<GuestSafeString> msgNameA{};
    msgNameA->cstr = 0x1029cfe0u;
    msgNameA->vtbl = kSafeStringVtblAddr;
    if (callS32(0x037b82e8u, self, msgNameA.ptr()) != 0) {
        if (callS32(0x03272e34u, self) != 0) {
            callVoid(0x03272ef0u, self);
        }
        return;
    }

    botw::GuestLocal<GuestSafeString> msgNameB{};
    msgNameB->cstr = 0x1029cfd8u;
    msgNameB->vtbl = kSafeStringVtblAddr;
    if (callS32(0x037b82e8u, self, msgNameB.ptr()) != 0) {
        if (callS32(0x032730f8u, self) != 0) {
            callVoid(0x0378a374u, readPtr(self + 0x00u), 0u);
            return;
        }

        u8* actor = readPtr(self + 0x00u);
        botw::GuestLocal<std::array<u8, 4>> outFlag{};
        if (readGuestU32(0x1048823cu) == 0u) {
            writeGuestU32(0x1048823cu, 1u);
            writeGuestU32(0x10488240u, 0x1029cd8cu);
        }
        if (actor != nullptr && vcallAt<u32>(actor, 0xe8u, 0x0cu, guestPtr(0x10488240u)) == 0u) {
            actor = nullptr;
        }

        if (callS32(0x031ca674u, readGuestU32(0x1046d3acu)) != 0 &&
            callS32(0x033adeacu, actor) != 0) {
            botw::GuestLocal<GuestSafeString> flagStr{};
            flagStr->cstr = 0x1029cfecu;
            flagStr->vtbl = kSafeStringVtblAddr;
            const u8* const mgr = readGuestPtr(0x1046d5b0u);
            callVoid(0x0320fa14u, readPtr(readPtr(mgr + 0x710u)), outFlag.ptr()->data(),
                     flagStr.ptr(), readU8(mgr + 0x714u), 1u);
        }
        if (readU8(outFlag.ptr()->data()) == 0u) {
            callVoid(0x032731b4u, self);
        }
    }
}

u32 registerResourceItem034f72d4(u8* self, u8* itemHolder) {
    if (readGuestU32(0x10493fb0u) == 0u) {
        writeGuestU32(0x10493fb0u, 1u);
        writeGuestU32(0x10493fb4u, 0x102d03d8u);
    }
    if (itemHolder == nullptr ||
        vcallAt<u32>(itemHolder, 0x00u, 0x0cu, guestPtr(0x10493fb4u)) == 0u) {
        return 0u;
    }

    u8* const item = readPtr(itemHolder + 0x30u);
    if (item == nullptr) {
        return 0u;
    }

    u8* const lock = self + 0x2cu;
    callVoid(0x030bb668u, lock);
    callVoid(0x034f1e38u, item);
    const bool notReady = (callU32(0x034f1af4u, item) == 0u);
    callVoid(0x030bb69cu, lock);

    if (notReady) {
        if (callU32(0x034f1c30u, item) != 0u) {
            callVoid(0x030bb668u, lock);
            callVoid(0x034f6a3cu, self, item);
            callVoid(0x030bb69cu, lock);
        } else if (readS32(self + 0xa0u) < readS32(self + 0xacu)) {
            u8* const node = readPtr(self + 0xa4u);
            if (node != nullptr) {
                writePtr(self + 0xa4u, readPtr(node + 0x00u));
                writeU32(node + 0x08u, 0u);
                writePtr(node + 0x00u, item);
                writeU32(node + 0x04u, 0u);
                callVoid(0x0308e7e8u, self + 0x98u, node + 0x04u);
            } else {
                callVoid(0x0308e7e8u, self + 0x98u, 4u);
            }
            writeU32(self + 0xa0u, readU32(self + 0xa0u) + 1u);
        }
    }
    return 1u;
}

u32 attachHandledActor033053bc(u8* self, u8* handleSpec) {
    botw::GuestLocal<std::array<u8, 12>> handleBuf{};
    const u32 hasHandle = resolveActorHandle(handleSpec, handleBuf.ptr()->data(), 0x102ad6d8u);
    if (hasHandle != 0u) {
        const u32 tag = callU32(0x0378daccu, self + 0x08u, handleSpec);
        if (callU32(0x03305188u, self, handleBuf.ptr()->data(), tag) != 0u) {
            callVoid(0x0378dc60u, self + 0x08u, handleSpec);
            callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
            return 1u;
        }
    }

    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    return 0u;
}

u32 bindNamedActorSlot03126e5c(u8* self, const u8* name, u8* actor) {
    u8* const entry = callPtr(0x03126a74u, self, name);
    if (entry == nullptr) {
        return 0u;
    }

    if (callS32(0x0378da88u, entry + 0x10u) == 0 ||
        callS32(0x0378da58u, entry + 0x10u, actor) != 0) {
        callVoid(0x0378dce8u, entry + 0x10u, actor, 0u);
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 12>> handleBuf{};
    (void)resolveActorHandle(entry + 0x10u, handleBuf.ptr()->data(), 0x1028415cu);
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    return 0u;
}

void resolvePositionOrFallback034e0224(u8* outVec3, const u8* spec) {
    if (readU32(spec + 0x28u) == 1u) {
        botw::GuestLocal<std::array<u8, 12>> handleBuf{};
        (void)resolveActorHandle(spec, handleBuf.ptr()->data(), 0x102ce1fcu);
        if (readU32(handleBuf.ptr()->data() + 0x04u) != 0u) {
            const u8* const mat = callPtr(0x030e3a9cu, handleBuf.ptr()->data());
            const f32 x = readF32(mat + 0x0cu);
            const f32 y = readF32(mat + 0x1cu);
            const f32 z = readF32(mat + 0x2cu);
            callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
            writeF32(outVec3 + 0x00u, x);
            writeF32(outVec3 + 0x04u, y);
            writeF32(outVec3 + 0x08u, z);
            return;
        }
        callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    }

    writeU32(outVec3 + 0x00u, readU32(spec + 0x14u));
    writeU32(outVec3 + 0x04u, readU32(spec + 0x18u));
    writeU32(outVec3 + 0x08u, readU32(spec + 0x1cu));
}

} // namespace ksys

BOTW_EXPORT(0x034eeb00, &ksys::constructDebugMenuEntry034eeb00);
BOTW_EXPORT(0x0380b104, &ksys::constructNamedStringEntry0380b104);
BOTW_EXPORT(0x0392ec18, &ksys::createParamNodeObj0392ec18);
BOTW_EXPORT(0x0394a438, &ksys::constructBufferListHolder0394a438);
BOTW_EXPORT(0x037c1fcc, &ksys::updateActorSubsystems037c1fcc);
BOTW_EXPORT(0x034fc420, &ksys::constructMenuPanel034fc420);
BOTW_EXPORT(0x03923c94, &ksys::constructStateTable03923c94);
BOTW_EXPORT(0x033f0df0, &ksys::constructPhysParamGroup033f0df0);
BOTW_EXPORT(0x034cc7dc, &ksys::constructNavEntry034cc7dc);
BOTW_EXPORT(0x0365ca10, &ksys::constructSixParamObj0365ca10);
BOTW_EXPORT(0x038ccb44, &ksys::constructDualListHolder038ccb44);
BOTW_EXPORT(0x03627140, &ksys::constructQueueEntry03627140);
BOTW_EXPORT(0x03678c38, &ksys::updateWorldManager03678c38);
BOTW_EXPORT(0x03443850, &ksys::constructSixParamBase03443850);
BOTW_EXPORT(0x033c9630, &ksys::constructMessageNode033c9630);
BOTW_EXPORT(0x0370a77c, &ksys::constructLinkEntry0370a77c);
BOTW_EXPORT(0x0397c67c, &ksys::constructThreeVecParam0397c67c);
BOTW_EXPORT(0x033f0cd8, &ksys::constructQuadParamBase033f0cd8);
BOTW_EXPORT(0x037bfee8, &ksys::constructFourPairEntry037bfee8);
BOTW_EXPORT(0x031bae00, &ksys::releasePendingWork031bae00);
BOTW_EXPORT(0x034b8e78, &ksys::checkPortConstraint034b8e78);
BOTW_EXPORT(0x033153b4, &ksys::resolveAndAttachActorA033153b4);
BOTW_EXPORT(0x032f1c94, &ksys::linkActors032f1c94);
BOTW_EXPORT(0x0331e3fc, &ksys::extractActorTransform0331e3fc);
BOTW_EXPORT(0x03998530, &ksys::updateMaterialSlotFlags03998530);
BOTW_EXPORT(0x03385170, &ksys::updateActorState03385170);
BOTW_EXPORT(0x03273468, &ksys::handleActorLinkMessage03273468);
BOTW_EXPORT(0x034f72d4, &ksys::registerResourceItem034f72d4);
BOTW_EXPORT(0x033053bc, &ksys::attachHandledActor033053bc);
BOTW_EXPORT(0x03126e5c, &ksys::bindNamedActorSlot03126e5c);
BOTW_EXPORT(0x034e0224, &ksys::resolvePositionOrFallback034e0224);
