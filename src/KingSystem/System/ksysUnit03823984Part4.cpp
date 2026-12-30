// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace {

struct SafeString03823984P4 {
    be<u32> cstr;
    be<u32> vtbl;
};
BOTW_CHECK_SIZE(SafeString03823984P4, 0x08);
BOTW_CHECK_OFFSET(SafeString03823984P4, cstr, 0x00);
BOTW_CHECK_OFFSET(SafeString03823984P4, vtbl, 0x04);

constexpr u32 kP4SafeStringVtblAddr = 0x10263910u;
constexpr u32 kP4EmptyStringAddr = 0x10263a00u;

constexpr u32 kP4OneF07658Addr = 0x10321038u;
constexpr u32 kP4ZeroF07658Addr = 0x10321244u;
constexpr u32 kP4HalfF07658Addr = 0x103212b0u;
constexpr u32 kP4ThreeF07658Addr = 0x103212b4u;
constexpr u32 kP4NegOneF07658Addr = 0x103212c8u;
constexpr u32 kP4NanErrFmtAddr = 0x103212d0u;

constexpr u32 kP4ColonStrAddr = 0x10321ae0u;
constexpr u32 kP4NoMoveStrAddr = 0x10321ae4u;
constexpr u32 kP4FmtFirstStrAddr = 0x10321aecu;
constexpr u32 kP4FmtNextStrAddr = 0x10321af0u;
constexpr u32 kP4ColPrefixStrAddr = 0x10321af8u;
constexpr u32 kP4NoClothSimStrAddr = 0x10321b00u;
constexpr u32 kP4MeshBoneStrAddr = 0x10321b14u;

constexpr u32 kP4HeapMgrAddr = 0x1046c8b0u;
constexpr u32 kP4ClothWorldMgrAddr = 0x1047c3d8u;
constexpr u32 kP4ClothBlendEnableAddr = 0x1047c414u;
constexpr u32 kP4ClothNormEnableAddr = 0x1047c416u;

constexpr u32 kP4Mat34IdentAddr = 0x10549864u;
constexpr u32 kP4Vec3DefaultAAddr = 0x10549ddcu;
constexpr u32 kP4Vec3DefaultBAddr = 0x10549de8u;
constexpr u32 kP4Vec3DefaultSclAddr = 0x10549e00u;

inline u8* addGuestOffsetP4(u8* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
#else
    return base + offset;
#endif
}

inline const u8* addGuestOffsetConstP4(const u8* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
#else
    return base + offset;
#endif
}

inline u8 readU8P4(const u8* base, u32 offset) { return *addGuestOffsetConstP4(base, offset); }

inline s16 readS16P4(const u8* base, u32 offset) {
    return static_cast<s16>(*reinterpret_cast<const be<s16>*>(addGuestOffsetConstP4(base, offset)));
}

inline u16 readU16P4(const u8* base, u32 offset) {
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(addGuestOffsetConstP4(base, offset)));
}

inline u32 readU32P4(const u8* base, u32 offset) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(addGuestOffsetConstP4(base, offset)));
}

inline s32 readS32P4(const u8* base, u32 offset) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(addGuestOffsetConstP4(base, offset)));
}

inline f32 readF32P4(const u8* base, u32 offset) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(addGuestOffsetConstP4(base, offset)));
}

inline u8* readPtrP4(const u8* base, u32 offset) {
    return static_cast<u8*>(
        *reinterpret_cast<const gptr<u8>*>(addGuestOffsetConstP4(base, offset)));
}

inline void writeU8P4(u8* base, u32 offset, u8 val) { *addGuestOffsetP4(base, offset) = val; }

inline void writeU32P4(u8* base, u32 offset, u32 val) {
    *reinterpret_cast<be<u32>*>(addGuestOffsetP4(base, offset)) = val;
}

inline void writeS32P4(u8* base, u32 offset, s32 val) {
    *reinterpret_cast<be<s32>*>(addGuestOffsetP4(base, offset)) = val;
}

inline void writePtrP4(u8* base, u32 offset, u8* val) {
    *reinterpret_cast<gptr<u8>*>(addGuestOffsetP4(base, offset)) = val;
}

