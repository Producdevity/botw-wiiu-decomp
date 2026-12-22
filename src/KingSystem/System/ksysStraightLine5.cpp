#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

struct GuestSafeString {
    be<u32> cstr;
    be<u32> vtbl;
};

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u64>(*botw::guest_to_host<be<u64>>(addr));
#else
    (void)addr;
    return 0ull;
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

[[maybe_unused]] inline u32 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestU64(u32 addr, u64 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u64>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestF32(u32 addr, f32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<f32>>(addr) = val;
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
    const u32 target = static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) { return *reinterpret_cast<const gptr<u8>*>(p); }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<be<u64>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<gptr<u8>*>(p) = v; }

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline s32 callS32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
#endif
}

template <typename... Args> inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ull;
#endif
}

template <typename... Args> inline f64 callF64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0;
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

[[maybe_unused]] inline void initFixedSafeString(u8* buf, u32 capacity, u32 vtblAddr) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, 0x10263950u);
    writeU32(buf + 0x08u, capacity);
    callVoid(0x030b0fbcu, buf);
    const u8 nul = static_cast<u8>(readGuestU8(0x10263a00u));
    writeU8(readPtr(buf + 0x00u), nul);
    writeU32(buf + 0x04u, vtblAddr);
}

[[maybe_unused]] inline u32 queryMaterialInfoImpl(const u8* owner, u8* outInfo, const u8* posPtr,
                                                  bool hasModeFlag, u32 materialType) {
    botw::GuestLocal<std::array<u8, 16>> queryState{};
    writeU32(queryState->data() + 0x00u, 0u);
    writeU32(queryState->data() + 0x04u, 0u);
    writeU32(queryState->data() + 0x08u, readU32(posPtr + 0x00u));
    writeU32(queryState->data() + 0x0cu, readU32(posPtr + 0x08u));

    const u32 found =
        hasModeFlag ? callU32(0x03698dd4u, queryState->data() + 0x00u, queryState->data() + 0x04u,
                              queryState->data() + 0x08u, readU32(owner + 0x8cu), 0u)
                    : callU32(0x0369eab4u, queryState->data() + 0x00u, queryState->data() + 0x04u,
                              queryState->data() + 0x08u, readU32(owner + 0x8cu));

    botw::GuestLocal<std::array<u8, 12>> argTuple{};
    botw::GuestLocal<std::array<u8, 12>> matMask{};
    if (found == 0u) {
        u32 subMatVal = 0u;
        if (readS32(queryState->data() + 0x00u) == -1) {
            writeU32(queryState->data() + 0x00u, 0u);
            writeU32(queryState->data() + 0x04u, 0u);
        } else {
            subMatVal = readU32(queryState->data() + 0x04u);
        }
        callVoid(0x0333bbd8u, matMask.ptr(), argTuple->data() + 0x00u, subMatVal,
                 argTuple->data() + 0x04u, argTuple->data() + 0x08u, 1u);
    } else {
        writeU32(argTuple->data() + 0x00u, readU32(queryState->data() + 0x00u));
        callVoid(0x0333bbd8u, matMask.ptr(), argTuple->data() + 0x00u,
                 readU32(queryState->data() + 0x04u), argTuple->data() + 0x04u,
                 argTuple->data() + 0x08u, 1u);
    }

    writeU32(outInfo + 0x00u, readU32(matMask->data()));
    callVoid(0x0333bcecu, matMask.ptr(), 2u);
    writeU32(outInfo + 0x04u, materialType);
    writeU32(outInfo + 0x08u, ~readU32(owner + 0x58u));
    return 0u;
}

} // namespace

