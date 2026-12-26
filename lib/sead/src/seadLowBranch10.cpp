#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline bool isOffsetGuestNull(const u8* base, u32 offset) {
    return static_cast<u32>(toGuestAddr(base) + offset) == 0u;
}

[[maybe_unused]] inline u8 readU8(const u8* ptr) { return *ptr; }

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

[[maybe_unused]] inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(ptr) = val;
}

[[maybe_unused]] inline void writeS16(u8* ptr, s16 val) {
    *reinterpret_cast<botw::be<s16>*>(ptr) = val;
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
}

[[maybe_unused]] inline void writePtr(u8* ptr, const void* target) {
    writeU32(ptr, toGuestAddr(target));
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

[[maybe_unused]] inline u32 ppcSlw(u32 val, u32 shift) {
    const u32 amt = shift & 0x3fu;
    return amt < 32u ? (val << amt) : 0u;
}

[[maybe_unused]] inline f64 u32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val);
    return std::bit_cast<f64>(bits) - bias;
}

[[maybe_unused]] inline void computeViewportBasis(const u8* entryPtr, u8* outState) {
    const f32 c00 = readF32(entryPtr + 0x00u);
    const f32 c01 = readF32(entryPtr + 0x04u);
    const f32 c02 = readF32(entryPtr + 0x08u);
    const f32 c03 = readF32(entryPtr + 0x0cu);
    const f32 c10 = readF32(entryPtr + 0x10u);
    const f32 c11 = readF32(entryPtr + 0x14u);
    const f32 c12 = readF32(entryPtr + 0x18u);
    const f32 c13 = readF32(entryPtr + 0x1cu);
    const f32 c20 = readF32(entryPtr + 0x20u);
    const f32 c21 = readF32(entryPtr + 0x24u);
    const f32 c22 = readF32(entryPtr + 0x28u);
    const f32 c23 = readF32(entryPtr + 0x2cu);

    const f32 row0 = -std::fma(c10, c13, c00 * c03);
    const f32 row1 = -std::fma(c11, c13, c01 * c03);
    const f32 row2 = -std::fma(c12, c13, c02 * c03);

    writePtr(outState + 0x1098u, entryPtr + 0x60u);
    writeF32(outState + 0xe0u, -std::fma(c20, c23, -row0));
    writeF32(outState + 0xe4u, -std::fma(c21, c23, -row1));
    writeF32(outState + 0xe8u, -std::fma(c22, c23, -row2));
}

[[maybe_unused]] inline void notifyWorkNodeStageCommon(u8* self, u32 vtblOffset) {
    u8* const listener = self + 0xe0u;
    callVoid(readU32(readPtr(listener) + vtblOffset), listener);

    u8* const queue = readPtr(self + 0x08u);
    if (queue == nullptr) {
        return;
    }

    if (readS32(queue + 0x8cu) != 0) {
        botw::GuestLocal<std::array<u8, 8>> msgBuf{};
        u8* const msg = msgBuf.ptr()->data();
        writeU8(msg + 0x00u, 0x17u);
        writePtr(msg + 0x04u, self);
        callVoid(0x0408a6c8u, queue, msg);
        return;
    }

    writeU32(queue + 0x8cu, 1u);
    botw::GuestLocal<std::array<u8, 4>> nodePtrBuf{};
    u8* const nodePtr = nodePtrBuf.ptr()->data();
    writePtr(nodePtr, self);

    u8* const owner = readPtr(queue + 0x08u);
    callVoid(readU32(readPtr(owner) + 0x74u), owner, nodePtr, 1u, queue, 7u);
    if (readU32(self + 0x10u) != 0u) {
        callVoid(0x04085b20u, nodePtr, 1u, queue);
    }

    const u32 result = callU32(0x0406f87cu, self) & 0xffu;
    if (result == 0u) {
        if (readU8(queue + 0xd2u) != 0u && readU8(self + 0xe8u) != 5u) {
            callVoid(0x0406f650u, self);
        }
        callVoid(0x040a21ccu, queue, self);
    }

    const s32 nextDepth = readS32(queue + 0x8cu) - 1;
    writeS32(queue + 0x8cu, nextDepth);
    if (nextDepth == 0 && readU8(queue + 0x94u) == 0u) {
        if (readU32(queue + 0x84u) != 0u) {
            callVoid(0x0408a6d0u, queue);
        }
        if (readS32(queue + 0x9cu) == 1 && readU32(queue + 0x88u) != 0u) {
            callVoid(0x0408a6e4u, queue);
        }
    }
}

