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

struct [[maybe_unused]] GuestVaList {
    u8 gpr;
    u8 fpr;
    std::array<u8, 2> pad;
    botw::be<u32> overflowArgArea;
    botw::be<u32> regSaveArea;
};

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

[[maybe_unused]] constexpr u32 kGx2DrawIndexedEx2Addr = 0x040045f0u;
[[maybe_unused]] constexpr u32 kGx2SetGeometryUniformBlockAddr = 0x04004818u;
[[maybe_unused]] constexpr u32 kGx2SetPixelUniformBlockAddr = 0x04004848u;
[[maybe_unused]] constexpr u32 kGx2SetVertexUniformBlockAddr = 0x04004918u;
[[maybe_unused]] constexpr u32 kOsGetTimeAddr = 0x040050a8u;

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

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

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

template <typename... Args> [[maybe_unused]] inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ull;
#endif
}

template <typename... Args> [[maybe_unused]] inline f64 callF64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0;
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

[[maybe_unused]] inline u32 ppcShiftLeft(u32 val, u32 shift) {
    return (shift & 0x20u) == 0u ? (val << (shift & 0x1fu)) : 0u;
}

[[maybe_unused]] inline f32 ppcFsel(f32 cond, f32 nonNegVal, f32 negVal) {
    return (cond >= 0.0f) ? nonNegVal : negVal;
}

[[maybe_unused]] inline f32 rsqrtFast(f32 x, u32 threeAddr, u32 halfAddr) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 halfEst = est * readGuestF32(halfAddr);
    const f32 sq = est * est;
    const f32 nr = std::fmaf(-sq, x, readGuestF32(threeAddr));
    return nr * halfEst;
}

[[maybe_unused]] inline void initFixedSafeString(u8* buf, u32 capacity, u32 vtblAddr) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, kBufferedSafeStringVtblAddr);
    writeU32(buf + 0x08u, capacity);
    callVoid(0x030b0fbcu, buf);
    const u8 nul = readGuestU8(kNullCharAddr);
    writeU8(readPtr(buf + 0x00u), nul);
    writeU32(buf + 0x04u, vtblAddr);
}

[[maybe_unused]] inline u8* resolveRelOffset(u8* fieldPtr) {
    const s32 rel = readS32(fieldPtr);
    return (rel != 0) ? (fieldPtr + rel) : nullptr;
}

[[maybe_unused]] inline void copyVec3Words(u8* dst, u32 baseAddr) {
    writeU32(dst + 0x00u, readGuestU32(baseAddr + 0x00u));
    writeU32(dst + 0x04u, readGuestU32(baseAddr + 0x04u));
    writeU32(dst + 0x08u, readGuestU32(baseAddr + 0x08u));
}

template <u32 BufSize, u32 Vtbl1, u32 Vtbl2>
[[maybe_unused]] inline u8* constructFormatFixedStr(u8* self, const u8* fmt) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, BufSize + 0x0cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initFixedSafeString(self, BufSize, Vtbl1);
    writeU32(self + 0x04u, Vtbl2);

    botw::GuestLocal<GuestVaList> vaList{};
    vaList->gpr = 2u;
    vaList->fpr = 0u;
    callVoid(0x030b0df8u, self, fmt, vaList.ptr());
    return self;
}

} // namespace