namespace ksys {

void initSoundDebugData03603098() {
    writeGuestU64(0x10558450u, callU64(0x040050a8u));
    writeGuestU64(0x10558458u, 0ull);
    writeGuestU32(0x10558460u, readGuestU32(0x102f8738u));
    writeGuestU32(0x10558464u, readGuestU32(0x102f873cu));
    writeGuestU32(0x10558468u, 0x008004efu);

    u32 entryIdx = 1u;
    if (readGuestU32(0x10486770u) == 0u) {
        writeGuestU32(0x10486770u, 1u);
    } else {
        entryIdx = readGuestU32(0x10490b54u) + 1u;
    }

    writeGuestU32(0x10490b54u, entryIdx);
    writeGuestU32(0x1055846cu, entryIdx);
    writeGuestU32(0x10558470u, 0x102f8740u);
    writeGuestU32(0x10558474u, 0x102f84b8u);
    writeGuestU32(0x10558478u, 9u);
    writeGuestU32(0x1055847cu, 0x10u);
    writeGuestU32(0x10558480u, 10u);
    writeGuestU32(0x10558484u, 0x10u);
    writeGuestU32(0x10558488u, 11u);
    writeGuestU32(0x1055848cu, 0x10u);
    writeGuestU32(0x10558490u, 12u);
    writeGuestU32(0x10558494u, 0x10u);
    writeGuestU32(0x10558498u, 0x1055890cu);
}

void initSystemParamTable037d322c() {
    u32 counter = 0u;
    if (readGuestU32(0x10486770u) == 0u) {
        writeGuestU32(0x10486770u, 1u);
    } else {
        counter = readGuestU32(0x10490b54u);
    }

    struct TableDesc {
        u32 baseAddr;
        u32 labelAddr;
        u32 firstId;
    };
    static constexpr std::array<TableDesc, 2> kTables = {{
        {0x10580488u, 0x1031cfc0u, 4u},
        {0x105804b8u, 0x1031cfd4u, 8u},
    }};

    for (const auto& table : kTables) {
        ++counter;
        writeGuestU32(table.baseAddr + 0x00u, counter);
        writeGuestU32(table.baseAddr + 0x04u, table.labelAddr);
        writeGuestU32(table.baseAddr + 0x08u, 0x1031cf18u);
        for (u32 i = 0u; i < 4u; ++i) {
            writeGuestU32(table.baseAddr + 0x0cu + i * 8u, table.firstId + i);
            writeGuestU32(table.baseAddr + 0x10u + i * 8u, 0x220u);
        }
        writeGuestU32(table.baseAddr + 0x2cu, 0x1055890cu);
    }

    writeGuestU32(0x10490b54u, counter);
}

void queryGroundMaterial031ab9cc(u8* outVec3, const u8* actor) {
    botw::GuestLocal<std::array<u8, 12>> outVec{};
    writeU32(outVec->data() + 0x00u, readGuestU32(0x1028dcd8u));
    writeU32(outVec->data() + 0x04u, readGuestU32(0x1028dcdcu));
    writeU32(outVec->data() + 0x08u, readGuestU32(0x1028dcd8u));

    u8* xlinkUser = readPtr(readPtr(actor + 0x398u) + 0x40u);
    if (xlinkUser != nullptr) {
        botw::GuestLocal<std::array<u8, 92>> raycast{};
        botw::GuestLocal<be<u32>> initArg{};
        *initArg = 0xfu;
        callVoid(0x034cc1f8u, raycast.ptr(), 0u, initArg.ptr());

        const f32 posX = readF32(actor + 0x204u);
        const f32 posY = readF32(actor + 0x214u);
        const f32 posZ = readF32(actor + 0x224u);
        const f32 startY = posY + readGuestF32(0x1028dce0u);
        const f32 endY = startY - readGuestF32(0x1028dce4u);

        botw::GuestLocal<std::array<u8, 12>> startPos{};
        botw::GuestLocal<std::array<u8, 12>> endPos{};
        writeF32(startPos->data() + 0x00u, posX);
        writeF32(startPos->data() + 0x04u, startY);
        writeF32(startPos->data() + 0x08u, posZ);
        writeF32(endPos->data() + 0x00u, posX);
        writeF32(endPos->data() + 0x04u, endY);
        writeF32(endPos->data() + 0x08u, posZ);

        callVoid(0x034c9dbcu, raycast.ptr(), startPos.ptr());
        callVoid(0x034c9dd8u, raycast.ptr(), endPos.ptr());

        botw::GuestLocal<be<u32>> layerArg{};
        *layerArg = 6u;
        callVoid(0x034c9b4cu, raycast.ptr(), layerArg.ptr());

        if (callU32(0x034cc2ccu, raycast.ptr(), 0u) != 0u) {
            botw::GuestLocal<std::array<u8, 12>> hitNormal{};
            callVoid(0x034c9f68u, raycast.ptr(), hitNormal.ptr());
            callVoid(0x034ca034u, raycast.ptr(), outVec.ptr());

            const u32 matBits = readU32(raycast->data() + 0x58u);
            const u32 matId = matBits & 0x3fu;
            const u32 subMat = (matBits >> 6u) & 0xfu;
            const u32 matVal = callU32(0x0383a3a0u, readGuestU32(0x1047c6e0u), matId, subMat);
            callVoid(0x03b9fc80u, xlinkUser, 0u, matId);
            callVoid(0x03b9fc80u, xlinkUser, 1u, matVal);
            callVoid(0x03b9fc80u, xlinkUser, 0xfu, matId);
        }

        callVoid(0x034cc278u, raycast.ptr(), 2u);
    }

    writeU32(outVec3 + 0x00u, readU32(outVec->data() + 0x00u));
    writeU32(outVec3 + 0x04u, readU32(outVec->data() + 0x04u));
    writeU32(outVec3 + 0x08u, readU32(outVec->data() + 0x08u));
}

void initColorPresetTable03194394() {
    struct PresetEntry {
        u32 dstAddr;
        u32 srcVecAddr;
        std::array<u32, 4> colorAddrs;
    };

    static constexpr std::array<PresetEntry, 9> kPresets = {{
        {0x1046cf94u, 0x1054a51cu, {0x1028c2a4u, 0x1028c168u, 0x1028c168u, 0x1028c2a8u}},
        {0x1046cfb8u, 0x1054a51cu, {0x1028c168u, 0x1028c168u, 0x1028c2acu, 0x1028c2a8u}},
        {0x1046cfdcu, 0x1054a51cu, {0x1028c168u, 0x1028c2b0u, 0x1028c2b0u, 0x1028c2a8u}},
        {0x1046d000u, 0x1054a51cu, {0x1028c2b0u, 0x1028c2b0u, 0x1028c168u, 0x1028c2a8u}},
        {0x1046d024u, 0x1054a51cu, {0x1028c2b0u, 0x1028c2b0u, 0x1028c2b0u, 0x1028c2a8u}},
        {0x1046d048u, 0x1054a51cu, {0x1028c174u, 0x1028c2b0u, 0x1028c168u, 0x1028c2a8u}},
        {0x1046d06cu, 0x1054a55cu, {0x1028c168u, 0x1028c17cu, 0x1028c17cu, 0x1028c2acu}},
        {0x1046d090u, 0x1054a55cu, {0x1028c168u, 0x1028c2b0u, 0x1028c2b0u, 0x1028c2a8u}},
        {0x1046d0b4u, 0x1054a51cu, {0x1028c2b4u, 0x1028c168u, 0x1028c168u, 0x1028c2a8u}},
    }};

    for (const auto& preset : kPresets) {
        for (u32 i = 0u; i < 4u; ++i) {
            writeGuestU32(preset.dstAddr + i * 4u, readGuestU32(preset.srcVecAddr + i * 4u));
            writeGuestU32(preset.dstAddr + 0x10u + i * 4u, readGuestU32(preset.colorAddrs[i]));
        }
    }
}

void initSystemStringTable037dd690() {
    writeGuestU64(0x10580560u, callU64(0x040050a8u));
    writeGuestU32(0x10580568u, 0u);
    writeGuestU32(0x1058056cu, 0u);
    writeGuestU32(0x10580570u, 0u);
    writeGuestU32(0x10580574u, readGuestU32(0x1031e388u));
    writeGuestU32(0x10580578u, readGuestU32(0x1031e38cu));
    writeGuestU32(0x1058057cu, 0x008004efu);
    writeGuestU32(0x10580580u, 0x1031e3f0u);
    writeGuestU32(0x10580584u, 0x10263910u);
    writeGuestU32(0x10580588u, 0x1031e454u);
    writeGuestU32(0x1058058cu, 0x10263910u);
    writeGuestU32(0x10580590u, 0x1031e390u);
    writeGuestU32(0x10580594u, 0x10263910u);
    writeGuestU32(0x10580598u, 3u);
    writeGuestU32(0x1058059cu, 2u);

    struct StrEntry {
        u32 dstAddr;
        u32 strAddr;
    };
    static constexpr std::array<StrEntry, 7> kEntries = {{
        {0x10580528u, 0x1031e414u},
        {0x10580530u, 0x1031e47cu},
        {0x10580538u, 0x1031e3b8u},
        {0x10580540u, 0x1031e494u},
        {0x10580548u, 0x1031e42cu},
        {0x10580550u, 0x1031e4b4u},
        {0x10580558u, 0x1031e3ccu},
    }};
    for (const auto& entry : kEntries) {
        writeGuestU32(entry.dstAddr + 0x00u, entry.strAddr);
        writeGuestU32(entry.dstAddr + 0x04u, 0x10263910u);
    }

    callVoid(0x030bb6a4u, guestPtr(0x105805a0u));
    callVoid(0x0420ce6cu, guestPtr(0x1047c37cu));
}

void enqueueArchiveLoad037eed08(u8* owner, u8* arg) {
    u8* target = readPtr(arg + 0x08u);
    if (target == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> msgOrReqBuf{};
    if (callU32(0x037ed488u, owner) == 0u) {
        callVoid(readGuestU32(readU32(target + 0x288u) + 0x1cu), target + 0x284u);
        callVoid(0x037f3768u, msgOrReqBuf.ptr(), guestPtr(0x1031fcd0u), readU32(target + 0x284u));
    }
    callVoid(0x037f61dcu, target, arg);

    botw::GuestLocal<std::array<u8, 0xc0>> loadArg{};
    writeU32(loadArg->data() + 0x1cu, 0x10263a00u);
    writeU32(loadArg->data() + 0x20u, 0x10263910u);
    writeU32(loadArg->data() + 0x24u, 0x1031f7ccu);
    initFixedSafeString(loadArg->data() + 0x34u, 0x80u, 0x1031f704u);

    botw::GuestLocal<std::array<u8, 80>> queryBuf{};
    callVoid(0x037e5bfcu, queryBuf.ptr());

    (*loadArg)[0x00] = 1u;
    (*loadArg)[0x01] = 1u;
    (*loadArg)[0x02] = 3u;
    writeU32(loadArg->data() + 0x04u, readU32(owner + 0xe4u));
    writePtr(loadArg->data() + 0x0cu, owner + 0x1ecu);
    writePtr(loadArg->data() + 0x10u, target);
    writePtr(loadArg->data() + 0x18u, owner + 0x1f4u);

    botw::GuestLocal<GuestSafeString> pathStr;
    pathStr->cstr = 0x1031fcc0u;
    pathStr->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, loadArg->data() + 0x1cu, pathStr.ptr());

    writeU32(msgOrReqBuf->data() + 0x00u, 0u);
    writePtr(msgOrReqBuf->data() + 0x04u, loadArg->data());
    writeU32(msgOrReqBuf->data() + 0x08u, 0u);
    callVoid(0x037d9294u, readPtr(owner + 0xf4u), msgOrReqBuf.ptr());
    callVoid(0x037e5be8u, queryBuf.ptr(), 0u);
}

u32 queryMaterialInfoWithMode038157a8(const u8* owner, u8* outInfo, u32 unusedKey,
                                      const u8* posPtr) {
    (void)unusedKey;
    return queryMaterialInfoImpl(owner, outInfo, posPtr, true, 8u);
}

void initEnvFilterTable03910708() {
    writeGuestU32(0x10595284u, readGuestU32(0x10338088u));
    writeGuestU32(0x10595254u, readGuestU32(0x103380b4u));
    writeGuestU32(0x10595268u, readGuestU32(0x103380c0u));
    writeGuestU32(0x10595260u, readGuestU32(0x103380bcu));
    writeGuestU32(0x10595280u, readGuestU32(0x103380b0u));
    writeGuestU32(0x10595258u, readGuestU32(0x103380b8u));
    writeGuestU32(0x1059525cu, readGuestU32(0x103380bcu));
    writeGuestU32(0x10595264u, readGuestU32(0x103380bcu));

    const f32 baseVal = readGuestF32(0x103380c4u);
    const f32 cThree = readGuestF32(0x10338090u);
    const f32 cHalf = readGuestF32(0x10338080u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(baseVal)));
    const f32 nr = static_cast<f32>(-((est * est) * baseVal - cThree));
    const f32 sqrtVal = (nr * (est * cHalf)) * baseVal;
    writeGuestF32(0x1059526cu, sqrtVal);