[[maybe_unused]] inline void destroyTempBufferCommon(u8* self, u32 deleteFlags) {
    if (self == nullptr) {
        return;
    }

    u8* const sysHolder = callPtr(0x0434d168u, guestPtr(0x1045cc14u));
    if (self != nullptr) {
        u8* basePtr = readPtr(self + 0x0cu);
        if (basePtr == readPtr(self + 0x00u)) {
            basePtr = readPtr(self + 0x0cu);
            writeU32(self + 0x04u, 0u);
        }

        u8* const sysState = readPtr(sysHolder);
        const u32 alignedBytes = (readU32(self + 0x10u) * 4u + 0x7fu) & 0xffffff80u;
        const u32 baseAddr = toGuestAddr(basePtr);
        if (readS32(sysState + 0x08u) < static_cast<s32>(alignedBytes) ||
            baseAddr + alignedBytes != readU32(sysState + 0x0cu) ||
            readU32(sysState + 0x14u) == baseAddr) {
            callVoid(0x03f8b108u);
        } else {
            writeU32(sysState + 0x0cu, baseAddr);
        }

        const u32 allocWords = readU32(self + 0x08u);
        writeU32(self + 0x04u, 0u);
        if ((allocWords & 0x80000000u) == 0u) {
            u8* const defaultHeap = guestPtr(0x105baf54u);
            callVoid(readU32(readPtr(defaultHeap) + 0x2cu), defaultHeap, readPtr(self + 0x00u),
                     allocWords << 2u);
        }
        writeU32(self + 0x00u, 0u);
        writeU32(self + 0x08u, 0x80000000u);
    }

    if ((deleteFlags & 1u) != 0u && self != nullptr) {
        u8* const allocator = readPtr(readPtr(sysHolder) + 0x2cu);
        callVoid(readU32(readPtr(allocator) + 0x1cu), allocator, self, 0x18u);
    }
}

[[maybe_unused]] inline s32 packedSignBias(s32 diff) {
    return diff + static_cast<s32>((static_cast<u32>(diff) << 1u) & 0x10000u);
}

[[maybe_unused]] inline s16 packedLo(s32 val) {
    return static_cast<s16>(static_cast<u16>(static_cast<u32>(val) & 0xffffu));
}

[[maybe_unused]] inline s32 packedHi(s32 val) { return val >> 16; }

} // namespace