namespace ksys {

void flushDrawPassState0397737c(u8* self, u8* drawCtx, s32 layerIdx) {
    if ((readU8(self) & 1u) != 1u) {
        return;
    }

    const s8 slotByte = static_cast<s8>(readU8(self + 0x16b8u));
    callVoid(0x03976bacu, self, drawCtx, layerIdx);

    u8* mgr = readGuestPtr(0x1047e550u);
    u8* target = nullptr;
    if (readU32(mgr + 0x30u) > 2u) {
        target = readPtr(mgr + 0x34u) + 0x158u;
    }

    botw::GuestLocal<std::array<u8, 0x9cu>> ctxBuf{};
    u8* ctxPtr = ctxBuf.ptr()->data();
    callVoid(0x030c0928u, ctxPtr);

    const u32 mask = ppcShiftLeft(0xffu, static_cast<u32>(slotByte) << 2u);
    writeU32(ctxPtr + 0x6cu, mask);
    writeU32(ctxPtr + 0x04u, (readU32(ctxPtr + 0x04u) & 0xffffff8bu) | 0x22u);
    const u32 maskBits = (mask != 0u) ? 0u : 0x10u;
    writeU32(ctxPtr + 0x18u, maskBits | (readU32(ctxPtr + 0x18u) & 0xffff008fu));

    callVoid(0x030c0a80u, ctxPtr, drawCtx);
    callVoid(0x03a7ad10u, target, drawCtx, 1u);

    u8* bindings = readPtr(target + 0x3cu);
    const u32 uniformSize = readU32(self + 0x19a8u);
    const u32 uniformBuf = readU32(self + 0x19acu);
    if (readS32(bindings) != -1) {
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

    callVoid(0x03a84740u, readGuestPtr(0x1047ec50u) + 0x5b0u, drawCtx);

    u8* drawMgr = readGuestPtr(0x1047ebc0u);
    if (readU32(drawMgr + 0x3c8u) != 0u) {
        callVoid(kGx2DrawIndexedEx2Addr, readU32(drawMgr + 0x3b8u), readU32(drawMgr + 0x3c8u),
                 readU32(drawMgr + 0x3b4u), readU32(drawMgr + 0x3bcu) + readU32(drawMgr + 0x3c0u),
                 0u, 1u, 0u);
    }

    u8* slotObj = readPtr(self + static_cast<ptrdiff_t>(slotByte) * 4 +
                          static_cast<ptrdiff_t>(layerIdx) * 0x92c + 0x7a8);
    callVoid(0x03a775ecu, slotObj, drawCtx);
    writeU8(self, readU8(self) & 0xfeu);
}

void releaseEffectHandle037ec3c8(u8* mgr, u8* outHandlePtr, u8* targetNode) {
    if (outHandlePtr == nullptr || readPtr(outHandlePtr) == nullptr ||
        callS32(0x037f599cu, readPtr(outHandlePtr)) == 0) {
        callVoid(0x037fbff0u);
        return;
    }

    if (callS32(0x037f56e0u, readPtr(outHandlePtr)) < 1 &&
        callS32(0x037f57acu, readPtr(outHandlePtr)) == 0 &&
        callS32(0x037f61f8u, readPtr(outHandlePtr)) == 0) {
        callVoid(0x037f61e8u, readPtr(outHandlePtr));

        botw::GuestLocal<std::array<u8, 0xc0u>> reqBuf{};
        u8* req = reqBuf.ptr()->data();
        writeU8(req + 0x00u, 0u);
        writeU8(req + 0x01u, 1u);
        writeU8(req + 0x02u, 0u);
        writeU32(req + 0x04u, 0u);
        writeU32(req + 0x08u, 0u);
        writeU32(req + 0x0cu, 0u);
        writeU32(req + 0x10u, 0u);
        writeU32(req + 0x14u, 0u);
        writeU32(req + 0x18u, 0u);

        u8* strWrap = req + 0x1cu;
        writeU32(strWrap + 0x00u, kNullCharAddr);
        writeU32(strWrap + 0x04u, kSafeStringVtblAddr);
        writeU32(strWrap + 0x08u, 0x1031f7ccu);
        writeU8(strWrap + 0x0cu, 0u);
        writeU32(strWrap + 0x10u, 0u);
        writeU32(strWrap + 0x14u, 0u);

        initFixedSafeString(req + 0x34u, 0x80u, 0x1031f704u);

        botw::GuestLocal<std::array<u8, 0x50u>> guardBuf{};
        callVoid(0x037e5bfcu, guardBuf.ptr()->data());

        writePtr(req + 0x10u, readPtr(outHandlePtr));
        writeU8(req + 0x00u, 1u);
        writeU32(req + 0x04u, readU32(mgr + 0xe4u));
        writePtr(req + 0x0cu, mgr + 0x20cu);
        writePtr(req + 0x18u, mgr + 0x214u);
        writeU8(req + 0x02u, 4u);
        writeU8(req + 0x01u, 0u);

        botw::GuestLocal<GuestSafeString> rhsStr{};
        rhsStr->cstr = 0x1031fbb4u;
        rhsStr->vtbl = kSafeStringVtblAddr;
        callVoid(0x030b0cb8u, strWrap, rhsStr.ptr());

        if (targetNode == nullptr) {
            targetNode = readPtr(outHandlePtr) + 0x174u;
        }
        callVoid(0x037d8690u, targetNode, req);
        callVoid(0x037e5be8u, guardBuf.ptr()->data(), 0u);
        writePtr(outHandlePtr, nullptr);
    }
}

void resolveArchiveIndices036eb84c(u8* self) {
    u8* header = readPtr(self);
    writeU32(self + 0x494u,
             callU32(0x03c071b4u, resolveRelOffset(header + 0x18u), guestPtr(0x10308a0cu)));

    header = readPtr(self);
    writeU32(self + 0x498u,
             callU32(0x03c071b4u, resolveRelOffset(header + 0x18u), guestPtr(0x10308a14u)));

    writeU32(self + 0x5e4u, 0x0bu);
    writeU32(self + 0x5ecu, 0x0cu);
    writeU32(self + 0x5f0u, 0x0du);
    writeU32(self + 0x5f4u, 5u);
    writeU32(self + 0x5f8u, 3u);
    writeU32(self + 0x5e8u, 4u);

    header = readPtr(self);
    u8* secBase = resolveRelOffset(header + 0x18u);
    const u32 secOff = readU32(self + 0x494u) * 0x10u;
    u8* secEntry = (secBase != nullptr) ? (secBase + secOff) : guestPtr(secOff);
    u8* subBlock = resolveRelOffset(secEntry + 0x24u);
    u8* subTablePtr = (subBlock != nullptr) ? (subBlock + 0x30u) : guestPtr(0x30u);

    writeU32(self + 0x5d8u,
             callU32(0x03c071b4u, resolveRelOffset(subTablePtr), guestPtr(0x10308a2cu)));
    writeU32(self + 0x5dcu,
             callU32(0x03c071b4u, resolveRelOffset(subTablePtr), guestPtr(0x10308a38u)));
    writeU32(self + 0x5e0u,
             callU32(0x03c071b4u, resolveRelOffset(subTablePtr), guestPtr(0x10308a20u)));
}

f32 lookupClampedTableFloat0317a3b4(u32 idx, const u8* keyPtr) {
    const s32 key = readS32(keyPtr);
    if (key < 0 || key > 8) {
        return readGuestF32(0x1028b33cu);
    }

    const u32 tableEntryAddr = 0x1046ceb4u + (static_cast<u32>(key) * 4u + idx) * 4u;
    u8* gMgr = readGuestPtr(0x1047be88u);
    if (gMgr != nullptr) {
        u8* sub = nullptr;
        if (readU32(gMgr + 0x45cu) > 6u) {
            sub = readPtr(readPtr(gMgr + 0x464u) + 0x18u);
        }
        if (sub != nullptr) {
            if (callS32(0x0364be58u, sub) != 0) {
                const f32 lim = readGuestF32(0x1046ce68u + idx * 4u);
                const f32 val = readGuestF32(tableEntryAddr);
                return ppcFsel(lim - val, val, lim);
            }
            if (callS32(0x0364be60u, sub) != 0) {
                const f32 lim = readGuestF32(0x1046ce78u + idx * 4u);
                const f32 val = readGuestF32(tableEntryAddr);
                return ppcFsel(lim - val, val, lim);
            }
        }
    }

    return readGuestF32(tableEntryAddr);
}

void syncAndClearFlaggedSlots03598228(u8* self, u32 unused, u32 deferToFlag) {
    (void)unused;
    if (readU8(self + 0x21u) == 0u) {
        u8 flags = readU8(self + 0x20u);
        u8* sub = readPtr(readGuestPtr(0x1047c390u) + 0x18u);
        if (deferToFlag == 0u) {
            if ((flags & 1u) != 0u) {
                botw::GuestLocal<botw::be<u32>> zeroBuf(0u);
                callVoid(0x03513210u, sub, zeroBuf.ptr());
                flags = readU8(self + 0x20u);
            }
            if (((flags >> 1u) & 1u) != 0u) {
                botw::GuestLocal<botw::be<u32>> zeroBuf(0u);
                callVoid(0x035132ccu, sub, zeroBuf.ptr());
                flags = readU8(self + 0x20u);
            }
        } else {
            if ((flags & 1u) != 0u) {
                writeU8(sub + 0x50u, readU8(sub + 0x50u) | 2u);
                flags = readU8(self + 0x20u);
            }
            if (((flags >> 1u) & 1u) != 0u) {
                writeU8(sub + 0x50u, readU8(sub + 0x50u) | 4u);
                flags = readU8(self + 0x20u);
            }
        }
        writeU8(self + 0x20u, flags & 0xfcu);
    }

    u8* target = readPtr(readGuestPtr(0x1047c390u) + 0x40u);
    botw::GuestLocal<botw::be<u32>> idA(0x1eu);
    callVoid(0x0357a9ccu, target, idA.ptr(), 0u);
    botw::GuestLocal<botw::be<u32>> idB(0x1bu);
    callVoid(0x0357a9ccu, target, idB.ptr(), 0u);
    botw::GuestLocal<botw::be<u32>> idC(0x1cu);
    callVoid(0x0357a9ccu, target, idC.ptr(), 0u);
    botw::GuestLocal<botw::be<u32>> idD(0x1du);
    callVoid(0x0357a9ccu, target, idD.ptr(), 0u);

    if (((readU8(self + 0x20u) >> 2u) & 1u) != 0u) {
        botw::GuestLocal<botw::be<u32>> idE(0x1au);
        callVoid(0x03579e04u, target, idE.ptr());
        writeU8(self + 0x20u, readU8(self + 0x20u) & 0xfbu);
    }
}

u32 classifyGridQuadrant035c9cb0(f32 x, f32 y) {
    const f32 cellSize = readGuestF32(0x102eb214u);
    const f32 zero = readGuestF32(0x102eb220u);

    const f32 qx = x / cellSize;
    s32 ix = static_cast<s32>(qx);
    if (static_cast<f32>(ix) != qx && qx < zero) {
        ix -= 1;
    }

    const f32 qy = y / cellSize;
    s32 iy = static_cast<s32>(qy);
    const f32 rx = std::fmaf(-static_cast<f32>(ix), cellSize, x);
    if (static_cast<f32>(iy) != qy && qy < zero) {
        iy -= 1;
    }
    const f32 ry = std::fmaf(-static_cast<f32>(iy), cellSize, y);

    const f32 halfCell = readGuestF32(0x102eb224u);
    const f32 baseX = ppcFsel(rx - halfCell, halfCell, zero);
    const f32 baseY = ppcFsel(ry - halfCell, halfCell, zero);
    const f32 dx = rx - baseX;
    const f32 dy = ry - baseY;

    const u32 bitXHigh = (rx < halfCell) ? 0u : 4u;
    const u32 bitYHigh = (ry < halfCell) ? 0u : 8u;
    const f32 quarterCell = readGuestF32(0x102eb228u);
    const u32 bitYMid = (dy < quarterCell) ? 0u : 2u;
    const u32 bitXMid = (dx < quarterCell) ? 0u : 1u;
    return bitXHigh + bitYHigh + bitXMid + bitYMid;
}

u32 findOrInsertTreeNode0385fe1c(u8* tree, u8* outNodePtr, u32 key, u32 valA, u32 valB, u8* heap) {
    u8* found = callPtr(0x0385fdecu, tree, key);
    writePtr(outNodePtr, found);
    if (found != nullptr) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 0x1cu>> tempEntry{};
    u8* entryPtr = tempEntry.ptr()->data();
    callVoid(0x0385f8acu, entryPtr);

    u32 flag = 0u;
    if (readU8(tree + 0x04u) == 0u && callS32(0x03713e70u) == 0) {
        flag = 1u;
    }

    if (callS32(0x0385fab0u, entryPtr, key, valA, valB, heap, flag) != 0) {
        if (callS32(0x0385f9e8u, entryPtr) == 0) {
            callVoid(0x0385f96cu, entryPtr, 2u);
            return 1u;
        }
        u8* node = callPtr(0x0308e5a0u, 0x1cu, heap, 4u);
        if (node != nullptr) {
            node = callPtr(0x0385f8acu, node);
            if (node != nullptr) {
                callVoid(0x0385fc8cu, node, entryPtr);
                u8* root = callPtr(0x03860298u, tree, readPtr(tree), node);
                writePtr(tree, root);
                writeU32(root + 0x08u, 1u);
                writePtr(outNodePtr, node);
                callVoid(0x0385f96cu, entryPtr, 2u);
                return 1u;
            }
        }
    }

    callVoid(0x0385f96cu, entryPtr, 2u);
    return 0u;
}

u32 readYamlNestedString035d6090(u8* self, u8* outVal, const u8* sectionKey, const u8* entryKey) {
    writeU32(outVal, 0x102ed320u);

    botw::GuestLocal<std::array<u8, 8>> outerIter{};
    callVoid(0x0396bd98u, outerIter.ptr()->data());
    if (callS32(0x0396c2bcu, readPtr(self + 0x10u), outerIter.ptr()->data(), sectionKey) == 0) {
        botw::GuestLocal<std::array<u8, 8>> logRes{};
        callVoid(0x035d642cu, readGuestPtr(0x1047c184u) + 0x28u, logRes.ptr()->data(),
                 guestPtr(0x102ed330u), sectionKey);
        u8* logObj = readPtr(logRes.ptr()->data());
        if (logObj != nullptr && readU8(logRes.ptr()->data() + 0x04u) != 0u) {
            writeU8(logObj + 0x2cu, 1u);
        }
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 8>> innerIter{};
    callVoid(0x0396bd98u, innerIter.ptr()->data());
    if (callS32(0x0396c2bcu, outerIter.ptr()->data(), innerIter.ptr()->data(),
                guestPtr(0x102ed324u)) == 0) {
        return 0u;
    }

    if (callS32(0x0396cb30u, innerIter.ptr()->data(), outVal, entryKey) != 0) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 8>> logRes{};
    callVoid(0x035d642cu, readGuestPtr(0x1047c184u) + 0x28u, logRes.ptr()->data(),
             guestPtr(0x102ed35cu), sectionKey, entryKey);
    u8* logObj = readPtr(logRes.ptr()->data());
    if (logObj != nullptr && readU8(logRes.ptr()->data() + 0x04u) != 0u) {
        writeU8(logObj + 0x2cu, 1u);
    }
    return 0u;
}

void resetPendingState031402d0(u8* self) {
    if (readU32(self + 0x04u) != 0u) {
        return;
    }

    const u32 targetVal = readU32(self + 0x38u);
    if (readU32(self + 0x34u) == targetVal) {
        botw::GuestLocal<std::array<u8, 0x40cu>> strBuf{};
        if (readU32(self + 0x08u) != targetVal) {
            initFixedSafeString(strBuf.ptr()->data(), 0x400u, 0x10285a48u);
            callVoid(0x031401f8u, self, strBuf.ptr()->data());
            writeU32(self + 0x08u, readU32(self + 0x38u));
        }
        if (readU32(self + 0x10u) != 0u) {
            initFixedSafeString(strBuf.ptr()->data(), 0x400u, 0x10285a48u);
            callVoid(0x031401f8u, self, strBuf.ptr()->data());
            writeU32(self + 0x10u, 0u);
        }
        if (readU32(self + 0x14u) != 0u) {
            initFixedSafeString(strBuf.ptr()->data(), 0x400u, 0x10285a48u);
            callVoid(0x031401f8u, self, strBuf.ptr()->data());
            writeU32(self + 0x14u, 0u);
        }
    } else {
        writeU32(self + 0x08u, targetVal);
        writeU32(self + 0x10u, 0u);
        writeU32(self + 0x14u, 0u);
    }

    writeU8(self + 0x1bu, 0u);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU8(self + 0x1au, 0u);
    writeU8(self + 0x1fu, 0u);
    writeU8(self + 0x1du, 0u);
}

void drawWorldLayer034042e0(u8* self, u8* drawCtx, s32 pass, u8* world, u8* viewInfo) {
    if (readPtr(self + 0x844u) != nullptr) {
        callVoid(0x038bf7ecu, readPtr(self + 0x844u), pass, viewInfo);
    }

    if (pass == 1) {
        if (readU8(viewInfo) == 0u) {
            callVoid(0x03402e40u, self, drawCtx, 1, world, viewInfo);
            if (readPtr(self + 0x1f4u) != nullptr) {
                callVoid(0x038b3494u, readPtr(self + 0x1f4u), drawCtx, world, viewInfo);
            }

            u8* viewMgr = readPtr(world + 0x2d18u);
            const u32 viewIdx = readU8(viewInfo);
            u8* viewArr = readPtr(viewMgr + 0x08u);
            if (viewIdx < readU32(viewMgr + 0x04u)) {
                viewArr += viewIdx * 0x3444u;
            }
            u8* ctx = readPtr(viewArr + 0x2e5cu);
            callVoid(0x039789f8u, ctx, 0u, 2u);
            callVoid(0x039789f8u, ctx, 0u, 1u);
            callVoid(0x039789f8u, ctx, 1u, 1u);
            callVoid(0x03a05278u, viewMgr, viewIdx, 0x200000u);
            callVoid(0x03976b74u, ctx, 0u, 0x0fu);
            callVoid(0x03976b74u, ctx, 1u, 0x0eu);
            callVoid(0x03976b74u, ctx, 2u, 0x1fu);
        }

        if (readPtr(self + 0x850u) != nullptr &&
            ((readU32(readGuestPtr(0x1047ec78u) + 0xf8u) >> 1u) & 1u) != 1u) {
            callVoid(0x033dcdecu, readPtr(self + 0x850u), drawCtx, viewInfo);
        }
    }
}

void destroyActorHolder0330d6c4(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    callVoid(0x0378c734u, self + 0x58u);
    u8* member144 = self + 0x144u;
    u8* gdtMgr = readGuestPtr(0x1046d5b0u);
    if (gdtMgr != nullptr) {
        callVoid(0x03205fbcu, gdtMgr, member144);
    }

    callVoid(0x0331b1c0u, self + 0x1c0u, 2u);
    callVoid(0x030bb614u, self + 0x184u, 2u);

    writeU32(self + 0x150u, 0x102ae030u);
    if (readU8(self + 0x17cu) != 0u) {
        u8* refEntry = readPtr(self + 0x160u);
        if (refEntry != nullptr) {
            writePtr(self + 0x160u, nullptr);
            callVoid(0x0308e808u, self + 0x154u);
            writeS32(refEntry + 0x08u, readS32(refEntry + 0x08u) - 1);
        }
        writeU8(self + 0x17cu, 0u);
    }
    callVoid(0x030a5ab4u, member144, 0u);

    callVoid(0x0420cd64u, self + 0x98u, 10u, 0x0cu, 0x0331a3d8u, 0u, 0u);

    writeU32(self + 0x7cu, 0u);
    writeU32(self + 0x80u, 0u);
    writeU32(self + 0x78u, 0xffffffffu);
    writeU32(self + 0x74u, 0xffffffffu);

    callVoid(0x0378da14u, self + 0x68u);
    callVoid(0x0378c734u, self + 0x60u);
    callVoid(0x0378c734u, self + 0x58u);
    callVoid(0x0378da14u, self + 0x4cu);
    callVoid(0x0378da14u, self + 0x40u);
    callVoid(0x0378da14u, self + 0x34u);
    callVoid(0x0378da14u, self + 0x28u);
    callVoid(0x0378da14u, self + 0x1cu);
    callVoid(0x0378da14u, self + 0x10u);

    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void computeDebugDrawBounds03796b7c(u8* self, u8* outCtx) {
    u8* holder = readPtr(self + 0x330u);
    if (holder != nullptr) {
        u8* firstNode = nullptr;
        if (readU32(holder + 0x1cu) != 0u) {
            firstNode = readPtr(readPtr(holder + 0x24u));
        }
        if (readPtr(firstNode) != nullptr) {
            u8* shape = readPtr(readPtr(firstNode) + 0x38u);
            const u32 radius = readU32(shape + 0x0cu);
            botw::GuestLocal<std::array<botw::be<u32>, 3>> vecBuf{};
            (*vecBuf)[0] = radius;
            (*vecBuf)[1] = radius;
            (*vecBuf)[2] = radius;
            callVoid(0x02523e94u, outCtx, vecBuf.ptr()->data(), shape);
            return;
        }
    }

    const u32 defScale = readGuestU32(0x1031a790u);
    botw::GuestLocal<std::array<botw::be<u32>, 3>> scaleBuf{};
    (*scaleBuf)[0] = defScale;
    (*scaleBuf)[1] = defScale;
    (*scaleBuf)[2] = defScale;

    u8* paramObj = callPtr(0x032a12a0u, readPtr(self + 0x448u), 0u);
    if (paramObj != nullptr) {
        const u32 val = readU32(paramObj + 0x20u);
        (*scaleBuf)[0] = val;
        (*scaleBuf)[1] = val;
        (*scaleBuf)[2] = val;
    }

    botw::GuestLocal<std::array<botw::be<u32>, 3>> posBuf{};
    (*posBuf)[0] = readU32(self + 0x204u);
    (*posBuf)[1] = readU32(self + 0x214u);
    (*posBuf)[2] = readU32(self + 0x224u);
    callVoid(0x02523e94u, outCtx, scaleBuf.ptr()->data(), posBuf.ptr()->data());
}

void initSubsystemGroup0355caa0(u8* self, u8* heap) {
    u8* subA = callPtr(0x0308e5a0u, 0x78u, heap, 4u);
    u8* objA = (subA != nullptr) ? callPtr(0x0355f05cu, subA) : nullptr;
    writePtr(self + 0x04u, objA);
    callVoid(0x0355f27cu, objA, heap);

    u8* subB = callPtr(0x0308e5a0u, 0x100cu, heap, 4u);
    u8* objB = (subB != nullptr) ? callPtr(0x035654acu, subB) : nullptr;
    writePtr(self + 0x08u, objB);
    callVoid(0x035660e8u, objB, heap);

    u8* subC = callPtr(0x0308e5a0u, 0x7270u, heap, 4u);
    u8* objC = (subC != nullptr) ? callPtr(0x0355ffd4u, subC) : nullptr;
    writePtr(self + 0x0cu, objC);
    callVoid(0x035605c4u, objC, heap);

    u8* subD = callPtr(0x0308e5a0u, 0x6cu, heap, 4u);
    u8* objD = (subD != nullptr) ? callPtr(0x0355b974u, subD) : nullptr;
    writePtr(self + 0x10u, objD);
    callVoid(0x0355bac8u, objD, heap);

    u8* subE = callPtr(0x0308e5a0u, 0x78u, heap, 4u);
    u8* objE = (subE != nullptr) ? callPtr(0x03558780u, subE) : nullptr;
    writePtr(self + 0x18u, objE);
    callVoid(0x03558958u, objE, heap);

    u8* subF = callPtr(0x0308e5a0u, 0xb4u, heap, 4u);
    u8* objF = (subF != nullptr) ? callPtr(0x03570accu, subF) : nullptr;
    writePtr(self + 0x1cu, objF);
    callVoid(0x03571ad0u, objF, heap);

    u8* subG = callPtr(0x0308e5a0u, 0x294u, heap, 4u);
    u8* objG = (subG != nullptr) ? callPtr(0x038ebe7cu, subG) : nullptr;
    writePtr(self + 0x20u, objG);
    callVoid(0x038ee174u, objG, heap);

    writeU8(self + 0x38u, 0u);
}

u32 setupBoneConstraint03859eb8(u8* self, u8* actorA, const u8* nameA, u8* actorB, const u8* nameB,
                                u8* outList, u32 flag) {
    callVoid(0x03859e7cu, self);
    writeU8(self + 0x7cu, 0u);
    const u8 nul = readGuestU8(kNullCharAddr);

    if (readU8(readPtr(nameA)) == nul) {
        writeU8(self + 0x7cu, 2u);
    } else {
        if (callS32(0x0398863cu, self + 0x10u, readPtr(actorA + 0x330u), nameA) == 0) {
            callVoid(0x03859e7cu, self);
            return 0u;
        }
    }

    if (readU8(readPtr(nameB)) == nul) {
        writeU8(self + 0x7cu, readU8(self + 0x7cu) | 4u);
        callVoid(0x0378dce8u, self, actorA, 0u);
        callVoid(0x03c6fe5cu, outList, self + 0x4cu);
    } else {
        if (callS32(0x0398863cu, self + 0x30u, readPtr(actorB + 0x330u), nameB) == 0) {
            callVoid(0x03859e7cu, self);
            return 0u;
        }
        callVoid(0x0378dce8u, self, actorA, 0u);
        callVoid(0x03c6fe5cu, outList, self + 0x4cu);
    }

    if (flag == 0u) {
        writeU8(self + 0x7cu, readU8(self + 0x7cu) & 0xfeu);
    } else {
        writeU8(self + 0x7cu, readU8(self + 0x7cu) | 1u);
    }
    return 1u;
}

u8* constructTransformTracker0314d4c8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x50u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x4cu, 0x10286b48u);
    copyVec3Words(self + 0x00u, 0x10549e00u);
    copyVec3Words(self + 0x0cu, 0x10549dd0u);
    copyVec3Words(self + 0x18u, 0x10549dd0u);

    u8* ring = self + 0x24u;
    callVoid(0x04211384u, ring, 0x18u);
    callVoid(0x0420cbd8u, ring, 2u, 0x0cu, 0x0314f1dcu);
    copyVec3Words(ring + 0x00u, 0x10549dd0u);
    copyVec3Words(ring + 0x0cu, 0x10549dd0u);

    callVoid(0x03420860u, self + 0x44u);
    const u32 defaultFloatBits = readGuestU32(0x10286944u);
    writeU32(self + 0x3cu, defaultFloatBits);
    writeU32(self + 0x40u, defaultFloatBits);
    return self;
}

u8* createPhysicsShape0345c924(u8* self, u8* ctx) {
    const u32 valA = callU32(0x034595e8u, self);
    const u32 valB = callU32(0x03459604u, self);
    u8* subA = callPtr(0x0345c2d8u, ctx);
    u8* shape = (subA != nullptr) ? callPtr(0x0405c2acu, subA) : nullptr;

    botw::GuestLocal<std::array<u8, 0x40u>> bufA{};
    botw::GuestLocal<std::array<u8, 0x40u>> bufB{};
    callVoid(0x0345c390u, bufA.ptr()->data(), self + 0x18u);
    callVoid(0x0345c390u, bufB.ptr()->data(), self + 0x48u);
    callVoid(0x0405c5b8u, shape, bufA.ptr()->data(), bufB.ptr()->data());

    const u32 mode = (readU8(self + 0x0cu) != 0u) ? 3u : 1u;
    u8* matPtr = callPtr(0x0345959cu, shape, self, ctx);
    u8* matArg = (matPtr != nullptr) ? readPtr(matPtr) : shape;

    u8* subB = callPtr(0x0345c2f0u, ctx);
    u8* body = nullptr;
    if (subB != nullptr) {
        const u32 param = callU32(0x0345963cu, subB);
        body = callPtr(0x0406ae18u, subB, param, 0u, matArg, mode);
    }

    u8* obj = callPtr(0x0308e5a0u, 0x80u, ctx, 4u);
    u8* result =
        (obj != nullptr) ? callPtr(0x0345c308u, obj, body, valA, valB, shape, matPtr) : nullptr;
    callVoid(0x03459658u, result, ctx);
    return result;
}

u8* constructStateNode03529524(u8* self, const u8* cfg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x15cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<botw::be<u32>> initParam(readU32(cfg + 0x04u));
    writeU32(self + 0x00u, 0x102d8088u);
    callVoid(0x03548524u, self + 0x04u, initParam.ptr());
    writeU8(self + 0x12cu, 0u);
    writeU32(self + 0x134u, 0u);
    writeU32(self + 0x00u, 0x102d80b8u);
    writeU32(self + 0x04u, 0x102d8100u);
    writeU32(self + 0x130u, 0u);
    writeU8(self + 0x12du, 1u);
    writeU32(self + 0x138u, 0u);

    writeU32(self + 0x13cu, 0u);
    writeU32(self + 0x04u, 0x102d81d0u);
    writeU32(self + 0x00u, 0x102d8188u);

    writeU32(self + 0x144u, 0u);
    writeU8(self + 0x140u, 0u);
    writeU32(self + 0x00u, 0x102d82a4u);
    writeU32(self + 0x04u, 0x102d830cu);
    callVoid(0x03bb5748u, readGuestF32(0x102d825cu), self + 0x148u);

    botw::GuestLocal<GuestSafeString> keyStr{};
    keyStr->cstr = 0x102d8260u;
    keyStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x03548710u, self + 0x04u, readU32(cfg + 0x08u), keyStr.ptr(), 0u);
    return self;
}

void resolveActorAimPos03437b3c(u8* self, u8* outTarget, u8* obj) {
    botw::GuestLocal<std::array<u8, 0x0cu>> outVec{};
    copyVec3Words(outVec.ptr()->data(), 0x10549dd0u);

    if (readS32(obj + 0x370u) < 0) {
        botw::GuestLocal<botw::be<u32>> keyBuf(0u);
        botw::GuestLocal<std::array<u8, 0x0cu>> tmpVec{};
        if (callS32(0x0342fbb4u, obj) == 0) {
            *keyBuf = callU32(0x0344405cu, obj) + 0x84u;
            callVoid(0x03441fb0u, tmpVec.ptr()->data(), readPtr(self + 0x84u), keyBuf.ptr());
        } else {
            *keyBuf = readU32(obj + 0x488u);
            callVoid(0x03441fb0u, tmpVec.ptr()->data(), readPtr(self + 0x84u), keyBuf.ptr());
        }
        writeU32(outVec.ptr()->data() + 0x00u, readU32(tmpVec.ptr()->data() + 0x00u));
        writeU32(outVec.ptr()->data() + 0x04u, readU32(tmpVec.ptr()->data() + 0x04u));
        writeU32(outVec.ptr()->data() + 0x08u, readU32(tmpVec.ptr()->data() + 0x08u));
    } else {
        const s32 mode = readS32(obj + 0x250u);
        if (mode == 0 || mode == 2 || mode == 3) {
            botw::GuestLocal<std::array<u8, 0x0cu>> tmpVec{};
            callVoid(0x034421c0u, tmpVec.ptr()->data(), readPtr(self + 0x84u), obj + 0x370u);
            writeU32(outVec.ptr()->data() + 0x00u, readU32(tmpVec.ptr()->data() + 0x00u));
            writeU32(outVec.ptr()->data() + 0x04u, readU32(tmpVec.ptr()->data() + 0x04u));
            writeU32(outVec.ptr()->data() + 0x08u, readU32(tmpVec.ptr()->data() + 0x08u));
        }
    }

    callVoid(0x034463f8u, outTarget, outVec.ptr()->data());
}

u8* constructWorkerThread038de5a4(u8* self, u8* heap, u32 stackSize, u32 priority) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xd0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<GuestSafeString> threadName{};
    threadName->cstr = 0x10334080u;
    threadName->vtbl = kSafeStringVtblAddr;
    callVoid(0x030bbb3cu, self, threadName.ptr(), heap, priority, 1u, 0x7fffffffu, stackSize,
             0x20u);

