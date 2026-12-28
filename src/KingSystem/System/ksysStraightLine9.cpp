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

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<be<s32>*>(p) = v; }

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

[[maybe_unused]] inline void initFixedSafeString(u8* buf, u32 capacity, u32 vtblAddr) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, 0x10263950u);
    writeU32(buf + 0x08u, capacity);
    callVoid(0x030b0fbcu, buf);
    const u8 nul = static_cast<u8>(readGuestU8(0x10263a00u));
    writeU8(readPtr(buf + 0x00u), nul);
    writeU32(buf + 0x04u, vtblAddr);
}

[[maybe_unused]] inline s32 searchBoneIndexAndLog(u8* modelObj, u32 boneNameAddr, u32 errFmtAddr) {
    botw::GuestLocal<GuestSafeString> boneName;
    boneName->cstr = boneNameAddr;
    boneName->vtbl = 0x10263910u;

    const u32 vtbl = readU32(modelObj + 0x74u);
    const s32 boneIdx = callS32(readGuestU32(vtbl + 0x3cu), modelObj, boneName.ptr());
    if (boneIdx < 0) {
        botw::GuestLocal<GuestSafeString> modelName;
        callVoid(readGuestU32(readU32(modelObj + 0x74u) + 0x2cu), modelObj, modelName.ptr());
        callVoid(readGuestU32(static_cast<u32>(modelName->vtbl) + 0x1cu), modelName.ptr());
        botw::GuestLocal<std::array<u8, 268>> errMsg{};
        callVoid(0x0343f4ecu, errMsg.ptr(), guestPtr(errFmtAddr),
                 guestPtr(static_cast<u32>(modelName->cstr)));
    }
    return boneIdx;
}

} // namespace

namespace ksys {

u32 readVec3FromConfig0323f810(u8* outVec, u8* cfg) {
    const f32 defVal = readGuestF32(0x10298b64u);
    botw::GuestLocal<std::array<be<f32>, 3>> vals{};
    (*vals)[0] = defVal;
    (*vals)[1] = defVal;
    (*vals)[2] = defVal;

    u32 ok0 = callU32(0x0396c600u, cfg, vals->data() + 0, guestPtr(0x10298b70u));
    if (ok0 == 0u) {
        botw::GuestLocal<be<s32>> intVal(0);
        ok0 = callU32(0x0396c450u, cfg, intVal.ptr(), guestPtr(0x10298b70u));
        (*vals)[0] = static_cast<f32>(static_cast<f64>(static_cast<s32>(*intVal)));
    }
    u32 combined = ok0 & 1u;

    u32 ok1 = callU32(0x0396c600u, cfg, vals->data() + 1, guestPtr(0x10298b7cu));
    if (ok1 == 0u) {
        botw::GuestLocal<be<s32>> intVal(0);
        ok1 = callU32(0x0396c450u, cfg, intVal.ptr(), guestPtr(0x10298b7cu));
        (*vals)[1] = static_cast<f32>(static_cast<f64>(static_cast<s32>(*intVal)));
    }
    combined &= ok1;

    u32 ok2 = callU32(0x0396c600u, cfg, vals->data() + 2, guestPtr(0x10298b88u));
    if (ok2 == 0u) {
        botw::GuestLocal<be<s32>> intVal(0);
        ok2 = callU32(0x0396c450u, cfg, intVal.ptr(), guestPtr(0x10298b88u));
        (*vals)[2] = static_cast<f32>(static_cast<f64>(static_cast<s32>(*intVal)));
    }
    combined &= ok2;

    writeF32(outVec + 0x00u, static_cast<f32>((*vals)[0]));
    writeF32(outVec + 0x04u, static_cast<f32>((*vals)[1]));
    writeF32(outVec + 0x08u, static_cast<f32>((*vals)[2]));
    return combined;
}

void resolveResourceEntry035fdd20(u8* unusedOwner, u8* outDst, u8* keyArg, u8* paramArg) {
    (void)unusedOwner;
    botw::GuestLocal<std::array<u8, 8>> resHandle{};
    callVoid(0x03a38bf4u, resHandle.ptr());

    if (keyArg != nullptr && callU32(0x03394870u, keyArg, 0x2a2d0822u) == 0u) {
        botw::GuestLocal<GuestSafeString> keyStr;
        keyStr->cstr = readU32(keyArg + 0x04u);
        keyStr->vtbl = 0x10263910u;
        callVoid(0x0339c4b4u, keyStr.ptr(), keyArg);
        callVoid(readGuestU32(static_cast<u32>(keyStr->vtbl) + 0x1cu), keyStr.ptr());

        botw::GuestLocal<be<u32>> resolvedStrPtr{};
        callVoid(0x0310f1a0u, readGuestPtr(0x1046ca84u), resolvedStrPtr.ptr(),
                 static_cast<u32>(keyStr->cstr));

        botw::GuestLocal<std::array<u8, 272>> fixedStr{};
        initFixedSafeString(fixedStr->data(), 0x100u, 0x102f7948u);
        callVoid(0x030b0e10u, fixedStr.ptr(), guestPtr(0x102f79d0u),
                 static_cast<u32>(*resolvedStrPtr));

        u8* found = callPtr(0x03a37d9cu, readGuestPtr(0x1047e628u), fixedStr.ptr());
        if (found != nullptr) {
            callVoid(readGuestU32(static_cast<u32>(keyStr->vtbl) + 0x1cu), keyStr.ptr());
            callVoid(0x030b0e10u, fixedStr.ptr(), guestPtr(0x102f79c8u),
                     static_cast<u32>(keyStr->cstr));
            callVoid(readGuestU32(readU32(fixedStr->data() + 0x04u) + 0x1cu), fixedStr.ptr());

            botw::GuestLocal<std::array<u8, 8>> tmpHandle{};
            callVoid(0x03a38ad0u, found, tmpHandle.ptr(), readPtr(fixedStr->data()));
            callVoid(0x03a38d9cu, resHandle.ptr(), tmpHandle.ptr());
        }
    }

    callVoid(0x036108d0u, outDst, paramArg, resHandle.ptr());
}

u8* loadShaderResource0340f0e0(u8* owner, u8* nameSafeStr) {
    botw::GuestLocal<std::array<u8, 1040>> pathStr{};
    initFixedSafeString(pathStr->data(), 0x400u, 0x102c10a4u);

    callVoid(readGuestU32(readU32(nameSafeStr + 0x04u) + 0x1cu), nameSafeStr);
    callVoid(0x030b0e10u, pathStr.ptr(), guestPtr(0x102c1bf8u), guestPtr(0x102c1c00u),
             readPtr(nameSafeStr));

    botw::GuestLocal<std::array<u8, 84>> loadArg{};
    u8* la = loadArg->data();
    callVoid(0x037e5bfcu, loadArg.ptr());
    writeU32(la + 0x50u, 0u);
    callVoid(0x030b0cb8u, la + 0x48u, pathStr.ptr());
    writeU32(la + 0x20u, readU32(owner + 0x14u));
    writeU8(la + 0x16u, 1u);

    botw::GuestLocal<GuestSafeString> extStr;
    extStr->cstr = 0x102c1c08u;
    extStr->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, la + 0x08u, extStr.ptr());
    writeU32(la + 0x50u, callU32(0x037d36f8u, readPtr(owner + 0x0cu)));

