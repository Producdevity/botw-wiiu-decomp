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
[[maybe_unused]] constexpr u32 kGx2QueryBeginAddr = 0x040046e0u;
[[maybe_unused]] constexpr u32 kGx2QueryEndAddr = 0x040046f0u;
[[maybe_unused]] constexpr u32 kGx2SetGeometryUniformBlockAddr = 0x04004818u;
[[maybe_unused]] constexpr u32 kGx2SetPixelUniformBlockAddr = 0x04004848u;
[[maybe_unused]] constexpr u32 kGx2SetVertexUniformBlockAddr = 0x04004918u;
[[maybe_unused]] constexpr u32 kOsGetThreadSpecificAddr = 0x040050c0u;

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

[[maybe_unused]] inline void writeGuestU16(u32 addr, u16 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u16>>(addr) = val;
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

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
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

[[maybe_unused]] inline f32 signedWordToFloat(u32 word, f64 biasDouble) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(word ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - biasDouble);
}

[[maybe_unused]] inline f32 rsqrtFast(f32 x, u32 threeAddr, u32 halfAddr) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 halfEst = est * readGuestF32(halfAddr);
    const f32 sq = est * est;
    const f32 nr = std::fmaf(-sq, x, readGuestF32(threeAddr));
    return nr * halfEst;
}