    writeU32(self + 0x9cu, 0u);
    writeU32(self + 0x0cu, 0x103340ccu);
    writeU8(self + 0x98u, 0u);
    writeU8(self + 0x99u, 0u);
    writeU64(self + 0xa0u, callU64(kOsGetTimeAddr));
    writeU64(self + 0xa8u, callU64(kOsGetTimeAddr));
    writeU32(self + 0xb0u, 0u);

    u8* list = self + 0xb4u;
    writePtr(list + 0x00u, list);
    writePtr(list + 0x04u, list);
    writeU32(list + 0x08u, 0u);
    writeU32(list + 0x0cu, 0u);
    writeU32(list + 0x10u, 0u);
    writeU32(list + 0x14u, 0u);

    botw::GuestLocal<GuestSafeString> subHeapName{};
    subHeapName->cstr = 0x103340a0u;
    subHeapName->vtbl = kSafeStringVtblAddr;
    writePtr(self + 0xb0u, callPtr(0x030a5fa0u, 0x19000u, subHeapName.ptr(), heap, 4u, 1u, 0u));
    return self;
}

u8* constructFormatFixedStr1024A03975d24(u8* self, const u8* fmt) {
    return constructFormatFixedStr<0x400u, 0x10347f1cu, 0x10347f84u>(self, fmt);
}