    u8* res = callPtr(0x037f0eb8u, readGuestPtr(0x1047c3c8u), loadArg.ptr());
    if (readGuestU32(0x104867c8u) == 0u) {
        writeGuestU32(0x104867c8u, 1u);
        writeGuestU32(0x1049160cu, 0x102c111cu);
    }
    if (res == nullptr || callU32(readGuestU32(readU32(res) + 0x0cu), res) == 0u) {
        res = nullptr;
    }
    callVoid(0x037e5be8u, loadArg.ptr(), 0u);
    return res;
}

void copyBoneTransformA0343bbc8(u8* unusedOwner, u8* dstModel, u8* srcModel) {
    (void)unusedOwner;
    const s32 srcIdx = searchBoneIndexAndLog(srcModel, 0x102c6344u, 0x102c633cu);
    const s32 dstIdx = searchBoneIndexAndLog(dstModel, 0x102c634cu, 0x102c633cu);
    if (dstIdx < 0) {
        return;
    }
    if (srcIdx >= 0) {
        botw::GuestLocal<std::array<u8, 48>> mtx{};
        botw::GuestLocal<std::array<u8, 12>> vec{};
        callVoid(readGuestU32(readU32(srcModel + 0x74u) + 0x64u), srcModel, mtx.ptr(), vec.ptr(),
                 srcIdx);
        callVoid(readGuestU32(readU32(dstModel + 0x74u) + 0x54u), dstModel, mtx.ptr(), dstIdx);
    }
}

void copyBoneTransformB0343ce24(u8* unusedOwner, u8* dstModel, u8* srcModel) {
    (void)unusedOwner;
    const s32 srcIdx = searchBoneIndexAndLog(srcModel, 0x102c63fcu, 0x102c63ecu);
    const s32 dstIdx = searchBoneIndexAndLog(dstModel, 0x102c63f4u, 0x102c63ecu);
    if (dstIdx < 0) {
        return;
    }
    if (srcIdx >= 0) {
        botw::GuestLocal<std::array<u8, 48>> mtx{};
        callVoid(readGuestU32(readU32(srcModel + 0x74u) + 0x74u), srcModel, mtx.ptr(), srcIdx);
        callVoid(readGuestU32(readU32(dstModel + 0x74u) + 0x6cu), dstModel, mtx.ptr(), dstIdx);
    }
}

void initEffectSystem033efbd4(u8* sys, u8* heap) {
    u8* allocHeap = heap;
    if (allocHeap == nullptr) {
        allocHeap = callPtr(0x030aa1acu, readGuestPtr(0x1046c8b0u));
    }
    u8* buf = callPtr(readGuestU32(readU32(allocHeap + 0x0cu) + 0x34u), allocHeap, 0x100u, 4u);
    if (buf != nullptr) {
        writePtr(sys + 0x18u, buf);
        writeU32(sys + 0x14u, 0x10u);
    }
    callVoid(0x033ef84cu, sys);
    callVoid(0x03a75920u, sys + 0x19cu);
    writeU32(sys + 0x1d8u, 0u);
    writePtr(sys + 0x1b8u, sys + 0x1dcu);

    botw::GuestLocal<GuestSafeString> nameStr;
    nameStr->cstr = 0x102beb98u;
    nameStr->vtbl = 0x10263910u;
    callVoid(0x03abd63cu, sys + 0x5e4u, 1u, nameStr.ptr(), heap);

    u8* sub = sys + 0x350u;
    callVoid(0x03a837f4u, sub, 2u, heap);
    callVoid(0x03a83d34u, sub, 6u, 1u, 0u, 1u);
    callVoid(0x03a83d34u, sub, 6u, 0x10u, 0u, 1u);
    callVoid(0x03a83958u, sub, heap, 2u, 1u);
    callVoid(0x033ef994u, sys, heap);
    callVoid(0x03a8431cu, sys + 0x530u, 1u, heap);
    callVoid(0x03a84518u, sys + 0x530u, 0u, sys + 0x3b4u, 0u);
    callVoid(0x03a8458cu, sys + 0x530u);
}