[[maybe_unused]] inline f32 ppcFsel(f32 cond, f32 nonNegVal, f32 negVal) {
    return (cond >= 0.0f) ? nonNegVal : negVal;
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

[[maybe_unused]] inline void initDelegate(u8* slot, u8* owner, u32 baseVtbl, u32 fnAddr,
                                          u32 finalVtbl) {
    writePtr(slot + 0x04u, owner);
    writeU32(slot + 0x00u, baseVtbl);
    writeU16(slot + 0x08u, 0u);
    writeU16(slot + 0x0au, 0xffffu);
    writeU32(slot + 0x0cu, fnAddr);
    writeU32(slot + 0x00u, finalVtbl);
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

[[maybe_unused]] inline void bindUniformBlockEntry(const u8* entry, u32 bufPtr, u32 bufSize) {
    if (readS32(entry) == -1) {
        return;
    }
    const s32 pixelLoc = readS8(entry + 0x01u);
    if (pixelLoc != -1) {
        callVoid(kGx2SetPixelUniformBlockAddr, pixelLoc, bufSize, bufPtr);
    }
    const s32 vertexLoc = readS8(entry + 0x00u);
    if (vertexLoc != -1) {
        callVoid(kGx2SetVertexUniformBlockAddr, vertexLoc, bufSize, bufPtr);
    }
    const s32 geomLoc = readS8(entry + 0x02u);
    if (geomLoc != -1) {
        callVoid(kGx2SetGeometryUniformBlockAddr, geomLoc, bufSize, bufPtr);
    }
}

[[maybe_unused]] inline void matrix3ToQuat(u8* outQuatArg, const u8* mat, u32 strideWords) {
    const f32 m00 = readF32(mat + 0x00u);
    const f32 m01 = readF32(mat + 0x04u);
    const f32 m02 = readF32(mat + 0x08u);
    const f32 m10 = readF32(mat + strideWords * 4u + 0x00u);
    const f32 m11 = readF32(mat + strideWords * 4u + 0x04u);
    const f32 m12 = readF32(mat + strideWords * 4u + 0x08u);
    const f32 m20 = readF32(mat + strideWords * 8u + 0x00u);
    const f32 m21 = readF32(mat + strideWords * 8u + 0x04u);
    const f32 m22 = readF32(mat + strideWords * 8u + 0x08u);

    const f32 cOne = readGuestF32(0x102cd228u);
    const f32 cQuarter = readGuestF32(0x102cd230u);
    const f32 cHalf = readGuestF32(0x102cd234u);
    const f32 cZero = readGuestF32(0x102cd22cu);

    const f32 diagW = cQuarter * (m00 + m11 + m22 + cOne);
    const f32 diagX = std::fmaf(-cHalf, m11 + m22, diagW);
    const f32 diagZ = std::fmaf(-cHalf, m00 + m11, diagW);
    const f32 diagY = std::fmaf(-cHalf, m22 + m00, diagW);

    enum class QuatAxis { X, Y, Z, W };
    QuatAxis axis = QuatAxis::Z;
    if (diagW <= diagX) {
        if (diagY < diagX) {
            if (diagZ < diagX) {
                axis = QuatAxis::X;
            }
        } else if (diagZ < diagY) {
            axis = QuatAxis::Y;
        }
    } else if (diagY < diagW) {
        if (diagZ < diagW) {
            axis = QuatAxis::W;
        }
    } else if (diagZ < diagY) {
        axis = QuatAxis::Y;
    }

    botw::GuestLocal<std::array<u8, 16>> quatBuf;
    u8* const q = quatBuf.ptr()->data();

    switch (axis) {
    case QuatAxis::X: {
        f32 inv = cZero;
        if (cZero < diagX) {
            inv = rsqrtFast(diagX, 0x102cd238u, 0x102cd234u);
        }
        const f32 scale = inv * cQuarter;
        writeF32(q + 0x00u, diagX * inv);
        writeF32(q + 0x04u, (m01 + m10) * scale);
        writeF32(q + 0x08u, (m02 + m20) * scale);
        writeF32(q + 0x0cu, (m21 - m12) * scale);
        break;
    }
    case QuatAxis::W: {
        f32 inv = cZero;
        if (cZero < diagW) {
            inv = rsqrtFast(diagW, 0x102cd238u, 0x102cd234u);
        }
        const f32 scale = inv * cQuarter;
        writeF32(q + 0x00u, (m21 - m12) * scale);
        writeF32(q + 0x04u, (m02 - m20) * scale);
        writeF32(q + 0x08u, (m10 - m01) * scale);
        writeF32(q + 0x0cu, diagW * inv);
        break;
    }
    case QuatAxis::Y: {
        f32 inv = cZero;
        if (cZero < diagY) {
            inv = rsqrtFast(diagY, 0x102cd238u, 0x102cd234u);
        }
        const f32 scale = inv * cQuarter;
        writeF32(q + 0x00u, (m10 + m01) * scale);
        writeF32(q + 0x04u, diagY * inv);
        writeF32(q + 0x08u, (m12 + m21) * scale);
        writeF32(q + 0x0cu, (m02 - m20) * scale);
        break;
    }
    case QuatAxis::Z: {
        f32 inv = cZero;
        if (cZero < diagZ) {
            inv = rsqrtFast(diagZ, 0x102cd238u, 0x102cd234u);
        }
        const f32 scale = inv * cQuarter;
        writeF32(q + 0x00u, (m20 + m02) * scale);
        writeF32(q + 0x04u, (m21 + m12) * scale);
        writeF32(q + 0x08u, diagZ * inv);
        writeF32(q + 0x0cu, (m10 - m01) * scale);
        break;
    }
    }
    callVoid(0x034d0288u, outQuatArg, q);
}

[[maybe_unused]] inline void mat3FromCallToQuat(u8* outObj, u8* val_1, u8* val_2, u8* val_3,
                                                u32 matFnAddr) {
    botw::GuestLocal<std::array<u8, 36>> matBuf;
    u8* const m = matBuf.ptr()->data();
    callVoid(matFnAddr, m, outObj + 0x10u, outObj + 0x1cu, val_1, val_2, val_3);

    const f32 m00 = readF32(m + 0x00u);
    const f32 m01 = readF32(m + 0x04u);
    const f32 m02 = readF32(m + 0x08u);
    const f32 m10 = readF32(m + 0x0cu);
    const f32 m11 = readF32(m + 0x10u);
    const f32 m12 = readF32(m + 0x14u);
    const f32 m20 = readF32(m + 0x18u);
    const f32 m21 = readF32(m + 0x1cu);
    const f32 m22 = readF32(m + 0x20u);

    const f32 cOne = readGuestF32(0x1030586cu);
    const f32 cZero = readGuestF32(0x10305870u);
    const f32 cHalf = readGuestF32(0x10305970u);
    const f32 cQuarter = readGuestF32(0x1030599cu);

    const f32 diagW = cQuarter * (m00 + m11 + m22 + cOne);
    const f32 diagX = std::fmaf(-cHalf, m11 + m22, diagW);
    const f32 diagZ = std::fmaf(-cHalf, m22 + m00, diagW);
    const f32 diagY = std::fmaf(-cHalf, m00 + m11, diagW);

    enum class QuatAxis { X, Y, Z, W };
    QuatAxis axis = QuatAxis::Y;
    if (diagW <= diagX) {
        if (diagZ < diagX) {
            if (diagY < diagX) {
                axis = QuatAxis::X;
            }
        } else if (diagY < diagZ) {
            axis = QuatAxis::Z;
        }
    } else if (diagZ < diagW) {
        if (diagY < diagW) {
            axis = QuatAxis::W;
        }
    } else if (diagY < diagZ) {
        axis = QuatAxis::Z;
    }

    switch (axis) {
    case QuatAxis::X: {
        f32 inv = cZero;
        if (cZero < diagX) {
            inv = rsqrtFast(diagX, 0x10305974u, 0x10305970u);
        }
        const f32 scale = inv * cQuarter;
        writeF32(outObj + 0x00u, diagX * inv);
        writeF32(outObj + 0x0cu, (m21 - m12) * scale);
        writeF32(outObj + 0x04u, (m01 + m10) * scale);
        writeF32(outObj + 0x08u, (m02 + m20) * scale);
        break;
    }
    case QuatAxis::W: {
        f32 inv = cZero;
        if (cZero < diagW) {
            inv = rsqrtFast(diagW, 0x10305974u, 0x10305970u);
        }
        const f32 scale = inv * cQuarter;
        writeF32(outObj + 0x00u, (m21 - m12) * scale);
        writeF32(outObj + 0x04u, (m02 - m20) * scale);
        writeF32(outObj + 0x0cu, diagW * inv);
        writeF32(outObj + 0x08u, (m10 - m01) * scale);
        break;
    }
    case QuatAxis::Z: {
        f32 inv = cZero;
        if (cZero < diagZ) {
            inv = rsqrtFast(diagZ, 0x10305974u, 0x10305970u);
        }
        const f32 scale = inv * cQuarter;
        writeF32(outObj + 0x04u, diagZ * inv);
        writeF32(outObj + 0x0cu, (m02 - m20) * scale);
        writeF32(outObj + 0x08u, (m12 + m21) * scale);
        writeF32(outObj + 0x00u, (m10 + m01) * scale);
        break;
    }
    case QuatAxis::Y: {
        f32 inv = cZero;
        if (cZero < diagY) {
            inv = rsqrtFast(diagY, 0x10305974u, 0x10305970u);
        }
        const f32 scale = inv * cQuarter;
        writeF32(outObj + 0x0cu, (m10 - m01) * scale);
        writeF32(outObj + 0x00u, (m20 + m02) * scale);
        writeF32(outObj + 0x08u, diagY * inv);
        writeF32(outObj + 0x04u, (m21 + m12) * scale);
        break;
    }
    }
}

[[maybe_unused]] inline u8* createActionWrapperCommon(u8* val_1, u8* val_2, u32 strAddr, u32 vtbl20,
                                                      u32 vtbl238, u32 vtbl18c, u32 vtbl220) {
    u8* const arg1Resolved = callPtr(0x037d36f8u, val_1);
    u32 lockState = 1u;
    if (arg1Resolved != nullptr) {
        lockState = callU32(0x030aa420u, readGuestPtr(0x1046c8b0u), arg1Resolved);
    }
    botw::GuestLocal<std::array<u8, 4>> outFlag;
    u8* const mem = callPtr(0x0308e5f8u, 0x248u, arg1Resolved, val_2, outFlag.ptr()->data());
    u8* result = nullptr;
    if (mem != nullptr) {
        botw::GuestLocal<GuestSafeString> nameStr;
        nameStr->cstr = strAddr;
        nameStr->vtbl = kSafeStringVtblAddr;
        callVoid(0x03ad3140u, mem, nameStr.ptr(), 0u);
        writeU32(mem + 0x190u, 0x1cu);
        writeU32(mem + 0x20u, 0x1030c550u);
        writeU32(mem + 0x18cu, 0x1030beb8u);
        initFixedSafeString(mem + 0x194u, 0x80u, 0x1030bd08u, 0x1030bd38u);

        u8* const inner = mem + 0x220u;
        callVoid(0x037e591cu, inner);
        writeU32(mem + 0x20u, vtbl20);
        writeU32(mem + 0x238u, vtbl238);
        writeU32(mem + 0x18cu, vtbl18c);
        writeU32(mem + 0x220u, vtbl220);
        initZeroPair(mem + 0x240u);
        result = inner;
    }
    if (lockState != 1u) {
        callVoid(0x030aa420u, readGuestPtr(0x1046c8b0u), lockState);
    }
    return result;
}

[[maybe_unused]] inline void drawSubMeshPassCommon(u8* self, u8* drawCtx, s32 shapeIdx,
                                                   const u8* meshNode) {
    u8* slotPtr = readPtr(self + 0x44u);
    if (readU32(self + 0x40u) > 10u) {
        slotPtr += 10u * 4u;
    }
    const u8* const shapeTable = readPtr(readPtr(slotPtr));
    u8* shape;
    if (shapeIdx < 1) {
        shape = readPtr(shapeTable + 0x08u);
    } else {
        shape = readPtr(shapeTable + 0x10u);
        if (static_cast<u32>(shapeIdx - 1) < readU32(shapeTable + 0x0cu)) {
            shape += shapeIdx * 0xac - 0xac;
        }
    }
    callVoid(0x03a7ad10u, shape, drawCtx, 1u);

    const u8* ubEntry = readPtr(shape + 0x3cu);
    if (readU32(shape + 0x38u) > 2u) {
        ubEntry += 24u;
    }
    const u8* const ownerUb = readPtr(self + 0x4acu);
    bindUniformBlockEntry(ubEntry, readU32(ownerUb + 0x08u), readU32(ownerUb + 0x04u));

    const u8* ubEntry2 = readPtr(shape + 0x3cu);
    if (readU32(shape + 0x38u) > 3u) {
        ubEntry2 += 36u;
    }
    bindUniformBlockEntry(ubEntry2, readU32(meshNode + 0x58u), readU32(meshNode + 0x54u));

    const u8* const subNode = readPtr(meshNode + 0xbcu);
    if (subNode != nullptr && ((readU8(subNode) >> 3u) & 1u) != 0u) {
        u8* passObj = readPtr(shape + 0x4cu);
        if (readU32(shape + 0x48u) > 6u) {
            passObj += 0x48u;
        }
        callVoid(0x03a833ecu, subNode + 0x4cu, drawCtx, passObj, 0xffffffffu, 0u);
    }
}

} // namespace

namespace ksys {

void drawWorldTileQuad03691f84(u8* drawCtx, const u8* tileDesc, u32 unusedArg2, const u8* minVec,
                               const u8* maxVec, u32 mipShift) {
    (void)unusedArg2;
    const u8* const mgr = readGuestPtr(0x1047bf14u);
    const u8* const shapeMgr = readPtr(readPtr(readPtr(mgr + 0x2c0u) + 0x260u));
    const u8* const arr = readPtr(shapeMgr + 0x18u);
    const u32 count = readU32(shapeMgr + 0x14u);
    const u8* const arr1 = (count > 1u) ? (arr + 0x1cu) : arr;
    const u8* const arr2 = (count > 2u) ? (arr + 0x38u) : arr;
    const u32 bit = (static_cast<u32>(readU8(tileDesc)) >> 3u) & 1u;
    const u32 idx = static_cast<u32>(readU16(arr + 0x18u)) * (bit ^ 1u) +
                    static_cast<u32>(readU16(arr1 + 0x18u)) +
                    static_cast<u32>(readU16(arr2 + 0x18u));

    const u8* shape;
    if (idx == 0u) {
        shape = readPtr(shapeMgr + 0x08u);
    } else {
        shape = readPtr(shapeMgr + 0x10u);
        if (idx - 1u < readU32(shapeMgr + 0x0cu)) {
            shape += idx * 0xacu - 0xacu;
        }
    }

    const u32 shift = mipShift & 0x3fu;
    const s32 texDiv = (shift < 32u) ? (static_cast<s32>(readU16(tileDesc + 0x08u)) >> shift) : 0;
    const u64 texDivBits =
        (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(static_cast<u32>(texDiv));
    const f32 denom = static_cast<f32>(std::bit_cast<f64>(texDivBits) - readGuestF64(0x103043b0u));
    const f32 tileExtent = readGuestF32(0x103042c4u);
    const f32 step = tileExtent / denom;

    const f64 bias = readGuestF64(0x103042b8u);
    const f32 zeroThresh = readGuestF32(0x10304240u);

    const f32 scaledMinX = readF32(minVec + 0x00u) / step;
    u32 qMinX = static_cast<u32>(ppcFctiwz(static_cast<f64>(scaledMinX)));
    if (signedWordToFloat(qMinX, bias) != scaledMinX && scaledMinX < zeroThresh) {
        qMinX -= 1u;
    }

    const f32 scaledMinY = readF32(minVec + 0x04u) / step;
    u32 qMinY = static_cast<u32>(ppcFctiwz(static_cast<f64>(scaledMinY)));
    const f32 minX = signedWordToFloat(qMinX, bias) * step;
    if (signedWordToFloat(qMinY, bias) != scaledMinY && scaledMinY < zeroThresh) {
        qMinY -= 1u;
    }

    const f32 scaledMaxX = readF32(maxVec + 0x00u) / step;
    u32 qMaxX = static_cast<u32>(ppcFctiwz(static_cast<f64>(scaledMaxX)));
    const f32 minY = signedWordToFloat(qMinY, bias) * step;
    if (signedWordToFloat(qMaxX, bias) != scaledMaxX && zeroThresh <= scaledMaxX) {
        qMaxX += 1u;
    }

    const f32 scaledMaxY = readF32(maxVec + 0x04u) / step;
    u32 qMaxY = static_cast<u32>(ppcFctiwz(static_cast<f64>(scaledMaxY)));
    if (signedWordToFloat(qMaxY, bias) != scaledMaxY && zeroThresh <= scaledMaxY) {
        qMaxY += 1u;
    }

    const f32 maxY = signedWordToFloat(qMaxY, bias) * step;
    const f32 height = maxY - minY;
    const f32 width = signedWordToFloat(qMaxX, bias) * step - minX;

    botw::GuestLocal<std::array<u8, 16>> rectUniformA;
    u8* const rectA = rectUniformA.ptr()->data();
    writeF32(rectA + 0x00u, width);
    writeF32(rectA + 0x04u, height);
    writeF32(rectA + 0x08u, (width + (minX + minX)) - tileExtent);
    writeF32(rectA + 0x0cu, -((height + (minY + minY)) - tileExtent));

    botw::GuestLocal<std::array<u8, 16>> rectUniformB;
    u8* const rectB = rectUniformB.ptr()->data();
    writeF32(rectB + 0x00u, width);
    writeF32(rectB + 0x04u, height);
    writeF32(rectB + 0x08u, minX);
    writeF32(rectB + 0x0cu, minY);

    u8* ubSlot = readPtr(shape + 0x34u);
    if (readS32(ubSlot) != -1) {
        callVoid(0x03a788f8u, ubSlot, drawCtx, 4u, rectA);
        ubSlot = readPtr(shape + 0x34u);
    }
    if (readU32(shape + 0x30u) > 1u) {
        ubSlot += 12u;
    }
    if (readS32(ubSlot) != -1) {
        callVoid(0x03a788f8u, ubSlot, drawCtx, 4u, rectB);
    }
    const u8* const drawMgr = readGuestPtr(0x1047ebc0u);
    if (readU32(drawMgr + 0x1d8u) != 0u) {
        callVoid(kGx2DrawIndexedEx2Addr, readU32(drawMgr + 0x1c8u), readU32(drawMgr + 0x1d8u),
                 readU32(drawMgr + 0x1c4u), readU32(drawMgr + 0x1ccu) + readU32(drawMgr + 0x1d0u),
                 0u, 1u, 0u);
    }
}

void mat33ToQuat034d02ac(u8* outQuatArg, const u8* mat33) { matrix3ToQuat(outQuatArg, mat33, 3u); }

void mat34ToQuat034d0640(u8* outQuatArg, const u8* mat34) { matrix3ToQuat(outQuatArg, mat34, 4u); }

void dispatchModelMaterialPhase039ab208(u8* self, u32 phase, u8* entry) {
    const u32 slotIdx = static_cast<u32>(readU8(entry + 0x18u));
    u8* slot = readPtr(self + 0x9cu);
    if (slotIdx < readU32(self + 0x98u)) {
        slot += slotIdx * 0x244u;
    }
    u8* const targetObj = readPtr(entry + 0x14u);
    if (phase == 0u) {
        if ((readU8(slot + 0x02u) & 1u) == 0u) {
            callVoid(0x03b25d30u, readPtr(self + 0x4708u), targetObj, readU8(slot));
            writeU16(entry + 0x26u, readU16(entry + 0x26u) | 1u);
            writeU8(slot + 0x02u, readU8(slot + 0x02u) | 1u);
        }
        return;
    }
    if (phase == 1u) {
        callVoid(0x039d1b30u, self + 0x28d8u, targetObj, slotIdx, readPtr(self + 0x2d18u));
        callVoid(0x039a8ac8u, self, targetObj, slot, 0u);
        return;
    }
    if (phase < 3u) {
        u8* const resMgr = readPtr(self + 0x2d18u);
        u8* resEntry = readPtr(resMgr + 0x08u);
        if (static_cast<u32>(readU8(slot)) < readU32(resMgr + 0x04u)) {
            resEntry += static_cast<u32>(readU8(slot)) * 0x3444u;
        }
        u8* const modelRes = readPtr(resEntry + 0x2e5cu);
        callVoid(0x039dfb3cu, self + 0x1240u, targetObj, slot, 0u);
        writePtr(entry + 0x74u, modelRes + 0x2e4cu);

        const u32 subIdx = static_cast<u32>(readU8(slot));
        u8* subArr = readPtr(self + 0x15f8u);
        const u32 subCount = readU32(self + 0x15f4u);
        const u8 flag = (subIdx < subCount) ? readU8(subArr + subIdx * 0x122cu + 0x360u)
                                            : readU8(subArr + 0x360u);
        if (flag != 0u) {
            if (subIdx < subCount) {
                subArr += subIdx * 0x122cu;
            }
            if (readU8(subArr + 0x360u) != 0u) {
                u8* const linkPtr = subArr + 0x6c0u;
                writePtr(slot + 0x10u, linkPtr);
                writePtr(slot + 0x14u, linkPtr);
                writePtr(entry + 0x38u, linkPtr);
                writePtr(entry + 0x34u, linkPtr);
            }
        }

        callVoid(0x039cfa10u, self + 0x28d8u, targetObj, slot, resMgr, self + 0x1240u);
        callVoid(0x039a9d28u, self, targetObj, readU8(slot), 5u);
        u32 extra = 0u;
        if (callS32(0x039d3bbcu, self + 0x3bd0u) != 0) {
            extra = readU32(self + 0x3f64u);
        }
        callVoid(0x03978418u, modelRes, targetObj, readU8(slot), extra);
        callVoid(0x03976bacu, modelRes, targetObj, 1u);
        callVoid(0x0399a190u, entry, readU32(modelRes + 0x04u));
        callVoid(0x030c0b7cu, entry + 0x11cu, targetObj);
        return;
    }
    if (phase != 3u) {
        return;
    }
    const u8* const resMgr = readPtr(self + 0x2d18u);
    u8* resEntry = readPtr(resMgr + 0x08u);
    if (static_cast<u32>(readU8(slot)) < readU32(resMgr + 0x04u)) {
        resEntry += static_cast<u32>(readU8(slot)) * 0x3444u;
    }
    u8* const modelRes = readPtr(resEntry + 0x2e5cu);
    callVoid(0x0399c258u, slot, 0x10u, modelRes + 0x2e4cu);
    callVoid(0x0399c258u, slot, 4u, modelRes + 0x29ccu);
    callVoid(0x0399c258u, slot, 0x16u, modelRes + 0x2b4cu);
    callVoid(0x0399c258u, slot, 5u, modelRes + 0x26ccu);
    callVoid(0x0399c258u, slot, 7u, modelRes + 0x2cccu);

    botw::GuestLocal<GuestSafeString> nameStr;
    nameStr->cstr = 0x1034bf48u;
    nameStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x039787c4u, modelRes, targetObj, nameStr.ptr());
    callVoid(0x039a9d28u, self, targetObj, readU8(slot), 1u);
    callVoid(0x039b1ce8u, self + 0x2b28u, targetObj, slot, 1u);
    callVoid(0x039a9d28u, self, targetObj, readU8(slot), 7u);
    callVoid(0x039b2480u, self + 0x2b28u, targetObj, slot);
    callVoid(0x039787b4u, modelRes, targetObj, readU8(slot));
    callVoid(0x03976bacu, modelRes, targetObj, 1u);
}

void initDebugPaletteGlobals039234a4() {
    writeGuestU32(0x105952c4u, readGuestU32(0x1033958cu));
    writeGuestU32(0x105952ccu, readGuestU32(0x10339590u));
    writeGuestU32(0x105952d4u, readGuestU32(0x10339594u));
    writeGuestU32(0x105952c8u, readGuestU32(0x10339424u));
    writeGuestU32(0x105952dcu, readGuestU32(0x1033959cu));
    writeGuestU32(0x105952d0u, readGuestU32(0x1033941cu));
    writeGuestU16(0x105952e8u, 0x0333u);
    writeGuestU32(0x105952d8u, readGuestU32(0x10339598u));
    writeGuestU32(0x10595310u, readGuestU32(0x103395a0u));
    writeGuestU32(0x10595318u, readGuestU32(0x103395a8u));
    writeGuestU32(0x10595320u, readGuestU32(0x103395acu));
    writeGuestU32(0x105952e0u, readGuestU32(0x10339584u));
    writeGuestU32(0x1059532cu, readGuestU32(0x103393c8u));
    writeGuestU32(0x105952e4u, readGuestU32(0x10339588u));
    writeGuestU32(0x1059531cu, readGuestU32(0x103393c8u));
    writeGuestU32(0x10595314u, readGuestU32(0x103395a4u));
    writeGuestU8(0x105952ecu, 0x40u);
    writeGuestU32(0x10595324u, readGuestU32(0x103395b0u));
    writeGuestU8(0x105952edu, 0x40u);
    writeGuestU8(0x105952eeu, 0x40u);
    writeGuestU8(0x105952efu, 0xffu);
    writeGuestU32(0x10595328u, readGuestU32(0x103395b4u));

    writeGuestU8(0x105952f1u, 0x00u);
    writeGuestU8(0x105952f2u, 0x00u);
    writeGuestU8(0x105952f3u, 0xffu);
    writeGuestU8(0x105952f0u, 0xffu);

    writeGuestU8(0x105952f6u, 0x00u);
    writeGuestU8(0x105952f7u, 0xffu);
    writeGuestU8(0x105952f5u, 0x80u);
    writeGuestU8(0x105952f4u, 0xffu);

    writeGuestU8(0x105952fau, 0x00u);
    writeGuestU8(0x105952fbu, 0xffu);
    writeGuestU8(0x105952f9u, 0x80u);
    writeGuestU8(0x105952f8u, 0xffu);

    writeGuestU8(0x105952feu, 0x00u);
    writeGuestU8(0x105952fdu, 0xffu);
    writeGuestU8(0x105952fcu, 0xffu);
    writeGuestU8(0x105952ffu, 0xffu);

    writeGuestU8(0x10595302u, 0x00u);
    writeGuestU8(0x10595300u, 0x80u);
    writeGuestU8(0x10595303u, 0xffu);
    writeGuestU8(0x10595301u, 0x80u);

    writeGuestU8(0x10595304u, 0x80u);
    writeGuestU8(0x10595305u, 0x80u);
    writeGuestU8(0x10595307u, 0xffu);
    writeGuestU8(0x10595306u, 0x40u);

    writeGuestU8(0x10595308u, 0x40u);
    writeGuestU8(0x1059530au, 0x80u);
    writeGuestU8(0x1059530bu, 0xffu);
    writeGuestU8(0x10595309u, 0x80u);

    writeGuestU8(0x1059530cu, 0x00u);
    writeGuestU8(0x1059530eu, 0x80u);
    writeGuestU8(0x1059530fu, 0xffu);
    writeGuestU8(0x1059530du, 0x80u);
}

u8* createActionWrapperA03723778(u8* unused, u8* val_1, u8* val_2) {
    (void)unused;
    return createActionWrapperCommon(val_1, val_2, 0x1030c140u, 0x103169c0u, 0x10316a70u,
                                     0x10316a60u, 0x10316a80u);
}

u8* createActionWrapperB03728334(u8* unused, u8* val_1, u8* val_2) {
    (void)unused;
    return createActionWrapperCommon(val_1, val_2, 0x1030bc90u, 0x102f2130u, 0x102f21d8u,
                                     0x102f21c8u, 0x102f21e8u);
}

u32 switchPhysicsBody0344f3d8(u8* self, s32 enable, u32 bodyIdx) {
    u32 activeBit = (readU32(self + 0xe8u) >> 16u) & 1u;
    if (activeBit == 0u) {
        if (callS32(0x03486c1cu, readPtr(self + 0x04u)) != 0) {
            return 0u;
        }
        activeBit = (readU32(self + 0xe8u) >> 16u) & 1u;
    }

    if ((enable == 0 && activeBit == 0u) || (enable != 0 && activeBit != 0u)) {
        if (bodyIdx == readU32(self + 0x1e0u) || static_cast<s32>(bodyIdx) < 0) {
            return 0u;
        }
    } else if (static_cast<s32>(bodyIdx) < 0) {
        bodyIdx = readU32(self + 0x1e0u);
    }

    if (readS32(readPtr(self + 0x18u)) <= static_cast<s32>(bodyIdx)) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 48>> xformBuf;
    u8* const xform = xformBuf.ptr()->data();

    if (enable == 0) {
        if (readU32(self + 0x1e0u) != bodyIdx) {
            callVoid(0x0344a798u, self, bodyIdx, 0u);
        }
        if (readPtr(self + 0x230u) == nullptr) {
            return 0u;
        }
        callVoid(0x03488a30u, readPtr(self + 0x230u), xform);
        callVoid(0x03486cd4u, readPtr(self + 0x04u), xform, 1u);
        callVoid(0x0344b864u, self);
        callVoid(0x03485e4cu, readPtr(self + 0x04u));
        callVoid(0x03485f68u, readPtr(self + 0x230u));
        const u32 flags = readU32(self + 0xe8u);
        writeU32(self + 0x230u, 0u);
        writeU32(self + 0xe8u, flags & 0xfffeffffu);
        return 1u;
    }

    if (readU32(self + 0x1e0u) != bodyIdx) {
        callVoid(0x0344a798u, self, bodyIdx, 0u);
    }
    u8* slot = readPtr(self + 0x22cu);
    if (bodyIdx < readU32(self + 0x228u)) {
        slot += bodyIdx * 4u;
    }
    writePtr(self + 0x230u, readPtr(slot));
    callVoid(0x0344e6a0u, self, xform);
    callVoid(0x03485f68u, readPtr(self + 0x04u));
    callVoid(0x03486cd4u, readPtr(self + 0x230u), xform, 1u);
    callVoid(0x03485e4cu, readPtr(self + 0x230u));
    writeU32(self + 0xe8u, readU32(self + 0xe8u) | 0x10000u);
    return 1u;
}

u8* constructSoundResource0397a5e4(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0xbd0u)) == nullptr) {
        return nullptr;
    }

    callVoid(0x03979160u, self);
    writeU32(self + 0x0cu, 0x10348614u);
    writeU32(self + 0x10u, 0x103486d4u);
    writeU32(self + 0xb84u, 0u);

    u8* const loader = self + 0xb88u;
    callVoid(0x030a594cu, loader);
    writeU32(loader + 0x14u, kSafeStringVtblAddr);
    writeU32(loader + 0x10u, 0x1034847cu);
    writeU32(loader + 0x1cu, 0u);
    writeU32(loader + 0x18u, 0u);
    writeU32(loader + 0x0cu, 0x1036d95cu);
    writeU32(loader + 0x20u, 1u);
    writeU32(loader + 0x30u, 0u);
    writeU32(loader + 0x24u, 0x103484a0u);
    writeU16(loader + 0x2cu, 0u);
    writeU16(loader + 0x2eu, 0u);
    writeU32(loader + 0x28u, 0u);
    writeU32(loader + 0x24u, 0x103484b8u);

    writeU8(self + 0xbccu, 0xffu);
    writeU8(self + 0xbcdu, 0u);
    writeU32(self + 0xba4u, 0xffffff9cu);

    initDelegate(self + 0xbacu, self, 0x103484a0u, 0x0397a94cu, 0x10348590u);

    botw::GuestLocal<GuestSafeString> extStr;
    extStr->cstr = 0x103485fcu;
    extStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x030b0cb8u, self + 0xb98u, extStr.ptr());
    writeU32(self + 0xba0u, 1u);
    return self;
}

