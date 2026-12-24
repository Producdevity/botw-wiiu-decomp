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
[[maybe_unused]] constexpr u32 kOsBlockMoveAddr = 0x04004fd0u;
[[maybe_unused]] constexpr u32 kOsGetSystemInfoAddr = 0x040050a0u;
[[maybe_unused]] constexpr u32 kOsGetSystemTimeAddr = 0x040050a8u;
[[maybe_unused]] constexpr u32 kOsGetThreadSpecificAddr = 0x040050c0u;
[[maybe_unused]] constexpr u32 kOsGetTimeAddr = 0x040050c8u;
[[maybe_unused]] constexpr u32 kOsMemoryBarrierAddr = 0x04005140u;

[[maybe_unused]] constexpr u32 kGhsArrayConstructAddr = 0x0420cbd8u;
[[maybe_unused]] constexpr u32 kGhsDestructorRegisterAddr = 0x0420ce6cu;
[[maybe_unused]] constexpr u32 kGhsArrayPreInitAddr = 0x04211384u;
[[maybe_unused]] constexpr u32 kGhsUdiv64Addr = 0x04211b90u;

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

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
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

[[maybe_unused]] inline void writeGuestU64(u32 addr, u64 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u64>>(addr) = val;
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

[[maybe_unused]] inline s8 readS8(const u8* p) { return static_cast<s8>(*p); }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeS16(u8* p, s16 v) { *reinterpret_cast<botw::be<s16>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, const u8* v) {
    *reinterpret_cast<botw::gptr<u8>*>(p) = const_cast<u8*>(v);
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

[[maybe_unused]] inline s32 ppcFctiwzF32(f32 value) {
    if (std::isnan(value) || value <= -2147483648.0f) {
        return INT32_MIN;
    }
    if (value >= 2147483648.0f) {
        return INT32_MAX;
    }
    return static_cast<s32>(value);
}

[[maybe_unused]] inline s32 ppcFctiwzF64(f64 value) {
    if (std::isnan(value) || value <= -2147483648.0) {
        return INT32_MIN;
    }
    if (value >= 2147483648.0) {
        return INT32_MAX;
    }
    return static_cast<s32>(value);
}

[[maybe_unused]] inline void initSafeString(u8* strObj, u32 cstrGuestAddr) {
    writeU32(strObj + 0x00u, cstrGuestAddr);
    writeU32(strObj + 0x04u, kSafeStringVtblAddr);
}

[[maybe_unused]] inline void initBufferedSafeString(u8* strObj, u32 bufSize, u32 finalVtbl) {
    writePtr(strObj + 0x00u, strObj + 0x0cu);
    writeU32(strObj + 0x04u, kBufferedSafeStringVtblAddr);
    writeU32(strObj + 0x08u, bufSize);
    callVoid(0x030b0fbcu, strObj);
    writeU8(strObj + 0x0cu, readGuestU8(kNullCharAddr));
    writeU32(strObj + 0x04u, finalVtbl);
}

[[maybe_unused]] inline void copySafeStringIntoBuffered(u8* dstStrObj, const u8* srcStrObj) {
    u8* const dst = readPtr(dstStrObj + 0x00u);
    vcallAt<void>(srcStrObj, 0x04u, 0x1cu);
    const u8* const src = readPtr(srcStrObj + 0x00u);
    if (dst == src) {
        return;
    }
    vcallAt<void>(srcStrObj, 0x04u, 0x1cu);
    const u8 nul = readGuestU8(kNullCharAddr);
    const u8* scan = readPtr(srcStrObj + 0x00u);
    s32 len = 0;
    while (*scan != nul) {
        ++len;
        ++scan;
        if (len > 0x80000) {
            len = 0;
            break;
        }
    }
    const s32 cap = readS32(dstStrObj + 0x08u);
    if (len >= cap) {
        len = cap - 1;
    }
    callVoid(kOsBlockMoveAddr, dst, src, static_cast<u32>(len), 0u);
    writeU8(dst + len, nul);
}

[[maybe_unused]] inline void copySafeStringCstrIntoBuffered(u8* dstStrObj, u32 cstrGuestAddr,
                                                            u32 innerVtbl, u32 outerVtbl) {
    botw::GuestLocal<std::array<u8, 8>> tmpStr{};
    initSafeString(tmpStr.ptr()->data(), cstrGuestAddr);
    writePtr(dstStrObj + 0x00u, dstStrObj + 0x0cu);
    writeU32(dstStrObj + 0x04u, kBufferedSafeStringVtblAddr);
    callVoid(0x030b0fbcu, dstStrObj);
    writeU32(dstStrObj + 0x04u, innerVtbl);
    copySafeStringIntoBuffered(dstStrObj, tmpStr.ptr()->data());
    writeU32(dstStrObj + 0x04u, outerVtbl);
}

[[maybe_unused]] inline void initFixedStringSlot(u32 strObjAddr, u32 bufSize, u32 vtblAddr,
                                                 u32 dtorSlotAddr) {
    u8* const strObj = guestPtr(strObjAddr);
    initBufferedSafeString(strObj, bufSize, vtblAddr);
    callVoid(kGhsDestructorRegisterAddr, guestPtr(dtorSlotAddr));
}

[[maybe_unused]] inline void interpolateClipEdge(const u8* baseVert, const u8* verts, u32 otherIdx,
                                                 f32 clipY, u8* outVert) {
    const u8* const otherVert = verts + (otherIdx < 8u ? otherIdx * 12u : 0u);
    const f32 baseX = readF32(baseVert + 0x00u);
    const f32 baseY = readF32(baseVert + 0x04u);
    const f32 baseZ = readF32(baseVert + 0x08u);
    const f32 otherX = readF32(otherVert + 0x00u);
    const f32 otherY = readF32(otherVert + 0x04u);
    const f32 otherZ = readF32(otherVert + 0x08u);
    const f32 t = (baseY - clipY) / (baseY - otherY);
    writeF32(outVert + 0x00u, std::fmaf(otherX - baseX, t, baseX));
    writeF32(outVert + 0x04u, std::fmaf(otherY - baseY, t, baseY));
    writeF32(outVert + 0x08u, std::fmaf(otherZ - baseZ, t, baseZ));
}

[[maybe_unused]] inline u8* resolveActorLinkToHandle(u8* handleBuf, const u8* linkBase) {
    writeU32(handleBuf + 0x04u, 0u);
    writeU8(handleBuf + 0x08u, 0u);
    writeU8(handleBuf + 0x00u, 0u);
    if (readS32(linkBase + 0x04u) == -1) {
        callVoid(0x031f9dc0u, handleBuf, nullptr);
        return nullptr;
    }
    u8* const holder = callPtr(0x0378d87cu, readPtr(linkBase + 0x00u));
    u8* actor = callPtr(0x0378d8dcu, readPtr(linkBase + 0x00u), readU32(linkBase + 0x04u),
                        readU8(linkBase + 0x08u));
    u8* handleRes = nullptr;
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x102a22b0u);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            actor = nullptr;
        }
        handleRes = callPtr(0x031f9dc0u, handleBuf, actor);
    }
    if (holder != nullptr) {
        callVoid(0x030bb69cu, holder);
    }
    return handleRes;
}