    const f32 scale = readGuestF32(0x103380a0u);
    const f32 num = readGuestF32(0x103380c8u);
    const u8 byteA = static_cast<u8>(static_cast<s32>(scale * (num / sqrtVal)));
    const u8 byteB = static_cast<u8>(static_cast<s32>(scale / sqrtVal));
    const u8 negA = static_cast<u8>(0u - static_cast<u32>(byteA));
    const u8 negB = static_cast<u8>(0u - static_cast<u32>(byteB));

    writeGuestU8(0x10595288u, byteA);
    writeGuestU8(0x10595289u, byteB);

    writeGuestU8(0x1047cf8cu, byteA);
    writeGuestU8(0x1047cf8du, negA);
    writeGuestU8(0x1047cf8fu, byteB);
    writeGuestU8(0x1047cf90u, byteB);
    writeGuestU8(0x1047cf92u, negB);
    writeGuestU8(0x1047cf94u, byteA);
    writeGuestU8(0x1047cf96u, negB);
    writeGuestU8(0x1047cf97u, negA);
    writeGuestU8(0x1047cf98u, byteB);
    writeGuestU8(0x1047cf99u, byteB);
    writeGuestU8(0x1047cf9au, byteA);
    writeGuestU8(0x1047cf9du, byteA);
    writeGuestU8(0x1047cf9fu, negA);
    writeGuestU8(0x1047cfa0u, negB);
    writeGuestU8(0x1047cfa1u, negA);
    writeGuestU8(0x1047cfa3u, negB);
    writeGuestU8(0x1047cfa6u, byteB);
    writeGuestU8(0x1047cfa7u, byteA);
    writeGuestU8(0x1047cfa8u, negA);
    writeGuestU8(0x1047cfa9u, negB);
    writeGuestU8(0x1047cfaau, byteA);
    writeGuestU8(0x1047cfabu, byteB);
    writeGuestU8(0x1047cfadu, negB);
    writeGuestU8(0x1047cfaeu, negA);