u8* constructClothSubObj03550f20(u8* self, const u8* spec) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x190u)) == nullptr) {
        return nullptr;
    }

    const u32 typeId = readU32(spec + 0x00u);
    writeU32(self + 0x08u, typeId);
    writeU8(self + 0x04u, 0u);
    writeU32(self + 0x00u, 0x102e0c80u);

    botw::GuestLocal<std::array<u8, 4>> argWord;
    writeU32(argWord.ptr()->data(), readU32(spec + 0x04u));
    callVoid(0x03548524u, self + 0x0cu, argWord.ptr()->data());
    writeU32(self + 0x00u, 0x102e0cf8u);
    writeU32(self + 0x0cu, 0x102e0d70u);

    writeU32(self + 0x140u, 0u);
    writeU32(self + 0x134u, 0u);
    writeU32(self + 0x13cu, 5u);
    writeU32(self + 0x144u, 0xffffffffu);
    writeU32(self + 0x138u, 5u);
    writeU32(self + 0x0cu, 0x102e0f08u);
    writeU32(self + 0x00u, 0x102e0e80u);

    initZeroPair(self + 0x148u);
    writeU32(self + 0x150u, 0u);
    initZeroPair(self + 0x154u);
    writeU32(self + 0x15cu, 0u);
    writeU32(self + 0x160u, 0u);

    botw::GuestLocal<std::array<u8, 4>> initZero;
    writeU32(initZero.ptr()->data(), 0u);
    callVoid(0x03bb5df0u, self + 0x164u, initZero.ptr()->data(), readGuestF32(0x102e0df8u));
    writeU32(self + 0x188u, 0xffffffffu);
    writeU8(self + 0x18cu, 0u);

    const u32 kind = readU32(spec + 0x00u);
    if (kind > 0x15u) {
        u32 nameAddr = 0u;
        if (kind < 0x1au) {
            nameAddr = readGuestU32(kind * 4u + 0x102e0db0u);
        } else if (kind == 0x22u) {
            nameAddr = 0x102e0e18u;
        } else {
            return self;
        }
        botw::GuestLocal<GuestSafeString> nameStr;
        nameStr->cstr = nameAddr;
        nameStr->vtbl = kSafeStringVtblAddr;
        callVoid(0x03550b98u, self, spec, nameStr.ptr());
    }
    return self;
}