void dtor03655c90(u8* obj, u32 flags) {
    if (obj == nullptr) {
        return;
    }
    writeU32(obj + 0x0cu, 0x10301460u);
    if (toGuestAddr(obj + 0x1cacu) != 0u) {
        callVoid(0x0420cd64u, obj + 0x1f94u, 3u, 0x3cu, 0x0365cc58u, 0u, 0u);
        callVoid(0x0420cd64u, obj + 0x1e20u, 3u, 0x7cu, 0x0365cc6cu, 0u, 0u);
        callVoid(0x0420cd64u, obj + 0x1cacu, 3u, 0x7cu, 0x0365cc6cu, 0u, 0u);
    }
    callVoid(0x0420cd64u, obj + 0x17ccu, 8u, 0x9cu, 0x0365cc80u, 0u, 0u);
    callVoid(0x0420cd64u, obj + 0x12ecu, 8u, 0x9cu, 0x0365cc80u, 0u, 0u);
    callVoid(0x0420cd64u, obj + 0x3a4u, 3u, 0x518u, 0x0365cca8u, 0u, 0u);
    callVoid(0x0420cd64u, obj + 0x5cu, 3u, 0x118u, 0x0365cd10u, 0u, 0u);
    callVoid(0x03670f78u, obj, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, obj);
    }
}

u32 checkBoneOrParamZero03472360(u8* unusedOwner, u8* owner, u8* keyArg, u8* targetArg) {
    (void)unusedOwner;
    const u64 pair = callU64(0x03471634u, targetArg);
    const u32 hiAddr = static_cast<u32>(pair >> 32);
    const u32 loVal = static_cast<u32>(pair);

    u32 packedVal = 0u;
    if (readU32(owner + 0x24u) != 0u) {
        u8* valPtr =
            callPtr(0x034713dcu, readPtr(owner + 0x20u), readPtr(owner + 0x0cu), owner + 0x10cu,
                    owner + 0x124u, owner + 0xacu, keyArg, readU32(owner + 0x24u));
        packedVal = readU32(valPtr);
    }

    u8* obj = guestPtr(hiAddr);
    if (obj == nullptr) {
        botw::GuestLocal<be<u32>> loLocal(loVal);
        const f32 v = callF32(0x03465f94u, loLocal.ptr(), packedVal & 0xffffu);
        const f32 eps = readGuestF32(0x102c8ffcu);
        return (eps < std::fabs(static_cast<f64>(v))) ? 0u : 1u;
    }

    u8* sub = readPtr(obj + 0x2cu);
    const u32 lo16 = packedVal & 0xffffu;
    botw::GuestLocal<be<u32>> paramWord(readU32(readPtr(obj + 0x08u) + 0x104u));
    if (sub != nullptr) {
        return callU32(readGuestU32(readU32(sub) + 0x2cu), sub, obj, lo16, packedVal >> 16, lo16,
                       packedVal >> 16, paramWord.ptr());
    }

    botw::GuestLocal<be<u32>> loLocal(loVal);
    const f32 v = callF32(0x03465f94u, loLocal.ptr(), lo16);
    const f32 eps = readGuestF32(0x102c8ffcu);
    return (eps < std::fabs(static_cast<f64>(v))) ? 0u : 1u;
}

void loadTeraMesh034cd394(u8* owner, u8* resHandle) {
    if (callU32(0x037e5f50u, resHandle) == 0u) {
        botw::GuestLocal<std::array<u8, 80>> loadArg{};
        u8* la = loadArg->data();
        callVoid(0x037e5bfcu, loadArg.ptr());
        writeU32(la + 0x04u, 2u);

        botw::GuestLocal<GuestSafeString> extStr;
        extStr->cstr = 0x102ccfa0u;
        extStr->vtbl = 0x10263910u;
        callVoid(0x030b0cb8u, la + 0x08u, extStr.ptr());
        writeU8(la + 0x16u, 1u);

        botw::GuestLocal<std::array<u8, 268>> pathStr{};
        initFixedSafeString(pathStr->data(), 0x100u, 0x102ccf10u);
        callVoid(readGuestU32(readU32(owner + 0x08u) + 0x1cu), owner + 0x04u);
        callVoid(0x030b0e10u, pathStr.ptr(), guestPtr(0x102ccf78u), readPtr(owner + 0x04u),
                 readU32(resHandle + 0x30u), readU32(resHandle + 0x34u));

        u8* aocMgr = readGuestPtr(0x1046cd60u);
        if (aocMgr != nullptr) {
            writeU32(la + 0x34u, callU32(0x031667e4u, aocMgr, pathStr.ptr()));
        }
        callVoid(0x037e63a4u, resHandle, pathStr.ptr(), loadArg.ptr(), 0u);
        callVoid(0x037e5be8u, loadArg.ptr(), 0u);
    }
    if (callU32(0x037e7300u, resHandle) != 0u) {
        callVoid(0x037e6bb0u, resHandle, 0u);
    }
}