[[maybe_unused]] inline void initListHead(u8* head) {
    writePtr(head + 0x04u, head);
    writeU32(head + 0x08u, 0u);
    writePtr(head + 0x00u, head);
}

[[maybe_unused]] inline void notifyThreadMgrIfFlagged(const u8* self) {
    u8* const mgr = readGuestPtr(0x1046d224u);
    if ((readU8(mgr + 0x64u) & 1u) != 0u) {
        callVoid(kOsGetThreadSpecificAddr, readU32(readGuestPtr(0x1046c920u) + 0x60u));
        u8* const curMgr = readGuestPtr(0x1046d224u);
        if (self != curMgr) {
            writeU8(curMgr + 0x65u, 100u);
        }
    }
}

} // namespace

namespace ksys {

void initStaticSoundResources_033c3abc() {
    writeGuestU32(0x1054f8c4u, 0u);
    writeGuestU32(0x1054f8d0u, 0x8004efu);
    writeGuestU32(0x1054f8c8u, readGuestU32(0x102bbddcu));
    writeGuestU32(0x1054f8ccu, readGuestU32(0x102bbdd8u));

    initFixedStringSlot(0x1054f910u, 0x100u, 0x102bba38u, 0x1046ecd4u);
    callVoid(kGhsArrayConstructAddr, guestPtr(0x1054fa1cu), 10u, 0x40cu, 0x033c410cu);
    callVoid(kGhsDestructorRegisterAddr, guestPtr(0x1046ece0u));
    callVoid(kGhsArrayConstructAddr, guestPtr(0x10552294u), 10u, 0x10u, 0x033c4868u);
    callVoid(kGhsArrayConstructAddr, guestPtr(0x10552334u), 5u, 0x10cu, 0x033c4998u);
    callVoid(kGhsDestructorRegisterAddr, guestPtr(0x1046ececu));

    initFixedStringSlot(0x10552870u, 0x100u, 0x102bba38u, 0x1046ecf8u);
    initFixedStringSlot(0x1055297cu, 0x100u, 0x102bba38u, 0x1046ed04u);
    initFixedStringSlot(0x1054f8d4u, 8u, 0x102bb900u, 0x1046ed10u);

    u8* const shortStr = guestPtr(0x1054f8e8u);
    writeU32(shortStr + 0x08u, 8u);
    copySafeStringCstrIntoBuffered(shortStr, 0x102bbde0u, 0x102bb8d0u, 0x102bb900u);
    callVoid(kGhsDestructorRegisterAddr, guestPtr(0x1046ed1cu));

    initFixedStringSlot(0x10552a88u, 0x100u, 0x102bba38u, 0x1046ed28u);
    initFixedStringSlot(0x10552b94u, 0x100u, 0x102bba38u, 0x1046ed34u);
    initFixedStringSlot(0x1054f8fcu, 8u, 0x102bb900u, 0x1046ed40u);
}

void clipFrustumQuad_038d6398(u8* ctx, u8* outBuf, const u8* verts, const u8* idxPtr, f32 clipY) {
    const u32 idx = readU32(idxPtr);
    const u32 quadBase = static_cast<u32>((static_cast<s32>(idx) >> 2) * 4);
    const u32 nextIdx = quadBase + ((idx + 1u) & 3u);
    const u32 prevIdx = quadBase + ((idx + 3u) & 3u);
    const u32 oppIdx = (idx + 4u) & 7u;

    botw::GuestLocal<std::array<u8, 48>> quadVerts{};
    u8* const vBase = quadVerts.ptr()->data();
    const u8* const srcBase = verts + (idx < 8u ? idx * 12u : 0u);
    writeU32(vBase + 0x00u, readU32(srcBase + 0x00u));
    writeU32(vBase + 0x04u, readU32(srcBase + 0x04u));
    writeU32(vBase + 0x08u, readU32(srcBase + 0x08u));

    interpolateClipEdge(vBase, verts, nextIdx, clipY, vBase + 0x0cu);
    interpolateClipEdge(vBase, verts, prevIdx, clipY, vBase + 0x18u);
    interpolateClipEdge(vBase, verts, oppIdx, clipY, vBase + 0x24u);

    callVoid(0x038d6170u, ctx, outBuf, vBase, vBase + 0x0cu, vBase + 0x18u, vBase + 0x24u);
}

void initActorMotionState_03193690(u8* self, const u8* cfg, u32 mode) {
    u8* const unit = callPtr(0x031a0308u, readGuestU32(0x1046d21cu));
    writePtr(self + 0x00u, unit);
    writeU16(self + 0x08u, 0u);
    writePtr(self + 0x6cu, readPtr(cfg + 0x0cu));
    u8* const owner = readPtr(cfg + 0x08u);
    writeU32(self + 0x70u, mode);
    writePtr(self + 0x74u, owner);
    writePtr(self + 0x68u, readPtr(cfg + 0x10u));

    if (owner == nullptr) {
        u8* const parent = readPtr(self + 0x6cu);
        if (parent != nullptr) {
            writePtr(self + 0x74u, readPtr(parent + 0x0cu));
            if (((readU8(parent + 0x04u) >> 6u) & 1u) == 0u ||
                (writeU16(self + 0x08u, readU16(self + 0x08u) | 0x400u),
                 readU32(self + 0x6cu) != 0u)) {
                notifyThreadMgrIfFlagged(self);
            } else {
                notifyThreadMgrIfFlagged(self);
            }
        } else {
            notifyThreadMgrIfFlagged(self);
        }
    } else {
        writeU16(self + 0x08u, readU16(self + 0x08u) | 0x40u);
        u8* const parent = readPtr(self + 0x6cu);
        if (parent != nullptr && (((readU8(parent + 0x04u) >> 6u) & 1u) == 0u ||
                                  (writeU16(self + 0x08u, readU16(self + 0x08u) | 0x400u),
                                   readU32(self + 0x6cu) != 0u))) {
            notifyThreadMgrIfFlagged(self);
        } else {
            notifyThreadMgrIfFlagged(self);
        }
    }

    u8* const curUnit = readPtr(self + 0x00u);
    const bool matchesDefault = readF32(curUnit + 0x1bcu) == readGuestF32(0x1028c17cu);
    writeU32(self + 0x1cu, readU32(curUnit + 0x1bcu));

    if (matchesDefault) {
        writeU16(self + 0x08u, readU16(self + 0x08u) | 0x200u);
    } else {
        writeU16(self + 0x08u, readU16(self + 0x08u) & 0xfdffu);
    }

    writeU32(self + 0x20u, readU32(curUnit + 0x1ccu));
    writeU32(self + 0x28u, readGuestU32(0x1028c168u));
    writeU32(self + 0x24u, readU32(curUnit + 0x1ecu));
    writeU32(self + 0x2cu, readU32(curUnit + 0x1fcu));
    writeU32(self + 0x30u, readU32(curUnit + 0x20cu));
    writeU32(self + 0x34u, readU32(curUnit + 0x21cu));
    writeU8(self + 0x0au, static_cast<u8>(readU32(curUnit + 0x22cu)));
    callVoid(0x03193640u, self);

    writeU32(self + 0x0cu, readGuestU32(0x10549df4u));
    writeU32(self + 0x10u, readGuestU32(0x10549df8u));
    writeU32(self + 0x14u, readGuestU32(0x10549dfcu));
    const s32 status = callS32(0x0341aac0u);
    const u16 flags = readU16(self + 0x08u);
    if (status == 1) {
        writeU16(self + 0x08u, flags | 0x80u);
    } else {
        writeU16(self + 0x08u, flags & 0xff7fu);
    }
}

u32 pollTimedEventQueue_03422224(u8* self, u8* dst) {
    (void)self;
    u32 result = 0xffffffffu;
    const u64 ticks = callU64(kOsGetTimeAddr);
    const u8* const sysInfo = callPtr(kOsGetSystemInfoAddr);
    const u32 timerClock = readU32(sysInfo) >> 2u;
    const u32 nowMs =
        static_cast<u32>(callU64(kGhsUdiv64Addr, ticks * 1000ull, static_cast<u64>(timerClock)));

    u8* const mgr = readGuestPtr(0x10553b80u);
    if (readS32(mgr + 0x1808u) == 0 && readS32(mgr + 0x1804u) != 0) {
        u32 slotOff = 0u;
        for (s32 rem = 0x1e; rem != 0; --rem) {
            const s16 state = readS16(mgr + slotOff + 0x14e6u);
            if (state == 1) {
                writeS16(mgr + slotOff + 0x14e6u, 2);
            } else if (state == 2) {
                writeS16(mgr + slotOff + 0x14e4u, 0);
                writeS16(mgr + slotOff + 0x14e6u, 0);
            }
            slotOff += 8u;
        }

        u8* queueEntry = mgr + readU32(mgr + 0x00u) * 16u + 0x14u;
        const u32 dueMs = readU32(queueEntry + 0x00u);
        const u32 elapsedMs = nowMs - readU32(mgr + 0x10u);
        if (dueMs <= elapsedMs) {
            if (dueMs != 0u) {
#if BOTW_GUEST_LAYOUT
                const f64 dueDouble = std::bit_cast<f64>(0x4330000000000000ull |
                                                         static_cast<u64>(dueMs ^ 0x80000000u)) -
                                      readGuestF64(0x102c3280u);
#else
                const f64 dueDouble = static_cast<f64>(static_cast<s32>(dueMs));
#endif
                const s32 scaledDue = ppcFctiwzF64(dueDouble * readGuestF64(0x102c3288u));
                const s32 delta = static_cast<s32>(elapsedMs) - scaledDue;
                writeU32(mgr + 0x17b0u, delta > 0x1e0 ? 1u : 0u);
                queueEntry = mgr + readU32(mgr + 0x00u) * 16u + 0x14u;
            }
            if (readS32(queueEntry + 0x0cu) == 1) {
                if (callS32(0x03424284u, dst, readPtr(queueEntry + 0x04u), 0u) != 0) {
                    writeS32(mgr + 0x1808u, 1);
                    return 0xffffffffu;
                }
                const u32 head = readU32(mgr + 0x00u);
                writeU32(mgr + head * 16u + 0x14u, 0x7fffffffu);
                writeU32(mgr + head * 16u + 0x20u, 0u);
                const u32 nextHead = head + 1u;
                writeU32(mgr + 0x00u, nextHead == 0x1eu ? 0u : nextHead);
                result = 0u;
            }
        }

        if (readS32(mgr + 0x1808u) == 0 && readS32(mgr + 0x14bcu) != 0 &&
            readU32(mgr + 0x00u) == readU32(mgr + 0x04u) &&
            readS32(mgr + readU32(mgr + 0x00u) * 16u + 0x20u) == 0) {
            writeS32(mgr + 0x1808u, 1);
        }
    }
    return result;
}

void initSceneBufferPool_031cae5c(u8* self, u32 val_1, u8* heap) {
    if (callS32(0x031cad88u, self, 0x23f000u, val_1) == 0) {
        return;
    }

    u8* blockBuf = nullptr;
    if (heap == nullptr) {
        callVoid(0x03887034u, readPtr(self + 0x17504u));
        callVoid(0x0388a298u, readPtr(self + 0x17504u));
        callVoid(0x0388a59cu, readPtr(self + 0x17504u));
        blockBuf = callPtr(0x0308e5a0u, 0x30c0u, readPtr(self + 0x17504u), 4u);
    } else {
        u8* const ptrBuf = callPtr(0x0308e5a0u, 4u, heap, 4u);
        u8* objA = nullptr;
        if (ptrBuf != nullptr) {
            objA = callPtr(0x0388baa8u, ptrBuf, heap);
        }
        writePtr(self + 0x174a8u, objA);

        u8* const bufB = callPtr(0x0308e5a0u, 0xf0u, heap, 4u);
        u8* objB = nullptr;
        if (bufB != nullptr) {
            objB = callPtr(0x031c18b0u, bufB);
        }
        writePtr(self + 0x174b0u, objB);

        callVoid(0x03887034u, readPtr(self + 0x17504u));
        callVoid(0x0388a298u, readPtr(self + 0x17504u));
        callVoid(0x0388a59cu, readPtr(self + 0x17504u));
        blockBuf = callPtr(0x0308e5a0u, 0x30c0u, readPtr(self + 0x17504u), 4u);
    }

    u8* mgrObj = nullptr;
    if (blockBuf != nullptr) {
        mgrObj = callPtr(0x038834a8u, blockBuf);
    }
    writePtr(self + 0x175bcu, mgrObj);

    u8* const itemPool = callPtr(0x0308e5a0u, 0x74800u, readPtr(self + 0x17504u), 4u);
    if (itemPool != nullptr) {
        callVoid(kGhsArrayConstructAddr, itemPool, 0x100u, 0x748u, 0x031ce0b4u);
        u8* cur = itemPool;
        for (u32 i = 0u; i < 0x100u; ++i) {
            callVoid(0x031b59ccu, cur);
            cur += 0x748u;
        }
        writePtr(self + 0x175c0u, itemPool);
    } else {
        writeU32(self + 0x175c0u, 0u);
    }

    u8* const stateBuf = callPtr(0x0308e5a0u, 0x7cu, readPtr(self + 0x17504u), 4u);
    u8* stateObj = nullptr;
    if (stateBuf != nullptr) {
        stateObj = callPtr(0x031e1034u, stateBuf, readPtr(self + 0x17504u));
    }
    writePtr(self + 0x175c4u, stateObj);

    u8* const smallPool = callPtr(0x0308e5a0u, 0x2580u, readPtr(self + 0x17504u), 4u);
    if (smallPool != nullptr) {
        callVoid(kGhsArrayConstructAddr, smallPool, 200u, 0x30u, 0x031ce358u);
    }
    writePtr(self + 0x175c8u, smallPool);

    u8* const tailBuf = callPtr(0x0308e5a0u, 0x180u, readPtr(self + 0x17504u), 4u);
    u8* tailObj = nullptr;
    if (tailBuf != nullptr) {
        tailObj = callPtr(0x031f5ef4u, tailBuf);
    }
    writePtr(self + 0x17644u, tailObj);
}

u32 loadResourceUnit_037f5fb4(u8* self, u8* heap) {
    if (callS32(0x037f58b8u) != 0) {
        return 1u;
    }

    const s32 prevRef = readS32(self + 0x208u);
    writeS32(self + 0x208u, prevRef + 1);
    if (prevRef < 1) {
        callVoid(0x037f5cd0u, self);
        u8* const resObj = readPtr(self + 0x20u);
        if (resObj == nullptr) {
            writeS32(self + 0x0cu, 0x0c);
            callVoid(0x03626ff0u, self + 0x20cu);
            callVoid(0x037fbff0u);
            return 0u;
        }

        if (readGuestU32(0x10485f08u) == 0u) {
            writeGuestU32(0x10485f08u, 1u);
            writeGuestU32(0x1048b0d8u, 0x10320160u);
        }

        if (vcallAt<s32>(resObj, 0x00u, 0x0cu, guestPtr(0x1048b0d8u)) != 0 &&
            vcallAt<s32>(resObj, 0x00u, 0x34u) != 0) {
            const u32 arg = readU32(self + 0x310u);
            if (readS32(self + 0x0cu) == 8) {
                writeS32(self + 0x0cu, 10);
                if (heap != nullptr) {
                    callVoid(0x037e5990u, resObj, heap);
                }
                if (callS32(0x037e59a8u, resObj, heap, arg) == 0) {
                    callVoid(0x037f5da0u, self);
                    callVoid(0x037f5f70u, self);
                    writeS32(self + 0x0cu, 0x0c);
                    callVoid(0x03626ff0u, self + 0x20cu);
                    callVoid(0x037fbff0u);
                    return 0u;
                }
            }

            writeS32(self + 0x0cu, 0x0d);
            const s32 loadRes = callS32(0x037f5bb4u, self, heap);
            callVoid(0x037f5da0u, self);
            if (loadRes == 0) {
                callVoid(0x037f5f70u, self);
                callVoid(0x03626ff0u, self + 0x20cu);
                callVoid(0x037fbff0u);
                return 0u;
            }
        }
        callVoid(0x03626ff0u, self + 0x20cu);
        return 1u;
    }

    callVoid(0x03626f68u, self + 0x20cu);
    const s32 state = readS32(self + 0x0cu);
    if (state != 0x0c && state != 0x0f) {
        return 1u;
    }
    callVoid(0x037fbff0u);
    return 0u;
}

void updateModelMaterialFlags_033eee0c(u8* self, const u8* modelSet, u32 mask) {
    (void)self;
    u32 count = readU16(readPtr(modelSet + 0x08u) + 0x24u);
    const u32 maskBit14 = (mask >> 14u) & 1u;
    if (count == 0u) {
        return;
    }

    u32 modelOff = 0u;
    do {
        u8* const model = readPtr(modelSet + 0x0cu) + modelOff;
        u8* const resModel = readPtr(model + 0x164u);
        const s32 nameRel = readS32(resModel + 0x38u);
        u8* const matName = nameRel != 0 ? resModel + 0x38u + nameRel : nullptr;
        u8* const resData = readPtr(model + 0x0cu);

        const u32 matIdx = callU32(0x03c071b4u, matName, readGuestU32(0x1046f394u));
        const u32 flagBit4 = (readU32(model + 0xc4u) >> 4u) & 1u;
        u32 valBits = 0u;
        if (((flagBit4 == 0u && maskBit14 == 0u) || ((mask >> 12u) & 1u) != 0u)) {
            valBits = 0x20u;
            if ((flagBit4 == 0u && maskBit14 == 0u) || ((mask >> 13u) & 1u) != 0u) {
                valBits |= 0x40u;
            }
        } else if (((mask >> 13u) & 1u) != 0u) {
            valBits |= 0x40u;
        }

        if (matIdx != 0xffffffffu) {
#if BOTW_GUEST_LAYOUT
            const f64 valDouble =
                std::bit_cast<f64>(0x4330000000000000ull | static_cast<u64>(valBits)) -
                readGuestF64(0x102be748u);
#else
            const f64 valDouble = static_cast<f64>(valBits);
#endif
            const f32 normVal = static_cast<f32>(valDouble) / readGuestF32(0x102be750u);

            const s32 matArrRel = readS32(resData + 0x34u);
            u8* const matArr = matArrRel != 0 ? resData + 0x34u + matArrRel : nullptr;
            const s32 paramArrRel = readS32(resData + 0x3cu);
            u8* const paramArr = paramArrRel != 0 ? resData + 0x3cu + paramArrRel : nullptr;
            const u32 paramOff = readU16(matArr + matIdx * 20u + 2u);
            writeF32(paramArr + paramOff, normVal);

            u8* const modelInfo = readPtr(model + 0x164u);
            const s32 infoMatRel = readS32(modelInfo + 0x34u);
            u8* const infoMatArr = infoMatRel != 0 ? modelInfo + 0x34u + infoMatRel : nullptr;
            u8* const entry = infoMatArr + matIdx * 20u;
            if (readS32(entry + 0x04u) >= 0) {
                const u32 wordIdx = static_cast<u32>(static_cast<s32>(matIdx) >> 5);
                writeU16(model + 0x168u, readU16(model + 0x168u) | 4u);
                u8* const dirtyBits = readPtr(model + 0x170u) + wordIdx * 4u;
                writeU32(dirtyBits, readU32(dirtyBits) | std::rotl(1u, matIdx & 0x1fu));
            }

            const u32 linkedIdx = readU16(entry + 0x0cu);
            u8* const curModelInfo = readPtr(model + 0x164u);
            const s32 curMatRel = readS32(curModelInfo + 0x34u);
            u8* const curMatArr = curMatRel != 0 ? curModelInfo + 0x34u + curMatRel : nullptr;
            if (readS32(curMatArr + linkedIdx * 20u + 0x04u) >= 0) {
                const u32 wordIdx = static_cast<u32>(static_cast<s32>(linkedIdx) >> 5);
                writeU16(model + 0x168u, readU16(model + 0x168u) | 4u);
                u8* const dirtyBits = readPtr(model + 0x170u) + wordIdx * 4u;
                writeU32(dirtyBits, readU32(dirtyBits) | std::rotl(1u, linkedIdx & 0x1fu));
            }

            writeF32(readPtr(model + 0x18cu) + readU16(entry + 0x02u), normVal);
            callVoid(0x03bf7454u, model + 0x164u, 0u);
        }

        --count;
        modelOff += 0x1e8u;
    } while (count != 0u);
}

void syncShaderResourceState_0399ae28(u8* self, u32 unused, const u8* stateWrap) {
    (void)unused;
    u8* const state = readPtr(stateWrap + 0x04u);
    writePtr(self + 0x110u, state);
    callVoid(0x03973780u, state, readPtr(self + 0x14u), readU32(stateWrap + 0x00u),
             readU8(self + 0x1bu), ((readU16(self + 0x26u) >> 5u) & 1u) != 0u ? 1u : 0u);

    if (readU32(state + 0x08u) != readU32(self + 0xb4u)) {
        writeU32(self + 0xb4u, readU32(state + 0x08u));
        writeU32(self + 0xc4u, readU32(state + 0xa0u));
        writeU32(self + 0xccu, readU32(state + 0xa8u));

        const u8* const uboSlots = state + 0x98u;
        const u8* const samplerPtr = state + 0xbcu;
        if (readU32(self + 0xbcu) != readU32(uboSlots)) {
            writeU32(self + 0xbcu, readU32(uboSlots));
            u8* const ctxObj = readPtr(self + 0x1cu);
            u8* const ctxA = readPtr(ctxObj + 0x04u);
            u8* const ctxB = readPtr(ctxObj + 0x08u);
            if (readS32(uboSlots) != -1) {
                if (readS8(state + 0x99u) != -1) {
                    callVoid(kGx2SetPixelUniformBlockAddr, static_cast<s32>(readS8(state + 0x99u)),
                             ctxB, ctxA);
                }
                if (readS8(uboSlots) != -1) {
                    callVoid(kGx2SetVertexUniformBlockAddr, static_cast<s32>(readS8(uboSlots)),
                             ctxB, ctxA);
                }
                if (readS8(state + 0x9au) != -1) {
                    callVoid(kGx2SetGeometryUniformBlockAddr,
                             static_cast<s32>(readS8(state + 0x9au)), ctxB, ctxA);
                }
            }
        }

        if (readU32(self + 0xe0u) != readU32(samplerPtr)) {
            writeU32(self + 0xe0u, readU32(samplerPtr));
            callVoid(0x03a0b25cu, readPtr(readPtr(self + 0x10u) + 0x1a8u), readPtr(self + 0x14u),
                     samplerPtr);
        }

        if (readU32(self + 0xd0u) != readU32(state + 0xacu)) {
            const u32 paramVal = readU32(state + 0xacu);
            writeU8(self + 0x24u, 0xffu);
            writeU32(self + 0xd0u, paramVal);
        }
    }

    if (readU32(state + 0x0cu) != readU32(self + 0x30u)) {
        writeU32(self + 0x30u, readU32(state + 0x0cu));
        const u32 dirtyMask = readU32(state + 0x10u);
        if ((dirtyMask & readGuestU32(0x10595eb4u)) != 0u) {
            for (u32 i = 0u; i < 0x1du; ++i) {
                if ((dirtyMask & (1u << i)) != 0u) {
                    callVoid(0x03a833ecu, readPtr(self + 0x34u + i * 4u), readPtr(self + 0x14u),
                             state + 0x14u + i * 4u, 0u, 1u);
                }
            }
        }
    }
}

void refreshLinkedActors_03293810(u8* self) {
    u8* const linksBase = self + 0x08u;
    for (u32 idx = 0u; idx < 3u; ++idx) {
        u8* const slot = idx < 6u ? (linksBase + idx * 12u) : linksBase;
        if (callS32(0x0378da88u, slot) != 0) {
            botw::GuestLocal<std::array<u8, 24>> locals{};
            u8* const handleBuf = locals.ptr()->data();
            resolveActorLinkToHandle(handleBuf, slot);
            if (readGuestU32(0x1047c350u) != 0u) {
                const s32 mode = callS32(0x037d5468u);
                u8* const flagPtr = handleBuf + (mode != 0 ? 0x0cu : 0x10u);
                writeU32(flagPtr, 0x4000001u);
                u8* const refPtr = callPtr(0x030e0414u, handleBuf);
                callVoid(mode != 0 ? 0x037d6b44u : 0x037d6ab8u, self + 0x84u, refPtr, flagPtr, 0u,
                         1u);
            }
            callVoid(0x031f9d70u, handleBuf, 2u);
        }
    }
}

void initStaticTaskArg_0322e354() {
    writeGuestU64(0x1054c6f8u, callU64(kOsGetSystemTimeAddr));
    writeGuestU32(0x1054c700u, 0u);
    writeGuestU32(0x1054c704u, 0u);
    writeGuestU32(0x1054c708u, 0u);
    writeGuestU32(0x1054c70cu, readGuestU32(0x10298278u));
    writeGuestU32(0x1054c710u, readGuestU32(0x1029827cu));
    writeGuestU32(0x1054c714u, 0x8004efu);
    writeGuestU32(0x1054c718u, 0u);
    writeGuestU32(0x1054c71cu, 0x5au);
    writeGuestU32(0x1054c720u, 0x20u);

    u8* const strObj = guestPtr(0x1054c724u);
    writeU32(strObj + 0x08u, 0x80u);
    copySafeStringCstrIntoBuffered(strObj, 0x102977b9u, 0x10297a30u, 0x10297a60u);
    writeGuestU32(0x1054c7b0u, 0u);
    callVoid(kGhsArrayConstructAddr, guestPtr(0x1054c7b4u), 1u, 8u, 0x0322e520u);
    callVoid(kGhsDestructorRegisterAddr, guestPtr(0x1046d5b8u));
}

s32 evaluateLinkedActorFlags_03290c48(u8* self) {
    s32 total = 0;
    u8* const linksBase = self + 0x08u;
    for (u32 idx = 0u; idx < 3u; ++idx) {
        u8* const slot = idx < 6u ? (linksBase + idx * 12u) : linksBase;
        if (callS32(0x0378da88u, slot) != 0) {
            botw::GuestLocal<std::array<u8, 12>> handleBuf{};
            resolveActorLinkToHandle(handleBuf.ptr()->data(), slot);
            total += callS32(0x0328c7f4u, handleBuf.ptr()->data(), guestPtr(0x1054cc40u));
            callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
        }
    }

    u8* const statePtr = callPtr(0x03290c40u, self);
    if (((readU32(statePtr) >> 2u) & 1u) != 0u && total == 0) {
        total = 1;
    }
    return total;
}

void unregisterTaskItem_03994ac4(u8* self, u8* item) {
    u8* const listener = readPtr(self + 0x40u);
    if (listener != nullptr) {
        vcallAt<void>(listener, 0x00u, 0x3cu, item);
    }

    u8* const mutex = self + 0x104u;
    callVoid(0x030bb668u, mutex);

    if (readU32(item + 0xc8u) != 0u || readU32(item + 0xc4u) != 0u) {
        callVoid(0x0308e808u, item + readS32(self + 0x14cu));
        writeS32(self + 0x148u, readS32(self + 0x148u) - 1);
    }

    if (readU32(item + 0xd0u) != 0u || readU32(item + 0xccu) != 0u) {
        if (callS32(0x0308e978u, self + 0x150u, item + readS32(self + 0x15cu)) != -1) {
            callVoid(0x0308e808u, item + readS32(self + 0x15cu));
            writeS32(self + 0x158u, readS32(self + 0x158u) - 1);
        } else if (callS32(0x0308e978u, self + 0x160u, item + readS32(self + 0x16cu)) != -1) {
            callVoid(0x0308e808u, item + readS32(self + 0x16cu));
            writeS32(self + 0x168u, readS32(self + 0x168u) - 1);
        }
    }

    u8* const ptrArray = readPtr(self + 0x180u);
    const u32 count = readU32(self + 0x178u);
    for (u32 i = 0u; i < count; ++i) {
        u8* const subObj = readPtr(ptrArray + i * 4u);
        if (callS32(0x03994abcu, subObj, item) != 0) {
            if (subObj != nullptr) {
                vcallAt<void>(subObj, 0x00u, 0x14u, 3u);
            }
            callVoid(0x0308eb18u, self + 0x178u, i, 1u);
            callVoid(0x030bb69cu, mutex);
            return;
        }
    }
    callVoid(0x030bb69cu, mutex);
}

u32 hasAnyActiveActorA_0329222c(const u8* self) {
    const u8* const linksBase = self + 0x08u;
    for (u32 idx = 0u; idx < 3u; ++idx) {
        const u8* const slot = idx < 6u ? (linksBase + idx * 12u) : linksBase;
        if (callS32(0x0378da88u, slot) != 0) {
            botw::GuestLocal<std::array<u8, 12>> handleBuf{};
            resolveActorLinkToHandle(handleBuf.ptr()->data(), slot);
            if (callS32(0x0328bf40u, handleBuf.ptr()->data()) != 0) {
                callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
                return 1u;
            }
            callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
        }
    }
    return 0u;
}

u32 hasAnyActiveActorB_0329255c(const u8* self) {
    const u8* const linksBase = self + 0x08u;
    for (u32 idx = 0u; idx < 3u; ++idx) {
        const u8* const slot = idx < 6u ? (linksBase + idx * 12u) : linksBase;
        if (callS32(0x0378da88u, slot) != 0) {
            botw::GuestLocal<std::array<u8, 12>> handleBuf{};
            resolveActorLinkToHandle(handleBuf.ptr()->data(), slot);
            if (callS32(0x0328c178u, handleBuf.ptr()->data()) != 0) {
                callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
                return 1u;
            }
            callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
        }
    }
    return 0u;
}

void setSlotStateFlag_038e418c(const u8* slotRef, u32 state) {
    const u32 slotId = readU32(slotRef + 0x00u);
    u8* const rawOwner = readPtr(slotRef + 0x08u);
    const u32 ownerGuest = readU32(slotRef + 0x08u) & 0xfffffffcu;
    u8* const owner = guestPtr(ownerGuest);

    if (readU32(owner + 0x2f30u) <= slotId && slotId < readU32(owner + 0x2f34u) + 0x20u) {
        u8* const tlsSlot = callPtr(0x038e36e8u, slotId);
        if (tlsSlot == nullptr || readU32(tlsSlot + 0x00u) != 0xad000d1eu) {
            callVoid(0x038e0780u, rawOwner, rawOwner + 0x2ff4u);
            callVoid(0x038e0b44u, readPtr(slotRef + 0x08u), readPtr(slotRef + 0x08u) + 0x2ff4u, 1u);
        }
        callVoid(kOsMemoryBarrierAddr);
        const u32 entryIdx = readU8(tlsSlot + 0x1cu);
        if (entryIdx != 0u) {
            u8* entry = nullptr;
            if (entryIdx - 1u < readU32(owner + 0x2f0cu)) {
                entry = readPtr(owner + 0x2f10u) + (entryIdx - 1u) * 100u;
            }
            callVoid(0x030bb668u, entry + 0x28u);
            callVoid(kOsMemoryBarrierAddr);
            if (entryIdx == readU8(tlsSlot + 0x1cu)) {
                writeU8(entry + 0x0du, static_cast<u8>(state));
            }
            callVoid(0x030bb69cu, entry + 0x28u);
        }
        writeU32(tlsSlot + 0x18u, ((state & 1u) << 15u) | (readU32(tlsSlot + 0x18u) & 0xffff7fffu));
        return;
    }

    const u32 entryCount = readU32(owner + 0x2f14u);
    if (entryCount == 0u) {
        return;
    }

    for (u32 i = 0u; i < entryCount; ++i) {
        u8* entry = nullptr;
        if (i < readU32(owner + 0x2f0cu)) {
            entry = readPtr(owner + 0x2f10u) + i * 100u;
        }
        if (readU8(entry + 0x0cu) != 0u && readU32(entry + 0x20u) == slotId) {
            callVoid(0x030bb668u, entry + 0x28u);
            callVoid(kOsMemoryBarrierAddr);
            writeU8(entry + 0x0du, static_cast<u8>(state));
            callVoid(0x030bb69cu, entry + 0x28u);
            return;
        }
    }
}

void initStaticActorMgrArg_031a69dc() {
    writeGuestU64(0x1054bab0u, callU64(kOsGetSystemTimeAddr));
    writeGuestU32(0x1054bab8u, 0u);
    writeGuestU32(0x1054babcu, 0u);
    writeGuestU32(0x1054bac0u, 0u);
    writeGuestU32(0x1054bac4u, readGuestU32(0x1028d458u));
    writeGuestU32(0x1054bac8u, readGuestU32(0x1028d45cu));
    writeGuestU32(0x1054baccu, 0x8004efu);

    u8* const strObj = guestPtr(0x1054bad0u);
    writeU32(strObj + 0x08u, 0x100u);
    copySafeStringCstrIntoBuffered(strObj, 0x1028d460u, 0x1028d248u, 0x1028d278u);
    callVoid(kGhsDestructorRegisterAddr, guestPtr(0x1046d22cu));
}

u32 initChannelSlotTable_03280028(u8* self, u8* heap) {
    if (heap == nullptr) {
        heap = callPtr(0x030aa1acu, readGuestU32(0x1046c8b0u));
    }
    u8* slots = vcallAt<u8*>(heap, 0x0cu, 0x34u, 0x38u, 4u);
    if (slots != nullptr) {
        for (u32 i = 0u; i < 7u; ++i) {
            u8* const slot = slots + i * 8u;
            writeU8(slot + 0x04u, 0u);
            writeU32(slot + 0x00u, 0x38u);
        }
        writePtr(self + 0x30u, slots);
        writeU32(self + 0x2cu, 7u);
    } else {
        slots = readPtr(self + 0x30u);
    }

    if (slots == nullptr) {
        return 0u;
    }

    static constexpr std::array<u32, 7> kSlotIds = {0x20u, 0x21u, 0x23u, 0x25u,
                                                    0x24u, 0x29u, 0x27u};
    static constexpr std::array<u32, 7> kSlotOffsets = {0u, 1u, 2u, 4u, 3u, 5u, 6u};
    writeU32(slots, kSlotIds[0]);
    for (u32 i = 1u; i < 7u; ++i) {
        u8* dst = readPtr(self + 0x30u);
        if (kSlotOffsets[i] < readU32(self + 0x2cu)) {
            dst += kSlotOffsets[i] * 8u;
        }
        writeU32(dst, kSlotIds[i]);
    }
    return 1u;
}

void formatCoordLabel_034dcd98(u8* dst, const u8* coordVec2) {
    botw::GuestLocal<std::array<u8, 128>> locals{};
    u8* const base = locals.ptr()->data();
    u8* const keyBuf = base + 0x00u;
    u8* const pairBuf = base + 0x08u;
    u8* const fmtBuf = base + 0x18u;
    u8* const labelObj = base + 0x54u;

    const s32 coordX = ppcFctiwzF32(readF32(coordVec2 + 0x00u));
    const s32 coordY = ppcFctiwzF32(readF32(coordVec2 + 0x04u));
    writeS32(pairBuf + 0x00u, coordX);
    writeS32(pairBuf + 0x04u, coordY);

    const u32 keyA = callU32(0x034dc91cu, pairBuf);
    callVoid(0x034dc968u, labelObj, keyA);
    const u32 keyB = callU32(0x034dc91cu, pairBuf);

    writeU32(fmtBuf + 0x08u, 0x30u);
    copySafeStringCstrIntoBuffered(fmtBuf, 0x102ce078u, 0x102cddb8u, 0x102cdde8u);
    callVoid(0x034db844u, dst, fmtBuf, keyB);
    (void)keyBuf;
}

void scanConfigSlotLimits_035f812c(u8* self) {
    botw::GuestLocal<std::array<u8, 128>> locals{};
    u8* const base = locals.ptr()->data();
    u8* const keyResult = base + 0x00u;
    u8* const tmpResult = base + 0x08u;
    u8* const fmtStr = base + 0x10u;
    u8* const rootKey = base + 0x5cu;

    initSafeString(rootKey, 0x102f69dcu);
    u8* const cfgNode = callPtr(0x03a37d9cu, readGuestU32(0x1047e628u), rootKey);
    writeU16(self + 0x4cu, 0u);
    writeU16(self + 0x4eu, 0u);

    initBufferedSafeString(fmtStr, 0x40u, 0x102f67f0u);
    for (s32 i = 0; i < 10; ++i) {
        callVoid(0x030b0e10u, fmtStr, guestPtr(0x102f69c0u), i);
        vcallAt<void>(fmtStr, 0x04u, 0x1cu);
        callVoid(0x03a38ad0u, cfgNode, keyResult, readPtr(fmtStr + 0x00u));
        if (readS32(keyResult + 0x00u) != 0) {
            const s32 val = readS32(keyResult + 0x04u);
            if (static_cast<s32>(readU16(self + 0x4cu)) < val) {
                writeU16(self + 0x4cu, static_cast<u16>(val));
            }
        }

        callVoid(0x030b0e10u, fmtStr, guestPtr(0x102f69ccu), i);
        vcallAt<void>(fmtStr, 0x04u, 0x1cu);
        callVoid(0x03a38ad0u, cfgNode, tmpResult, readPtr(fmtStr + 0x00u));
        callVoid(0x03a38d9cu, keyResult, tmpResult);
        if (readS32(keyResult + 0x00u) != 0) {
            const s32 val = readS32(keyResult + 0x04u);
            if (static_cast<s32>(readU16(self + 0x4eu)) < val) {
                writeU16(self + 0x4eu, static_cast<u16>(val));
            }
        }
    }
}

u8* constructShortNameHolder_0367b864(u8* self, u8* srcStr) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x2cu)) == nullptr) {
        return nullptr;
    }

    writePtr(self + 0x00u, self + 0x0cu);
    writeU32(self + 0x04u, kSafeStringVtblAddr);
    writeU32(self + 0x08u, 0x20u);
    writeU32(self + 0x04u, kBufferedSafeStringVtblAddr);
    callVoid(0x030b0fbcu, self);
    writeU32(self + 0x04u, 0x10302b50u);
    copySafeStringIntoBuffered(self, srcStr);
    writeU32(self + 0x04u, 0x10302b80u);
    return self;
}