u8* constructFormatFixedStr32_0398150c(u8* self, const u8* fmt) {
    return constructFormatFixedStr<0x20u, 0x103487fcu, 0x103489acu>(self, fmt);
}

u8* constructFormatFixedStr1024B03990930(u8* self, const u8* fmt) {
    return constructFormatFixedStr<0x400u, 0x1034a434u, 0x1034a49cu>(self, fmt);
}

u32 openAsyncHandle0355e018(u8* self, const u8* name) {
    if (readU32(self + 0x48u) != 0u) {
        return 0u;
    }

    u8* mgr = readPtr(readGuestPtr(0x1047c390u) + 0x30u);
    u8* handle = callPtr(0x0308e5a0u, 0x10u, readU32(mgr + 0x0cu), 4u);
    if (handle == nullptr) {
        writePtr(self + 0x44u, nullptr);
    } else {
        writeU32(handle + 0x00u, 0x102e6accu);
        writeU32(handle + 0x04u, 0u);
        writeU32(handle + 0x08u, 0u);
        writeU8(handle + 0x0cu, 0u);
        writePtr(self + 0x44u, handle);
    }

    botw::GuestLocal<GuestSafeString> nameStr{};
    nameStr->cstr = toGuestAddr(name);
    nameStr->vtbl = kSafeStringVtblAddr;
    if (callS32(0x03593ce8u, mgr, nameStr.ptr(), handle, readU32(mgr + 0x0cu), 0u, 0u, 0u) == 0) {
        callVoid(0x035940e0u, mgr, readPtr(self + 0x44u));
        writePtr(self + 0x44u, nullptr);
        return 0u;
    }

    writeU32(self + 0x48u, 1u);
    return 1u;
}