void initComponent032e088c(u8* comp) {
    callVoid(0x032f9914u, comp + 0x08u, 1u, 1u);
    callVoid(0x032e0808u, comp);

    writeU32(comp + 0xc8u, 0u);
    writeU32(comp + 0xccu, 0u);
    const u32 cA = readGuestU32(0x102ab3e8u);
    writeU32(comp + 0x00u, 0u);
    writeU32(comp + 0xbcu, 0u);
    writeU32(comp + 0xc4u, cA);
    const u32 cB = readGuestU32(0x102ab43cu);
    writeU32(comp + 0xc0u, cA);
    writeU32(comp + 0xdcu, cB);
    writeU32(comp + 0xecu, cB);
    writeU32(comp + 0xd8u, cA);
    writeU32(comp + 0xe8u, cA);
    writeU32(comp + 0xe4u, cA);
    writeU32(comp + 0xe0u, cA);
    writeU32(comp + 0xd4u, cA);
    writeU32(comp + 0xd0u, cA);

    u8* listNode = readPtr(readPtr(readPtr(comp + 0x04u) + 0x39cu) + 0x78u);
    u8* elems = readPtr(listNode + 0x244u);
    if (0x2fu < readU32(listNode + 0x240u)) {
        elems += 0x2fu * 4u;
    }
    u8* entry = readPtr(elems);
    if (entry != nullptr) {
        writePtr(comp + 0x58u, entry + 0x90u);
        writePtr(comp + 0x6cu, entry + 0xe0u);
        writeU32(comp + 0x80u, 0x102ac300u);
        writePtr(comp + 0x7cu, entry + 0xf0u);
        writePtr(comp + 0x68u, entry + 0xd0u);
        writePtr(comp + 0x5cu, entry + 0xa0u);
        writePtr(comp + 0x64u, entry + 0xc0u);
        writePtr(comp + 0x60u, entry + 0xb0u);
        writePtr(comp + 0x8cu, entry + 0x100u);
        writeU32(comp + 0xecu, readU32(entry + 0x40u));
        writeU32(comp + 0xf0u, readU32(entry + 0x50u));
        if (readU8(entry + 0x60u) != 0u) {
            writeU16(comp + 0x3eu, static_cast<u16>(readU16(comp + 0x3eu) | 2u));
        } else {
            writeU16(comp + 0x3eu, static_cast<u16>(readU16(comp + 0x3eu) & 0xfffdu));
        }
    }
}

u32 checkParamSlot034717f0(u8* unusedOwner, u8* holder, u8* item) {
    (void)unusedOwner;
    u8* target = readPtr(holder + 0x74u);
    if (target == nullptr) {
        return 1u;
    }

    const u32 key = readU32(item + 0x68u);
    if (callU32(0x03471690u, target, key) != 0u) {
        return 0u;
    }

    u8* lock = target + 0x34u;
    callVoid(0x030bb668u, lock);

    u8* sub = readPtr(target + 0x2cu);
    const u32 packed = readU32(item + 0x68u);
    const u32 lo16 = packed & 0xffffu;
    const u32 hi16 = packed >> 16;
    botw::GuestLocal<be<u32>> byteVal(static_cast<u32>(readU8(target + 0x194u)));
    botw::GuestLocal<be<u32>> paramWord(readU32(readPtr(target + 0x08u) + 0x104u));
    if (sub == nullptr) {
        const f32 v = callF32(0x03465f94u, byteVal.ptr(), lo16);
        const f32 eps = readGuestF32(0x102c8ffcu);
        const u32 res = (eps < std::fabs(static_cast<f64>(v))) ? 0u : 1u;
        callVoid(0x030bb69cu, lock);
        return res;
    }

    const u32 res =
        callU32(readGuestU32(readU32(sub) + 0x24u), sub, target, lo16, hi16, paramWord.ptr());
    callVoid(0x030bb69cu, lock);
    return res;
}