u8* constructLongNameHolder_0386f910(u8* self, u8* srcStr) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x4cu)) == nullptr) {
        return nullptr;
    }

    writePtr(self + 0x00u, self + 0x0cu);
    writeU32(self + 0x04u, kSafeStringVtblAddr);
    writeU32(self + 0x08u, 0x40u);
    writeU32(self + 0x04u, kBufferedSafeStringVtblAddr);
    callVoid(0x030b0fbcu, self);
    writeU32(self + 0x04u, 0x10329dd4u);
    copySafeStringIntoBuffered(self, srcStr);
    writeU32(self + 0x04u, 0x10329e04u);
    return self;
}

} // namespace ksys

BOTW_EXPORT(0x033c3abc, &ksys::initStaticSoundResources_033c3abc);
BOTW_EXPORT(0x038d6398, &ksys::clipFrustumQuad_038d6398);
BOTW_EXPORT(0x03193690, &ksys::initActorMotionState_03193690);
BOTW_EXPORT(0x03422224, &ksys::pollTimedEventQueue_03422224);
BOTW_EXPORT(0x031cae5c, &ksys::initSceneBufferPool_031cae5c);
BOTW_EXPORT(0x037f5fb4, &ksys::loadResourceUnit_037f5fb4);
BOTW_EXPORT(0x033eee0c, &ksys::updateModelMaterialFlags_033eee0c);
BOTW_EXPORT(0x0399ae28, &ksys::syncShaderResourceState_0399ae28);
BOTW_EXPORT(0x03293810, &ksys::refreshLinkedActors_03293810);
BOTW_EXPORT(0x0322e354, &ksys::initStaticTaskArg_0322e354);
BOTW_EXPORT(0x03290c48, &ksys::evaluateLinkedActorFlags_03290c48);
BOTW_EXPORT(0x03994ac4, &ksys::unregisterTaskItem_03994ac4);
BOTW_EXPORT(0x0329222c, &ksys::hasAnyActiveActorA_0329222c);
BOTW_EXPORT(0x0329255c, &ksys::hasAnyActiveActorB_0329255c);
BOTW_EXPORT(0x038e418c, &ksys::setSlotStateFlag_038e418c);
BOTW_EXPORT(0x031a69dc, &ksys::initStaticActorMgrArg_031a69dc);
BOTW_EXPORT(0x03280028, &ksys::initChannelSlotTable_03280028);
BOTW_EXPORT(0x034dcd98, &ksys::formatCoordLabel_034dcd98);
BOTW_EXPORT(0x035f812c, &ksys::scanConfigSlotLimits_035f812c);
BOTW_EXPORT(0x0367b864, &ksys::constructShortNameHolder_0367b864);
BOTW_EXPORT(0x0386f910, &ksys::constructLongNameHolder_0386f910);