void drawModelOverlay036f40e4(u32 unused, u8* drawCtx, u8* entry, u8* modelObj, const u8* vecA,
                              const u8* vecB, const u8* vecC) {
    (void)unused;
    u8* bindings = readPtr(entry + 0x34u);
    const u32 count = readU32(entry + 0x30u);
    u8* slot2 = (count < 3u) ? bindings : (bindings + 0x18u);
    if (readS32(slot2) != -1) {
        callVoid(0x03a788f8u, slot2, drawCtx, 4u, vecC);
        bindings = readPtr(entry + 0x34u);
    }

    if (readS32(bindings) != -1) {
        callVoid(0x03a788f8u, bindings, drawCtx, 4u, vecA);
        bindings = readPtr(entry + 0x34u);
    }

    if (readU32(entry + 0x30u) > 1u) {
        bindings += 0x0cu;
    }
    if (readS32(bindings) != -1) {
        callVoid(0x03a788f8u, bindings, drawCtx, 4u, vecB);
    }

    callVoid(0x03a833ecu, modelObj, drawCtx, readU32(entry + 0x4cu), 0xffffffffu, 0u);
    callVoid(0x03a84740u, readGuestPtr(0x1047ec50u) + 0x4fcu, drawCtx);

    u8* drawMgr = readGuestPtr(0x1047ebc0u);
    if (readU32(drawMgr + 0x1d8u) != 0u) {
        callVoid(kGx2DrawIndexedEx2Addr, readU32(drawMgr + 0x1c8u), readU32(drawMgr + 0x1d8u),
                 readU32(drawMgr + 0x1c4u), readU32(drawMgr + 0x1ccu) + readU32(drawMgr + 0x1d0u),
                 0u, 1u, 0u);
    }
}