    writeGuestU32(0x10595274u, readGuestU32(0x103380bcu));
    writeGuestU32(0x10595270u, readGuestU32(0x103380bcu));
    writeGuestU32(0x1059527cu, readGuestU32(0x103380c0u));
    writeGuestU32(0x10595278u, readGuestU32(0x103380ccu));
}

u32 queryMaterialInfo0381593c(const u8* owner, u8* outInfo, u32 unusedKey, const u8* posPtr) {
    (void)unusedKey;
    return queryMaterialInfoImpl(owner, outInfo, posPtr, false, 6u);
}

void initCaptureTexture0361ce48(u8* owner, u8* nameSafeStr) {
    if (readU8(owner + 0x2fcu) == 0u) {
        botw::GuestLocal<be<u32>> initFlag{};
        *initFlag = 1u;
        callVoid(0x034ede7cu, readGuestPtr(0x1046ff74u), initFlag.ptr());
    }

    u8* heap = readPtr(readGuestPtr(0x1046ff74u) + 0x24u);
    if (heap == nullptr) {
        heap = callPtr(0x037d36acu);
        if (heap == nullptr) {
            return;
        }
    }

    const u32 colorR = readGuestU32(0x102fc28cu);
    const u32 colorG = readGuestU32(0x102fc290u);
    const u32 colorB = readGuestU32(0x102fc294u);
    writeU32(owner + 0xb8u, colorR);
    writeU32(owner + 0xbcu, colorG);
    writeU32(owner + 0xc0u, colorB);
    writeU32(owner + 0xc4u, colorB);
    writeU32(owner + 0xc8u, colorR);
    writeU32(owner + 0xccu, colorG);
    callVoid(0x03a75920u, owner + 0xb8u);

    callVoid(0x03a7e618u, owner + 0x18u, 1u, 0x1du, 0x500u, 0x2d0u, 1u, 1u, 0u, 0u, 1u, colorB,
             colorB, colorR, colorG);

    const u32 sizeArg = readU32(owner + 0x50u);
    const u32 alignArg = readU32(owner + 0x68u);
    u8* allocObj = callPtr(0x0308e5a0u, 0x1cu, heap, 4u);

    botw::GuestLocal<std::array<u8, 12>> allocInfo{};
    if (allocObj != nullptr) {
        callVoid(0x03a4d9f4u, allocObj);
        writeU32(allocObj + 0x18u, 0x102fc27cu);
        callVoid(0x03a4db98u, allocObj, sizeArg, heap, alignArg, 0u);
        callVoid(0x03a4d844u, allocInfo.ptr(), allocObj, 0u);
    } else {
        callVoid(0x03a4db98u, 0u, sizeArg, heap, alignArg, 0u);
        callVoid(0x03a4d844u, allocInfo.ptr(), 0u, 0u);
    }

    const u32 info0 = readU32(allocInfo->data() + 0x00u);
    const u32 info1 = readU32(allocInfo->data() + 0x04u);
    const u32 info2 = readU32(allocInfo->data() + 0x08u);
    writeU32(owner + 0x2ecu, info0);
    writeU32(owner + 0x2f0u, info1);
    writeU32(owner + 0x2f4u, info2);

    botw::GuestLocal<std::array<u8, 12>> copyBlock{};
    writeU32(copyBlock->data() + 0x00u, info0);
    writeU32(copyBlock->data() + 0x04u, info1);
    writeU32(copyBlock->data() + 0x08u, info2);
    callVoid(0x03a7e6f8u, owner + 0x18u, copyBlock.ptr(), 0u);

    writeU32(owner + 0x250u, readU32(owner + 0x250u) & 0xfffffffcu);
    writeU32(owner + 0x254u, readU32(owner + 0x254u) & 0xfffffff9u);
    writeU32(owner + 0x268u, readU32(owner + 0x268u) & 0xfffffeffu);
    callVoid(0x03421964u, heap);

    botw::GuestLocal<GuestSafeString> resHeapName;
    resHeapName->cstr = 0x102fc298u;
    resHeapName->vtbl = 0x10263910u;
    u8* resHeap = callPtr(0x030a5fa0u, 0x08700000u, resHeapName.ptr(), heap, 4u, 1u, 0u);
    writePtr(owner + 0x2e8u, resHeap);

    callVoid(readGuestU32(readU32(nameSafeStr + 0x04u) + 0x1cu), nameSafeStr);
    u8* gfxMgr = readGuestPtr(0x1046f5e0u);
    callVoid(0x03421a9cu, gfxMgr, readPtr(nameSafeStr), resHeap, heap);
    callVoid(0x034221acu, gfxMgr);

    writeU8(owner + 0x15u, 1u);
    writeU32(owner + 0x2f8u, 0xffffffffu);
}