void applyMaterialEffect03376754(u8* unusedSelf, u8* handle, u8* outValA, u8* outValB, f32 dist,
                                 f32 angle, f32 coeffA, f32 coeffB) {
    (void)unusedSelf;
    if (handle == nullptr) {
        return;
    }

    const f32 minVal = readGuestF32(0x102b69dcu);
    const f32 normScale = readGuestF32(0x1046ddc4u);
    if (!(normScale > minVal)) {
        return;
    }

    const f32 maxVal = readGuestF32(0x102b69f8u);
    if (angle < maxVal) {
        const f32 diff = maxVal - angle;
        const f32 diffSq = diff * diff;
        f32 valA = minVal;
        f32 valB = maxVal;
        if (!(dist < minVal)) {
            f32 t = dist / normScale;
            if (t < minVal) {
                t = minVal;
            } else if (maxVal < t) {
                t = maxVal;
            }
            const f32 linear = std::fmaf(readGuestF32(0x1046ddccu), t, readGuestF32(0x1046ddc8u));
            valA = (t * t * coeffA) * diffSq;
            valB = linear * coeffB;
        }

        u8* target = readPtr(handle + 0x00u);
        if (target != nullptr) {
            const u32 expectedId = readU32(handle + 0x04u);
            if (readU32(target + 0x0cu) == expectedId) {
                if (readU32(target + 0x0cu) == expectedId) {
                    writeF32(target + 0x58u, ppcFsel(valA, valA, minVal));
                    writeU16(target + 0x54u, readU16(target + 0x54u) | 1u);
                    writeU16(target + 0x56u, readU16(target + 0x56u) | 1u);
                    target = readPtr(handle + 0x00u);
                }
                if (target != nullptr && readU32(target + 0x0cu) == expectedId) {
                    writeF32(target + 0x64u, ppcFsel(valB, valB, minVal));
                    writeU16(target + 0x54u, readU16(target + 0x54u) | 4u);
                    writeU16(target + 0x56u, readU16(target + 0x56u) | 4u);
                }
            }
        }
        if (outValA != nullptr) {
            writeF32(outValA, valA);
        }
        if (outValB != nullptr) {
            writeF32(outValB, valB);
        }
        return;
    }

    u8* target = readPtr(handle + 0x00u);
    if (target != nullptr) {
        const u32 expectedId = readU32(handle + 0x04u);
        if (readU32(target + 0x0cu) == expectedId) {
            writeF32(target + 0x58u, minVal);
            writeU16(target + 0x54u, readU16(target + 0x54u) | 1u);
            writeU16(target + 0x56u, readU16(target + 0x56u) | 1u);
            target = readPtr(handle + 0x00u);
        }
        if (target != nullptr && readU32(target + 0x0cu) == expectedId) {
            writeF32(target + 0x64u, maxVal);
            writeU16(target + 0x54u, readU16(target + 0x54u) | 4u);
            writeU16(target + 0x56u, readU16(target + 0x56u) | 4u);
        }
    }
    if (outValA != nullptr) {
        writeF32(outValA, minVal);
    }
    if (outValB != nullptr) {
        writeF32(outValB, maxVal);
    }
}