u8* constructParamObj0376bb10(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x34u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x1030e3ccu);
    callVoid(0x03ad4ed0u, self + 0x04u);
    writeU32(self + 0x1cu, 0x1030f0b8u);

    u8* param = self + 0x20u;
    writeU32(self + 0x00u, 0x1030eb3cu);
    callVoid(0x03acfe58u, param);
    writeU32(param + 0x10u, kSafeStringVtblAddr);
    writeU32(param + 0x08u, 0x1030f028u);
    writeU32(param + 0x0cu, kNullCharAddr);

    botw::GuestLocal<GuestSafeString> defaultVal{};
    defaultVal->cstr = 0x1031629cu;
    defaultVal->vtbl = kSafeStringVtblAddr;
    botw::GuestLocal<GuestSafeString> nameStr{};
    nameStr->cstr = 0x103162a4u;
    nameStr->vtbl = kSafeStringVtblAddr;
    botw::GuestLocal<GuestSafeString> labelStr{};
    labelStr->cstr = 0x103162acu;
    labelStr->vtbl = kSafeStringVtblAddr;
    botw::GuestLocal<GuestSafeString> typeStr{};
    typeStr->cstr = 0x1030e2e4u;
    typeStr->vtbl = kSafeStringVtblAddr;

    callVoid(0x03acfdfcu, param, nameStr.ptr(), labelStr.ptr(), typeStr.ptr(), self + 0x04u);
    callVoid(0x030b0cb8u, self + 0x2cu, defaultVal.ptr());
    return self;
}

} // namespace ksys