u32 updateShaderParamGroups03689454(u8* owner, u8* paramObj) {
    if ((readU32(owner + 0x29e0u) & 2u) == 0u) {
        for (u32 i = 0u; i < 9u; ++i) {
            callVoid(readGuestU32(readU32(paramObj + 0x0cu) + 0x7cu), paramObj);
            callVoid(0x0367d55cu, owner + 0x18u + i * 0x46cu, paramObj);
        }
        callVoid(readGuestU32(readU32(paramObj + 0x0cu) + 0x7cu), paramObj);
        writeU32(owner + 0x29e0u, readU32(owner + 0x29e0u) | 0xff02u);
        return 1u;
    }

    u8* subMgr = readPtr(readGuestPtr(0x1047bf14u) + 0x940u);
    if (subMgr != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> foundBuf{};
        callVoid(0x03693424u, subMgr + 0x58u, foundBuf.ptr(), guestPtr(0x10304200u));
        u8* foundObj = readPtr(foundBuf->data() + 0x00u);
        if (foundObj != nullptr) {
            const f64 dVal = callF64(0x04211484u, readGuestU64(0x1054ab18u));
            const f64 scaled = readGuestF64(0x103041f8u) * dVal;
            writeU64(foundObj + 0x20u, callU64(0x04211720u, scaled));
            if (readU8(foundBuf->data() + 0x04u) != 0u) {
                writeU8(foundObj + 0x2cu, 1u);
            }
        }
    }
    return 0u;
}