void resetBoneTranslation03437d10(u8* unusedOwner, u8* modelObj, u8* targetArg) {
    (void)unusedOwner;
    if (modelObj == nullptr || targetArg == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 48>> xform{};
    callVoid(0x020225b4u, xform.ptr(), guestPtr(0x10554274u));

    const s32 boneIdx = searchBoneIndexAndLog(modelObj, 0x102c602cu, 0x102c6024u);
    if (boneIdx < 0) {
        return;
    }

    botw::GuestLocal<std::array<u8, 48>> mtx{};
    botw::GuestLocal<std::array<u8, 12>> vec{};
    callVoid(readGuestU32(readU32(modelObj + 0x74u) + 0x64u), modelObj, mtx.ptr(), vec.ptr(),
             boneIdx);
    callVoid(0x03c6fe90u, xform.ptr(), mtx.ptr(), mtx.ptr());

    u8* m = mtx->data();
    writeU32(m + 0x0cu, readGuestU32(0x10549dd0u));
    writeU32(m + 0x1cu, readGuestU32(0x10549dd4u));
    writeU32(m + 0x2cu, readGuestU32(0x10549dd8u));
    callVoid(readGuestU32(readU32(modelObj + 0x74u) + 0x4cu), modelObj, mtx.ptr(), vec.ptr(),
             boneIdx);
}

void formatStatusMessage038f3fa0(u8* status, u8* outStr, u8* modePtr) {
    callVoid(0x038f32ecu, status);
    if (readU8(status + 0x54u) == 0u) {
        callVoid(readGuestU32(readU32(status + 0x10u) + 0x1cu), status + 0x0cu);
        const u32 mode = readU32(modePtr);
        const u32 kind = readU32(status + 0x00u);
        callVoid(0x030b0e10u, outStr, guestPtr(0x10335d48u), readU32(status + 0x0cu),
                 readGuestU32(0x1047ccd8u + mode * 4u), readGuestU32(0x1047cce8u + kind * 4u));
        return;
    }

    const u32 mode = readU32(modePtr);
    u32 tableAddr = 0x1047cd24u;
    if (mode == 1u) {
        tableAddr = 0x1047cd0cu;
    } else if (mode == 2u) {
        tableAddr = 0x1047cd18u;
    }
    callVoid(readGuestU32(readU32(status + 0x10u) + 0x1cu), status + 0x0cu);
    const u32 kind = readU32(status + 0x00u);
    callVoid(0x030b0e10u, outStr, guestPtr(0x10335d58u), readU32(status + 0x0cu),
             readGuestU32(tableAddr + kind * 4u));
}

u32 lockAndLog031aaec8(u8* mgr, u8* ctx, u8* entry) {
    if (entry == nullptr) {
        return 0u;
    }
    callVoid(0x030bb668u, mgr + 0x04u);
    callVoid(0x031aa464u, entry);
    callVoid(0x030bb69cu, mgr + 0x04u);

    if (readU8(mgr + 0x00u) != 0u) {
        callVoid(readGuestU32(readU32(entry + 0x08u) + 0x1cu), entry + 0x04u);
        const u32 entryStr = readU32(entry + 0x04u);
        if (ctx == nullptr) {
            callVoid(0x03788e70u, readGuestPtr(0x1047c210u), guestPtr(0x1028dc34u), entryStr,
                     readU32(entry + 0x2f8u), guestPtr(0x1028dc20u), 0u, readU32(entry + 0x50u));
        } else {
            callVoid(readGuestU32(readU32(ctx + 0x08u) + 0x1cu), ctx + 0x04u);
            callVoid(0x03788e70u, readGuestPtr(0x1047c210u), guestPtr(0x1028dc34u), entryStr,
                     readU32(entry + 0x2f8u), readU32(ctx + 0x04u), ctx, readU32(entry + 0x50u));
        }
    }
    return 1u;
}

void submitDefaultShape0396b254(u8* owner, u8* arg) {
    botw::GuestLocal<std::array<u8, 132>> shape{};
    u8* s = shape->data();

    const u32 cA = readGuestU32(0x10346350u);
    const u32 cB = readGuestU32(0x10346354u);
    const u32 cC = readGuestU32(0x10346358u);
    const u32 cD = readGuestU32(0x1034635cu);
    const u32 cE = readGuestU32(0x10346360u);

    const u32 v0 = readGuestU32(0x10549e00u);
    const u32 v1 = readGuestU32(0x10549e04u);
    const u32 v2 = readGuestU32(0x10549e08u);
    const u32 z0 = readGuestU32(0x10549dd0u);
    const u32 z1 = readGuestU32(0x10549dd4u);
    const u32 z2 = readGuestU32(0x10549dd8u);

    writeU32(s + 0x00u, 0x10346320u);
    writeU32(s + 0x04u, 0xffffffffu);
    writeU32(s + 0x08u, 1u);
    writeU32(s + 0x0cu, cA);
    writeU32(s + 0x10u, v0);
    writeU32(s + 0x14u, v1);
    writeU32(s + 0x18u, v2);
    writeU32(s + 0x1cu, z0);
    writeU32(s + 0x20u, z1);
    writeU32(s + 0x24u, z2);
    writeU32(s + 0x28u, cB);
    writeU32(s + 0x2cu, cC);
    writeU32(s + 0x30u, cA);
    writeU32(s + 0x34u, cA);
    writeU32(s + 0x38u, cD);
    writeU32(s + 0x3cu, cD);
    writeU32(s + 0x40u, cE);
    writeU32(s + 0x44u, cA);
    writeU32(s + 0x48u, cA);
    writeU32(s + 0x4cu, cA);
    writeU32(s + 0x50u, cA);
    writeU32(s + 0x54u, cA);
    writeU32(s + 0x58u, cA);
    writeU8(s + 0x5cu, 1u);
    writeU8(s + 0x5du, 0u);
    writeU8(s + 0x5eu, 0u);
    writeU32(s + 0x60u, 0u);
    writeU32(s + 0x64u, 0u);
    writeU32(s + 0x68u, 0xfu);
    writeU32(s + 0x6cu, 0u);
    writeU32(s + 0x70u, 0u);
    writeU32(s + 0x74u, 0x80000000u);
    writeU8(s + 0x78u, 0u);
    writeU8(s + 0x79u, 0u);
    writeU8(s + 0x7au, 0u);
    writeU8(s + 0x7bu, 0u);
    writeU8(s + 0x7cu, 0u);
    writeU32(s + 0x80u, 0x10346338u);

    callVoid(0x0348fbbcu, owner, shape.ptr(), arg, 0x0u);
}

u32 logAndUnlock031aaff8(u8* mgr, u8* ctx, u8* entry) {
    if (entry == nullptr) {
        return 0u;
    }
    if (readU8(mgr + 0x00u) != 0u) {
        callVoid(readGuestU32(readU32(entry + 0x08u) + 0x1cu), entry + 0x04u);
        const u32 entryStr = readU32(entry + 0x04u);
        if (ctx == nullptr) {
            callVoid(0x03788e70u, readGuestPtr(0x1047c210u), guestPtr(0x1028dc80u), entryStr,
                     guestPtr(0x1028dcbcu), 0u, readU32(entry + 0x50u));
        } else {
            callVoid(readGuestU32(readU32(ctx + 0x08u) + 0x1cu), ctx + 0x04u);
            callVoid(0x03788e70u, readGuestPtr(0x1047c210u), guestPtr(0x1028dc80u), entryStr,
                     readU32(ctx + 0x04u), ctx, readU32(entry + 0x50u));
        }
    }
    callVoid(0x030bb668u, mgr + 0x04u);
    callVoid(0x031aa35cu, entry);
    callVoid(0x030bb69cu, mgr + 0x04u);
    return 1u;
}

u8* findMaterialPair033ece44(u8* unusedOwner, u8* holder) {
    (void)unusedOwner;
    u8* slot = nullptr;
    if (readU32(holder + 0x1cu) != 0u) {
        slot = readPtr(readPtr(holder + 0x24u));
    }
    u8* model = readPtr(slot);

    botw::GuestLocal<GuestSafeString> nameA;
    nameA->cstr = readGuestU32(0x1046f38cu);
    nameA->vtbl = 0x10263910u;
    const s32 idxA = callS32(readGuestU32(readU32(model + 0x74u) + 0xd4u), model, 0u, nameA.ptr());

    botw::GuestLocal<GuestSafeString> nameB;
    nameB->cstr = readGuestU32(0x1046f390u);
    nameB->vtbl = 0x10263910u;
    const s32 idxB = callS32(readGuestU32(readU32(model + 0x74u) + 0xd4u), model, 0u, nameB.ptr());

    if (idxA == -1 || idxB == -1) {
        return nullptr;
    }

    u8* res = callPtr(readGuestU32(readU32(model + 0x74u) + 0x104u), model, 0u, idxA);
    callVoid(readGuestU32(readU32(model + 0x74u) + 0x104u), model, 0u, idxB);
    return res;
}

u8* createBoundsStruct0343fd50(u8* dst, u8* ctx, u8* src) {
    if (dst == nullptr) {
        dst = callPtr(0x0308e578u, 0x24u);
        if (dst == nullptr) {
            return nullptr;
        }
    }

    writeF32(dst + 0x00u, callF32(0x03441954u, readF32(src + 0x524u), ctx, 1u, 3u));
    writeF32(dst + 0x04u, callF32(0x03441954u, readF32(src + 0x534u), ctx, 1u, 4u));
    writeF32(dst + 0x08u, callF32(0x03441954u, readF32(src + 0x4f4u), ctx, 1u, 1u));
    writeF32(dst + 0x0cu, callF32(0x03441954u, readF32(src + 0x504u), ctx, 1u, 0u));
    writeF32(dst + 0x10u, callF32(0x03441cdcu, readF32(src + 0x4f4u), ctx, 0u, 1u));
    writeF32(dst + 0x14u, callF32(0x03441cdcu, readF32(src + 0x504u), ctx, 0u, 0u));
    writeF32(dst + 0x18u, callF32(0x03441cdcu, readF32(src + 0x4f4u), ctx, 1u, 1u));
    writeF32(dst + 0x1cu, callF32(0x03441cdcu, readF32(src + 0x504u), ctx, 1u, 0u));
    writeF32(dst + 0x20u, callF32(0x03441bd8u, ctx, src));
    return dst;
}

void initControllerMgr03516710(u8* mgr, u8* heap) {
    u8* raw = callPtr(0x0308e5a0u, 0x50u, heap, 4u);
    u8* sub = (raw != nullptr) ? callPtr(0x0352fc28u, raw) : nullptr;
    writePtr(mgr + 0x64u, sub);
    if (sub != nullptr) {
        callVoid(0x0352fcf8u, sub, heap);
    }

    callVoid(0x03511d6cu, mgr + 0x04u, 0x20u, heap);
    writePtr(mgr + 0x1cu, mgr + 0xa4u);
    writePtr(mgr + 0x20u, mgr + 0xb4u);

    const std::array<u32, 5> slots = {0u, 1u, 4u, 2u, 5u};
    botw::GuestLocal<std::array<be<u32>, 5>> slotVals{};
    for (u32 i = 0u; i < 5u; ++i) {
        (*slotVals)[i] = slots[i];
        callVoid(0x03512208u, mgr + 0x04u, slotVals->data() + i, heap);
    }

    u8* inst = callPtr(0x03bb14d8u);
    if (inst != nullptr) {
        botw::GuestLocal<GuestSafeString> key;
        key->cstr = 0x102d51acu;
        key->vtbl = 0x10263910u;
        writeU32(mgr + 0x7cu, callU32(0x03bbffb8u, inst, key.ptr()));
    }
}

u32 loadStage036b4360(u8* mgr, u8* stageName, u8* posArg, u8* rotArg, u8* initDesc, u32 flag) {
    u8* lock = mgr + 0xec4u;
    callVoid(0x030bc4e8u, lock);
    callVoid(0x036aaa7cu, mgr, 0u);
    callVoid(0x036de5a8u, readGuestPtr(readGuestU32(0x1047bf14u) + 0x2c8u));
    callVoid(0x036af720u, mgr, initDesc, (flag ^ 1u) & 0xffu);

    if (callU32(0x036b3d9cu, mgr, stageName, posArg, rotArg) == 0u) {
        callVoid(0x030bc56cu, lock);
        return 0u;
    }

    if (flag == 0u) {
        botw::GuestLocal<std::array<u8, 8>> ctx{};
        writePtr(ctx->data() + 0x00u, mgr);
        writeU8(ctx->data() + 0x04u, 1u);

        botw::GuestLocal<std::array<be<u32>, 2>> cb{};
        (*cb)[0] = readGuestU32(0x10304a10u);
        (*cb)[1] = readGuestU32(0x10304a14u);

        botw::GuestLocal<std::array<u8, 16>> tmp{};
        const u32 task = callU32(0x036b41b0u, ctx.ptr(), cb.ptr(), tmp.ptr());
        callVoid(0x03693c44u, readPtr(mgr + 0x04u), 4u, task);
    }

    if ((readGuestU32(readGuestU32(0x1047bf14u) + 0x944u) & 1u) == 0u) {
        callVoid(0x036accdcu, mgr);
    }
    callVoid(0x036abb08u, mgr);
    callVoid(0x030bc56cu, lock);
    return 1u;
}

void initWorldMgr03783d9c(u8* mgr, u8* heap) {
    writeU32(mgr + 0x6fa4u, readGuestU32(0x10318edcu));
    writeU8(mgr + 0x6fa0u, 1u);
    writeU32(mgr + 0x1ff08u, 0u);
    writeU32(mgr + 0x1353cu, (readU32(mgr + 0x1353cu) & 0xffffefffu) | 0x180u);

    callVoid(0x03783bfcu, mgr, 0x1u);
    callVoid(0x031b0418u, mgr + 0x71ccu);
    callVoid(0x0387f4d0u, readPtr(mgr + 0x13560u));
    callVoid(0x03880664u, mgr + 0x135a4u);

    botw::GuestLocal<std::array<u8, 36>> desc{};
    callVoid(0x03ba0c50u, desc.ptr(), guestPtr(0x10319150u), guestPtr(0x10580bc0u));
    u8* handle = callPtr(0x03b877c4u, readGuestPtr(0x1047f018u), desc.ptr(), heap, 0u);
    writePtr(mgr + 0x13544u, handle);
    callVoid(0x03b9f1c8u, handle, heap);
    callVoid(0x03b9f6bcu, readPtr(mgr + 0x13544u), 1u);

    botw::GuestLocal<GuestSafeString> keyA;
    keyA->cstr = 0x10319154u;
    keyA->vtbl = 0x10263910u;
    writeU32(mgr + 0x13548u, callU32(0x032965b8u, readGuestPtr(0x1046d688u), keyA.ptr()));

    botw::GuestLocal<GuestSafeString> keyB;
    keyB->cstr = 0x10319168u;
    keyB->vtbl = 0x10263910u;
    writeU32(mgr + 0x1354cu, callU32(0x032965b8u, readGuestPtr(0x1046d688u), keyB.ptr()));

    writeU32(mgr + 0x6f9cu, 0u);
    writeU8(mgr + 0x6f94u, 0u);
    writeU8(mgr + 0x6f95u, 0u);
    writeU32(mgr + 0x6f98u, readGuestU32(0x1031914cu));
}

u32 initConfigParams0392ca9c(u8* owner, u32 a1) {
    if (callU32(0x0392c450u, owner, a1) == 0u) {
        return 0u;
    }

    botw::GuestLocal<GuestSafeString> keyA;
    botw::GuestLocal<GuestSafeString> labelA;
    botw::GuestLocal<GuestSafeString> descA;
    keyA->cstr = readGuestU32(0x1047d078u);
    keyA->vtbl = 0x10263910u;
    labelA->cstr = 0x1033ad04u;
    labelA->vtbl = 0x10263910u;
    descA->cstr = 0x1033a0a8u;
    descA->vtbl = 0x10263910u;
    callVoid(0x03acfdfcu, owner + 0x7cu, keyA.ptr(), labelA.ptr(), descA.ptr(), owner + 0x60u);
    writeU8(owner + 0x88u, 0u);

    botw::GuestLocal<GuestSafeString> keyB;
    botw::GuestLocal<GuestSafeString> labelB;
    botw::GuestLocal<GuestSafeString> descB;
    keyB->cstr = readGuestU32(0x1047d074u);
    keyB->vtbl = 0x10263910u;
    labelB->cstr = 0x1033ad10u;
    labelB->vtbl = 0x10263910u;
    descB->cstr = 0x1033a0a8u;
    descB->vtbl = 0x10263910u;
    callVoid(0x03acfdfcu, owner + 0x8cu, keyB.ptr(), labelB.ptr(), descB.ptr(), owner + 0x60u);
    writeU8(owner + 0x98u, 1u);

    botw::GuestLocal<GuestSafeString> groupKey;
    groupKey->cstr = readGuestU32(0x1047d064u);
    groupKey->vtbl = 0x10263910u;
    callVoid(0x03ad425cu, owner + 0x04u, owner + 0x60u, groupKey.ptr());
    return 1u;
}

u32 loadPackedResource03593bc4(u8* owner, u8* resMgr, u8* nameSafeStr, u8* extStr, u8* typeArg,
                               u8* flagArg, u8* heap) {
    botw::GuestLocal<std::array<u8, 140>> pathStr{};
    initFixedSafeString(pathStr->data(), 0x80u, 0x102e6d24u);

    callVoid(readGuestU32(readGuestU32(0x10557decu) + 0x1cu), guestPtr(0x10557de8u));
    const u32 prefix = readGuestU32(0x10557de8u);
    callVoid(readGuestU32(readU32(nameSafeStr + 0x04u) + 0x1cu), nameSafeStr);
    callVoid(0x030b0e10u, pathStr.ptr(), guestPtr(0x102e70ecu), prefix, readPtr(nameSafeStr));

    botw::GuestLocal<std::array<u8, 80>> loadArg{};
    callVoid(0x037e5bfcu, loadArg.ptr());
    callVoid(0x03593374u, owner, loadArg.ptr(), extStr, typeArg, flagArg);
    if (heap != nullptr) {
        writePtr(loadArg->data() + 0x3cu, heap);
    }

    const u32 res = callU32(0x037e63a4u, resMgr, pathStr.ptr(), loadArg.ptr(), 0u);
    callVoid(0x037e5be8u, loadArg.ptr(), 0u);
    return res;
}

u32 attachBufferMgr037d70b8(u8* owner, u8* desc) {
    u8* existing = readPtr(desc + 0x0cu);
    if (existing == nullptr) {
        u8* heap = readPtr(desc + 0x08u);
        u8* raw = callPtr(0x0308e5a0u, 0xacu, heap, 4u);
        u8* created = (raw != nullptr) ? callPtr(0x0393efb0u, raw, heap) : nullptr;
        writePtr(owner + 0x12cu, created);

        botw::GuestLocal<std::array<u8, 16>> initArg{};
        u8* ia = initArg->data();
        writeU8(ia + 0x00u, 0u);
        writeU16(ia + 0x02u, readU16(desc + 0x00u));
        writeU16(ia + 0x04u, 1u);
        writePtr(ia + 0x08u, heap);
        writeU32(ia + 0x0cu, 0u);
        callVoid(0x036277c4u, created, initArg.ptr());
        callVoid(0x036288f4u, readPtr(owner + 0x12cu), owner);
    } else {
        writePtr(owner + 0x12cu, existing);
        writeU8(owner + 0x98u, static_cast<u8>(readU8(owner + 0x98u) | 0x10u));
        callVoid(0x036288f4u, existing, owner);
    }

    callVoid(0x03626f5cu, owner + 0xacu, 1u);
    callVoid(0x03626ff0u, owner + 0xacu);
    callVoid(0x03626f5cu, owner + 0xecu, 1u);
    callVoid(0x03626ff0u, owner + 0xecu);
    writeU32(owner + 0xa0u, readU32(desc + 0x04u));
    return 1u;
}

BOTW_EXPORT(0x0323f810, &readVec3FromConfig0323f810);
BOTW_EXPORT(0x035fdd20, &resolveResourceEntry035fdd20);
BOTW_EXPORT(0x0340f0e0, &loadShaderResource0340f0e0);
BOTW_EXPORT(0x0343bbc8, &copyBoneTransformA0343bbc8);
BOTW_EXPORT(0x0343ce24, &copyBoneTransformB0343ce24);
BOTW_EXPORT(0x033efbd4, &initEffectSystem033efbd4);
BOTW_EXPORT(0x03655c90, &dtor03655c90);
BOTW_EXPORT(0x03472360, &checkBoneOrParamZero03472360);
BOTW_EXPORT(0x034cd394, &loadTeraMesh034cd394);
BOTW_EXPORT(0x032e088c, &initComponent032e088c);
BOTW_EXPORT(0x034717f0, &checkParamSlot034717f0);
BOTW_EXPORT(0x03437d10, &resetBoneTranslation03437d10);
BOTW_EXPORT(0x038f3fa0, &formatStatusMessage038f3fa0);
BOTW_EXPORT(0x031aaec8, &lockAndLog031aaec8);
BOTW_EXPORT(0x0396b254, &submitDefaultShape0396b254);
BOTW_EXPORT(0x031aaff8, &logAndUnlock031aaff8);
BOTW_EXPORT(0x033ece44, &findMaterialPair033ece44);
BOTW_EXPORT(0x0343fd50, &createBoundsStruct0343fd50);
BOTW_EXPORT(0x03516710, &initControllerMgr03516710);
BOTW_EXPORT(0x036b4360, &loadStage036b4360);
BOTW_EXPORT(0x03783d9c, &initWorldMgr03783d9c);
BOTW_EXPORT(0x0392ca9c, &initConfigParams0392ca9c);
BOTW_EXPORT(0x03593bc4, &loadPackedResource03593bc4);
BOTW_EXPORT(0x037d70b8, &attachBufferMgr037d70b8);

} // namespace ksys
