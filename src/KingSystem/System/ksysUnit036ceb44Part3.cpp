#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstdint>
#include <utility>

namespace {

constexpr u32 kConstOneF32Addr = 0x10305d90u;
constexpr u32 kConstZeroF32Addr = 0x10305d94u;
constexpr u32 kConstTwoF32Addr = 0x10306234u;
constexpr u32 kConstThreeF32Addr = 0x10306240u;
constexpr u32 kConstFourF32Addr = 0x10306278u;
constexpr u32 kOuterTileBiasTableAddr = 0x103062f4u;
constexpr u32 kInnerCornerBiasTableAddr = 0x10306324u;
constexpr u32 kDefaultVec4Addr = 0x10549db0u;

constexpr u32 kFnMakeVec4 = 0x036cecf0u;
constexpr u32 kFnFlushUniformIndex = 0x036cee70u;
constexpr u32 kFnUploadUniformVec4Const = 0x036ceef4u;
constexpr u32 kFnUploadUniformVec4Dyn = 0x036ceefcu;
constexpr u32 kFnUploadUniformZeroSlot = 0x036cef04u;
constexpr u32 kFnGetUniformBufPtr = 0x036cf008u;
constexpr u32 kFnGetPatchUboAt = 0x036cf4acu;
constexpr u32 kFnGetPatchRectAt = 0x036cfea4u;
constexpr u32 kFnFlushUniformDesc = 0x03a4d724u;
constexpr u32 kFnUpdateUniformVec4 = 0x03a83f6cu;

inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

inline u8* addGuestOffset(u8* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return guestPtr(botw::host_to_guest(base) + offset);
#else
    return base ? (base + offset) : nullptr;
#endif
}

inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

inline u8 readU8(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return *ptr;
#else
    (void)ptr;
    return 0u;
#endif
}

inline u16 readU16(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
#else
    (void)ptr;
    return 0u;
#endif
}

inline u32 readU32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
#else
    (void)ptr;
    return 0u;
#endif
}

inline f32 readF32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
#else
    (void)ptr;
    return 0.0f;
#endif
}

inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