inline u8 readGuestU8P4(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

inline u32 readGuestU32P4(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline s32 readGuestS32P4(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*botw::guest_to_host<be<s32>>(addr));
#else
    (void)addr;
    return 0;
#endif
}

inline f32 readGuestF32P4(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

inline u8* guestPtrP4(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

inline u8* readGuestPtrP4(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

template <typename... Args> inline u8* callPtrP4(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> inline u32 callU32P4(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline void callVoidP4(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

inline f32 strictMulF32P4(f32 a, f32 b) {
    volatile f32 prod = a * b;
    return prod;
}

inline f32 negateF32P4(f32 val) {
    return std::bit_cast<f32>(std::bit_cast<u32>(val) ^ 0x80000000u);
}

inline f32 fnmsubsP4(f32 a, f32 c, f32 b) { return negateF32P4(std::fmaf(a, c, negateF32P4(b))); }

inline f32 invSqrtP4(f32 value, f32 half, f32 three) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(half));
    return fnmsubsP4(estSq, value, three) * halfEst;
}

inline void normalizeVec3P4(std::array<be<f32>, 3>& vec, f32 zeroF, f32 halfF, f32 threeF) {
    const f32 x = static_cast<f32>(vec[0]);
    const f32 y = static_cast<f32>(vec[1]);
    const f32 z = static_cast<f32>(vec[2]);
    const f32 lenSq = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (lenSq > zeroF) {
        const f32 inv = invSqrtP4(lenSq, halfF, threeF);
        vec[0] = x * inv;
        vec[1] = y * inv;
        vec[2] = z * inv;
    }
}

inline void copyGuestWordsP4(u8* dst, u32 srcGuestAddr, u32 wordCount) {
    for (u32 idx = 0u; idx < wordCount; ++idx) {
        writeU32P4(dst, idx * 4u, readGuestU32P4(srcGuestAddr + idx * 4u));
    }
}

inline u8* allocFromHeapP4(u8* heap, u32 byteSize) {
    u8* curHeap = heap;
    if (curHeap == nullptr) {
        curHeap = callPtrP4(0x030aa1acu, readGuestPtrP4(kP4HeapMgrAddr));
    }
    const u32 allocFn = readU32P4(readPtrP4(curHeap, 0x0cu), 0x34u);
    return callPtrP4(allocFn, curHeap, byteSize, 4u);
}

inline u8* indexClothBoneSlotP4(u8* table, u32 grpIdx, u32 simIdx, u32 boneIdx) {
    u8* grpSlot = readPtrP4(table, 0x08u);
    if (grpIdx < readU32P4(table, 0x04u)) {
        grpSlot = addGuestOffsetP4(grpSlot, grpIdx * 8u);
    }
    u8* simSlot = readPtrP4(grpSlot, 0x04u);
    if (simIdx < readU32P4(grpSlot, 0x00u)) {
        simSlot = addGuestOffsetP4(simSlot, simIdx * 8u);
    }
    u8* boneSlot = readPtrP4(simSlot, 0x04u);
    if (boneIdx < readU32P4(simSlot, 0x00u)) {
        boneSlot = addGuestOffsetP4(boneSlot, boneIdx * 120u);
    }
    return boneSlot;
}

inline u32 safeStringVcallAddrP4(const u8* ss) { return readU32P4(readPtrP4(ss, 0x04u), 0x1cu); }

inline s32 safeStringCalcLengthP4(u8* ss, u8 term) {
    callVoidP4(safeStringVcallAddrP4(ss), ss);
    const u8* const str = readPtrP4(ss, 0x00u);
    if (readU8P4(str, 0u) == term) {
        return 0;
    }
    s32 len = 0;
    while (true) {
        ++len;
        if (len > 0x80000) {
            return 0;
        }
        if (readU8P4(str, static_cast<u32>(len)) == term) {
            return len;
        }
    }
}

inline bool safeStringsEqualObjP4(u8* lhs, u8* rhs, u8 term) {
    callVoidP4(safeStringVcallAddrP4(lhs), lhs);
    callVoidP4(safeStringVcallAddrP4(lhs), lhs);
    const u32 lhsGuest = readU32P4(lhs, 0x00u);
    callVoidP4(safeStringVcallAddrP4(rhs), rhs);
    const u32 rhsGuest = readU32P4(rhs, 0x00u);
    if (lhsGuest == rhsGuest) {
        return true;
    }
    const u8* const lhsStr = readPtrP4(lhs, 0x00u);
    const u8* const rhsStr = readPtrP4(rhs, 0x00u);
    for (u32 idx = 0u; idx < 0x80001u; ++idx) {
        const u8 chA = readU8P4(lhsStr, idx);
        const u8 chB = readU8P4(rhsStr, idx);
        if (chA != chB) {
            return false;
        }
        if (chA == term) {
            return true;
        }
    }
    return false;
}

inline bool safeStringPrefixMatchP4(SafeString03823984P4* sub, SafeString03823984P4* needle,
                                    s32 needleLen, u8 term) {
    u8* const subPtr = reinterpret_cast<u8*>(sub);
    u8* const needlePtr = reinterpret_cast<u8*>(needle);
    const u32 vtblFn = readGuestU32P4(kP4SafeStringVtblAddr + 0x1cu);
    callVoidP4(vtblFn, subPtr);
    callVoidP4(safeStringVcallAddrP4(subPtr), subPtr);
    const u32 subGuest = static_cast<u32>(sub->cstr);
    callVoidP4(safeStringVcallAddrP4(needlePtr), needlePtr);
    const u32 needleGuest = static_cast<u32>(needle->cstr);
    if (subGuest == needleGuest || needleLen <= 0) {
        return true;
    }
    const u8* const sPtr = readPtrP4(subPtr, 0x00u);
    const u8* const nPtr = readPtrP4(needlePtr, 0x00u);
    for (s32 idx = 0; idx < needleLen; ++idx) {
        const u8 chS = readU8P4(sPtr, static_cast<u32>(idx));
        const u8 chN = readU8P4(nPtr, static_cast<u32>(idx));
        if (chS != chN) {
            return false;
        }
        if (chS == term) {
            return true;
        }
    }
    return true;
}

inline s32 safeStringFindIndexP4(SafeString03823984P4* haystack, u32 needleGuestAddr, u8 term,
                                 bool reverse) {
    botw::GuestLocal<SafeString03823984P4> needle;
    needle->cstr = needleGuestAddr;
    needle->vtbl = kP4SafeStringVtblAddr;
    const s32 hayLen = safeStringCalcLengthP4(reinterpret_cast<u8*>(haystack), term);
    const s32 needleLen = safeStringCalcLengthP4(reinterpret_cast<u8*>(needle.ptr()), term);
    const s32 maxStart = hayLen - needleLen;
    if (maxStart < 0) {
        return -1;
    }
    botw::GuestLocal<SafeString03823984P4> sub;
    if (!reverse) {
        for (s32 pos = 0; pos <= maxStart; ++pos) {
            sub->cstr = static_cast<u32>(haystack->cstr) + static_cast<u32>(pos);
            sub->vtbl = kP4SafeStringVtblAddr;
            if (safeStringPrefixMatchP4(sub.ptr(), needle.ptr(), needleLen, term)) {
                return pos;
            }
        }
    } else {
        for (s32 pos = maxStart; pos >= 0; --pos) {
            sub->cstr = static_cast<u32>(haystack->cstr) + static_cast<u32>(pos);
            sub->vtbl = kP4SafeStringVtblAddr;
            if (safeStringPrefixMatchP4(sub.ptr(), needle.ptr(), needleLen, term)) {
                return pos;
            }
        }
    }
    return -1;
}

inline void releaseHavokRefP4(u8* obj) {
    if (obj == nullptr) {
        return;
    }
    const u32 word = readU32P4(obj, 0x04u);
    if ((word >> 16) == 0u) {
        return;
    }
    const u32 newRef = ((word & 0xffffu) - 1u) & 0xffffu;
    writeU32P4(obj, 0x04u, (word & 0xffff0000u) | newRef);
    if (newRef == 0u) {
        const u32 dtorFn = readU32P4(readPtrP4(obj, 0x00u), 0x24u);
        callVoidP4(dtorFn, obj);
    }
}

inline void fetchModelBoneMatrixP4(u8* model, s16 modelIdx, s16 boneIdx, u8* outMat) {
    u8* slot = nullptr;
    if (static_cast<u32>(static_cast<s32>(modelIdx)) < readU32P4(model, 0x1cu)) {
        slot = readPtrP4(addGuestOffsetP4(readPtrP4(model, 0x24u),
                                          static_cast<u32>(static_cast<s32>(modelIdx)) * 4u),
                         0x00u);
    }
    u8* const subModel = readPtrP4(slot, 0x00u);
    const u32 getMatFn = readU32P4(readPtrP4(subModel, 0x74u), 0x74u);
    callVoidP4(getMatFn, subModel, outMat, static_cast<s32>(boneIdx));
}

} // namespace

namespace ksys {

bool applyClothSimTransformsToModel_03807658(u8* self, u32 groupIdx, const u8* scaleOrigin,
                                             u8* nanErrStr, u32 useRelativeTransform,
                                             f32 posScale) {
    u8* const table = readPtrP4(self, 0x5cu);
    if (table == nullptr || readPtrP4(table, 0x14u) == nullptr) {
        return false;
    }

    const u32 grpArrCnt = readU32P4(self, 0x0cu);
    u8* const grpArrBase = readPtrP4(self, 0x10u);
    u8* const grpEntry = addGuestOffsetP4(grpArrBase, groupIdx < grpArrCnt ? groupIdx * 44u : 0u);
    u8* const clothInst = readPtrP4(grpEntry, 0x00u);
    if (clothInst == nullptr) {
        return false;
    }

    const u8 blendEnabled = readGuestU8P4(kP4ClothBlendEnableAddr);
    const f32 oneF = readGuestF32P4(kP4OneF07658Addr);
    const f32 zeroF = readGuestF32P4(kP4ZeroF07658Addr);

    f32 blendWeight = oneF;
    if (blendEnabled != 0u && useRelativeTransform == 0u) {
        blendWeight = readF32P4(grpEntry, 0x10u);
        if (blendWeight == zeroF) {
            return true;
        }
    }

    const s32 simCount = readS32P4(clothInst, 0x30u);
    const u32 worldOffsetAddr = readGuestU32P4(kP4ClothWorldMgrAddr) + 0x2d4u;
    if (simCount <= 0) {
        return true;
    }

    const f32 halfF = readGuestF32P4(kP4HalfF07658Addr);
    const f32 negOneF = readGuestF32P4(kP4NegOneF07658Addr);
    const f32 threeF = readGuestF32P4(kP4ThreeF07658Addr);
    const bool scaleIsOne = (posScale == oneF);

    for (u32 simIdx = 0u; simIdx < static_cast<u32>(simCount); ++simIdx) {
        u8* const simSet =
            readPtrP4(addGuestOffsetP4(readPtrP4(clothInst, 0x2cu), simIdx * 4u), 0x00u);
        if (simSet == nullptr) {
            return false;
        }
        const s32 boneCount = readS32P4(simSet, 0x0cu);
        if (boneCount <= 0) {
            continue;
        }

        for (u32 boneIdx = 0u; boneIdx < static_cast<u32>(boneCount); ++boneIdx) {
            u8* const boneSlot = indexClothBoneSlotP4(table, groupIdx, simIdx, boneIdx);
            const s16 modelIdx = readS16P4(boneSlot, 0x3cu);
            const u8 activeFlag = readU8P4(boneSlot, 0x68u);
            if (modelIdx == -1 || readS16P4(boneSlot, 0x3eu) == -1 || activeFlag == 0u) {
                continue;
            }

            const u8* const srcMat = addGuestOffsetP4(readPtrP4(simSet, 0x08u), boneIdx * 64u);
            const f32 c0x = readF32P4(srcMat, 0x00u);
            const f32 c0y = readF32P4(srcMat, 0x04u);
            const f32 c0z = readF32P4(srcMat, 0x08u);
            const f32 c1x = readF32P4(srcMat, 0x10u);
            const f32 c1y = readF32P4(srcMat, 0x14u);
            const f32 c1z = readF32P4(srcMat, 0x18u);
            const f32 c2x = readF32P4(srcMat, 0x20u);
            const f32 c2y = readF32P4(srcMat, 0x24u);
            const f32 c2z = readF32P4(srcMat, 0x28u);
            const f32 c3x = readF32P4(srcMat, 0x30u);
            const f32 c3y = readF32P4(srcMat, 0x34u);
            const f32 c3z = readF32P4(srcMat, 0x38u);

            const f32 sclX = readF32P4(boneSlot, 0x30u);
            const f32 sclY = readF32P4(boneSlot, 0x34u);
            const f32 sclZ = readF32P4(boneSlot, 0x38u);

            botw::GuestLocal<std::array<be<f32>, 3>> axisX;
            botw::GuestLocal<std::array<be<f32>, 3>> axisY;
            botw::GuestLocal<std::array<be<f32>, 3>> axisZ;

            if (readU8P4(boneSlot, 0x6au) != 0u) {
                (*axisX.ptr())[0] = c0x;
                (*axisX.ptr())[1] = c0y;
                (*axisX.ptr())[2] = c0z;
                const f32 refX = readF32P4(boneSlot, 0x5cu);
                const f32 refY = readF32P4(boneSlot, 0x60u);
                const f32 refZ = readF32P4(boneSlot, 0x64u);
                const f32 dot =
                    std::fmaf(c0z, refZ, strictMulF32P4(c0x, refX) + strictMulF32P4(c0y, refY));
                if (dot < zeroF) {
                    (*axisX.ptr())[0] = c0x * negOneF;
                    (*axisX.ptr())[1] = c0y * negOneF;
                    (*axisX.ptr())[2] = negateF32P4(c0z);
                }
                callVoidP4(0x03c6fc8cu, addGuestOffsetP4(boneSlot, 0x6cu), axisX.ptr(),
                           axisZ.ptr());
                normalizeVec3P4(*axisZ.ptr(), zeroF, halfF, threeF);
                callVoidP4(0x03c6fc8cu, axisX.ptr(), axisZ.ptr(), axisY.ptr());
                normalizeVec3P4(*axisY.ptr(), zeroF, halfF, threeF);
            } else {
                (*axisX.ptr())[0] = c0x;
                (*axisX.ptr())[1] = c0y;
                (*axisX.ptr())[2] = c0z;
                (*axisY.ptr())[0] = c1x;
                (*axisY.ptr())[1] = c1y;
                (*axisY.ptr())[2] = c1z;
                (*axisZ.ptr())[0] = c2x;
                (*axisZ.ptr())[1] = c2y;
                (*axisZ.ptr())[2] = c2z;
            }

            f32 posX = c3x + readGuestF32P4(worldOffsetAddr + 0x00u);
            f32 posY = c3y + readGuestF32P4(worldOffsetAddr + 0x04u);
            f32 posZ = c3z + readGuestF32P4(worldOffsetAddr + 0x08u);

            u8* const grpFlagEntry = addGuestOffsetP4(
                readPtrP4(self, 0x10u), groupIdx < readU32P4(self, 0x0cu) ? groupIdx * 44u : 0u);
            if (((readU32P4(grpFlagEntry, 0x0cu) >> 12) & 1u) != 0u) {
                return false;
            }

            const bool hasNan = std::isnan(static_cast<f32>((*axisX.ptr())[0])) ||
                                std::isnan(static_cast<f32>((*axisX.ptr())[1])) ||
                                std::isnan(static_cast<f32>((*axisX.ptr())[2])) ||
                                std::isnan(static_cast<f32>((*axisY.ptr())[0])) ||
                                std::isnan(static_cast<f32>((*axisY.ptr())[1])) ||
                                std::isnan(static_cast<f32>((*axisY.ptr())[2])) ||
                                std::isnan(static_cast<f32>((*axisZ.ptr())[0])) ||
                                std::isnan(static_cast<f32>((*axisZ.ptr())[1])) ||
                                std::isnan(static_cast<f32>((*axisZ.ptr())[2])) ||
                                std::isnan(posX) || std::isnan(posY) || std::isnan(posZ);
            if (hasNan) {
                if (nanErrStr != nullptr) {
                    const u32 clothNameGuest =
                        readU32P4(readPtrP4(clothInst, 0x08u), 0x08u) & 0xfffffffeu;
                    botw::GuestLocal<SafeString03823984P4> boneNameOut;
                    callVoidP4(0x0394c6a0u, table, boneNameOut.ptr(), groupIdx, simIdx, boneIdx);
                    callVoidP4(safeStringVcallAddrP4(reinterpret_cast<u8*>(boneNameOut.ptr())),
                               boneNameOut.ptr());
                    callVoidP4(0x030b0e10u, nanErrStr, guestPtrP4(kP4NanErrFmtAddr), clothNameGuest,
                               boneIdx, static_cast<u32>(boneNameOut->cstr));
                }
                u8* const grpErrEntry =
                    addGuestOffsetP4(readPtrP4(self, 0x10u),
                                     groupIdx < readU32P4(self, 0x0cu) ? groupIdx * 44u : 0u);
                writeU32P4(grpErrEntry, 0x0cu, readU32P4(grpErrEntry, 0x0cu) | 0x1000u);
                return false;
            }

            if (!scaleIsOne && useRelativeTransform == 0u) {
                const f32 ox = readF32P4(scaleOrigin, 0x00u);
                const f32 oy = readF32P4(scaleOrigin, 0x04u);
                const f32 oz = readF32P4(scaleOrigin, 0x08u);
                posX = ox + strictMulF32P4(posX - ox, posScale);
                posY = oy + strictMulF32P4(posY - oy, posScale);
                posZ = oz + strictMulF32P4(posZ - oz, posScale);
            }

            if (blendWeight != oneF) {
                botw::GuestLocal<std::array<be<f32>, 12>> modelMat;
                fetchModelBoneMatrixP4(readPtrP4(table, 0x14u), readS16P4(boneSlot, 0x3cu),
                                       readS16P4(boneSlot, 0x3eu),
                                       reinterpret_cast<u8*>(modelMat.ptr()));
                const auto& m = *modelMat.ptr();
                const f32 m00 = static_cast<f32>(m[0]);
                const f32 m01 = static_cast<f32>(m[1]);
                const f32 m03 = static_cast<f32>(m[3]);
                const f32 m10 = static_cast<f32>(m[4]);
                const f32 m11 = static_cast<f32>(m[5]);
                const f32 m13 = static_cast<f32>(m[7]);
                const f32 m20 = static_cast<f32>(m[8]);
                const f32 m21 = static_cast<f32>(m[9]);
                const f32 m23 = static_cast<f32>(m[11]);

                (*axisX.ptr())[0] =
                    std::fmaf(static_cast<f32>((*axisX.ptr())[0]) - m00, blendWeight, m00);
                (*axisX.ptr())[1] =
                    std::fmaf(static_cast<f32>((*axisX.ptr())[1]) - m10, blendWeight, m10);
                (*axisX.ptr())[2] =
                    std::fmaf(static_cast<f32>((*axisX.ptr())[2]) - m20, blendWeight, m20);
                (*axisY.ptr())[0] =
                    std::fmaf(static_cast<f32>((*axisY.ptr())[0]) - m01, blendWeight, m01);
                (*axisY.ptr())[1] =
                    std::fmaf(static_cast<f32>((*axisY.ptr())[1]) - m11, blendWeight, m11);
                (*axisY.ptr())[2] =
                    std::fmaf(static_cast<f32>((*axisY.ptr())[2]) - m21, blendWeight, m21);
                posX = std::fmaf(posX - m03, blendWeight, m03);
                posY = std::fmaf(posY - m13, blendWeight, m13);
                posZ = std::fmaf(posZ - m23, blendWeight, m23);

                if (readU8P4(boneSlot, 0x6au) != 0u) {
                    callVoidP4(0x03c6fc8cu, axisY.ptr(), axisX.ptr(), axisZ.ptr());
                    normalizeVec3P4(*axisZ.ptr(), zeroF, halfF, threeF);
                    callVoidP4(0x03c6fc8cu, axisX.ptr(), axisZ.ptr(), axisY.ptr());
                    normalizeVec3P4(*axisY.ptr(), zeroF, halfF, threeF);
                } else {
                    callVoidP4(0x03c6fc8cu, axisX.ptr(), axisY.ptr(), axisZ.ptr());
                    normalizeVec3P4(*axisZ.ptr(), zeroF, halfF, threeF);
                    callVoidP4(0x03c6fc8cu, axisZ.ptr(), axisX.ptr(), axisY.ptr());
                    normalizeVec3P4(*axisY.ptr(), zeroF, halfF, threeF);
                }
            }

            if (readGuestU8P4(kP4ClothNormEnableAddr) != 0u) {
                normalizeVec3P4(*axisX.ptr(), zeroF, halfF, threeF);
                normalizeVec3P4(*axisY.ptr(), zeroF, halfF, threeF);
                normalizeVec3P4(*axisZ.ptr(), zeroF, halfF, threeF);
            }

            botw::GuestLocal<std::array<be<f32>, 12>> outMat;
            (*outMat.ptr())[0] = static_cast<f32>((*axisX.ptr())[0]) * sclX;
            (*outMat.ptr())[1] = static_cast<f32>((*axisY.ptr())[0]) * sclY;
            (*outMat.ptr())[2] = static_cast<f32>((*axisZ.ptr())[0]) * sclZ;
            (*outMat.ptr())[3] = posX;
            (*outMat.ptr())[4] = static_cast<f32>((*axisX.ptr())[1]) * sclX;
            (*outMat.ptr())[5] = static_cast<f32>((*axisY.ptr())[1]) * sclY;
            (*outMat.ptr())[6] = static_cast<f32>((*axisZ.ptr())[1]) * sclZ;
            (*outMat.ptr())[7] = posY;
            (*outMat.ptr())[8] = static_cast<f32>((*axisX.ptr())[2]) * sclX;
            (*outMat.ptr())[9] = static_cast<f32>((*axisY.ptr())[2]) * sclY;
            (*outMat.ptr())[10] = static_cast<f32>((*axisZ.ptr())[2]) * sclZ;
            (*outMat.ptr())[11] = posZ;

            if (useRelativeTransform != 0u) {
                u8* const refMetaBase = readPtrP4(table, 0x10u);
                const u32 refMetaCnt = readU32P4(table, 0x0cu);
                u8* const refMeta =
                    addGuestOffsetP4(refMetaBase, groupIdx < refMetaCnt ? groupIdx * 56u : 0u);
                const u32 refSim = readU32P4(refMeta, 0x30u);
                const u32 refBone = readU32P4(refMeta, 0x34u);
                u8* const refSlot = indexClothBoneSlotP4(table, groupIdx, refSim, refBone);

                botw::GuestLocal<std::array<be<f32>, 12>> refModelMat;
                fetchModelBoneMatrixP4(readPtrP4(table, 0x14u), readS16P4(refSlot, 0x3cu),
                                       readS16P4(refSlot, 0x3eu),
                                       reinterpret_cast<u8*>(refModelMat.ptr()));

                botw::GuestLocal<std::array<be<f32>, 12>> invRefMat;
                u8* const refMatSrc =
                    addGuestOffsetP4(readPtrP4(table, 0x10u),
                                     groupIdx < readU32P4(table, 0x0cu) ? groupIdx * 56u : 0u);
                callVoidP4(0x03c6ff74u, refMatSrc, invRefMat.ptr());
                callVoidP4(0x03c6fe90u, refModelMat.ptr(), invRefMat.ptr(), invRefMat.ptr());
                callVoidP4(0x03c6fe90u, invRefMat.ptr(), outMat.ptr(), outMat.ptr());

                if (!scaleIsOne) {
                    const f32 ox = readF32P4(scaleOrigin, 0x00u);
                    const f32 oy = readF32P4(scaleOrigin, 0x04u);
                    const f32 oz = readF32P4(scaleOrigin, 0x08u);
                    (*outMat.ptr())[3] =
                        ox + strictMulF32P4(static_cast<f32>((*outMat.ptr())[3]) - ox, posScale);
                    (*outMat.ptr())[7] =
                        oy + strictMulF32P4(static_cast<f32>((*outMat.ptr())[7]) - oy, posScale);
                    (*outMat.ptr())[11] =
                        oz + strictMulF32P4(static_cast<f32>((*outMat.ptr())[11]) - oz, posScale);
                }
            }

            callVoidP4(0x03986044u, readPtrP4(table, 0x14u), addGuestOffsetP4(boneSlot, 0x3cu),
                       outMat.ptr());

            u8* const grpDbgEntry = addGuestOffsetP4(
                readPtrP4(self, 0x10u), groupIdx < readU32P4(self, 0x0cu) ? groupIdx * 44u : 0u);
            if (((readU32P4(grpDbgEntry, 0x0cu) >> 5) & 1u) != 0u) {
                botw::GuestLocal<be<u32>> dbgLocal;
                callVoidP4(0x03809424u, dbgLocal.ptr(),
                           readGuestU32P4(readGuestU32P4(kP4ClothWorldMgrAddr) + 0x22cu));
            }
        }
    }

    return true;
}

bool initClothBoneTable_0380b61c(u8* clothObj, u8* outTable, u8* modelObj, u8* subInfo, u8* heap,
                                 u8* errStr) {
    const s32 groupCount = readS32P4(clothObj, 0x18u);
    u8 allResolved = 1u;
    if (groupCount <= 0) {
        return false;
    }

    u8* const grpBuf = allocFromHeapP4(heap, static_cast<u32>(groupCount) << 3);
    if (grpBuf != nullptr) {
        for (u32 idx = 0u; idx < static_cast<u32>(groupCount); ++idx) {
            writeU32P4(grpBuf, idx * 8u + 0x04u, 0u);
            writeU32P4(grpBuf, idx * 8u + 0x00u, 0u);
        }
        writePtrP4(outTable, 0x08u, grpBuf);
        writeS32P4(outTable, 0x04u, groupCount);
    }

    u8* const matBuf = allocFromHeapP4(heap, static_cast<u32>(groupCount) * 56u);
    if (matBuf != nullptr) {
        for (u32 idx = 0u; idx < static_cast<u32>(groupCount); ++idx) {
            u8* const elem = addGuestOffsetP4(matBuf, idx * 56u);
            copyGuestWordsP4(elem, kP4Mat34IdentAddr, 12u);
            writeU32P4(elem, 0x34u, 0u);
            writeU32P4(elem, 0x30u, 0u);
        }
        writePtrP4(outTable, 0x10u, matBuf);
        writeS32P4(outTable, 0x0cu, groupCount);
    }

    for (u32 grpIdx = 0u; grpIdx < static_cast<u32>(groupCount); ++grpIdx) {
        u8* grpEntry = readPtrP4(clothObj, 0x1cu);
        if (grpIdx < readU32P4(clothObj, 0x18u)) {
            grpEntry = addGuestOffsetP4(grpEntry, grpIdx * 12u);
        }
        u8* const grpData = readPtrP4(grpEntry, 0x00u);
        const s32 simCount = readS32P4(grpData, 0x28u);
        if (simCount <= 0) {
            return false;
        }

        u8* outGrpSlot = readPtrP4(outTable, 0x08u);
        if (grpIdx < readU32P4(outTable, 0x04u)) {
            outGrpSlot = addGuestOffsetP4(outGrpSlot, grpIdx * 8u);
        }
        u8* const simBuf = allocFromHeapP4(heap, static_cast<u32>(simCount) << 3);
        if (simBuf != nullptr) {
            for (u32 sIdx = 0u; sIdx < static_cast<u32>(simCount); ++sIdx) {
                writeU32P4(simBuf, sIdx * 8u + 0x04u, 0u);
                writeU32P4(simBuf, sIdx * 8u + 0x00u, 0u);
            }
            writePtrP4(outGrpSlot, 0x04u, simBuf);
            writeS32P4(outGrpSlot, 0x00u, simCount);
        }

        u8* subElem = nullptr;
        if (subInfo != nullptr && static_cast<s32>(grpIdx) < readS32P4(subInfo, 0x60u)) {
            subElem = readPtrP4(subInfo, 0x108u);
            if (grpIdx < readU32P4(subInfo, 0x104u)) {
                subElem = addGuestOffsetP4(subElem, grpIdx * 196u);
            }
        }

        for (u32 simIdx = 0u; simIdx < static_cast<u32>(simCount); ++simIdx) {
            u8* grpEntrySim = readPtrP4(clothObj, 0x1cu);
            if (grpIdx < readU32P4(clothObj, 0x18u)) {
                grpEntrySim = addGuestOffsetP4(grpEntrySim, grpIdx * 12u);
            }
            u8* const simData =
                readPtrP4(readPtrP4(readPtrP4(grpEntrySim, 0x00u), 0x24u), simIdx * 4u);
            const s32 boneCount = readS32P4(simData, 0x10u);
            if (boneCount <= 0) {
                return false;
            }

            u8* outGrpSim = readPtrP4(outTable, 0x08u);
            if (grpIdx < readU32P4(outTable, 0x04u)) {
                outGrpSim = addGuestOffsetP4(outGrpSim, grpIdx * 8u);
            }
            u8* outSimSlot = readPtrP4(outGrpSim, 0x04u);
            if (simIdx < readU32P4(outGrpSim, 0x00u)) {
                outSimSlot = addGuestOffsetP4(outSimSlot, simIdx * 8u);
            }

            u8* const boneBuf = allocFromHeapP4(heap, static_cast<u32>(boneCount) * 120u);
            if (boneBuf != nullptr) {
                for (u32 bIdx = 0u; bIdx < static_cast<u32>(boneCount); ++bIdx) {
                    u8* const dst = addGuestOffsetP4(boneBuf, bIdx * 120u);
                    copyGuestWordsP4(dst, kP4Mat34IdentAddr, 12u);
                    copyGuestWordsP4(addGuestOffsetP4(dst, 0x30u), kP4Vec3DefaultSclAddr, 3u);
                    callVoidP4(0x039886b4u, addGuestOffsetP4(dst, 0x3cu));
                    copyGuestWordsP4(addGuestOffsetP4(dst, 0x5cu), kP4Vec3DefaultAAddr, 3u);
                    writeU8P4(dst, 0x68u, 0u);
                    writeU8P4(dst, 0x69u, 0u);
                    writeU8P4(dst, 0x6au, 0u);
                    copyGuestWordsP4(addGuestOffsetP4(dst, 0x6cu), kP4Vec3DefaultBAddr, 3u);
                }
                writePtrP4(outSimSlot, 0x04u, boneBuf);
                writeS32P4(outSimSlot, 0x00u, boneCount);
            }

            u8* grpEntryLookup = readPtrP4(clothObj, 0x1cu);
            if (grpIdx < readU32P4(clothObj, 0x18u)) {
                grpEntryLookup = addGuestOffsetP4(grpEntryLookup, grpIdx * 12u);
            }
            u8* const simLookup =
                readPtrP4(readPtrP4(readPtrP4(grpEntryLookup, 0x00u), 0x24u), simIdx * 4u);
            const u32 simNameGuest = readU32P4(simLookup, 0x08u) & 0xfffffffeu;
            u8* const container = readPtrP4(clothObj, 0x24u);
            u8* const simCls = callPtrP4(0x03e5fad4u);
            const u32 simTypeName = callU32P4(0x03f787e0u, simCls);
            u8* const rootSet = callPtrP4(0x041cf084u, container, simTypeName, 0u);
            if (rootSet == nullptr) {
                return false;
            }
            u8* const boneContainer = callPtrP4(0x03e5f8d0u, rootSet, simNameGuest);
            if (boneContainer == nullptr) {
                return false;
            }

            const u8 term = readGuestU8P4(kP4EmptyStringAddr);

            for (u32 boneIdx = 0u; boneIdx < static_cast<u32>(boneCount); ++boneIdx) {
                botw::GuestLocal<SafeString03823984P4> boneName;
                boneName->cstr =
                    readU32P4(readPtrP4(boneContainer, 0x18u), boneIdx * 8u) & 0xfffffffeu;
                boneName->vtbl = kP4SafeStringVtblAddr;

                if (safeStringFindIndexP4(boneName.ptr(), kP4NoMoveStrAddr, term, false) != -1) {
                    continue;
                }

                if (subElem != nullptr &&
                    safeStringsEqualObjP4(reinterpret_cast<u8*>(boneName.ptr()),
                                          addGuestOffsetP4(subElem, 0xbcu), term)) {
                    u8* matSlot = readPtrP4(outTable, 0x10u);
                    if (grpIdx < readU32P4(outTable, 0x0cu)) {
                        matSlot = addGuestOffsetP4(matSlot, grpIdx * 56u);
                    }
                    writeU32P4(matSlot, 0x30u, simIdx);
                    u8* matSlot2 = readPtrP4(outTable, 0x10u);
                    if (grpIdx < readU32P4(outTable, 0x0cu)) {
                        matSlot2 = addGuestOffsetP4(matSlot2, grpIdx * 56u);
                    }
                    writeU32P4(matSlot2, 0x34u, boneIdx);
                }

                const s32 colonIdx =
                    safeStringFindIndexP4(boneName.ptr(), kP4ColonStrAddr, term, true);
                bool usedStripped = false;
                if (colonIdx > 0) {
                    const s32 fullLen =
                        safeStringCalcLengthP4(reinterpret_cast<u8*>(boneName.ptr()), term);
                    if (colonIdx < fullLen - 1) {
                        u8* const boneSlot =
                            indexClothBoneSlotP4(outTable, grpIdx, simIdx, boneIdx);
                        callVoidP4(safeStringVcallAddrP4(reinterpret_cast<u8*>(boneName.ptr())),
                                   boneName.ptr());
                        botw::GuestLocal<SafeString03823984P4> stripped;
                        stripped->cstr =
                            static_cast<u32>(boneName->cstr) + static_cast<u32>(colonIdx) + 1u;
                        stripped->vtbl = kP4SafeStringVtblAddr;
                        callVoidP4(0x0398863cu, addGuestOffsetP4(boneSlot, 0x40u), modelObj,
                                   stripped.ptr());
                        usedStripped = true;
                    }
                }
                if (!usedStripped) {
                    u8* const boneSlot = indexClothBoneSlotP4(outTable, grpIdx, simIdx, boneIdx);
                    callVoidP4(0x0398863cu, addGuestOffsetP4(boneSlot, 0x40u), modelObj,
                               boneName.ptr());
                }

                u8* const boneSlotCheck = indexClothBoneSlotP4(outTable, grpIdx, simIdx, boneIdx);
                if (readS16P4(boneSlotCheck, 0x3cu) == -1 ||
                    readS16P4(boneSlotCheck, 0x3eu) == -1) {
                    allResolved = 0u;
                    if (errStr != nullptr) {
                        const u8 firstCh = readU8P4(readPtrP4(errStr, 0x00u), 0u);
                        callVoidP4(safeStringVcallAddrP4(reinterpret_cast<u8*>(boneName.ptr())),
                                   boneName.ptr());
                        const u32 nameCStr = static_cast<u32>(boneName->cstr);
                        if (firstCh == term) {
                            callVoidP4(0x030b0e10u, errStr, guestPtrP4(kP4FmtFirstStrAddr),
                                       nameCStr);
                        } else {
                            callVoidP4(0x030b0f34u, errStr, guestPtrP4(kP4FmtNextStrAddr),
                                       nameCStr);
                        }
                    }
                }

                u8* const boneSlotFlag = indexClothBoneSlotP4(outTable, grpIdx, simIdx, boneIdx);
                writeU8P4(boneSlotFlag, 0x68u, 0u);

                u8* const boneSlotCol = indexClothBoneSlotP4(outTable, grpIdx, simIdx, boneIdx);
                const s32 colIdx =
                    safeStringFindIndexP4(boneName.ptr(), kP4ColPrefixStrAddr, term, false);
                writeU8P4(boneSlotCol, 0x69u, colIdx != -1 ? 1u : 0u);

                u8* const metaContainer = readPtrP4(clothObj, 0x24u);
                u8* const metaCls = callPtrP4(0x041c63dcu);
                const u32 metaTypeName = callU32P4(0x03f787e0u, metaCls);
                u8* const metaObj = callPtrP4(0x041cf084u, metaContainer, metaTypeName, 0u);
                if (metaObj == nullptr) {
                    continue;
                }
                callVoidP4(safeStringVcallAddrP4(reinterpret_cast<u8*>(boneName.ptr())),
                           boneName.ptr());
                u8* const metaEntry =
                    callPtrP4(0x041c5d64u, metaObj, static_cast<u32>(boneName->cstr));
                if (metaEntry == nullptr) {
                    continue;
                }

                botw::GuestLocal<gptr<u8>> propMeshBone;
                botw::GuestLocal<gptr<u8>> propNoCloth;
                callVoidP4(0x041c3010u, metaEntry, propMeshBone.ptr(),
                           guestPtrP4(kP4MeshBoneStrAddr));
                callVoidP4(0x041c3010u, metaEntry, propNoCloth.ptr(),
                           guestPtrP4(kP4NoClothSimStrAddr));

                u8* noCloth = static_cast<u8*>(*propNoCloth.ptr());
                if (noCloth != nullptr) {
                    if (readU8P4(readPtrP4(noCloth, 0x08u), 0u) != 0u) {
                        u8* const boneSlotNoSim =
                            indexClothBoneSlotP4(outTable, grpIdx, simIdx, boneIdx);
                        writeU8P4(boneSlotNoSim, 0x68u, 0u);
                        noCloth = static_cast<u8*>(*propNoCloth.ptr());
                    }
                    releaseHavokRefP4(noCloth);
                }
                *propNoCloth.ptr() = nullptr;

                releaseHavokRefP4(static_cast<u8*>(*propMeshBone.ptr()));
                *propMeshBone.ptr() = nullptr;
            }
        }

        u8* grpEntryOp = readPtrP4(clothObj, 0x1cu);
        if (grpIdx < readU32P4(clothObj, 0x18u)) {
            grpEntryOp = addGuestOffsetP4(grpEntryOp, grpIdx * 12u);
        }
        u8* const grpOpData = readPtrP4(grpEntryOp, 0x00u);
        const s32 opCount = readS32P4(grpOpData, 0x34u);
        u8* foundOp = nullptr;
        if (opCount > 0) {
            u8* const opArr = readPtrP4(grpOpData, 0x30u);
            for (u32 opIdx = 0u; opIdx < static_cast<u32>(opCount); ++opIdx) {
                u8* const op = readPtrP4(opArr, opIdx * 4u);
                const s32 opKind = readS32P4(op, 0x0cu);
                if (opKind == 16 || opKind == 17) {
                    foundOp = op;
                    break;
                }
            }
        }

        const s32 foundOpKind =
            foundOp != nullptr ? readS32P4(foundOp, 0x0cu) : readGuestS32P4(0x0cu);
        if (foundOpKind == 16) {
            const s32 count16 = readS32P4(foundOp, 0x28u);
            if (count16 > 0) {
                u16 prevVal = 0u;
                for (u32 idx = 0u; idx < static_cast<u32>(count16); ++idx) {
                    const u16 curVal = readU16P4(readPtrP4(foundOp, 0x24u), idx * 2u);
                    if (idx > 0u && prevVal != curVal) {
                        const u32 targetSim = readU32P4(foundOp, 0x14u);
                        u8* const slot =
                            indexClothBoneSlotP4(outTable, grpIdx, targetSim, idx - 1u);
                        writeU8P4(slot, 0x68u, 1u);
                    }
                    prevVal = curVal;
                }
            }
        } else if (foundOpKind == 17) {
            const s32 count17 = readS32P4(foundOp, 0x1cu);
            if (count17 > 0) {
                for (u32 idx = 0u; idx < static_cast<u32>(count17); ++idx) {
                    const u32 targetSim = readU32P4(foundOp, 0x14u);
                    const u32 targetBone =
                        static_cast<u32>(readU16P4(readPtrP4(foundOp, 0x18u), idx * 4u)) >> 6;
                    u8* const slot = indexClothBoneSlotP4(outTable, grpIdx, targetSim, targetBone);
                    writeU8P4(slot, 0x68u, 1u);
                }
            }
        }
    }

    return allResolved != 0u;
}

BOTW_EXPORT(0x03807658, &ksys::applyClothSimTransformsToModel_03807658);
BOTW_EXPORT(0x0380b61c, &ksys::initClothBoneTable_0380b61c);

} // namespace ksys