u8* constructNetworkMgr033c839c(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x160u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0x102bccacu);
    callVoid(0x030bb49cu, self + 0x04u);
    writeU32(self + 0x40u, 0u);
    writeU32(self + 0x44u, 0u);
    writeU32(self + 0x54u, 0u);
    writeU32(self + 0x48u, 0u);
    writeU32(self + 0x50u, 0xffffffffu);
    writeU32(self + 0x4cu, 0u);
    callVoid(0x033c80c4u, self + 0x58u);
    initZeroPair(self + 0xacu);
    callVoid(0x033c8180u, self + 0xb4u);
    initZeroPair(self + 0xc0u);
    callVoid(0x033c8258u, self + 0xc8u);
    callVoid(0x033c82c4u, self + 0x120u);
    initDelegate(self + 0x134u, self, 0x102bbe90u, 0x033d09a0u, 0x102bbf38u);
    initDelegate(self + 0x144u, self, 0x102bbe90u, 0x033d1770u, 0x102bbf38u);
    writeU32(self + 0x158u, 0u);
    writeU32(self + 0x154u, 0u);
    writeU32(self + 0x15cu, 0u);
    return self;
}

void initRevivalFlagHandle03137718(u8* self, s32 propagate) {
    u8* const flagName = callPtr(0x031375c8u, self);
    botw::GuestLocal<GuestSafeString> nameStr;
    if (callS32(0x03137628u, flagName) == 0) {
        writeU32(self + 0x2cu, 0xffffffffu);
        nameStr->cstr = toGuestAddr(flagName);
        nameStr->vtbl = kSafeStringVtblAddr;
        if (callS32(0x03395d00u, nameStr.ptr()) != 0) {
            botw::GuestLocal<GuestSafeString> gdtStr;
            gdtStr->cstr = toGuestAddr(flagName);
            gdtStr->vtbl = kSafeStringVtblAddr;
            const u32 handle =
                callU32(0x03204b94u, readGuestPtr(0x1046d5b0u), gdtStr.ptr(), self + 0x1cu);
            writeU32(self + 0x2cu, handle);
        }
    } else {
        botw::GuestLocal<std::array<u8, 4>> outIsNew;
        writeU8(outIsNew.ptr()->data(), 0u);
        writeU16(self + 0x06u, readU16(self + 0x06u) | 1u);
        nameStr->cstr = toGuestAddr(flagName);
        nameStr->vtbl = kSafeStringVtblAddr;
        const u32 handle = callU32(0x0311fdbcu, nameStr.ptr(), self, outIsNew.ptr()->data());
        writeU32(self + 0x2cu, handle);
        if (readU8(outIsNew.ptr()->data()) != 0u) {
            writeU16(self + 0x06u, readU16(self + 0x06u) | 2u);
        }
        nameStr->cstr = toGuestAddr(flagName);
        nameStr->vtbl = kSafeStringVtblAddr;
        if (callS32(0x0311f9b4u, nameStr.ptr()) != 0) {
            writeU16(self + 0x06u, readU16(self + 0x06u) | 4u);
        }
    }

    if (propagate != 0 && readPtr(self + 0x28u) != nullptr &&
        ((readU16(self + 0x06u) >> 1u) & 1u) == 0u) {
        u8* const linkA = callPtr(0x0313dde0u, readPtr(self + 0x28u), 0x15u);
        u8* targetA = (linkA != nullptr) ? readPtr(linkA) : nullptr;
        if (targetA != nullptr && (readU16(self + 0x06u) & 1u) != 0u) {
            if (((readU16(targetA + 0x06u) >> 1u) & 1u) == 0u) {
                writeU32(self + 0x2cu, readU32(targetA + 0x2cu));
            }
            return;
        }
        u8* const linkB = callPtr(0x0313dc30u, readPtr(self + 0x28u) + 0x20u, 0x15u);
        u8* const targetB = (linkB != nullptr) ? readPtr(linkB) : nullptr;
        if (targetB != nullptr && (readU16(targetB + 0x06u) & 1u) != 0u &&
            ((readU16(targetB + 0x06u) >> 1u) & 1u) == 0u) {
            writeU32(targetB + 0x2cu, readU32(self + 0x2cu));
        }
    }
}

