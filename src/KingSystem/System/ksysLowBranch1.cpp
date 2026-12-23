#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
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

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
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

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) { return *reinterpret_cast<const gptr<u8>*>(p); }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<gptr<u8>*>(p) = v; }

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

[[maybe_unused]] inline void writeGuestSafeString(u32 addr, u32 strAddr) {
    writeGuestU32(addr + 0x00u, strAddr);
    writeGuestU32(addr + 0x04u, 0x10263910u);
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

[[maybe_unused]] inline u8* assureAndGetSafeStrPtr(u8* safeStr) {
    callVoid(readGuestU32(readU32(safeStr + 0x04u) + 0x1cu), safeStr);
    return readPtr(safeStr);
}

[[maybe_unused]] inline u8* assureAndGetGuestSafeStrPtr(u32 safeStrAddr) {
    callVoid(readGuestU32(readGuestU32(safeStrAddr + 0x04u) + 0x1cu), guestPtr(safeStrAddr));
    return readGuestPtr(safeStrAddr);
}

[[maybe_unused]] inline void readYamlFloatPair(u8* yamlNode, u32 keyAddr, f32& outA, f32& outB,
                                               u32& ok, bool maskFirst) {
    botw::GuestLocal<std::array<u8, 8>> outerIter{};
    callVoid(0x0396bd98u, outerIter.ptr()->data());
    if (callS32(0x0396c2bcu, yamlNode, outerIter.ptr()->data(), guestPtr(keyAddr)) == 0) {
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> innerIter{};
    callVoid(0x0396bd98u, innerIter.ptr()->data());
    if (callS32(0x0396c904u, outerIter.ptr()->data(), innerIter.ptr()->data(), 0u) == 0) {
        return;
    }

    botw::GuestLocal<be<f32>> fValA{};
    u32 okA = callU32(0x0396cd04u, innerIter.ptr()->data(), fValA.ptr(), 0u);
    if (okA == 0u) {
        botw::GuestLocal<be<s32>> iValA(0);
        okA = callU32(0x0396cbccu, innerIter.ptr()->data(), iValA.ptr(), 0u);
        *fValA = static_cast<f32>(static_cast<f64>(static_cast<s32>(*iValA)));
    }
    outA = static_cast<f32>(*fValA);

    botw::GuestLocal<be<f32>> fValB{};
    u32 okB = callU32(0x0396cd04u, innerIter.ptr()->data(), fValB.ptr(), 1u);
    if (okB == 0u) {
        botw::GuestLocal<be<s32>> iValB(0);
        okB = callU32(0x0396cbccu, innerIter.ptr()->data(), iValB.ptr(), 1u);
        *fValB = static_cast<f32>(static_cast<f64>(static_cast<s32>(*iValB)));
    }
    outB = static_cast<f32>(*fValB);

    if (maskFirst) {
        ok = (okA & 1u) & okB;
    } else {
        ok = ok & okA & okB;
    }
}

struct ParamFieldSpec {
    u32 fnAddr;
    u32 fieldOffset;
    u32 nameAddr;
};

[[maybe_unused]] inline bool loadParamGroup(u8* dst, u8* arg, u32 globalPtrOffset,
                                            const std::array<ParamFieldSpec, 11>& specs) {
    bool allOk = true;
    botw::GuestLocal<GuestSafeString> keyStr;
    for (const auto& spec : specs) {
        keyStr->cstr = spec.nameAddr;
        keyStr->vtbl = 0x10263910u;
        const u32 sysPtr = readGuestU32(0x1046d5b0u);
        u8* mgr = readPtr(guestPtr(sysPtr + globalPtrOffset));
        const u8 flag = static_cast<u8>(readGuestU8(sysPtr + 0x714u));
        const s32 res =
            callS32(spec.fnAddr, mgr, dst + spec.fieldOffset, keyStr.ptr(), arg, flag, 1u);
        allOk = (res == 1) && allOk;
    }
    return allOk;
}

[[maybe_unused]] inline void initTextureAlloc(u8* mem, u32 size, u8* heap, u32 align, u32 flags,
                                              u8* outInfo) {
    if (mem == nullptr) {
        callVoid(0x03a4db98u, nullptr, size, heap, align, flags);
        callVoid(0x03a4d844u, outInfo, nullptr, 0u);
        return;
    }
    callVoid(0x03a4d9f4u, mem);
    writeU32(mem + 0x18u, 0x103058c0u);
    callVoid(0x03a4db98u, mem, size, heap, align, flags);
    callVoid(0x03a4d844u, outInfo, mem, 0u);
}

[[maybe_unused]] inline void initAglParamNode(u8* param, u32 vtblAddr, u32 keyAddr, u32 labelAddr,
                                              u32 groupAddr, u8* owner) {
    callVoid(0x03acfe58u, param);
    writeU32(param + 0x08u, vtblAddr);
    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = keyAddr;
    keyStr->vtbl = 0x10263910u;
    botw::GuestLocal<GuestSafeString> labelStr;
    labelStr->cstr = labelAddr;
    labelStr->vtbl = 0x10263910u;
    botw::GuestLocal<GuestSafeString> groupStr;
    groupStr->cstr = groupAddr;
    groupStr->vtbl = 0x10263910u;
    callVoid(0x03acfdfcu, param, keyStr.ptr(), labelStr.ptr(), groupStr.ptr(), owner);
}

} // namespace

namespace ksys {

void initGlobalTables0328cbfc() {
    writeGuestU32(0x1054cba8u, 0u);
    writeGuestU32(0x1054cbacu, readGuestU32(0x102a1968u));
    writeGuestU32(0x1054cbb0u, readGuestU32(0x102a196cu));
    writeGuestU32(0x1054cbb4u, 0x008004efu);

    static constexpr std::array<std::array<u32, 3>, 6> kIdTuples{{
        {0x0du, 2u, 0x0cu},
        {0x0eu, 3u, 0x0cu},
        {0x0fu, 4u, 0x0cu},
        {0x10u, 6u, 0x0cu},
        {0x15u, 1u, 0x12u},
        {0x16u, 0x14u, 0x13u},
    }};
    for (u32 i = 0u; i < 6u; ++i) {
        const u32 base = 0x1054cbb8u + i * 12u;
        writeGuestU32(base + 0u, kIdTuples[i][0]);
        writeGuestU32(base + 4u, kIdTuples[i][1]);
        writeGuestU32(base + 8u, kIdTuples[i][2]);
    }

    static constexpr std::array<u32, 7> kGroupA{{
        0x102a1a6cu,
        0x102a1b00u,
        0x102a1a18u,
        0x102a1a2cu,
        0x102a1b14u,
        0x102a1b2cu,
        0x102a1b44u,
    }};
    for (u32 i = 0u; i < 7u; ++i) {
        writeGuestSafeString(0x1054cc00u + i * 8u, kGroupA[i]);
    }
    callVoid(0x0420ce6cu, guestPtr(0x1046d660u));

    static constexpr std::array<u32, 23> kGroupB{{
        0x102a19b8u, 0x102a1a7cu, 0x102a1b54u, 0x102a1b60u, 0x102a1b6cu, 0x102a19e8u,
        0x102a1a88u, 0x102a1b7cu, 0x102a1b88u, 0x102a1a94u, 0x102a1b94u, 0x102a1ba0u,
        0x102a1aa0u, 0x102a1bacu, 0x102a1bc8u, 0x102a1be4u, 0x102a1ab0u, 0x102a1c04u,
        0x102a1c14u, 0x102a1a40u, 0x102a1c20u, 0x102a1c3cu, 0x102a1c54u,
    }};
    for (u32 i = 0u; i < 23u; ++i) {
        writeGuestSafeString(0x1054cc38u + i * 8u, kGroupB[i]);
    }
    callVoid(0x0420ce6cu, guestPtr(0x1046d66cu));

    static constexpr std::array<u32, 24> kGroupC{{
        0x102a19c0u, 0x102a19c8u, 0x102a1a4cu, 0x102a19d0u, 0x102a1990u, 0x102a1970u,
        0x102a1978u, 0x102a1980u, 0x102a1998u, 0x102a19d8u, 0x102a19a0u, 0x102a19a8u,
        0x102a1a58u, 0x102a19f8u, 0x102a1c70u, 0x102a1c88u, 0x102a1a08u, 0x102a1accu,
        0x102a19b0u, 0x102a19e0u, 0x102a1988u, 0x102a1ae0u, 0x102a1c9cu, 0x102a1cacu,
    }};
    for (u32 i = 0u; i < 24u; ++i) {
        writeGuestSafeString(0x1054ccf0u + i * 8u, kGroupC[i]);
    }
    callVoid(0x0420ce6cu, guestPtr(0x1046d678u));

    writeGuestSafeString(0x1054cdb0u, 0x102a1af0u);
    writeGuestSafeString(0x1054cdb8u, 0x102a1cb8u);
}

u32 readVec3Pairs03241ff8(u8* outFloats, u8* yamlNode) {
    f32 f0 = 0.0f;
    f32 f1 = 0.0f;
    f32 f2 = 0.0f;
    f32 f3 = 0.0f;
    f32 f4 = 0.0f;
    f32 f5 = 0.0f;
    u32 ok = 1u;

    readYamlFloatPair(yamlNode, 0x10298bc4u, f0, f1, ok, true);
    readYamlFloatPair(yamlNode, 0x10298bd0u, f2, f3, ok, false);
    readYamlFloatPair(yamlNode, 0x10298bdcu, f4, f5, ok, false);

    writeF32(outFloats + 0x00u, f0);
    writeF32(outFloats + 0x04u, f1);
    writeF32(outFloats + 0x0cu, f3);
    writeF32(outFloats + 0x08u, f2);
    writeF32(outFloats + 0x10u, f4);
    writeF32(outFloats + 0x14u, f5);
    return ok;
}

void setPostEffectFlag033edbdc(u8* unusedOwner, s32 enable) {
    (void)unusedOwner;
    u8* mgrBase = readGuestPtr(0x1046f428u);
    if (readU32(mgrBase + 0xbcu) == 0u || readPtr(readPtr(mgrBase + 0xc4u)) == nullptr) {
        return;
    }

    u8* inner = (readU32(mgrBase + 0xbcu) != 0u) ? readPtr(readPtr(mgrBase + 0xc4u)) : nullptr;
    if (readU32(inner + 0x41ecu) == 0u) {
        return;
    }

    u8* env = readPtr(inner + 0x41ecu);
    botw::GuestLocal<GuestSafeString> groupName;
    groupName->cstr = 0x102be930u;
    groupName->vtbl = 0x10263910u;
    const u32 idx = callU32(0x0398665cu, env, groupName.ptr());
    if (idx == 0xffffffffu) {
        return;
    }

    u8* entryPtr = nullptr;
    if (idx < readU32(env + 0x1cu)) {
        entryPtr = readPtr(readPtr(env + 0x24u) + idx * 4u);
    }
    u8* obj = readPtr(entryPtr);
    if (obj == nullptr) {
        return;
    }

    const u32 vtbl = readU32(obj + 0x74u);
    botw::GuestLocal<GuestSafeString> nameStr;

    nameStr->cstr = 0x102be920u;
    nameStr->vtbl = 0x10263910u;
    const u32 slotA = callU32(readGuestU32(vtbl + 0xc4u), obj, nameStr.ptr());

    nameStr->cstr = 0x102be928u;
    nameStr->vtbl = 0x10263910u;
    const u32 slotB = callU32(readGuestU32(vtbl + 0xc4u), obj, nameStr.ptr());

    nameStr->cstr = 0x102be940u;
    nameStr->vtbl = 0x10263910u;
    const u32 paramA = callU32(readGuestU32(vtbl + 0xd4u), obj, slotA, nameStr.ptr());

    nameStr->cstr = 0x102be940u;
    nameStr->vtbl = 0x10263910u;
    const u32 paramB = callU32(readGuestU32(vtbl + 0xd4u), obj, slotB, nameStr.ptr());

    u8* vecSrcA = callPtr(readGuestU32(vtbl + 0x154u), obj, slotA, paramA);
    botw::GuestLocal<std::array<be<u32>, 4>> vecA{};
    for (u32 i = 0u; i < 4u; ++i) {
        (*vecA)[i] = readU32(vecSrcA + i * 4u);
    }

    u8* vecSrcB = callPtr(readGuestU32(vtbl + 0x154u), obj, slotB, paramB);
    botw::GuestLocal<std::array<be<u32>, 4>> vecB{};
    for (u32 i = 0u; i < 4u; ++i) {
        (*vecB)[i] = readU32(vecSrcB + i * 4u);
    }

    const u32 flagBits = (enable != 0) ? readGuestU32(0x102be918u) : readGuestU32(0x102be91cu);
    (*vecA)[3] = flagBits;
    (*vecB)[3] = flagBits;

    callVoid(readGuestU32(vtbl + 0x15cu), obj, slotA, paramA, vecA.ptr());
    callVoid(readGuestU32(vtbl + 0x15cu), obj, slotB, paramB, vecB.ptr());
}

u8* loadEntry0388189c(u8* mgr, u8* heap, u8* nameCstr, u32 flags) {
    botw::GuestLocal<std::array<u8, 144>> pathBuf{};
    callVoid(0x0388225cu, pathBuf.ptr()->data(), guestPtr(0x1032bc10u));
    if (callS32(0x037efcd8u, readGuestPtr(0x1047c3c8u), pathBuf.ptr()->data(), 0u) == 0) {
        return nullptr;
    }

    u8* lockA = mgr + 0x9450u;
    callVoid(0x030bb668u, lockA);
    if (heap == nullptr) {
        heap = readPtr(readGuestPtr(0x1047c210u) + 0x1feb8u);
    }

    u8* lockB = mgr + 0x9414u;
    callVoid(0x030bb668u, lockB);
    u8* entry = callPtr(0x0388141cu, mgr, nameCstr);
    if (entry != nullptr) {
        const u32 nextRef = readU32(entry + 0x04u) + 1u;
        writeU32(entry + 0x04u, nextRef);
        callVoid(0x03788e70u, readGuestPtr(0x1047c210u), guestPtr(0x1032bbe0u), nextRef, nameCstr);
        callVoid(0x030bb69cu, lockB);
        callVoid(0x030bb69cu, lockA);
        return entry;
    }

    callVoid(0x030bb69cu, lockB);
    callVoid(0x030bb668u, lockB);
    entry = callPtr(0x038814b4u, mgr, 10u);
    if (entry != nullptr) {
        writeU32(entry + 0x04u, readU32(entry + 0x04u) + 1u);
    }
    callVoid(0x030bb69cu, lockB);

    if (entry != nullptr) {
        u8* subStr = nullptr;
        if (readU32(entry + 0x00u) != 0u) {
            u8* candidate =
                readPtr(readPtr(readPtr(readGuestPtr(0x1047e3f0u) + 0x14u) + 0x68u) + 0x28u);
            if (candidate != nullptr && readU8(candidate) != 0u) {
                subStr = candidate;
            }
        }
        if (callS32(0x038814ecu, entry, nameCstr, flags) != 0) {
            u8* lockC = mgr + 0x948cu;
            callVoid(0x030bb668u, lockC);
            callVoid(0x038816a8u, entry, heap, nameCstr, subStr);
            callVoid(0x030bb69cu, lockC);

            callVoid(0x030bb668u, lockB);
            writeU32(mgr + 0x0cu, readU32(mgr + 0x0cu) + readU32(entry + 0x0cu));
            writeU32(mgr + 0x10u, readU32(mgr + 0x10u) + readU32(entry + 0x10u));
            writeU32(mgr + 0x08u, readU32(mgr + 0x08u) + 1u);
            callVoid(0x030bb69cu, lockB);

            const f32 scale = readGuestF32(0x1032bbd0u);
            const f32 totalMb =
                (static_cast<f32>(static_cast<f64>(readS32(mgr + 0x10u))) * scale) * scale;
            callVoid(0x03788e70u, totalMb, readGuestPtr(0x1047c210u), guestPtr(0x1032bc58u),
                     readU32(entry + 0x04u), nameCstr, readU32(entry + 0x00u),
                     readU32(mgr + 0x08u));
            callVoid(0x030bb69cu, lockA);
            return entry;
        }
        callVoid(0x030bb668u, lockB);
        writeU32(entry + 0x04u, readU32(entry + 0x04u) - 1u);
        callVoid(0x030bb69cu, lockB);
    }

    callVoid(0x03788e70u, readGuestPtr(0x1047c210u), guestPtr(0x1032bc24u), nameCstr);
    callVoid(0x030bb69cu, lockA);
    return nullptr;
}

u8* allocHeapBlock038e2288(u8* heap, u8* block, s32 size, s32 alignOrOffset, u32 alignVal) {
    const s32 blockSize = readS32(block + 0x04u);
    u8* splitBlock = nullptr;
    if (readU32(block + 0x00u) != 0xd15ab1edu) {
        callVoid(0x038e0780u, heap, heap + 0x2ff4u);
        callVoid(0x038e0b44u, heap, heap + 0x2ff4u, 1u);
    }
    callVoid(0x038e2204u, heap, block);
    callVoid(0x038e1004u, heap, block);

    u8* allocBlock = block;
    s32 hdrSize = alignOrOffset;
    if (hdrSize < 1) {
        const s32 step = hdrSize + 0x20;
        const u32 rem = static_cast<u32>(-step);
        const s32 newSize = blockSize + step;
        if (rem < 0x25u) {
            hdrSize = -hdrSize;
            writeU16(block + 0x18u,
                     static_cast<u16>(static_cast<s16>(blockSize - (hdrSize + size))));
            writeU32(block + 0x00u, 0xad000d1eu);
            writeU32(block + 0x14u, 0u);
            writeU32(block + 0x18u, readU32(block + 0x18u) & 0xffff3fffu);
        } else {
            splitBlock = block + static_cast<s32>(rem);
            callVoid(0x038e1004u, heap, splitBlock);
            const s32 oldStep = readS32(block + 0x04u);
            u8* nextBlock = (oldStep != 0) ? (block + oldStep) : nullptr;
            writeU32(block + 0x04u, rem);
            writeU32(splitBlock + 0x08u, static_cast<u32>(step));
            hdrSize = 0x20;
            writeU32(splitBlock + 0x04u, static_cast<u32>(newSize));
            writeU32(nextBlock + 0x08u, static_cast<u32>(-newSize));
            writeU16(splitBlock + 0x18u,
                     static_cast<u16>(static_cast<s16>(newSize - (size + 0x20))));
            writeU32(splitBlock + 0x00u, 0xad000d1eu);
            writeU32(splitBlock + 0x14u, 0u);
            writeU32(splitBlock + 0x18u, readU32(splitBlock + 0x18u) & 0xffff3fffu);
            allocBlock = splitBlock;
        }
    } else {
        const s32 total = static_cast<s32>((static_cast<u32>(size) + 3u) & 0xfffffffcu) + hdrSize;
        const u32 rem = static_cast<u32>(blockSize - total);
        if (rem < 0x25u) {
            writeU16(block + 0x18u, static_cast<u16>(rem));
            writeU32(block + 0x00u, 0xad000d1eu);
            writeU32(block + 0x14u, 0u);
            writeU32(block + 0x18u, readU32(block + 0x18u) & 0xffff3fffu);
        } else {
            splitBlock = block + total;
            callVoid(0x038e1004u, heap, splitBlock);
            const s32 oldStep = readS32(block + 0x04u);
            u8* nextBlock = (oldStep != 0) ? (block + oldStep) : nullptr;
            writeU32(block + 0x04u, static_cast<u32>(total));
            writeU32(splitBlock + 0x04u, rem);
            writeU32(splitBlock + 0x08u, static_cast<u32>(-total));
            writeU32(nextBlock + 0x08u, static_cast<u32>(-static_cast<s32>(rem)));
            writeU16(block + 0x18u, 0u);
            writeU32(block + 0x00u, 0xad000d1eu);
            writeU32(block + 0x14u, 0u);
            writeU32(block + 0x18u, readU32(block + 0x18u) & 0xffff3fffu);
        }
    }

    u32 log2 = 0u;
    if ((alignVal >> 16) != 0u) {
        log2 = 16u;
        alignVal >>= 16;
    }
    if ((alignVal >> 8) != 0u) {
        log2 |= 8u;
        alignVal >>= 8;
    }
    if ((alignVal >> 4) != 0u) {
        log2 |= 4u;
        alignVal >>= 4;
    }
    if ((alignVal >> 2) != 0u) {
        log2 |= 2u;
        alignVal >>= 2;
    }
    if ((alignVal >> 1) != 0u) {
        log2 |= 1u;
    }

    writeU8(allocBlock + 0x1du, 0u);
    writeU8(allocBlock + 0x1cu, 0u);
    writeU16(allocBlock + 0x1eu, static_cast<u16>(static_cast<s16>(hdrSize)));
    writeU32(allocBlock + 0x18u,
             (((log2 - 1u) << 10) & 0x3c00u) | (readU32(allocBlock + 0x18u) & 0xffffc3ffu));
    writeU16(allocBlock + hdrSize - 2, static_cast<u16>(static_cast<s16>(hdrSize)));

    if (splitBlock != nullptr) {
        callVoid(0x038e1620u, heap, splitBlock);
    }
    callVoid(0x038e1620u, heap, block);

    const s32 usedDelta = readS32(allocBlock + 0x04u);
    writeU32(heap + 0x2fecu, static_cast<u32>(readS32(heap + 0x2fecu) + usedDelta));
    writeU32(heap + 0x2ff0u, static_cast<u32>(readS32(heap + 0x2ff0u) - usedDelta));
    return allocBlock + hdrSize;
}

u8* ctor03982328(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x344u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03983438u, self);
    writeU32(self + 0x18u, 0x10349abcu);
    writeU32(self + 0x1cu, 0x10349ba4u);

    u8* p0 = self + 0x2f8u;
    initAglParamNode(p0, 0x103496b0u, 0x103498ccu, 0x103498a8u, 0x1034942bu, self);
    writeU32(p0 + 0x0cu, readGuestU32(0x10549ddcu));
    writeU32(p0 + 0x10u, readGuestU32(0x10549de0u));
    writeU32(p0 + 0x14u, readGuestU32(0x10549de4u));
    writeU32(self + 0x300u, 0x103497d0u);

    u8* p1 = self + 0x310u;
    initAglParamNode(p1, 0x10349500u, 0x103498c0u, 0x103498b0u, 0x10349428u, self);
    writeU8(p1 + 0x0cu, 1u);

    u8* p2 = self + 0x320u;
    initAglParamNode(p2, 0x10349620u, 0x103498a0u, 0x103498e4u, 0x103498f4u, self);
    writeU32(p2 + 0x0cu, readGuestU32(0x1034989cu));

    u8* p3 = self + 0x330u;
    initAglParamNode(p3, 0x10349620u, 0x103498d8u, 0x10349908u, 0x10349918u, self);
    writeU32(p3 + 0x0cu, readGuestU32(0x10349860u));

    writeU8(self + 0x340u, 0u);
    return self;
}

void formatEntryDesc038cb350(u8* unusedOwner, u8* outStr, u8* tagSafeStr, u8* entry,
                             s32 includeSuffix) {
    (void)unusedOwner;
    u8* suffixCStr = guestPtr(0x10332580u);
    const u32 mode = callU32(0x0342fbb4u, entry);
    if (mode == 0u) {
        u8* tagA = assureAndGetSafeStrPtr(tagSafeStr);
        u8* tagB = assureAndGetSafeStrPtr(tagSafeStr);
        if (includeSuffix != 0 && readU8(entry + 0x4a8u) != 0u) {
            suffixCStr = assureAndGetGuestSafeStrPtr(0x1058d43cu);
        }
        u8* entryName = callPtr(0x0342fba0u, entry);
        callVoid(0x030b0e10u, outStr, guestPtr(0x10332584u), tagA, tagB, entryName, suffixCStr);
        return;
    }

    if (mode == 1u) {
        u8* tagA = assureAndGetSafeStrPtr(tagSafeStr);
        u8* tagB = assureAndGetSafeStrPtr(tagSafeStr);
        u32 subEntryAddr = 0x10554c20u;
        const u32 subIdx = readU32(entry + 0x2acu);
        if (subIdx < 6u) {
            subEntryAddr += subIdx * 8u;
        }
        u8* subStr = assureAndGetGuestSafeStrPtr(subEntryAddr);
        if (includeSuffix != 0 && readU8(entry + 0x4a8u) != 0u) {
            suffixCStr = assureAndGetGuestSafeStrPtr(0x1058d43cu);
        }
        u8* entryName = callPtr(0x0342fba0u, entry);
        callVoid(0x030b0e10u, outStr, guestPtr(0x10332598u), tagA, tagB, subStr, entryName,
                 suffixCStr);
        return;
    }

    if (mode == 2u) {
        u8* tagA = assureAndGetSafeStrPtr(tagSafeStr);
        u8* tagB = assureAndGetSafeStrPtr(tagSafeStr);
        if (includeSuffix != 0 && readU8(entry + 0x4a8u) != 0u) {
            suffixCStr = assureAndGetGuestSafeStrPtr(0x1058d43cu);
        }
        callVoid(0x030b0e10u, outStr, guestPtr(0x103325acu), tagA, tagB, suffixCStr);
    }
}

void registerActor03317400(u8* owner, u8* actor) {
    if (actor == nullptr) {
        callVoid(0x0378da14u, owner + 0x1cu);
        return;
    }

    if (callS32(readGuestU32(readU32(actor + 0xe8u) + 0x41cu), actor) == 0) {
        return;
    }
    if (callS32(0x0378da58u, owner + 0x1cu, actor) != 0) {
        return;
    }

    callVoid(0x0378dce8u, owner + 0x1cu, actor, 0u);

    botw::GuestLocal<std::array<u8, 48>> info{};
    u8* d = info.ptr()->data();
    const u32 emptyVtbl = readGuestU32(0x10549ff0u);
    callVoid(readGuestU32(emptyVtbl + 0x1cu), guestPtr(0x10549fecu));
    const u32 emptyStrAddr = readGuestU32(0x10549fecu);
    writeU32(d + 0x00u, emptyStrAddr);
    for (u32 i = 1u; i < 6u; ++i) {
        callVoid(readGuestU32(emptyVtbl + 0x1cu), guestPtr(0x10549fecu));
        writeU32(d + i * 4u, emptyStrAddr);
    }
    writeU32(d + 0x18u, readGuestU32(0x102ae4f4u));
    writeU32(d + 0x1cu, 0xffffffffu);
    writeU32(d + 0x20u, 0xffffffffu);
    writeU32(d + 0x24u, 0u);
    writeU32(d + 0x28u, 0xffffffffu);
    writeU8(d + 0x2cu, 0u);

    callVoid(readGuestU32(readU32(actor + 0x08u) + 0x1cu), actor + 0x04u);
    writeU32(d + 0x00u, readU32(actor + 0x04u));

    if (readGuestU32(0x1048688cu) == 0u) {
        writeGuestU32(0x1048688cu, 1u);
        writeGuestU32(0x104868f0u, 0x102ae010u);
    }

    if (callS32(readGuestU32(readU32(actor + 0xe8u) + 0x0cu), actor) == 0) {
        actor = nullptr;
    }

    if (actor != nullptr) {
        callVoid(0x030bb668u, actor + 0x578u);
        callVoid(0x030bb69cu, actor + 0x578u);
        callVoid(readGuestU32(readU32(actor + 0x5d8u) + 0x1cu), actor + 0x5d4u);
        writeU32(d + 0x10u, readU32(actor + 0x5d4u));
        callVoid(readGuestU32(readU32(actor + 0x83cu) + 0x1cu), actor + 0x838u);
        writeU32(d + 0x14u, readU32(actor + 0x838u));
        const f32 dist = callF32(0x032e429cu, actor);
        writeF32(d + 0x18u, dist);
        writeU32(d + 0x1cu, readU32(actor + 0x7b8u));
        writeU32(d + 0x20u, readU32(actor + 0x7bcu));
    }

    callVoid(0x0330e0c0u, owner, d, 5u);

    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = readU32(d + 0x00u);
    keyStr->vtbl = 0x10263910u;
    u8* gMgr = readGuestPtr(0x1047c318u);
    if (gMgr != nullptr && readU32(gMgr + 0x11cu) != 0u) {
        const f32 radius = callF32(0x03143a18u, readGuestF32(0x102ae4fcu), keyStr.ptr());
        writeF32(owner + 0x94u, radius * radius);
    }
}

BOTW_EXPORT(0x0328cbfc, &initGlobalTables0328cbfc);
BOTW_EXPORT(0x03241ff8, &readVec3Pairs03241ff8);
BOTW_EXPORT(0x033edbdc, &setPostEffectFlag033edbdc);
BOTW_EXPORT(0x0388189c, &loadEntry0388189c);
BOTW_EXPORT(0x038e2288, &allocHeapBlock038e2288);
BOTW_EXPORT(0x03982328, &ctor03982328);
BOTW_EXPORT(0x038cb350, &formatEntryDesc038cb350);
BOTW_EXPORT(0x03317400, &registerActor03317400);

} // namespace ksys