s32 sampleEnvGridData0397e6dc(const u8* owner, u8* outBuf, u8* gridObj, u8* reqParam,
                              const u8* posPtr) {
    const s32 gridIdx = callS32(0x0397def8u, gridObj + 0x74u, posPtr);
    if (gridIdx < 0) {
        return -3;
    }

    const s32 status = callS32(0x0397e0fcu, gridObj, gridIdx);
    if (status != 0) {
        return status;
    }

    u8* subObj = readPtr(owner + 0x1d4u);
    if (subObj != nullptr && readU32(subObj + 0x18u) == 4u) {
        callVoid(0x0397e1acu, subObj, reqParam, gridIdx);
    }

    botw::GuestLocal<std::array<be<f32>, 3>> weights{};
    (*weights)[0] = readGuestF32(0x10549dd0u);
    (*weights)[1] = readGuestF32(0x10549dd4u);
    (*weights)[2] = readGuestF32(0x10549dd8u);
    callVoid(0x0397e544u, gridObj + 0x74u, weights.ptr(), gridIdx, posPtr);

    const f32 tx = static_cast<f32>((*weights)[0]);
    const f32 ty = static_cast<f32>((*weights)[1]);
    const f32 tz = static_cast<f32>((*weights)[2]);

    botw::GuestLocal<std::array<u8, 108>> cornerA{};
    botw::GuestLocal<std::array<u8, 108>> cornerB{};
    botw::GuestLocal<std::array<u8, 108>> lerpX0{};
    botw::GuestLocal<std::array<u8, 108>> lerpX1{};
    botw::GuestLocal<std::array<u8, 108>> lerpY0{};
    botw::GuestLocal<std::array<u8, 108>> lerpY1{};

    callVoid(0x0397e678u, gridObj, cornerA.ptr(), gridIdx, 0u);
    callVoid(0x0397e678u, gridObj, cornerB.ptr(), gridIdx, 1u);
    callVoid(0x03a72f54u, tx, lerpX0.ptr(), cornerA.ptr(), cornerB.ptr());

    callVoid(0x0397e678u, gridObj, cornerA.ptr(), gridIdx, 4u);
    callVoid(0x0397e678u, gridObj, cornerB.ptr(), gridIdx, 5u);
    callVoid(0x03a72f54u, tx, lerpX1.ptr(), cornerA.ptr(), cornerB.ptr());
    callVoid(0x03a72f54u, ty, lerpY0.ptr(), lerpX0.ptr(), lerpX1.ptr());

    callVoid(0x0397e678u, gridObj, cornerA.ptr(), gridIdx, 2u);
    callVoid(0x0397e678u, gridObj, cornerB.ptr(), gridIdx, 3u);
    callVoid(0x03a72f54u, tx, lerpX0.ptr(), cornerA.ptr(), cornerB.ptr());

    callVoid(0x0397e678u, gridObj, cornerA.ptr(), gridIdx, 6u);
    callVoid(0x0397e678u, gridObj, cornerB.ptr(), gridIdx, 7u);
    callVoid(0x03a72f54u, tx, lerpX1.ptr(), cornerA.ptr(), cornerB.ptr());
    callVoid(0x03a72f54u, ty, lerpY1.ptr(), lerpX0.ptr(), lerpX1.ptr());

    callVoid(0x03a72f54u, tz, outBuf, lerpY0.ptr(), lerpY1.ptr());
    return 0;
}

BOTW_EXPORT(0x03603098, &initSoundDebugData03603098);
BOTW_EXPORT(0x037d322c, &initSystemParamTable037d322c);
BOTW_EXPORT(0x031ab9cc, &queryGroundMaterial031ab9cc);
BOTW_EXPORT(0x03194394, &initColorPresetTable03194394);
BOTW_EXPORT(0x037dd690, &initSystemStringTable037dd690);
BOTW_EXPORT(0x037eed08, &enqueueArchiveLoad037eed08);
BOTW_EXPORT(0x038157a8, &queryMaterialInfoWithMode038157a8);
BOTW_EXPORT(0x03910708, &initEnvFilterTable03910708);
BOTW_EXPORT(0x0381593c, &queryMaterialInfo0381593c);
BOTW_EXPORT(0x0361ce48, &initCaptureTexture0361ce48);
BOTW_EXPORT(0x03689454, &updateShaderParamGroups03689454);
BOTW_EXPORT(0x0397e6dc, &sampleEnvGridData0397e6dc);

} // namespace ksys