f32 calcWaterWaveBlend035c6ef0(u8* self, u8* val_1, const u8* params) {
    const u32 id0 = callU32(0x035c66ccu, self, val_1, readU8(params + 0x00u));
    const u8* const node0 = callPtr(0x035c69f8u, self, id0);
    const u32 id1 = callU32(0x035c66ccu, self, val_1, readU8(params + 0x01u));
    const u8* const node1 = callPtr(0x035c69f8u, self, id1);

    const f32 zero = readGuestF32(0x102ea310u);
    const bool valid0 = (node0 != nullptr && zero < readF32(node0 + 0x124u));
    const bool valid1 = (node1 != nullptr && zero < readF32(node1 + 0x124u));

    const f32 valLow = readGuestF32(0x102ea39cu);
    const f32 valHigh = readGuestF32(0x102ea314u);

    if (valid0) {
        if (valid1) {
            const f32 start =
                (readS32(node0 + 0x134u) > 0 || readF32(node0 + 0x114u) < zero) ? valHigh : valLow;
            const f32 end =
                (readS32(node1 + 0x134u) < 1 && zero <= readF32(node1 + 0x114u)) ? valLow : valHigh;
            const u32 idxMinus1 = static_cast<u32>(static_cast<s32>(readU8(params + 0x02u)) - 1);
            const f32 t =
                signedWordToFloat(idxMinus1, readGuestF64(0x102ea7c0u)) / readGuestF32(0x102ea7b8u);
            return std::fmaf(end - start, t, start);
        }
        if (readS32(node0 + 0x134u) > 0) {
            return valHigh;
        }
        return (zero <= readF32(node0 + 0x114u)) ? valLow : valHigh;
    }

    if (!valid1) {
        return valLow;
    }
    if (readS32(node1 + 0x134u) > 0) {
        return valHigh;
    }
    return (zero <= readF32(node1 + 0x114u)) ? valLow : valHigh;
}

u8* constructSoundHolder03973aa8(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x8a4u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0x10348038u);
    writeU32(self + 0x04u, 0u);
    callVoid(0x0420cbd8u, self + 0x08u, 0x3cu, 0x20u, 0x03975ea0u);
    writeU32(self + 0x788u, 0u);
    writeU16(self + 0x78cu, 0u);
    writeU8(self + 0x790u, 4u);
    writeU16(self + 0x792u, 0u);
    writeU8(self + 0x791u, 2u);
    initZeroTriple(self + 0x794u);
    writeU32(self + 0x7a0u, 0u);
    writeU32(self + 0x7a4u, 0u);
    writeU32(self + 0x7a8u, 0u);
    initFixedSafeString(self + 0x7acu, 0x80u, 0x10347ea4u, 0x10347ed4u);
    callVoid(0x03aed0d4u, self + 0x838u, 0xeu);
    return self;
}

void triggerChemicalFire031979fc(u8* self, s32 flagA, s32 level, s32 flagB, s32 flagC, s32 flagD) {
    if (callS32(0x031a3fbcu, readPtr(self + 0x4cu), self) != 0) {
        u8* const playerInfo = readGuestPtr(0x1046d224u);
        if ((readU8(playerInfo + 0x64u) & 1u) != 0u) {
            callVoid(kOsGetThreadSpecificAddr, readU32(readGuestPtr(0x1046c920u) + 0x60u));
            if (self != playerInfo) {
                writeU8(playerInfo + 0x65u, 100u);
            }
        }
    }

    if (level < 1) {
        return;
    }
    if ((readU32(readPtr(self + 0x14u) + 0x19cu) & 1u) == 0u) {
        return;
    }
    if ((readU8(self + 0x86u) & 1u) == 1u) {
        return;
    }

    writeU8(self + 0x14au, static_cast<u8>(level));
    writeU8(self + 0x89u, 2u);

    const u8* const spec = readPtr(self + 0x14u);
    u32 bits =
        (flagB == 0) ? (readU32(self + 0x08u) & 0xffdfffffu) : (readU32(self + 0x08u) | 0x200000u);
    bits = (flagD == 0) ? (bits & 0xffbfffffu) : (bits | 0x400000u);
    writeU32(self + 0x08u, bits);
    writeU32(self + 0x13cu, readU32(spec + 0x20cu));

    const u8* const paramObj = readPtr(self + 0x50u);
    const u32 paramFlags = readU32(paramObj + 0x04u);
    const u32 timerInit = readGuestU32(0x1028c564u);
    writeGuestU32(0x1028c564u, timerInit);
    writeU32(self + 0x158u, timerInit);

    if (((paramFlags >> 6u) & 1u) == 0u || (paramFlags & 1u) == 0u) {
        writeU32(self + 0x144u, readU32(paramObj + 0x08u));
    } else {
        const f32 baseDur = readF32(paramObj + 0x08u);
        const f32 capDur = readGuestF32(0x1028c590u);
        writeF32(self + 0x144u, ppcFsel(baseDur - capDur, capDur, baseDur));
    }

    if (flagA != 0) {
        writeU32(self + 0x08u, readU32(self + 0x08u) | 0x100000u);
    }
    if (flagC != 0) {
        callVoid(0x03196a8cu, self, 0u);
    }
}

u8* constructSmallCacheObj035f7a94(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0xacu)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x00u, 0x102f68a0u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x1cu, 0u);
    initZeroTriple(self + 0x28u);
    initZeroTriple(self + 0x34u);
    initZeroTriple(self + 0x40u);
    writeU16(self + 0x4cu, 0u);
    writeU16(self + 0x4eu, 0u);
    initFixedSafeString(self + 0x50u, 0x10u, 0x102f68b0u, 0x102f68e0u);
    writeU32(self + 0x6cu, 0u);
    callVoid(0x030bb49cu, self + 0x70u);
    return self;
}

u8* constructPhysicsParamHolder031a762c(u8* self, const u8* spec) {
    const u32 tag = readU32(spec);
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x1acu)) == nullptr) {
        return nullptr;
    }

    callVoid(0x030bcba0u, self, readGuestPtr(0x1046c928u));
    writeU32(self + 0x160u, 0u);
    writeU32(self + 0x15cu, 0u);
    writeU32(self + 0x130u, 0x1028d4f4u);
    writeU32(self + 0x164u, 0u);
    writeU32(self + 0x168u, 0xffffffffu);
    writeU32(self + 0x16cu, 0xffffffffu);
    writeU32(self + 0x170u, 0u);
    writeU32(self + 0x174u, 0u);
    writeU32(self + 0x17cu, 0u);
    writeU32(self + 0x180u, 0u);
    writeU32(self + 0x178u, tag);

    callVoid(0x0308ed04u, self + 0x184u);
    writePtr(self + 0x194u, self);
    writeU8(self + 0x1a0u, 0u);
    writeU32(self + 0x198u, 0x1028d4c0u);
    writeU32(self + 0x19cu, 0x1028d4d0u);

    const u32 initVal = readGuestU32(0x1028d4e0u);
    writeU32(self + 0x1a8u, initVal);
    writeU32(self + 0x1a4u, initVal);
    writeU32(self + 0x164u, readU32(self + 0x164u) | 0x13u);

    u8* const mgr = readGuestPtr(0x1046d2dcu);
    if (mgr != nullptr) {
        callVoid(0x031a98fcu, mgr, self);
    }
    return self;
}

void updateGridRegion0329616c(u8* self, s32 active) {
    if ((readU32(self + 0xd0u) & 1u) == 0u) {
        return;
    }

    if ((readU32(self + 0xd0u) & 6u) == 6u && active != 0) {
        callVoid(0x03295144u, self);
        const f32 origin = readGuestF32(0x102a2a2cu);
        const f32 step = readGuestF32(0x102a2a30u);
        s32 cellX = ppcFctiwz(
            static_cast<f64>((readF32(self + 0x10u) - origin) / step + readGuestF32(0x102a2a34u)));
        if (cellX < 0) {
            cellX = 0;
        } else if (cellX > 0x12) {
            cellX = 0x12;
        }
        s32 cellZ = ppcFctiwz(
            static_cast<f64>((readF32(self + 0x14u) - origin) / step + readGuestF32(0x102a2a38u)));
        if (cellZ < 0) {
            cellZ = 0;
        } else if (cellZ > 0x0e) {
            cellZ = 0x0e;
        }
        if (readS32(self + 0x18u) != cellX || readS32(self + 0x1cu) != cellZ) {
            callVoid(0x032951ecu, self);
        }
    } else if (readU32(self + 0x18u) != readGuestU32(0x1054cdd0u) ||
               readU32(self + 0x1cu) != readGuestU32(0x1054cdd4u)) {
        callVoid(0x032944c8u, self);
    }

    if (readPtr(self + 0x44u) != nullptr) {
        callVoid(0x03295830u, self);
    }
}