namespace sead {

void updateViewportRenderState_039bd008(u8* self, u32 renderTarget, u32 passDesc, u32 stageId,
                                        s32 mode, s32 depthFlag, const u8* viewInfo) {
    if (callU32(0x039bceb0u, self, stageId) == 0u) {
        return;
    }

    u8* const state = readPtr(self + 0x20cu);
    u8* const subBlock = state + 0x518u;
    const u32 savedTag = readU32(state + 0x598u);
    callVoid(0x039bcf2cu, self, static_cast<u32>(readU8(self)), passDesc, stageId == 8u ? 1u : 0u);

    u8* const globalCtx = readGuestPtr(0x1047e3f0u);
    u8* const stateCur = readPtr(self + 0x20cu);
    writeU32(stateCur + 0x5c4u, stageId);
    writeU32(stateCur + 0x5ccu, 0u);
    if ((readU32(globalCtx + 0x6e48u) >> 20u & 1u) != 0u && mode == 2) {
        writeS32(stateCur + 0x5c8u, 0);
    } else {
        writeS32(stateCur + 0x5c8u, mode);
    }

    if (stageId == 8u || stageId == 0x10u || stageId == 0x17u) {
        writeU32(readPtr(self + 0x20cu) + 0xf20u, 3u);
    } else {
        writeU32(readPtr(self + 0x20cu) + 0xf20u, 0u);
    }

    botw::GuestLocal<std::array<u8, 0xa0>> stackStateBuf{};
    u8* const bufBase = stackStateBuf.ptr()->data();

    if (stageId == 8u || stageId == 0x10u) {
        u8* const scopeObj = bufBase;
        callVoid(0x030c0928u, scopeObj);
        writeU32(scopeObj + 0x6cu, 0xffffffffu);
        writeU32(scopeObj + 0x18u, readU32(scopeObj + 0x18u) & 0xffffff8fu);
        callVoid(0x030c0a80u, scopeObj, renderTarget);

        const u32 viewIdx = viewInfo != nullptr ? static_cast<u32>(readU8(viewInfo + 0x29u)) : 0u;
        u8* const renderState = readPtr(self + 0x20cu);
        u8* const entryPtr = readPtr(self + 0x0cu) + viewIdx * 0x31cu;
        callVoid(0x03c6fe5cu, entryPtr, renderState + 0x40u);
        callVoid(0x03c6fa4cu, entryPtr + 0xc0u, renderState + 0xa0u);
        computeViewportBasis(entryPtr, renderState);

        writeU32(readPtr(self + 0x20cu) + 0x5d0u, renderTarget);
        callVoid(0x039fcde8u, readGuestPtr(0x1047e3f0u), renderTarget, subBlock, savedTag,
                 ppcSlw(1u, stageId), readPtr(self + 0x20cu), (readU8(self + 0x205u) >> 2u) & 1u);
    } else {
        u8* const scopeObj = bufBase + 0x08u;
        callVoid(0x030c0928u, scopeObj);
        const s32 effectiveFlag = (mode == 2) ? depthFlag : 0x0f;
        writeS32(scopeObj + 0x6cu, effectiveFlag);
        const u32 flagBits = (effectiveFlag != 0) ? 0x00u : 0x10u;
        writeU32(scopeObj + 0x18u, (readU32(scopeObj + 0x18u) & 0xffffff8fu) | (flagBits & 0x70u));
        callVoid(0x030c0a80u, scopeObj, renderTarget);

        const u32 viewIdx = viewInfo != nullptr ? static_cast<u32>(readU8(viewInfo + 0x29u)) : 0u;
        u8* const renderState = readPtr(self + 0x20cu);
        u8* const entryPtr = readPtr(self + 0x0cu) + viewIdx * 0x31cu;
        callVoid(0x03c6fe5cu, entryPtr, renderState + 0x40u);
        callVoid(0x03c6fa4cu, entryPtr + 0xc0u, renderState + 0xa0u);
        computeViewportBasis(entryPtr, renderState);

        writeF32(readPtr(self + 0x20cu) + 0xf8u, readF32(entryPtr + 0x14cu));
        writeF32(readPtr(self + 0x20cu) + 0xfcu, readF32(entryPtr + 0x148u));
        writeF32(readPtr(self + 0x20cu) + 0x100u, readF32(entryPtr + 0x154u));
        const f32 extraX = readF32(entryPtr + 0x15cu);
        const f32 extraY = readF32(entryPtr + 0x160u);
        u8* const dstState = readPtr(self + 0x20cu);
        writeF32(dstState + 0x104u, extraX);
        writeF32(dstState + 0x108u, extraY);
        writeU32(dstState + 0x5d0u, renderTarget);
        callVoid(0x039fcde8u, readGuestPtr(0x1047e3f0u), renderTarget, subBlock, savedTag,
                 ppcSlw(1u, stageId), readPtr(self + 0x20cu), (readU8(self + 0x205u) >> 2u) & 1u);
    }

    if (mode == 0 && stageId != 0x18u && stageId != 0x19u && stageId != 0x1au) {
        callVoid(0x0399c200u, self, renderTarget, 0u);
    }
}

u8* createLayoutPaneByTag_03c552cc(u8* self, u32 tag, u8* resPtr, u8* buildInfo, u8* parentPane) {
    (void)self;
    botw::GuestLocal<std::array<u8, 0x14>> textScratch{};
    u8* const scratch = textScratch.ptr()->data();

    if (tag < 0x70727431u) {
        if (tag == 0x626e6431u) {
            u8* const mem = callPtr(0x03c540d4u, 0xa4u, 4u);
            if (mem == nullptr) {
                return nullptr;
            }
            return callPtr(0x03c49164u, mem, resPtr, buildInfo, parentPane);
        }
        if (tag == 0x70616e31u) {
            u8* const mem = callPtr(0x03c540d4u, 0xa4u, 4u);
            if (mem != nullptr) {
                return callPtr(0x03c4952cu, mem, resPtr, parentPane);
            }
        } else if (tag == 0x70696331u) {
            u8* const mem = callPtr(0x03c540d4u, 0xc0u, 4u);
            if (mem == nullptr) {
                return nullptr;
            }
            return callPtr(0x03c48290u, mem, resPtr, buildInfo, parentPane);
        }
    } else {
        if (tag == 0x70727431u) {
            u8* const mem = callPtr(0x03c540d4u, 0xb0u, 4u);
            if (mem == nullptr) {
                return nullptr;
            }
            return callPtr(0x03c48004u, mem, resPtr, buildInfo, parentPane);
        }
        if (tag == 0x74787431u) {
            u8* const mem = callPtr(0x03c540d4u, 0x100u, 4u);
            if (mem == nullptr) {
                const u32 fnAddr = readU32(readPtr(guestPtr(0x08u)) + 0xb4u);
                callVoid(fnAddr, nullptr, parentPane, scratch);
                return nullptr;
            }
            u8* const pane = callPtr(0x03c4b000u, mem, resPtr, buildInfo, parentPane, scratch);
            callVoid(readU32(readPtr(pane + 0x08u) + 0xb4u), pane, parentPane, scratch);
            return pane;
        }
        if (tag == 0x776e6431u) {
            u8* const mem = callPtr(0x03c540d4u, 0xd8u, 4u);
            if (mem == nullptr) {
                return nullptr;
            }
            return callPtr(0x03c4d230u, mem, resPtr, buildInfo, parentPane);
        }
    }
    return nullptr;
}

u8* allocFromFixedHeap_0421339c(u8* self, u32 size, s32 align) {
    u8* const dbgMgr = readGuestPtr(0x1046c8b0u);
    const u32 blockSize = readU32(self + 0x94u);
    if (align < 0 || (blockSize & static_cast<u32>(align - 1)) != 0u || blockSize < size) {
        if (dbgMgr != nullptr) {
            u8* const errHandler = readPtr(dbgMgr + 0x08u);
            if (errHandler != nullptr) {
                botw::GuestLocal<std::array<u8, 0x14>> errBuf{};
                u8* const info = errBuf.ptr()->data();
                writePtr(info + 0x00u, self);
                writeU32(info + 0x04u, size);
                writeS32(info + 0x08u, align);
                writeU32(info + 0x0cu, size);
                writeS32(info + 0x10u, align);
                callVoid(readU32(readPtr(errHandler) + 0x0cu), errHandler, info);
            }
        }
        return nullptr;
    }

    u8* lockPtr = nullptr;
    if ((readU16(self + 0x90u) & 1u) != 0u) {
        lockPtr = self + 0x54u;
        callVoid(0x030bb668u, lockPtr);
    }

    u8* const block = readPtr(self + 0xa4u);
    if (block != nullptr) {
        writeU32(self + 0xa4u, readU32(block));
        writeS32(self + 0xa0u, readS32(self + 0xa0u) - readS32(self + 0x94u));
        if (lockPtr != nullptr) {
            callVoid(0x030bb69cu, lockPtr);
        }
        return block;
    }

    if (dbgMgr != nullptr) {
        u8* const errHandler = readPtr(dbgMgr + 0x08u);
        if (errHandler != nullptr) {
            botw::GuestLocal<std::array<u8, 0x14>> errBuf{};
            u8* const info = errBuf.ptr()->data();
            writePtr(info + 0x00u, self);
            writeU32(info + 0x04u, size);
            writeS32(info + 0x08u, align);
            writeU32(info + 0x0cu, readU32(self + 0x94u));
            writeS32(info + 0x10u, align);
            callVoid(readU32(readPtr(errHandler) + 0x0cu), errHandler, info);
        }
    }

    if (lockPtr != nullptr) {
        callVoid(0x030bb69cu, lockPtr);
    }
    return nullptr;
}

BOTW_EXPORT(0x039bd008, &sead::updateViewportRenderState_039bd008);
BOTW_EXPORT(0x03c552cc, &sead::createLayoutPaneByTag_03c552cc);
BOTW_EXPORT(0x0421339c, &sead::allocFromFixedHeap_0421339c);

} // namespace sead