BOTW_EXPORT(0x0397737c, &ksys::flushDrawPassState0397737c);
BOTW_EXPORT(0x037ec3c8, &ksys::releaseEffectHandle037ec3c8);
BOTW_EXPORT(0x036eb84c, &ksys::resolveArchiveIndices036eb84c);
BOTW_EXPORT(0x0317a3b4, &ksys::lookupClampedTableFloat0317a3b4);
BOTW_EXPORT(0x03598228, &ksys::syncAndClearFlaggedSlots03598228);
BOTW_EXPORT(0x035c9cb0, &ksys::classifyGridQuadrant035c9cb0);
BOTW_EXPORT(0x0385fe1c, &ksys::findOrInsertTreeNode0385fe1c);
BOTW_EXPORT(0x035d6090, &ksys::readYamlNestedString035d6090);
BOTW_EXPORT(0x031402d0, &ksys::resetPendingState031402d0);
BOTW_EXPORT(0x034042e0, &ksys::drawWorldLayer034042e0);
BOTW_EXPORT(0x0330d6c4, &ksys::destroyActorHolder0330d6c4);
BOTW_EXPORT(0x03796b7c, &ksys::computeDebugDrawBounds03796b7c);
BOTW_EXPORT(0x0355caa0, &ksys::initSubsystemGroup0355caa0);
BOTW_EXPORT(0x03859eb8, &ksys::setupBoneConstraint03859eb8);
BOTW_EXPORT(0x0314d4c8, &ksys::constructTransformTracker0314d4c8);
BOTW_EXPORT(0x0345c924, &ksys::createPhysicsShape0345c924);
BOTW_EXPORT(0x03529524, &ksys::constructStateNode03529524);
BOTW_EXPORT(0x03437b3c, &ksys::resolveActorAimPos03437b3c);
BOTW_EXPORT(0x038de5a4, &ksys::constructWorkerThread038de5a4);
BOTW_EXPORT(0x03975d24, &ksys::constructFormatFixedStr1024A03975d24);
BOTW_EXPORT(0x0398150c, &ksys::constructFormatFixedStr32_0398150c);
BOTW_EXPORT(0x03990930, &ksys::constructFormatFixedStr1024B03990930);
BOTW_EXPORT(0x0355e018, &ksys::openAsyncHandle0355e018);
BOTW_EXPORT(0x036f40e4, &ksys::drawModelOverlay036f40e4);
BOTW_EXPORT(0x0376bb10, &ksys::constructParamObj0376bb10);
