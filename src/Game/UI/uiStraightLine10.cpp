#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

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
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u32 guestAddrOf(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(p);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(p));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *p;
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(p));
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline s16 readS16(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s16>(*reinterpret_cast<const be<s16>*>(p));
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(p));
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(p));
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(p));
#else
    (void)p;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 val) {
#if BOTW_GUEST_LAYOUT
    *p = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU16(u8* p, u16 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u16>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeS32(u8* p, s32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<s32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeF32(u8* p, f32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<f32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* p, const u8* val) {
#if BOTW_GUEST_LAYOUT
    writeU32(p, botw::host_to_guest(val));
#else
    (void)p;
    (void)val;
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

[[maybe_unused]] inline f64 packedUintToDouble(u32 lowWord) {
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(lowWord);
    return std::bit_cast<f64>(bits);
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

[[maybe_unused]] inline void copyWords(u8* dst, const u8* src, u32 count) {
    for (u32 i = 0; i < count; ++i) {
        writeU32(dst + i * 4u, readU32(src + i * 4u));
    }
}

struct GuestSafeString {
    be<u32> cstr;
    be<u32> vtable;
};
BOTW_CHECK_SIZE(GuestSafeString, 0x08);

template <size_t N> struct GuestBufferedSafeString {
    be<u32> cstr;
    be<u32> vtable;
    be<u32> bufferSize;
    std::array<u8, N> buf;
};

template <size_t N>
[[maybe_unused]] inline void initBufferedSafeString(botw::GuestLocal<GuestBufferedSafeString<N>>& s,
                                                    u32 finalVtable) {
    s->cstr = guestAddrOf(s->buf.data());
    s->vtable = 0x10263950u;
    s->bufferSize = static_cast<u32>(N);
    callVoid(0x030b0fbcu, s.ptr());
    s->buf[0] = readGuestU8(0x10263a00u);
    s->vtable = finalVtable;
}

[[maybe_unused]] inline u32 resolveUiSoundHashEntry(const u8* self, u32 strOffset, u32 vtblOffset,
                                                    u32 globalStrAddr, u32 fmtAddr) {
    u8* globalStr = guestPtr(globalStrAddr);
    callVoid(readGuestU32(readU32(globalStr + 4u) + 0x1cu), globalStr);
    const u32 prefixPtr = readU32(globalStr);

    callVoid(readGuestU32(readU32(self + vtblOffset) + 0x1cu), self + strOffset);
    const u32 suffixPtr = readU32(self + strOffset);

    botw::GuestLocal<GuestBufferedSafeString<64>> fmtBuf;
    callVoid(0x02eac084u, fmtBuf.ptr(), guestPtr(fmtAddr), prefixPtr, suffixPtr);

    u8* gdtMgr = readGuestPtr(0x1046d5b0u);
    callVoid(readGuestU32(static_cast<u32>(fmtBuf->vtable) + 0x1cu), fmtBuf.ptr());
    const u32 hash = callU32(0x030c5d30u, guestPtr(static_cast<u32>(fmtBuf->cstr)));
    const u32 idx = callU32(0x0322de10u, readPtr(readPtr(gdtMgr + 0x70cu)), hash);
    return (readU32(gdtMgr + 0x740u) << 24) | idx;
}

[[maybe_unused]] inline void initUiCaptureTexture(u8* self, u8* texData, u8* texParam,
                                                  u32 slotOffset, u32 modeId) {
    callVoid(0x04004e58u, texData, texParam);
    writePtr(self + 0xc8u, callPtr(0x03c07520u, texData));

    u8* texObj = callPtr(0x02f38ec0u, readGuestPtr(0x1046bdd8u) + slotOffset);
    callVoid(0x03aee228u, texObj, texData, 0u);
    callVoid(0x04004fd0u, self + 0x2cu, texObj + 0x18u, 0x74u, 0u);

    writeU32(self + 0xacu, readU32(self + 0x38u));
    writeU32(self + 0xa4u, readU32(self + 0x3cu));
    writeU32(self + 0xb0u, 0x00010203u);
    writeU32(self + 0xa8u, 0u);
    writeU32(self + 0xa0u, 0u);
    callVoid(0x040046c8u, self + 0x2cu);

    botw::GuestLocal<std::array<u8, 4>> flagBuf;
    callVoid(0x03c53d80u, flagBuf.ptr()->data(), modeId, 1u);

    s32 width = readS32(texObj + 0x1cu);
    if (width < 1) {
        width = 1;
    }
    s32 height = static_cast<s32>(callU32(0x03a7e470u, texObj));
    const s32 texHeight = readS32(texObj + 0x20u);
    if (height < texHeight) {
        height = texHeight;
    }

    writeU32(self + 0x20u, 1u);
    writeU16(self + 0x24u, static_cast<u16>(width));
    writeU16(self + 0x26u, static_cast<u16>(height));
    writeU8(self + 0xccu, 1u);
    writeU8(self + 0x28u, flagBuf.ptr()->data()[3]);
}

[[maybe_unused]] inline void hideUiButtonHintByKey(u8* self, u32 strAddr) {
    botw::GuestLocal<GuestSafeString> key;
    key->cstr = strAddr;
    key->vtable = 0x10263910u;

    u8* layout = readPtr(self + 0x330u);
    const s32 packed = callS32(0x039860ecu, layout, key.ptr());
    const u32 arrIdx = static_cast<u32>(packed >> 16);

    u8* elemPtr = nullptr;
    if (arrIdx < readU32(layout + 0x1cu)) {
        elemPtr = readPtr(readPtr(layout + 0x24u) + arrIdx * 4u);
    }
    u8* target = readPtr(elemPtr);
    const s32 slotIdx = static_cast<s16>(packed);
    callVoid(readGuestU32(readU32(target + 0x74u) + 0x1b4u), target, slotIdx, 0u);
}

[[maybe_unused]] inline void scaleUiMatrixBottomRow(const u8* self, u8* mtx) {
    const f32 scaleX = readF32(self + 0x88u);
    const f32 scaleY = readF32(self + 0x8cu);

    writeF32(mtx + 0x20u, readF32(mtx + 0x20u) * scaleX);
    writeF32(mtx + 0x24u, readF32(mtx + 0x24u) * scaleX);
    writeF32(mtx + 0x28u, std::fmaf(readF32(mtx + 0x38u), scaleY, readF32(mtx + 0x28u)) * scaleX);
    writeF32(mtx + 0x2cu, std::fmaf(readF32(mtx + 0x2cu), scaleX, readF32(mtx + 0x3cu) * scaleY));
}

[[maybe_unused]] inline void negateUiMatrixRow(u8* row) {
    for (u32 i = 0; i < 4u; ++i) {
        writeF32(row + i * 4u, -readF32(row + i * 4u));
    }
}

[[maybe_unused]] inline u8* lookupUiDerivedPane(u8* layoutMgr, u32 nameAddr) {
    u8* root = readPtr(layoutMgr + 0x0cu);
    u8* pane = callPtr(readGuestU32(readU32(root + 8u) + 0x5cu), root, guestPtr(nameAddr), 1u);
    if (pane != nullptr) {
        pane = callPtr(0x03c49cb0u, pane);
    }
    return pane;
}

[[maybe_unused]] inline u8* findUiPaneBySafeString(u8* mgr, u32 nameAddr) {
    botw::GuestLocal<GuestSafeString> key;
    key->cstr = nameAddr;
    key->vtable = 0x10263910u;
    return callPtr(0x03009e0cu, mgr, key.ptr());
}

[[maybe_unused]] inline void applyUiTitleVisibility(u32 mode) {
    static constexpr std::array<u32, 9> kGroupA = {1u, 3u, 8u, 10u, 12u, 18u, 20u, 22u, 24u};
    static constexpr std::array<u32, 6> kGroupB = {9u, 13u, 19u, 21u, 23u, 25u};
    const u32 fnA = (mode == 0u) ? 0x02dae8b8u : 0x02dae8c0u;
    const u32 fnB = (mode == 0u) ? 0x02dae8c0u : 0x02dae8b8u;
    for (u32 id : kGroupA) {
        callVoid(fnA, id);
    }
    for (u32 id : kGroupB) {
        callVoid(fnB, id);
    }
    callVoid(0x03405148u, readGuestPtr(0x1046f428u), mode);
    callVoid(0x03058d44u, readGuestPtr(0x1046bdd8u), mode == 0u ? 1u : 0u);
}

} // namespace

namespace uking::ui {

u8* allocHeapBlock_030a7314(u8* heap, u32 size) {
    u8* block = callPtr(0x030a7274u, heap, size, readU8(heap + 0x94u));
    if (block == nullptr) {
        return nullptr;
    }

    const u32 blockSize = readU32(block + 0x0cu);
    if (blockSize - size < 0x11u) {
        callVoid(0x0308e808u, block + readS32(heap + 0xa4u));
        writeS32(heap + 0xa0u, readS32(heap + 0xa0u) - 1);
        callVoid(0x030a6e0cu, heap, block);
        return block;
    }

    const u32 remSize = (blockSize - size) - 0x10u;
    const u32 splitOff = remSize + static_cast<u32>(readU16(block + 0x0au)) + 0x10u;
    const u32 newGuestAddr = guestAddrOf(block) + splitOff;
    u8* newBlock = guestPtr(newGuestAddr);
    writeU32(block + 0x0cu, remSize);

    if (newGuestAddr == 0u) {
        writeGuestU32(0x0cu, size);
        callVoid(0x030a6e0cu, heap, nullptr);
        return nullptr;
    }

    writeU32(newBlock + 0x0cu, size);
    writeU16(newBlock + 0x0au, 0u);
    writeU16(newBlock + 0x08u, 0u);
    writeU32(newBlock + 0x04u, 0u);
    writeU32(newBlock + 0x00u, 0u);
    callVoid(0x030a6e0cu, heap, newBlock);
    return newBlock;
}

u32 statUiResourceFile_03093378(u8* self, u8* outSize, u8* pathArg) {
    botw::GuestLocal<std::array<u8, 2688>> cmdBlock;
    callVoid(0x04004ed8u, cmdBlock.ptr()->data());
    u8* fsClient = callPtr(0x03092d38u, self);

    botw::GuestLocal<GuestBufferedSafeString<256>> pathStr;
    initBufferedSafeString(pathStr, 0x1025f02cu);
    callVoid(readGuestU32(readU32(self + 0x50u) + 0xfcu), self, pathStr.ptr(), pathArg);
    callVoid(readGuestU32(static_cast<u32>(pathStr->vtable) + 0x1cu), pathStr.ptr());

    botw::GuestLocal<std::array<u8, 100>> fsStat;
    const s32 status = static_cast<s32>(callU32(0x04004eb8u, fsClient, cmdBlock.ptr()->data(),
                                                guestPtr(static_cast<u32>(pathStr->cstr)),
                                                fsStat.ptr()->data(), readU32(self + 0x5cu)));
    writeS32(self + 0x58u, status);
    if (status == 0) {
        writeU32(outSize, readU32(fsStat.ptr()->data() + 0x10u));
        return 1u;
    }
    return 0u;
}

f32 evalUiCurveHermite_030ca1b8(const u8* header, const u8* samples, f32 t) {
    const u8 flags = readU8(header + 3u);
    if ((flags & 1u) != 0u) {
        return readGuestF32(0x1027c028u);
    }
    if (t < readGuestF32(0x1027c028u)) {
        return readF32(samples);
    }

    const f64 u32Bias = readGuestF64(0x1027c048u);
    const s32 maxIdx = static_cast<s32>(static_cast<u32>(flags >> 1) - 1u);
    const f32 maxIdxF =
        static_cast<f32>(packedUintToDouble(static_cast<u32>(maxIdx) ^ 0x80000000u) - u32Bias);
    const f32 scaled = t * maxIdxF;
    const s32 idx = ppcFctiwz(static_cast<f64>(scaled));
    const f32 idxF =
        static_cast<f32>(packedUintToDouble(static_cast<u32>(idx) ^ 0x80000000u) - u32Bias);
    const f32 frac = scaled - idxF;
    const s32 byteOff = static_cast<s32>(static_cast<u32>(idx) << 3);
    if (idx >= maxIdx) {
        return readF32(samples + byteOff);
    }

    const f32 fracSq = frac * frac;
    const f32 c30 = readGuestF32(0x1027c030u);
    const f32 twoFrac = frac + frac;
    const f32 c30Frac = c30 * frac;
    const f32 c3c = readGuestF32(0x1027c03cu);
    const f32 twoFracSq = twoFrac * frac;
    const f32 c3cFrac = c3c * frac;
    const f32 c30FracSq = c30Frac * frac;
    const f32 c3cFracSq = c3cFrac * frac;
    const f32 w0Base = std::fmaf(twoFracSq, frac, -c30FracSq);
    const f32 fracCube = fracSq * frac;
    const f32 w2 = std::fmaf(c3cFracSq, frac, c30FracSq);
    const f32 c34 = readGuestF32(0x1027c034u);
    const f32 w1Base = fracCube - twoFracSq;

    const u8* pair = samples + byteOff;
    const f32 s0 = readF32(pair + 0x00u);
    const f32 s1 = readF32(pair + 0x04u);
    const f32 s2 = readF32(pair + 0x08u);
    const f32 s3 = readF32(pair + 0x0cu);

    const f32 w0 = w0Base + c34;
    const f32 term2 = s2 * w2;
    const f32 w1 = w1Base + frac;
    const f32 acc0 = std::fmaf(s0, w0, term2);
    const f32 w3 = fracCube - fracSq;
    const f32 acc1 = std::fmaf(s1, w1, acc0);
    return std::fmaf(s3, w3, acc1);
}

void addUiPaneTextDrawEntry_0308f9cc(u8* unusedCtx, u8* owner, const u8* pos, const u8* offset,
                                     u8* styleA, u8* styleB, u32 mode) {
    (void)unusedCtx;
    const f32 scale = readGuestF32(0x1025e83cu);
    const f32 offX = readF32(offset + 0u);
    const f32 offY = readF32(offset + 4u);
    const f32 posX = readF32(pos + 0u);
    const f32 posY = readF32(pos + 4u);

    botw::GuestLocal<std::array<u8, 56>> entryBuf;
    u8* entry = entryBuf.ptr()->data();

    writeF32(entry + 0x00u, std::fmaf(offX, scale, posX));
    writeF32(entry + 0x04u, -std::fmaf(offY, scale, -posY));
    writeU32(entry + 0x08u, readU32(pos + 8u));
    writeF32(entry + 0x0cu, offX);
    writeF32(entry + 0x10u, offY);
    writeU32(entry + 0x14u, readGuestU32(0x1054a51cu));
    writeU32(entry + 0x18u, readGuestU32(0x1054a520u));
    writeU32(entry + 0x1cu, readGuestU32(0x1054a524u));
    writeU32(entry + 0x20u, readGuestU32(0x1054a528u));
    writeU32(entry + 0x24u, readGuestU32(0x1054a51cu));
    writeU32(entry + 0x28u, readGuestU32(0x1054a520u));
    writeU32(entry + 0x2cu, readGuestU32(0x1054a524u));
    writeU32(entry + 0x30u, readGuestU32(0x1054a528u));
    writeU8(entry + 0x34u, 0u);

    if (mode == 0u) {
        callVoid(0x030a58b4u, entry, styleA, styleB);
    } else {
        callVoid(0x030a5900u, entry, styleA, styleB);
    }
    callVoid(0x030a5294u, owner + 0x104u, entry);
}

void setUiFlipMode_030c2454(u8* self, const u8* inMtx, u32 mode) {
    u8* mtx = self + 0x94u;
    callVoid(0x03c6fa4cu, inMtx, mtx);

    if (mode == 1u) {
        callVoid(0x030c1244u, mtx);
        negateUiMatrixRow(mtx + 0x00u);
    } else if (mode == 2u) {
        callVoid(0x030c1244u, mtx);
        negateUiMatrixRow(mtx + 0x10u);
    } else if (mode == 3u) {
        negateUiMatrixRow(mtx + 0x00u);
        negateUiMatrixRow(mtx + 0x10u);
    } else if (mode == 4u) {
        negateUiMatrixRow(mtx + 0x00u);
    } else if (mode == 5u) {
        negateUiMatrixRow(mtx + 0x10u);
    }

    writeU8(self + 0xecu, 1u);
    writeU8(self + 0x00u, 1u);
}

BOTW_EXPORT(0x030a7314, &uking::ui::allocHeapBlock_030a7314);
BOTW_EXPORT(0x03093378, &uking::ui::statUiResourceFile_03093378);
BOTW_EXPORT(0x030ca1b8, &uking::ui::evalUiCurveHermite_030ca1b8);
BOTW_EXPORT(0x0308f9cc, &uking::ui::addUiPaneTextDrawEntry_0308f9cc);
BOTW_EXPORT(0x030c2454, &uking::ui::setUiFlipMode_030c2454);

} // namespace uking::ui