u32 tryApplyChemicalTarget0319e714(u8* self, const u8* src, u32 unusedArg2, s32 notifyPlayer) {
    (void)unusedArg2;
    callVoid(0x03194b3cu, self);
    u8* const state = readPtr(self + 0x08u);
    f32 priority;
    if (readU32(state + 0x14u) != readU32(src + 0x170u) &&
        readF32(state + 0x18u) != (priority = readF32(src + 0x180u))) {
        if (priority <= readF32(state + 0x18u)) {
            return 0u;
        }
    } else {
        if (readU8(self + 0x16u) <= readU8(src + 0x16cu)) {
            return 0u;
        }
        priority = readF32(src + 0x180u);
    }

    writeF32(state + 0x18u, priority);
    writeU32(readPtr(self + 0x08u) + 0x14u, readU32(src + 0x170u));
    writeU8(self + 0x16u, readU8(src + 0x16cu));
    writeU32(readPtr(self + 0x08u) + 0x04u, readU32(src + 0x1a0u));

    const u8* const spec = readPtr(src + 0x14u);
    const u32 specFlags = readU32(spec + 0x19cu);
    if (((((specFlags >> 14u) & 1u) != 0u && ((readU32(src + 0x08u) >> 6u) & 1u) != 0u)) ||
        (((specFlags >> 8u) & 1u) != 0u && ((specFlags >> 3u) & 1u) != 0u &&
         ((readU8(src + 0x86u) >> 2u) & 1u) != 1u) ||
        (((specFlags >> 7u) & 1u) != 0u && ((specFlags >> 3u) & 1u) != 0u &&
         ((readU8(src + 0x86u) >> 2u) & 1u) != 1u)) {
        writeU32(self + 0x18u, readU32(src + 0x0cu));
    } else if (readU32(src + 0x178u) != 0u) {
        writeU32(self + 0x18u, readU32(src + 0x178u));
    }

    if (notifyPlayer != 0) {
        u8* const playerInfo = readGuestPtr(0x1046d224u);
        if ((readU8(playerInfo + 0x64u) & 1u) != 0u) {
            callVoid(kOsGetThreadSpecificAddr, readU32(readGuestPtr(0x1046c920u) + 0x60u));
            if (self != playerInfo) {
                writeU8(playerInfo + 0x65u, 100u);
            }
        }
    }
    return 1u;
}

u8* constructFilterEntry038d2f50(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x54u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0x10332b4cu);
    initFixedSafeString(self + 0x04u, 0x20u, 0x10332a30u, 0x10332a60u);
    writeU32(self + 0x30u, 0u);
    initZeroPair(self + 0x34u);
    initZeroPair(self + 0x3cu);
    initZeroPair(self + 0x44u);
    const u32 defaultVal = readGuestU32(0x10332b38u);
    writeU32(self + 0x50u, 0u);
    writeU32(self + 0x4cu, defaultVal);
    return self;
}

u8* createTerrainParamObj0392dfb4(u16 paramId, const u8* spec) {
    u8* const obj = callPtr(0x0308e5a0u, 0x9cu, readPtr(spec + 0x04u), 4u);
    if (obj == nullptr) {
        return nullptr;
    }

    const u16 subId = static_cast<u16>(readU32(spec + 0x0cu));
    writeU16(obj + 0x02u, subId);
    writeU16(obj + 0x00u, paramId);
    writeU32(obj + 0x54u, 0x1033ac54u);
    callVoid(0x03ad417cu, obj + 0x04u);
    writeU32(obj + 0x24u, 0x1033ac0cu);

    u8* const inner = obj + 0x28u;
    callVoid(0x03ad417cu, inner);
    writeU32(inner + 0x20u, 0x1033ac0cu);
    initZeroPair(inner + 0x24u);

    writeU32(obj + 0x54u, 0x1033ade0u);
    initZeroPair(obj + 0x58u);

    writeU32(obj + 0x54u, 0x1033ae80u);
    callVoid(0x03ad4ed0u, obj + 0x60u);
    writeU32(obj + 0x78u, 0x1033abc4u);

    callVoid(0x03acfe58u, obj + 0x7cu);
    writeU32(obj + 0x84u, 0x1033a984u);

    callVoid(0x03acfe58u, obj + 0x8cu);
    writeU32(obj + 0x94u, 0x1033a984u);

    return obj;
}

void updateClothFadeTimer03537bd8(u8* self) {
    if (readU8(self + 0x04u) == 0u || (readU8(self + 0x6cu) & 1u) == 0u) {
        return;
    }

    const f32 dt = callF32(0x0359c4d8u);
    const f32 curTimer = readF32(self + 0x150u);
    const f32 zero = readGuestF32(0x102da940u);
    f32 nextTimer = curTimer;
    if (!(curTimer < zero)) {
        nextTimer = curTimer - dt;
        if (nextTimer < zero) {
            writeF32(self + 0x150u, zero);
            nextTimer = zero;
        } else {
            writeF32(self + 0x150u, nextTimer);
        }
    }

    if (readU32(self + 0x138u) == 0u) {
        const f32 maxBlend = readF32(readPtr(self + 0x134u) + 0x1dcu);
        if (callS32(0x03537580u, self) == 0 || callS32(0x035375acu, self) < 3) {
            writeF32(self + 0x148u, zero);
        } else {
            const f32 curBlend = readF32(self + 0x148u);
            bool reachedEnd = true;
            if (curBlend < maxBlend) {
                f32 nextBlend = curBlend + dt;
                if (maxBlend < nextBlend) {
                    nextBlend = maxBlend;
                }
                writeF32(self + 0x148u, nextBlend);
                reachedEnd = !(nextBlend < maxBlend);
                nextTimer = readF32(self + 0x150u);
            }
            if (reachedEnd && nextTimer <= zero) {
                callVoid(0x03548814u, self + 0x0cu);
            }
        }
    }

    if (readU8(self + 0x17cu) != 0u) {
        callVoid(0x03537704u, self);
        writeU8(self + 0x17cu, 0u);
    }
    callVoid(0x03bb6048u, self + 0x158u);
    u8* const mgr = readPtr(readGuestPtr(0x1047c390u) + 0x158u);
    if (mgr != nullptr && readU8(self + 0x13cu) != 0u) {
        writeU8(mgr + 0x05u, 1u);
    }
}

u8* getActorSubNameSlot033943e4(u8* self, u32 slotIdx) {
    const u8* const holder = readPtr(self + 0x39cu);
    const u8* const table = readPtr(holder + 0x78u);
    if (table != nullptr) {
        u8* entries = readPtr(table + 0x244u);
        if (readU32(table + 0x240u) > 0x17u) {
            entries += 0x17u * 4u;
        }
        u8* const entry = readPtr(entries);
        if (entry != nullptr) {
            switch (slotIdx) {
            case 0u:
                return entry + 0xa4u;
            case 1u:
                return entry + 0xb8u;
            case 2u:
                return entry + 0xccu;
            case 3u:
                return entry + 0xe0u;
            case 4u:
                return entry + 0xf4u;
            case 5u:
                return entry + 0x108u;
            default:
                break;
            }
        }
    }
    return guestPtr(0x10549fecu);
}

u32 isValidActionState037e71a0(u8* self) {
    if (callS32(0x037e608cu, self) != 0) {
        return 0u;
    }

    bool hasActiveNode = false;
    if (callS32(0x037e5f50u, self) != 0) {
        u8* const node = readPtr(self + 0x08u);
        if (node != nullptr && callS32(0x037f588cu, node) != 0) {
            hasActiveNode = true;
        }
    }

    const s32 state = callS32(0x037e6208u, self);
    const bool validState =
        (state == 9 || state == 8 || state == 1 || state == 2 || state == 10 || state == 11 ||
         state == 12 || state == 13 || state == 3 || state == 14);
    if (!hasActiveNode && !validState) {
        return 0u;
    }
    return 1u;
}