inline void writeU32(u8* ptr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

inline void writeF32(u8* ptr, f32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

inline f32 u32ToF32(u32 value) { return static_cast<f32>(static_cast<f64>(value)); }

inline void uploadAndFlushPatchUbo(u8* ubo, const f32 (&slot0Vals)[4], const f32 (&slot5Vals)[4]) {
    botw::GuestLocal<std::array<botw::be<f32>, 4>> vecBuf;
    for (u32 i = 0u; i < 4u; ++i) {
        (*vecBuf)[i] = slot0Vals[i];
    }
    callVoid(kFnUpdateUniformVec4, ubo, readPtr(addGuestOffset(ubo, 4u)), 0u, vecBuf.ptr(), 0u, 1u);

    for (u32 i = 0u; i < 4u; ++i) {
        (*vecBuf)[i] = slot5Vals[i];
    }
    callVoid(kFnUpdateUniformVec4, ubo, readPtr(addGuestOffset(ubo, 4u)), 5u, vecBuf.ptr(), 0u, 1u);

    for (u32 slot = 1u; slot <= 3u; ++slot) {
        callVoid(kFnUpdateUniformVec4, ubo, readPtr(addGuestOffset(ubo, 4u)), slot,
                 guestPtr(kDefaultVec4Addr), 0u, 1u);
    }

    botw::GuestLocal<botw::be<u32>> zeroWord;
    *zeroWord = 0u;
    callVoid(kFnUpdateUniformVec4, ubo, readPtr(addGuestOffset(ubo, 4u)), 4u, zeroWord.ptr(), 0u,
             1u);

    const u32 stride = static_cast<u32>(readU8(addGuestOffset(ubo, 33u))) *
                       static_cast<u32>(readU16(addGuestOffset(ubo, 36u)));
    botw::GuestLocal<std::array<botw::be<u32>, 3>> flushDesc;
    (*flushDesc)[0] = readU32(addGuestOffset(ubo, 20u));
    (*flushDesc)[1] =
        readU32(addGuestOffset(ubo, 12u)) * stride + readU32(addGuestOffset(ubo, 24u));
    (*flushDesc)[2] = readU32(addGuestOffset(ubo, 28u));
    callVoid(kFnFlushUniformDesc, flushDesc.ptr(), readU32(addGuestOffset(ubo, 8u)));
}

inline void uploadIndexedPatchTile(u8* self, u32 tileIdx, u32 gx, u32 gy,
                                   const f32 (&slot5Vals)[4]) {
    u8* rectBase = addGuestOffset(self, 0x168u);
    u8* uboBase = addGuestOffset(self, 0x338u);
    u8* rect = addGuestOffset(rectBase, tileIdx * 16u);

    const f32 x0 = readF32(addGuestOffset(self, 4u + gx * 4u));
    const f32 y0 = readF32(addGuestOffset(self, 4u + gy * 4u));
    const f32 x1 = readF32(addGuestOffset(self, 8u + gx * 4u));
    const f32 y1 = readF32(addGuestOffset(self, 8u + gy * 4u));
    writeF32(rect, x0);
    writeF32(addGuestOffset(rect, 4u), y0);
    writeF32(addGuestOffset(rect, 8u), x1);
    writeF32(addGuestOffset(rect, 12u), y1);

    const f32 slot0Vals[4] = {static_cast<f32>(x1 - x0), static_cast<f32>(y1 - y0), x0, y0};
    uploadAndFlushPatchUbo(addGuestOffset(uboBase, tileIdx * 44u), slot0Vals, slot5Vals);
}

inline void uploadSpecialPatchTile(u8* ubo, f32 s0x, f32 s0y, f32 s0z, f32 s0w, f32 s5x, f32 s5y,
                                   f32 s5z, f32 s5w) {
    botw::GuestLocal<std::array<u8, 16>> tmpVec;
    u8* v0 = callPtr(kFnMakeVec4, tmpVec.ptr(), s0x, s0y, s0z, s0w);
    u8* b0 = callPtr(kFnGetUniformBufPtr, ubo, 0u);
    callVoid(kFnUploadUniformVec4Dyn, ubo, b0, 0u, v0, 0u);

    u8* v5 = callPtr(kFnMakeVec4, tmpVec.ptr(), s5x, s5y, s5z, s5w);
    u8* b5 = callPtr(kFnGetUniformBufPtr, ubo, 0u);
    callVoid(kFnUploadUniformVec4Dyn, ubo, b5, 5u, v5, 0u);

    for (u32 slot = 1u; slot <= 3u; ++slot) {
        u8* b = callPtr(kFnGetUniformBufPtr, ubo, 0u);
        callVoid(kFnUploadUniformVec4Const, ubo, b, slot, guestPtr(kDefaultVec4Addr), 0u);
    }

    u8* b4 = callPtr(kFnGetUniformBufPtr, ubo, 0u);
    callVoid(kFnUploadUniformZeroSlot, ubo, b4, 4u, 0u, 0u);
    callVoid(kFnFlushUniformIndex, ubo, 0u);
}

} // namespace

namespace ksys {

void initPatchUniformBlocks_036ccb64(u8* self, u32 gridSize) {
    const u32 quarter = gridSize >> 2u;
    const u32 step = quarter - 1u;
    const f32 denom = u32ToF32(gridSize - 2u);
    const f32 zeroF = readGuestF32(kConstZeroF32Addr);

    writeU32(self, quarter);
    writeF32(addGuestOffset(self, 4u), zeroF);
    writeF32(addGuestOffset(self, 8u), u32ToF32(step) / denom);
    writeF32(addGuestOffset(self, 12u), u32ToF32(step << 1u) / denom);
    writeF32(addGuestOffset(self, 16u), u32ToF32((step << 1u) + 2u) / denom);
    writeF32(addGuestOffset(self, 20u), u32ToF32(step * 3u + 2u) / denom);
    writeF32(addGuestOffset(self, 24u), u32ToF32((step << 2u) + 2u) / denom);
    writeF32(addGuestOffset(self, 28u), u32ToF32(step + 1u) / denom);
    writeF32(addGuestOffset(self, 32u), u32ToF32(step * 3u + 1u) / denom);

    constexpr u32 kOuterRingCoords[12][2] = {
        {0u, 0u}, {1u, 0u}, {3u, 0u}, {4u, 0u}, {0u, 1u}, {4u, 1u},
        {0u, 3u}, {4u, 3u}, {0u, 4u}, {1u, 4u}, {3u, 4u}, {4u, 4u},
    };
    for (u32 i = 0u; i < 12u; ++i) {
        const f32 slot5[4] = {zeroF, zeroF, readGuestF32(kOuterTileBiasTableAddr + i * 4u), zeroF};
        uploadIndexedPatchTile(self, i, kOuterRingCoords[i][0], kOuterRingCoords[i][1], slot5);
    }

    const f32 oneF = readGuestF32(kConstOneF32Addr);
    constexpr u32 kOuterVertCoords[2][2] = {{2u, 0u}, {2u, 4u}};
    for (u32 i = 0u; i < 2u; ++i) {
        const f32 slot5[4] = {oneF, zeroF, u32ToF32(i), zeroF};
        uploadIndexedPatchTile(self, 12u + i, kOuterVertCoords[i][0], kOuterVertCoords[i][1],
                               slot5);
    }

    constexpr u32 kOuterHorizCoords[2][2] = {{0u, 2u}, {4u, 2u}};
    for (u32 i = 0u; i < 2u; ++i) {
        const f32 slot5[4] = {oneF, oneF, u32ToF32(i), zeroF};
        uploadIndexedPatchTile(self, 14u + i, kOuterHorizCoords[i][0], kOuterHorizCoords[i][1],
                               slot5);
    }

    constexpr u32 kInnerCornerCoords[4][2] = {{1u, 1u}, {3u, 1u}, {1u, 3u}, {3u, 3u}};
    for (u32 i = 0u; i < 4u; ++i) {
        const f32 slot5[4] = {zeroF, oneF, readGuestF32(kInnerCornerBiasTableAddr + i * 4u), zeroF};
        uploadIndexedPatchTile(self, 16u + i, kInnerCornerCoords[i][0], kInnerCornerCoords[i][1],
                               slot5);
    }

    const f32 twoF = readGuestF32(kConstTwoF32Addr);
    constexpr u32 kInnerVertCoords[2][2] = {{2u, 1u}, {2u, 3u}};
    for (u32 i = 0u; i < 2u; ++i) {
        const f32 slot5[4] = {oneF, twoF, u32ToF32(i), zeroF};
        uploadIndexedPatchTile(self, 20u + i, kInnerVertCoords[i][0], kInnerVertCoords[i][1],
                               slot5);
    }

    const f32 threeF = readGuestF32(kConstThreeF32Addr);
    constexpr u32 kInnerHorizCoords[2][2] = {{1u, 2u}, {3u, 2u}};
    for (u32 i = 0u; i < 2u; ++i) {
        const f32 slot5[4] = {oneF, threeF, u32ToF32(i), zeroF};
        uploadIndexedPatchTile(self, 22u + i, kInnerHorizCoords[i][0], kInnerHorizCoords[i][1],
                               slot5);
    }

    {
        const f32 slot5[4] = {twoF, zeroF, zeroF, zeroF};
        uploadIndexedPatchTile(self, 24u, 2u, 2u, slot5);
    }

    u8* rectBase = addGuestOffset(self, 0x168u);
    u8* uboBase = addGuestOffset(self, 0x338u);
    const f32 fourF = readGuestF32(kConstFourF32Addr);

    {
        u8* rect25 = addGuestOffset(rectBase, 25u * 16u);
        writeF32(rect25, zeroF);
        writeF32(addGuestOffset(rect25, 4u), zeroF);
        writeF32(addGuestOffset(rect25, 8u), oneF);
        writeF32(addGuestOffset(rect25, 12u), zeroF);
        const f32 slot0[4] = {oneF, zeroF, zeroF, zeroF};
        const f32 slot5[4] = {fourF, zeroF, zeroF, zeroF};
        uploadAndFlushPatchUbo(addGuestOffset(uboBase, 25u * 44u), slot0, slot5);
    }

    {
        u8* rect26 = addGuestOffset(rectBase, 26u * 16u);
        writeF32(rect26, zeroF);
        writeF32(addGuestOffset(rect26, 4u), oneF);
        writeF32(addGuestOffset(rect26, 8u), oneF);
        writeF32(addGuestOffset(rect26, 12u), oneF);
        uploadSpecialPatchTile(addGuestOffset(uboBase, 26u * 44u), oneF, zeroF, zeroF, oneF, fourF,
                               zeroF, oneF, zeroF);
    }

    {
        u8* rect27 = callPtr(kFnGetPatchRectAt, rectBase, 27u);
        u8* ubo27 = callPtr(kFnGetPatchUboAt, uboBase, 27u);
        writeF32(rect27, zeroF);
        writeF32(addGuestOffset(rect27, 4u), zeroF);
        writeF32(addGuestOffset(rect27, 8u), zeroF);
        writeF32(addGuestOffset(rect27, 12u), oneF);
        uploadSpecialPatchTile(ubo27, zeroF, oneF, zeroF, zeroF, fourF, oneF, zeroF, zeroF);
    }

    {
        u8* rect28 = callPtr(kFnGetPatchRectAt, rectBase, 28u);
        u8* ubo28 = callPtr(kFnGetPatchUboAt, uboBase, 28u);
        writeF32(rect28, oneF);
        writeF32(addGuestOffset(rect28, 4u), zeroF);
        writeF32(addGuestOffset(rect28, 8u), oneF);
        writeF32(addGuestOffset(rect28, 12u), oneF);
        uploadSpecialPatchTile(ubo28, zeroF, oneF, oneF, zeroF, fourF, oneF, oneF, zeroF);
    }
}

BOTW_EXPORT(0x036ccb64, &ksys::initPatchUniformBlocks_036ccb64);

} // namespace ksys