void triggerSurfaceHitEffect0337692c(u8* self, u8* handle, u8* val_2, const u8* params) {
    if (readPtr(self + 0x04u) == nullptr || handle == nullptr || readU32(params + 0x04u) == 1u) {
        return;
    }
    if (readU32(params + 0x00u) != 0u && readPtr(handle + 0x00u) != nullptr &&
        readU32(readPtr(handle + 0x00u) + 0x0cu) == readU32(handle + 0x04u)) {
        return;
    }

    botw::GuestLocal<std::array<u8, 80>> strStorage;
    u8* const strObj = strStorage.ptr()->data();
    writePtr(strObj + 0x00u, strObj + 0x0cu);
    writeU32(strObj + 0x04u, kBufferedSafeStringVtblAddr);
    writeU32(strObj + 0x08u, 0x40u);
    callVoid(0x030b0fbcu, strObj);
    writeU8(readPtr(strObj + 0x00u), readGuestU8(kNullCharAddr));
    writeU32(strObj + 0x04u, 0x102b60fcu);

    if (callS32(0x03375c94u, self, strObj, params) == 0) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> matMask;
    u8* const maskPtr = matMask.ptr()->data();
    writeU32(maskPtr + 0x00u, readU32(params + 0x34u));
    writeU32(maskPtr + 0x04u, readU32(params + 0x38u));
    writeU32(maskPtr + 0x08u, 0x102b3138u);

    const s32 hit =
        callS32(0x0337639cu, self, maskPtr, readU8(params + 0x20u), readF32(params + 0x08u));
    callVoid(0x0333bcecu, maskPtr, 2u);
    if (hit != 1) {
        return;
    }

    vcallAt<void>(strObj, 0x04u, 0x1cu);
    callVoid(0x0359bb84u, readPtr(self + 0x04u), readPtr(strObj + 0x00u), handle, val_2);

    const u8* const target = readPtr(handle + 0x00u);
    if (target != nullptr && readU32(target + 0x0cu) == readU32(handle + 0x04u)) {
        const u32 mode = readU32(params + 0x00u);
        if (mode == 0u) {
            botw::GuestLocal<std::array<u8, 4>> outA;
            botw::GuestLocal<std::array<u8, 4>> outB;
            writeU32(outA.ptr()->data(), readGuestU32(0x102b69dcu));
            writeU32(outB.ptr()->data(), readGuestU32(0x102b69f8u));
            callVoid(0x03376528u, self, handle, readU32(params + 0x40u), outA.ptr()->data(),
                     outB.ptr()->data(), readF32(params + 0x08u), readF32(params + 0x14u),
                     readF32(params + 0x18u), readF32(params + 0x1cu), readF32(params + 0x24u),
                     readF32(params + 0x0cu), readF32(params + 0x10u));
            return;
        }
        if (mode <= 2u) {
            botw::GuestLocal<std::array<u8, 4>> outA;
            botw::GuestLocal<std::array<u8, 4>> outB;
            writeU32(outA.ptr()->data(), readGuestU32(0x102b69dcu));
            writeU32(outB.ptr()->data(), readGuestU32(0x102b69f8u));
            applyMaterialEffect03376754(self, handle, outA.ptr()->data(), outB.ptr()->data(),
                                        readF32(params + 0x08u), readF32(params + 0x1cu),
                                        readF32(params + 0x0cu), readF32(params + 0x10u));
        }
    }
}

void syncActorRigidBody031554f4(u8* self, u8* actor) {
    u8* const bodyCtrl = readPtr(actor + 0x404u);
    if (bodyCtrl == nullptr) {
        return;
    }

    if (callS32(0x031524e0u, self, actor) != 0) {
        writeU8(bodyCtrl + 0xb6u, 1u);
        return;
    }

    callVoid(0x0379c1b4u, actor, 0x1au, 1u);
    callVoid(0x030f02d0u, bodyCtrl, 1u);
    callVoid(0x03154d1cu, self, actor);
    callVoid(0x03154fc0u, self, actor);

    u8* const body = vcallAt<u8*>(actor, 0xe8u, 0x16cu);
    if (body == nullptr) {
        return;
    }

    callVoid(0x030bb668u, body + 0x198u);
    const u8 bodyState = readU8(body + 0x248u);
    callVoid(0x030bb69cu, body + 0x198u);

    const u32 selfBit = readU8(self + 0x68u) & 1u;
    const u32 actorFlag = callU32(0x03797790u, actor, 0x30u);
    if (readU8(bodyCtrl + 0xb5u) != 0u || selfBit != actorFlag) {
        callVoid(0x03153660u, self, actor, 0u);
    } else if ((std::isnan(readF32(body + 0x15cu)) || std::isnan(readF32(body + 0x160u)) ||
                std::isnan(readF32(body + 0x164u))) &&
               bodyState != 2u) {
        callVoid(0x03153660u, self, actor, 0u);
    }

    callVoid(0x0379c1b4u, actor, 0x30u, (readU8(self + 0x68u) & 1u) != 0u ? 1u : 0u);
    if (bodyState == 2u) {
        callVoid(0x031550b4u, self, actor, body);
    }
}

void unlinkActorHandle033181d8(u8* self, u8* val_1) {
    callVoid(0x032e59d0u, val_1);
    if (callS32(0x0378da58u, self + 0x28u, val_1) != 0) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    u8* const handle = handleBuf.ptr()->data();
    writeU8(handle + 0x00u, 0u);
    writeU32(handle + 0x04u, 0u);
    writeU8(handle + 0x08u, 0u);

    if (readS32(self + 0x2cu) == -1) {
        callVoid(0x031f9dc0u, handle, nullptr);
        callVoid(0x0378dce8u, self + 0x28u, val_1, 0u);
        callVoid(0x031f9d70u, handle, 2u);
        return;
    }

    u8* const lock = callPtr(0x0378d87cu, readPtr(self + 0x28u));
    u8* actor =
        callPtr(0x0378d8dcu, readPtr(self + 0x28u), readU32(self + 0x2cu), readU8(self + 0x30u));
    u32 hasHandle = 0u;
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x102ae000u);
        }
        if (vcallAt<u32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0u) {
            actor = nullptr;
        }
        hasHandle = callU32(0x031f9dc0u, handle, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    if (hasHandle != 0u) {
        callVoid(0x030e0984u, handle, 0u);
    }
    callVoid(0x0378dce8u, self + 0x28u, val_1, 0u);
    callVoid(0x031f9d70u, handle, 2u);
}

} // namespace ksys

BOTW_EXPORT(0x03691f84, &ksys::drawWorldTileQuad03691f84);
BOTW_EXPORT(0x034d02ac, &ksys::mat33ToQuat034d02ac);
BOTW_EXPORT(0x034d0640, &ksys::mat34ToQuat034d0640);
BOTW_EXPORT(0x039ab208, &ksys::dispatchModelMaterialPhase039ab208);
BOTW_EXPORT(0x039234a4, &ksys::initDebugPaletteGlobals039234a4);
BOTW_EXPORT(0x03723778, &ksys::createActionWrapperA03723778);
BOTW_EXPORT(0x03728334, &ksys::createActionWrapperB03728334);
BOTW_EXPORT(0x0344f3d8, &ksys::switchPhysicsBody0344f3d8);
BOTW_EXPORT(0x0397a5e4, &ksys::constructSoundResource0397a5e4);
BOTW_EXPORT(0x03550f20, &ksys::constructClothSubObj03550f20);
BOTW_EXPORT(0x03376754, &ksys::applyMaterialEffect03376754);
BOTW_EXPORT(0x033c839c, &ksys::constructNetworkMgr033c839c);
BOTW_EXPORT(0x03137718, &ksys::initRevivalFlagHandle03137718);
BOTW_EXPORT(0x035c6ef0, &ksys::calcWaterWaveBlend035c6ef0);
BOTW_EXPORT(0x03973aa8, &ksys::constructSoundHolder03973aa8);
BOTW_EXPORT(0x031979fc, &ksys::triggerChemicalFire031979fc);
BOTW_EXPORT(0x035f7a94, &ksys::constructSmallCacheObj035f7a94);
BOTW_EXPORT(0x031a762c, &ksys::constructPhysicsParamHolder031a762c);
BOTW_EXPORT(0x0329616c, &ksys::updateGridRegion0329616c);
BOTW_EXPORT(0x0319e714, &ksys::tryApplyChemicalTarget0319e714);
BOTW_EXPORT(0x038d2f50, &ksys::constructFilterEntry038d2f50);
BOTW_EXPORT(0x0392dfb4, &ksys::createTerrainParamObj0392dfb4);
BOTW_EXPORT(0x03537bd8, &ksys::updateClothFadeTimer03537bd8);
BOTW_EXPORT(0x033943e4, &ksys::getActorSubNameSlot033943e4);
BOTW_EXPORT(0x037e71a0, &ksys::isValidActionState037e71a0);
BOTW_EXPORT(0x0337692c, &ksys::triggerSurfaceHitEffect0337692c);
BOTW_EXPORT(0x031554f4, &ksys::syncActorRigidBody031554f4);
BOTW_EXPORT(0x033181d8, &ksys::unlinkActorHandle033181d8);
