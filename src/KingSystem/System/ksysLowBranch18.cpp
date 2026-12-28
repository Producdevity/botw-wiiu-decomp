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

[[maybe_unused]] constexpr u32 kOsGetCoreIdAddr = 0x04005070u;
[[maybe_unused]] constexpr u32 kOsTlsGetValueAddr = 0x04005288u;
[[maybe_unused]] constexpr u32 kGhsArrayConstructAddr = 0x0420cbd8u;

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

[[maybe_unused]] inline u8* pairPtr(u64 pair) {
#if BOTW_GUEST_LAYOUT
    const u32 addr = static_cast<u32>(pair >> 32u);
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)pair;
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

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<botw::gptr<u8>*>(p) = v; }

[[maybe_unused]] inline u32 ppcSlw(u32 val, u32 shift) {
    const u32 amt = shift & 0x3fu;
    return (amt < 32u) ? (val << amt) : 0u;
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

[[maybe_unused]] inline void initSafeString(u8* buf, u32 cstrAddr) {
    writeU32(buf + 0x00u, cstrAddr);
    writeU32(buf + 0x04u, kSafeStringVtblAddr);
}

[[maybe_unused]] inline void initFixedSafeString(u8* buf, u32 capacity, u32 baseVtbl,
                                                 u32 derivedVtbl) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, kBufferedSafeStringVtblAddr);
    writeU32(buf + 0x08u, capacity);
    callVoid(0x030b0fbcu, buf);
    writeU32(buf + 0x04u, baseVtbl);
    writeU8(readPtr(buf + 0x00u), readGuestU8(kNullCharAddr));
    writeU32(buf + 0x04u, derivedVtbl);
}

[[maybe_unused]] inline void initZeroHandle(u8* handleBuf) {
    writeU8(handleBuf + 0x00u, 0u);
    writeU32(handleBuf + 0x04u, 0u);
    writeU8(handleBuf + 0x08u, 0u);
}

[[maybe_unused]] inline u8* getGuardedRtti(u32 guardAddr, u32 slotAddr, u32 rttiAddr) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(slotAddr, rttiAddr);
    }
    return guestPtr(slotAddr);
}

[[maybe_unused]] inline u32 resolveActorHandle(const u8* handleSpec, u8* handleBuf, u32 rttiAddr) {
    const s32 id = readS32(handleSpec + 0x04u);
    if (id == -1) {
        callVoid(0x031f9dc0u, handleBuf, nullptr);
        return 0u;
    }

    u8* const lock = callPtr(0x0378d87cu, readPtr(handleSpec + 0x00u));
    u8* actor = callPtr(0x0378d8dcu, readPtr(handleSpec + 0x00u), id, readU8(handleSpec + 0x08u));
    if (actor != nullptr) {
        u8* const rtti = getGuardedRtti(0x10485cd8u, 0x10485cdcu, rttiAddr);
        if (vcallAt<u32>(actor, 0xe8u, 0x0cu, rtti) == 0u) {
            actor = nullptr;
        }
        callVoid(0x031f9dc0u, handleBuf, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return 1u;
}

template <u8* (*SelfFn)(u8*)> [[maybe_unused]] inline u8* rbRemoveMinFixup(u8* node) {
    u8* left = readPtr(node + 0x00u);
    if (left == nullptr) {
        return nullptr;
    }

    u8* cur = node;
    if ((readU32(left + 0x08u) & 1u) == 1u) {
        u8* const ll = readPtr(left + 0x00u);
        if (ll == nullptr || (readU32(ll + 0x08u) & 1u) == 1u) {
            writeU32(node + 0x08u, readU32(node + 0x08u) ^ 1u);
            u8* const nLeft = readPtr(node + 0x00u);
            writeU32(nLeft + 0x08u, readU32(nLeft + 0x08u) ^ 1u);
            u8* right = readPtr(node + 0x04u);
            writeU32(right + 0x08u, readU32(right + 0x08u) ^ 1u);

            right = readPtr(node + 0x04u);
            u8* const rl = readPtr(right + 0x00u);
            if (rl != nullptr && (readU32(rl + 0x08u) & 1u) != 1u) {
                cur = rl;
                writePtr(right + 0x00u, readPtr(cur + 0x04u));
                writePtr(cur + 0x04u, right);
                writeU32(cur + 0x08u, readU32(right + 0x08u));
                writeU32(right + 0x08u, 0u);
                writePtr(node + 0x04u, cur);
                writePtr(node + 0x04u, readPtr(cur + 0x00u));
                writePtr(cur + 0x00u, node);
                writeU32(cur + 0x08u, readU32(node + 0x08u));
                writeU32(node + 0x08u, 0u);
                writeU32(cur + 0x08u, readU32(cur + 0x08u) ^ 1u);
                u8* const cLeft = readPtr(cur + 0x00u);
                writeU32(cLeft + 0x08u, readU32(cLeft + 0x08u) ^ 1u);
                u8* const cRight = readPtr(cur + 0x04u);
                writeU32(cRight + 0x08u, readU32(cRight + 0x08u) ^ 1u);
            }
            left = readPtr(cur + 0x00u);
        }
    }

    writePtr(cur + 0x00u, SelfFn(left));

    u8* right = readPtr(cur + 0x04u);
    if (right != nullptr && (readU32(right + 0x08u) & 1u) != 1u) {
        writePtr(cur + 0x04u, readPtr(right + 0x00u));
        writePtr(right + 0x00u, cur);
        writeU32(right + 0x08u, readU32(cur + 0x08u));
        writeU32(cur + 0x08u, 0u);
        cur = right;
    }

    u8* newLeft = readPtr(cur + 0x00u);
    if (newLeft != nullptr && (readU32(newLeft + 0x08u) & 1u) != 1u) {
        u8* const ll2 = readPtr(newLeft + 0x00u);
        if (ll2 != nullptr && (readU32(ll2 + 0x08u) & 1u) != 1u) {
            writePtr(cur + 0x00u, readPtr(newLeft + 0x04u));
            writePtr(newLeft + 0x04u, cur);
            writeU32(newLeft + 0x08u, readU32(cur + 0x08u));
            writeU32(cur + 0x08u, 0u);
            cur = newLeft;
            newLeft = ll2;
        }
    }

    if (newLeft != nullptr && (readU32(newLeft + 0x08u) & 1u) != 1u) {
        u8* const curRight = readPtr(cur + 0x04u);
        if (curRight != nullptr && (readU32(curRight + 0x08u) & 1u) != 1u) {
            writeU32(cur + 0x08u, readU32(cur + 0x08u) ^ 1u);
            u8* const curLeft = readPtr(cur + 0x00u);
            writeU32(curLeft + 0x08u, readU32(curLeft + 0x08u) ^ 1u);
            writeU32(curRight + 0x08u, readU32(curRight + 0x08u) ^ 1u);
        }
    }
    return cur;
}

template <u32 KeyOff, u32 VptrOff, u8* (*SelfFn)(u8*, u8*, u8*)>
[[maybe_unused]] inline u8* rbInsertOrReplace(u8* tree, u8* node, u8* newNode) {
    if (node == nullptr) {
        writePtr(newNode + 0x00u, nullptr);
        writeU32(newNode + 0x08u, 0u);
        writePtr(newNode + 0x04u, nullptr);
        return newNode;
    }

    const u32 nodeKey = readU32(node + KeyOff);
    const u32 newKey = readU32(newNode + KeyOff);
    u8* left = nullptr;
    u8* right = nullptr;
    if (nodeKey < newKey) {
        right = SelfFn(tree, readPtr(node + 0x04u), newNode);
        left = readPtr(node + 0x00u);
        writePtr(node + 0x04u, right);
    } else if (newKey < nodeKey) {
        left = SelfFn(tree, readPtr(node + 0x00u), newNode);
        right = readPtr(node + 0x04u);
        writePtr(node + 0x00u, left);
    } else {
        if (node != newNode) {
            writePtr(newNode + 0x04u, readPtr(node + 0x04u));
            writePtr(newNode + 0x00u, readPtr(node + 0x00u));
            writeU32(newNode + 0x08u, readU32(node + 0x08u));
            vcallAt<void>(node, VptrOff, 0x14u);
        }
        right = readPtr(newNode + 0x04u);
        left = readPtr(newNode + 0x00u);
        node = newNode;
    }

    if (right != nullptr && (readU32(right + 0x08u) & 1u) != 1u &&
        (left == nullptr || (readU32(left + 0x08u) & 1u) == 1u)) {
        writePtr(node + 0x04u, readPtr(right + 0x00u));
        writePtr(right + 0x00u, node);
        writeU32(right + 0x08u, readU32(node + 0x08u));
        writeU32(node + 0x08u, 0u);
        left = readPtr(right + 0x00u);
        node = right;
    }

    u8* checkRight = left;
    if (left != nullptr && (readU32(left + 0x08u) & 1u) != 1u) {
        u8* const ll = readPtr(left + 0x00u);
        if (ll != nullptr && (readU32(ll + 0x08u) & 1u) != 1u) {
            writePtr(node + 0x00u, readPtr(left + 0x04u));
            writePtr(left + 0x04u, node);
            writeU32(left + 0x08u, readU32(node + 0x08u));
            writeU32(node + 0x08u, 0u);
            checkRight = ll;
            node = left;
        }
    }

    if (checkRight != nullptr && (readU32(checkRight + 0x08u) & 1u) != 1u) {
        u8* const nodeRight = readPtr(node + 0x04u);
        if (nodeRight != nullptr && (readU32(nodeRight + 0x08u) & 1u) != 1u) {
            writeU32(node + 0x08u, readU32(node + 0x08u) ^ 1u);
            u8* const nodeLeft = readPtr(node + 0x00u);
            writeU32(nodeLeft + 0x08u, readU32(nodeLeft + 0x08u) ^ 1u);
            writeU32(nodeRight + 0x08u, readU32(nodeRight + 0x08u) ^ 1u);
        }
    }
    return node;
}

template <u32 HandleOff, u32 TargetFn> [[maybe_unused]] inline u32 getLinkedActorState(u8* self) {
    if (callU32(0x0378da88u, self + HandleOff) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    initZeroHandle(handle);

    if (readS32(self + HandleOff + 0x04u) == -1) {
        callVoid(0x031f9dc0u, handle, nullptr);
    } else {
        u8* const lock = callPtr(0x0378d87cu, readPtr(self + HandleOff));
        u8* actor = callPtr(0x0378d8dcu, readPtr(self + HandleOff),
                            readU32(self + HandleOff + 0x04u), readU8(self + HandleOff + 0x08u));
        if (actor != nullptr) {
            u8* const rtti = getGuardedRtti(0x10485cd8u, 0x10485cdcu, 0x102a22b0u);
            if (vcallAt<u32>(actor, 0xe8u, 0x0cu, rtti) == 0u) {
                actor = nullptr;
            }
            callVoid(0x031f9dc0u, handle, actor);
        }
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
            const u32 result = callU32(TargetFn, handle);
            callVoid(0x031f9d70u, handle, 2u);
            return result;
        }
    }

    const u32 result = callU32(TargetFn, handle);
    callVoid(0x031f9d70u, handle, 2u);
    return result;
}

} // namespace

namespace ksys {

u64 triggerTimedEffectBySpeed03559710(f32 speed, u8* self, const u8* modePtr, u8* outArg) {
    const s32 mode = readS32(modePtr);
    u8* const xlinkUser = readPtr(self + 0x0cu);
    if (xlinkUser == nullptr) {
        return 0ull;
    }

    u32 tableAddr = 0u;
    if (mode == 1) {
        tableAddr = 0x105562e4u;
    } else if (mode == 2) {
        tableAddr = 0x10556304u;
    } else {
        return 0ull;
    }

    botw::GuestLocal<std::array<u8, 0x08>> safeStrBuf{};
    u8* const safeStr = safeStrBuf.ptr()->data();
    initSafeString(safeStr, readGuestU32(0x10549fecu));

    if (readGuestF32(0x10470220u) < speed) {
        if (speed <= readGuestF32(0x10470224u)) {
            callVoid(0x030b0cb8u, safeStr, guestPtr(tableAddr + 0x08u));
            if (readU8(readPtr(safeStr)) == readGuestU8(kNullCharAddr)) {
                return 0ull;
            }
        } else if (speed <= readGuestF32(0x10470228u)) {
            callVoid(0x030b0cb8u, safeStr, guestPtr(tableAddr + 0x10u));
            if (readU8(readPtr(safeStr)) == readGuestU8(kNullCharAddr)) {
                return 0ull;
            }
        } else {
            callVoid(0x030b0cb8u, safeStr, guestPtr(tableAddr + 0x18u));
            if (readU8(readPtr(safeStr)) == readGuestU8(kNullCharAddr)) {
                return 0ull;
            }
        }
    } else {
        callVoid(0x030b0cb8u, safeStr, guestPtr(tableAddr));
        if (readU8(readPtr(safeStr)) == readGuestU8(kNullCharAddr)) {
            return 0ull;
        }
    }

    vcallAt<void>(safeStr, 0x04u, 0x1cu);
    const u64 pair = callU64(0x0359baa8u, readPtr(self + 0x0cu), readPtr(safeStr), 0u);
    u8* const effHandle = pairPtr(pair);
    const u32 handleId = static_cast<u32>(pair);
    if (effHandle != nullptr && readU32(effHandle + 0x0cu) == handleId) {
        if (readU32(effHandle + 0x0cu) == handleId) {
            writeU32(effHandle + 0x00u, readU32(effHandle + 0x00u) & 0xfffffffdu);
        }
        if (readU32(effHandle + 0x0cu) == handleId) {
            u8* const effObj = callPtr(0x03b8f1e0u, effHandle);
            const u32 effAddr = toGuestAddr(effObj);
            if (effObj != nullptr && effAddr + 0x34u != 0u) {
                u8* const subObj = callPtr(0x03baa330u, effObj + 0x34u);
                if (subObj != nullptr && readS32(subObj + 0x04u) < 3) {
                    callVoid(0x03bd7010u, subObj + 0xf0u, outArg);
                }
            }
        }
    }
    return pair;
}

void initActorModelAndAnim032a4790(u8* self, u8* heap) {
    callVoid(0x032a3b04u, self, 1u);
    u8* actor = readPtr(self + 0x04u);
    if (actor != nullptr && readF32(self + 0x200u) == readGuestF32(0x102a34f8u)) {
        writeF32(self + 0x200u, readGuestF32(0x102a35d4u));
    }

    u8* const animCtrl = self + 0x28u;
    callVoid(0x03195398u, animCtrl, heap);
    u8* const modelMgr = readPtr(self + 0x0cu);
    const u32 modelHandle = vcallAt<u32>(modelMgr, 0x00u, 0x14u, readU32(self + 0x1fcu));
    callVoid(0x03195df4u, animCtrl, modelHandle, self);

    actor = readPtr(self + 0x04u);
    if (actor != nullptr) {
        if (callS32(0x03394870u, actor, 0x19f6c13au) == 0) {
            writeU32(self + 0x30u, readU32(self + 0x30u) & 0xfdffffffu);
        } else {
            writeU32(self + 0x30u, readU32(self + 0x30u) | 0x2000000u);
        }

        if (callS32(0x03394870u, readPtr(self + 0x04u), 0x2bc52291u) == 0) {
            writeU32(self + 0x30u, readU32(self + 0x30u) & 0xfff7ffffu);
        } else {
            writeU32(self + 0x30u, readU32(self + 0x30u) | 0x80000u);
        }

        actor = readPtr(self + 0x04u);
        if (actor != nullptr && callS32(0x036304f4u, actor + 0x04u) != 0) {
            u8* const actorMgr = readGuestPtr(0x1047c318u);
            if (actorMgr != nullptr) {
                u8* const dataMgr = readPtr(actorMgr + 0x11cu);
                if (dataMgr != nullptr) {
                    u8* const info = readPtr(readPtr(self + 0x04u) + 0x4fcu);
                    if (info != nullptr) {
                        const u32 idx = static_cast<u32>(readU16(info + 0x04u));
                        u8* slot = dataMgr + 0x2d0u;
                        if (idx < 6000u) {
                            slot += idx * 0x124u;
                        }
                        u8* const target = readPtr(slot + 0x90u);
                        writeU32(self + 0x08u, target != nullptr ? readU32(target + 0x08u) : 0u);
                    }
                }
            }
        }
    }

    callVoid(0x032a3f64u, self + 0x1f4u, animCtrl, readU32(self + 0x14u));
    callVoid(0x032a3fe8u, self);

    u8* const slotBlock = callPtr(0x0308e5a0u, 0x15cu, heap, 4u);
    if (slotBlock == nullptr) {
        writePtr(self + 0x10u, nullptr);
        callVoid(0x032a41ecu, self, animCtrl);
        return;
    }

    writeU8(slotBlock + 0x00u, 0u);
    writeU32(slotBlock + 0x04u, 0u);
    writeU32(slotBlock + 0x08u, 0u);
    callVoid(kGhsArrayConstructAddr, slotBlock + 0x0cu, 0x15u, 0x10u, 0x032a9fb0u);
    writePtr(self + 0x10u, slotBlock);
    callVoid(0x032a41ecu, self, animCtrl);
}

void setupEffectBoundingBox0389fcb4(u8* self, u8* handleOut, const u8* srcInfo) {
    u8* const actor = readPtr(srcInfo + 0x94u);
    if (actor != nullptr && readPtr(actor + 0x398u) != nullptr) {
        u8* const propObj = readPtr(readPtr(actor + 0x398u) + 0x40u);
        if (propObj != nullptr) {
            callVoid(0x03b9fe0cu, propObj, 4u, readF32(srcInfo + 0x54u));
        }
        writeU64(handleOut, callU64(0x031abb78u, actor, guestPtr(0x1032f8f0u)));
    }

    u8* handleNode = readPtr(handleOut + 0x00u);
    if (handleNode == nullptr || readU32(handleNode + 0x0cu) != readU32(handleOut + 0x04u)) {
        u8* ownerActor = readPtr(self + 0x1cu);
        u8* const propObj = readPtr(readPtr(ownerActor + 0x398u) + 0x40u);
        if (propObj != nullptr) {
            callVoid(0x03b9fe0cu, propObj, 4u, readF32(srcInfo + 0x54u));
            ownerActor = readPtr(self + 0x1cu);
        }
        writeU64(handleOut, callU64(0x031abb78u, ownerActor, guestPtr(0x1032f8f0u)));
    }

    if (actor == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> posBuf{};
    botw::GuestLocal<std::array<u8, 0x0c>> scaleBuf{};
    botw::GuestLocal<std::array<u8, 0x18>> aabbBuf{};
    botw::GuestLocal<std::array<u8, 0x30>> mtxBuf{};

    u8* const pos = posBuf.ptr()->data();
    writeU32(pos + 0x00u, readU32(srcInfo + 0x0cu));
    writeU32(pos + 0x04u, readU32(srcInfo + 0x1cu));
    writeU32(pos + 0x08u, readU32(srcInfo + 0x2cu));

    u8* const modelComp = readPtr(actor + 0x330u);
    bool builtFromModel = false;
    if (modelComp != nullptr) {
        u8* const modelSlot =
            (readU32(modelComp + 0x1cu) != 0u) ? readPtr(readPtr(modelComp + 0x24u)) : nullptr;
        if (readPtr(modelSlot) != nullptr) {
            const f32 minInit = readGuestF32(0x1032f740u);
            const f32 maxInit = readGuestF32(0x1032f744u);
            u8* const aabb = aabbBuf.ptr()->data();
            writeF32(aabb + 0x00u, minInit);
            writeF32(aabb + 0x04u, minInit);
            writeF32(aabb + 0x08u, minInit);
            writeF32(aabb + 0x0cu, maxInit);
            writeF32(aabb + 0x10u, maxInit);
            writeF32(aabb + 0x14u, maxInit);

            u8* const modelComp2 = readPtr(actor + 0x330u);
            u8* const modelSlot2 = (readU32(modelComp2 + 0x1cu) != 0u)
                                       ? readPtr(readPtr(modelComp2 + 0x24u))
                                       : nullptr;
            vcallAt<void>(readPtr(modelSlot2), 0x74u, 0x20cu, aabb, 0u);

            const f32 dx = readF32(aabb + 0x0cu) - readF32(aabb + 0x00u);
            const f32 dy = readF32(aabb + 0x10u) - readF32(aabb + 0x04u);
            const f32 dz = readF32(aabb + 0x14u) - readF32(aabb + 0x08u);
            const f32 maxXY = ((dy - dx) >= 0.0f) ? dy : dx;
            const f32 maxXYZ = ((dz - maxXY) >= 0.0f) ? dz : maxXY;

            u8* const scale = scaleBuf.ptr()->data();
            writeF32(scale + 0x00u, maxXYZ);
            writeF32(scale + 0x04u, maxXYZ);
            writeF32(scale + 0x08u, maxXYZ);
            callVoid(0x02523e94u, mtxBuf.ptr()->data(), scale, pos);
            builtFromModel = true;
        }
    }
    if (!builtFromModel) {
        callVoid(0x03c7006cu, mtxBuf.ptr()->data(), readF32(pos + 0x00u), readF32(pos + 0x04u),
                 readF32(pos + 0x08u));
    }

    handleNode = readPtr(handleOut + 0x00u);
    if (handleNode != nullptr && readU32(handleNode + 0x0cu) == readU32(handleOut + 0x04u)) {
        callVoid(0x03c6fe5cu, mtxBuf.ptr()->data(), handleNode + 0x7cu);
        const u32 val = readGuestU32(0x1032f5b0u);
        writeU32(handleNode + 0x78u, val);
        writeU32(handleNode + 0x74u, val);
        writeU32(handleNode + 0x138u, readU32(handleNode + 0x138u) | 8u);
        writeU32(handleNode + 0x70u, val);
    }
}

void resetSoundHandleParams03586580(const u8* self, const u8* handle) {
    const f32 defaultZero = readGuestF32(0x102e5918u);
    const f32 defaultVal = readGuestF32(0x102e5914u);
    u8* node = readPtr(handle + 0x00u);

    if (readS32(self + 0x18u) == 2) {
        if (node == nullptr) {
            return;
        }
        u32 handleId = readU32(handle + 0x04u);
        if (readU32(node + 0x0cu) == handleId) {
            writeF32(node + 0x64u, defaultVal);
            writeU16(node + 0x54u, readU16(node + 0x54u) | 4u);
            writeU16(node + 0x56u, readU16(node + 0x56u) | 4u);
            node = readPtr(handle + 0x00u);
            if (node == nullptr) {
                return;
            }
            handleId = readU32(handle + 0x04u);
        }
        if (readU32(node + 0x0cu) == handleId) {
            writeF32(node + 0x58u, defaultVal);
            writeU16(node + 0x54u, readU16(node + 0x54u) | 1u);
            writeU16(node + 0x56u, readU16(node + 0x56u) | 1u);
            node = readPtr(handle + 0x00u);
            if (node == nullptr) {
                return;
            }
            handleId = readU32(handle + 0x04u);
        }
        if (readU32(node + 0x0cu) == handleId) {
            writeS32(node + 0x74u, -1);
            writeU16(node + 0x54u, readU16(node + 0x54u) | 0x40u);
            writeU16(node + 0x56u, readU16(node + 0x56u) | 0x40u);
            node = readPtr(handle + 0x00u);
            if (node == nullptr) {
                return;
            }
            handleId = readU32(handle + 0x04u);
        }
        if (readU32(node + 0x0cu) == handleId) {
            writeF32(node + 0x78u, defaultZero);
            writeU16(node + 0x54u, readU16(node + 0x54u) | 0x80u);
            writeU16(node + 0x56u, readU16(node + 0x56u) | 0x80u);
        }
        return;
    }

    const f32 scaled64 = defaultVal / readGuestF32(0x104722bcu);
    if (node != nullptr && readU32(node + 0x0cu) == readU32(handle + 0x04u)) {
        writeF32(node + 0x64u, (scaled64 >= 0.0f) ? scaled64 : defaultZero);
        writeU16(node + 0x54u, readU16(node + 0x54u) | 4u);
        writeU16(node + 0x56u, readU16(node + 0x56u) | 4u);
        node = readPtr(handle + 0x00u);
    }

    const f32 scaled58 = defaultVal / readGuestF32(0x104722b8u);
    if (node != nullptr) {
        const u32 handleId = readU32(handle + 0x04u);
        bool enteredFirst = false;
        if (readU32(node + 0x0cu) == handleId) {
            writeF32(node + 0x58u, (scaled58 >= 0.0f) ? scaled58 : defaultZero);
            writeU16(node + 0x54u, readU16(node + 0x54u) | 1u);
            writeU16(node + 0x56u, readU16(node + 0x56u) | 1u);
            node = readPtr(handle + 0x00u);
            enteredFirst = true;
        }
        if (node != nullptr && (enteredFirst ? (readU32(node + 0x0cu) == readU32(handle + 0x04u))
                                             : (readU32(node + 0x0cu) == handleId))) {
            writeS32(node + 0x74u, 2);
            writeU16(node + 0x54u, readU16(node + 0x54u) | 0x40u);
            writeU16(node + 0x56u, readU16(node + 0x56u) | 0x40u);
            node = readPtr(handle + 0x00u);
        }
    }

    const s32 negVal = static_cast<s32>(-readGuestF32(0x104722c0u));
    if (node != nullptr && readU32(node + 0x0cu) == readU32(handle + 0x04u)) {
        writeS32(node + 0x74u, negVal);
        writeU16(node + 0x54u, readU16(node + 0x54u) | 0x40u);
        writeU16(node + 0x56u, readU16(node + 0x56u) | 0x40u);
    }
}

void applyMaterialSpeedEffect03376528(f32 speed, f32 unusedF2, f32 unusedF3, f32 wetness,
                                      f32 param5, f32 coeffA, f32 coeffB, u8* unusedSelf,
                                      const u8* handle1, const u8* handle2, u8* outVal1,
                                      u8* outVal2) {
    (void)unusedF2;
    (void)unusedF3;
    (void)unusedSelf;

    if (handle1 == nullptr) {
        return;
    }
    u8* node1 = readPtr(handle1 + 0x00u);
    if (node1 == nullptr) {
        return;
    }
    u32 id1 = readU32(handle1 + 0x04u);
    if (readU32(node1 + 0x0cu) != id1) {
        return;
    }

    const f32 cOne = readGuestF32(0x102b69f8u);
    const f32 cZero = readGuestF32(0x102b69dcu);

    if (wetness < cOne) {
        const f32 maxSpeed = readGuestF32(0x1046dda8u);
        const f32 clampedSpeed = (speed > maxSpeed) ? maxSpeed : speed;
        const f32 ratio = clampedSpeed / maxSpeed;
        const f32 diff = cOne - wetness;
        f32 val1 = ((ratio * ratio) * coeffA) * (diff * diff);

        if (handle2 != nullptr) {
            const u8* const node2 = readPtr(handle2 + 0x00u);
            if (node2 != nullptr) {
                const u32 id2 = readU32(handle2 + 0x04u);
                if (readU32(node2 + 0x0cu) == id2) {
                    const f32 kMix = readGuestF32(0x1046ddbcu);
                    const f32 invMix = cOne - kMix;
                    const f32 cur =
                        (readU32(node2 + 0x0cu) == id2) ? readF32(node2 + 0x58u) : cZero;
                    val1 *= std::fmaf(cOne - cur, invMix, kMix);
                }
            }
        }

        const f32 kThresh = readGuestF32(0x1046ddb0u);
        f32 val3 = cZero;
        if (cZero < kThresh && param5 < kThresh) {
            val3 = readGuestF32(0x1046ddacu) * (cOne - (param5 / kThresh));
        }

        if (readU32(node1 + 0x0cu) == id1) {
            writeF32(node1 + 0x58u, (val1 >= 0.0f) ? val1 : cZero);
            writeU16(node1 + 0x54u, readU16(node1 + 0x54u) | 1u);
            writeU16(node1 + 0x56u, readU16(node1 + 0x56u) | 1u);
            node1 = readPtr(handle1 + 0x00u);
            if (node1 != nullptr) {
                id1 = readU32(handle1 + 0x04u);
                if (readU32(node1 + 0x0cu) == id1) {
                    writeF32(node1 + 0x64u, (coeffB >= 0.0f) ? coeffB : cZero);
                    writeU16(node1 + 0x54u, readU16(node1 + 0x54u) | 4u);
                    writeU16(node1 + 0x56u, readU16(node1 + 0x56u) | 4u);
                    node1 = readPtr(handle1 + 0x00u);
                    if (node1 != nullptr) {
                        id1 = readU32(handle1 + 0x04u);
                        if (readU32(node1 + 0x0cu) == id1) {
                            writeF32(node1 + 0x68u, val3);
                            writeU16(node1 + 0x54u, readU16(node1 + 0x54u) | 8u);
                            writeU16(node1 + 0x56u, readU16(node1 + 0x56u) | 8u);
                        }
                    }
                }
            }
        }

        if (outVal1 != nullptr) {
            writeF32(outVal1, val1);
        }
        if (outVal2 != nullptr) {
            writeF32(outVal2, coeffB);
        }
        return;
    }

    if (readU32(node1 + 0x0cu) == id1) {
        writeF32(node1 + 0x58u, cZero);
        writeU16(node1 + 0x54u, readU16(node1 + 0x54u) | 1u);
        writeU16(node1 + 0x56u, readU16(node1 + 0x56u) | 1u);
        node1 = readPtr(handle1 + 0x00u);
        if (node1 != nullptr && readU32(node1 + 0x0cu) == readU32(handle1 + 0x04u)) {
            writeF32(node1 + 0x64u, cOne);
            writeU16(node1 + 0x54u, readU16(node1 + 0x54u) | 4u);
            writeU16(node1 + 0x56u, readU16(node1 + 0x56u) | 4u);
        }
    }
    if (outVal1 != nullptr) {
        writeF32(outVal1, cZero);
    }
    if (outVal2 != nullptr) {
        writeF32(outVal2, cOne);
    }
}

u32 finalizeResourceLoad037f9984(u8* self) {
    if (callS32(0x037fbcf8u) != 0) {
        callVoid(0x037fbff0u);
    }

    botw::GuestLocal<std::array<u8, 0x18c>> pathBuf{};
    u8* const pathStr = pathBuf.ptr()->data();
    writeU32(self + 0x0cu, 7u);
    initFixedSafeString(pathStr, 0x180u, 0x103201e0u, 0x103201e0u);

    const u32 resSize = callU32(0x037f6ef0u, self, pathStr);
    u8* targetRes = nullptr;
    if (resSize == 0u) {
        writeU32(self + 0x08u, readU32(self + 0x08u) | 0x100u);
        callVoid(0x037f5f70u, self);
        writeU32(self + 0x0cu, 9u);
        callVoid(0x03626ff0u, self + 0x20cu);
        callVoid(0x037fbff0u);
        return 0u;
    }

    if ((readU32(self + 0x08u) & 1u) == 0u) {
        targetRes = callPtr(0x037f8974u, self, resSize);
        if (targetRes == nullptr) {
            writeU32(self + 0x08u, readU32(self + 0x08u) | 0x80u);
            callVoid(0x037f5f70u, self);
            writeU32(self + 0x0cu, 9u);
            callVoid(0x03626ff0u, self + 0x20cu);
            u8* const parentRes = readPtr(self + 0x14u);
            if (parentRes != nullptr && callS32(0x037de398u, parentRes) != 0 &&
                callS32(0x037fbcf8u) == 0) {
                return 0u;
            }
            callVoid(0x037fbff0u);
            return 0u;
        }
    } else {
        targetRes = readPtr(self + 0x310u);
        const u32 maxCap = vcallAt<u32>(targetRes, 0x0cu, 0x84u, 4u);
        if (resSize > maxCap) {
            writeU32(self + 0x08u, readU32(self + 0x08u) | 0x80u);
            callVoid(0x037f5f70u, self);
            writeU32(self + 0x0cu, 9u);
            callVoid(0x03626ff0u, self + 0x20cu);
            callVoid(0x037fbff0u);
            return 0u;
        }
    }

    writePtr(self + 0x258u, targetRes);
    writePtr(self + 0x310u, targetRes);
    writePtr(self + 0x254u, targetRes);
    if (callS32(0x037fbcf8u) != 0) {
        callVoid(0x037fbff0u);
    }
    if (callS32(0x037f599cu, self) != 0 && readPtr(self + 0x80u) == nullptr &&
        readPtr(self + 0x7cu) == nullptr) {
        callVoid(0x037df13cu, readPtr(self + 0x18u), self);
    }
    if (((readU32(self + 0x08u) >> 5u) & 1u) != 0u) {
        callVoid(0x037f8a5cu, self, 0u);
    }
    return 1u;
}

u8* constructSoundController036026d0(u8* self, u8* owner) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xa0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03a28f2cu, self);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x10u, 0x102f8750u);

    u8* const inner = self + 0x1cu;
    callVoid(0x037d6bf8u, inner);
    writeU32(inner + 0x08u, 0x102f83b0u);

    u8* const sub = inner + 0x0cu;
    writeU32(sub + 0x00u, 0x102f8558u);
    u8* const cb = sub + 0x04u;
    writeU32(cb + 0x00u, 0x102f83e8u);
    u8* const ctx = cb + 0x04u;
    writeU32(ctx + 0x00u, 0x102f8508u);
    writePtr(ctx + 0x04u, self);
    writeU32(ctx + 0x08u, 0u);
    writeU32(ctx + 0x0cu, 0u);

    callVoid(0x03625d84u, sub + 0x18u, sub + 0x04u, guestPtr(0x1055846cu));
    writeU32(sub + 0x00u, 0x102f85c8u);
    callVoid(0x03625ca4u, sub + 0x2cu);
    writeU32(sub + 0x00u, 0x102f8638u);
    writeU32(sub + 0x2cu, 0x102f8408u);
    writeU32(sub + 0x00u, 0x102f86b8u);
    writeU32(sub + 0x2cu, 0x102f8438u);

    callVoid(0x03626504u, inner + 0x4cu, inner + 0x38u);
    u8* const regObj = callPtr(0x037d6cd4u, inner);
    vcallAt<void>(regObj, 0x00u, 0x24u, inner + 0x4cu);
    writeU32(inner + 0x04u, callU32(0x03625d64u, inner + 0x4cu));

    writeU8(self + 0x88u, 0u);
    writeU8(self + 0x91u, 0u);
    writeU32(self + 0x94u, 0u);
    writeU8(self + 0x90u, 1u);
    writeU32(self + 0x9cu, 0u);
    writeU32(self + 0x98u, 0u);
    writeU32(self + 0x8cu, 0u);

    const u32 ownerVal = readU32(owner + 0x0cu);
    writeU8(self + 0x88u, 0u);
    writePtr(self + 0x0cu, owner);
    writeU32(self + 0x08u, ownerVal + 0x80u);
    return self;
}

u8 enqueueSoundRequest034b69d0(u8* self, u8* bank, const u8* srcReq, u32 tag, s32 highPrio) {
    if (readU32(bank + 0x2cu) == 0u && readU32(bank + 0x28u) == 0u) {
        return 0u;
    }

    botw::GuestLocal<u8> outFlagBuf{};
    *outFlagBuf.ptr() = 0u;

    u8* const filter = readPtr(bank + 0x3cu);
    if (filter != nullptr) {
        botw::GuestLocal<std::array<u8, 0x10>> filterReqBuf{};
        u8* const filterReq = filterReqBuf.ptr()->data();
        writeU32(filterReq + 0x00u, readU32(srcReq + 0x04u));
        writePtr(filterReq + 0x04u, const_cast<u8*>(srcReq + 0x08u));
        writePtr(filterReq + 0x08u, const_cast<u8*>(srcReq + 0x14u));
        writeU32(filterReq + 0x0cu, tag);
        if (vcallAt<s32>(filter, 0x00u, 0x0cu, outFlagBuf.ptr(), filterReq) == 0) {
            return *outFlagBuf.ptr();
        }
    }

    const u32 slotIdx = callU32(0x034b6974u, self);
    if (slotIdx != 0xffffffffu) {
        u8* dst = readPtr(self + 0x08u);
        if (slotIdx < readU32(self + 0x04u)) {
            dst += slotIdx * 0x48u;
        }
        writeU32(dst + 0x00u, readU32(srcReq + 0x00u));
        writeU32(dst + 0x04u, readU32(srcReq + 0x04u));
        writeU32(dst + 0x08u, readU32(srcReq + 0x08u));
        writeU32(dst + 0x0cu, readU32(srcReq + 0x0cu));
        writeU32(dst + 0x10u, readU32(srcReq + 0x10u));
        writeU32(dst + 0x14u, readU32(srcReq + 0x14u));
        writeU32(dst + 0x18u, readU32(srcReq + 0x18u));
        writeU32(dst + 0x1cu, readU32(srcReq + 0x1cu));
        writeU32(dst + 0x20u, readU32(srcReq + 0x20u));
        writeU32(dst + 0x28u, 0u);
        writeU32(dst + 0x24u, readU32(srcReq + 0x24u));
        writeU32(dst + 0x34u, 0u);
        writeU32(dst + 0x30u, readU32(srcReq + 0x30u));
        writeU32(dst + 0x3cu, readU32(srcReq + 0x3cu));
        writeU32(dst + 0x40u, readU32(srcReq + 0x40u));
        writeU8(dst + 0x44u, readU8(srcReq + 0x44u));

        const s32 bankMode = readS32(bank + 0x1cu);
        if (readS32(bank + 0x08u) < readS32(bank + 0x34u) || (bankMode != 1 && bankMode != 0)) {
            const u32 queueIdx = callU32(0x034b69b4u, self, bank);
            const u32 cap = readU32(bank + 0x34u);

            u8* slotA = readPtr(bank + 0x38u);
            if (queueIdx < cap) {
                slotA += queueIdx * 4u;
            }
            writePtr(slotA, dst);

            u8* slotB = readPtr(bank + 0x38u);
            if (queueIdx < cap) {
                slotB += queueIdx * 4u;
            }
            writeU8(readPtr(slotB) + 0x44u, 0u);

            u8* slotC = readPtr(bank + 0x38u);
            if (queueIdx < cap) {
                slotC += queueIdx * 4u;
            }
            u8* const entry = readPtr(slotC);
            if (highPrio != 0) {
                writeU8(entry + 0x44u, readU8(entry + 0x44u) | 2u);
            } else {
                writeU8(entry + 0x44u, readU8(entry + 0x44u) & 0xfdu);
            }
        }
    }
    return *outFlagBuf.ptr();
}

void updateContactPointState03831c50(u8* self, u32 slot) {
    u8* const actor = readPtr(self + 0x04u);
    if (((readU32(readPtr(actor + 0x398u) + 0x90u) >> 8u) & 1u) != 0u) {
        return;
    }
    const u16 flags14 = readU16(self + 0x14u);
    if (((flags14 >> 4u) & 1u) != 0u || ((flags14 >> 5u) & 1u) != 0u) {
        return;
    }

    u8* counterPtr = readPtr(self + 0x1cu);
    const u32 counterCap = readU32(self + 0x18u);
    const u8 counterVal = (slot < counterCap) ? readU8(counterPtr + slot) : readU8(counterPtr);
    if (counterVal < readU8(self + 0x0cu)) {
        return;
    }

    if (slot < counterCap) {
        counterPtr += slot;
    }
    writeU8(counterPtr, 0u);

    botw::GuestLocal<std::array<u8, 0x18>> contactInfoBuf{};
    botw::GuestLocal<std::array<u8, 0x14>> matMaskBuf{};
    u8* const matMask = matMaskBuf.ptr()->data();
    callVoid(0x0333b888u, matMask);
    writeU32(matMask + 0x10u, 0u);

    u8* const contactInfo = contactInfoBuf.ptr()->data();
    if (callS32(0x038307c8u, self, slot, contactInfo) == 0) {
        writeU16(self + 0x12u, readU16(self + 0x12u) & static_cast<u16>(~ppcSlw(1u, slot)));
        callVoid(0x0333bcecu, matMask, 2u);
        return;
    }

    const u32 primaryIdx = readU8(self + 0x08u);
    u8* primaryPtr = readPtr(self + 0x1cu);
    if (primaryIdx < readU32(self + 0x18u)) {
        primaryPtr += primaryIdx;
    }
    if (readU8(self + 0x0du) <= readU8(primaryPtr)) {
        u16 flags0e = readU16(self + 0x0eu);
        if ((flags0e & 2u) != 0u) {
            callVoid(0x03830ed8u, self, slot, contactInfo);
            flags0e = readU16(self + 0x0eu);
        } else if ((flags0e & 4u) != 0u) {
            callVoid(0x0383105cu, self, slot, contactInfo);
            flags0e = readU16(self + 0x0eu);
        }
        if ((flags0e & 0x80u) != 0u) {
            callVoid(0x038311b8u, self);
        }
        const u32 clearIdx = readU8(self + 0x08u);
        u8* clearPtr = readPtr(self + 0x1cu);
        if (clearIdx < readU32(self + 0x18u)) {
            clearPtr += clearIdx;
        }
        writeU8(clearPtr, 0u);
    }

    callVoid(0x0383166cu, self, slot, contactInfo);
    if ((readU16(self + 0x0eu) & 0x40u) != 0u && readGuestU8(0x1047c524u) == 0u) {
        const f32 result = botw::abi::call<f32>(0x03c6fcf0u, readPtr(self + 0x04u) + 0x25cu);
        if (slot == 0u) {
            callVoid(0x03572b88u, readGuestPtr(0x10470628u), result);
        } else if (slot == 1u) {
            callVoid(0x03572bfcu, readGuestPtr(0x10470628u), result);
        }
    }
    callVoid(0x0333bcecu, matMask, 2u);
}

u8* constructSfxEmitter035ee960(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x3f0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x0360589cu, self);
    writeU32(self + 0x0cu, 0x102f3858u);
    writeU32(self + 0xa8u, 0x102f3c60u);
    writeU32(self + 0x10u, 0x102f3c50u);
    writeU32(self + 0xa4u, 0x102f3c78u);

    callVoid(0x03a38bf4u, self + 0x1c0u);
    writeU32(self + 0x1c8u, 0u);

    initFixedSafeString(self + 0x1ccu, 0x100u, 0x102f369cu, 0x102f36ccu);
    initFixedSafeString(self + 0x2d8u, 0x100u, 0x102f369cu, 0x102f36ccu);

    writeU32(self + 0x3e8u, 0u);
    writeU8(self + 0x3edu, 0u);
    writeU32(self + 0x3e4u, 0xffffffffu);
    writeU8(self + 0x3ecu, 0u);
    return self;
}

u8* constructParamEntry0392edec(u16 id, const u8* cfg) {
    u8* const self = callPtr(0x0308e5a0u, 0xb8u, readPtr(cfg + 0x04u), 4u);
    if (self == nullptr) {
        return nullptr;
    }

    const u16 subId = static_cast<u16>(readU32(cfg + 0x0cu));
    writeU16(self + 0x02u, subId);
    writeU16(self + 0x00u, id);
    writeU32(self + 0x54u, 0x1033ac54u);
    callVoid(0x03ad417cu, self + 0x04u);
    writeU32(self + 0x24u, 0x1033ac0cu);

    u8* const innerList = self + 0x28u;
    callVoid(0x03ad417cu, innerList);
    writeU32(innerList + 0x20u, 0x1033ac0cu);
    writeU32(innerList + 0x28u, 0u);
    writeU32(innerList + 0x24u, 0u);

    writeU32(self + 0x54u, 0x1033af20u);
    callVoid(0x03ad4ed0u, self + 0x58u);
    writeU32(self + 0x70u, 0x1033abc4u);

    u8* const paramStr = self + 0x74u;
    callVoid(0x03acfe58u, paramStr);
    writeU32(paramStr + 0x08u, 0x1033ab34u);
    writeU32(paramStr + 0x10u, kSafeStringVtblAddr);
    writeU32(paramStr + 0x0cu, kNullCharAddr);

    writeU32(self + 0x54u, 0x1033af68u);

    callVoid(0x03acfe58u, self + 0x88u);
    writeU32(self + 0x90u, 0x1033aa14u);

    callVoid(0x03acfe58u, self + 0x98u);
    writeU32(self + 0xa0u, 0x1033aaa4u);

    callVoid(0x03acfe58u, self + 0xa8u);
    writeU32(self + 0xb0u, 0x1033aaa4u);

    return self;
}

void updateEffectTransform0389dcdc(u8* self, const u8* srcInfo) {
    botw::GuestLocal<std::array<u8, 0x0c>> posBuf{};
    u8* const pos = posBuf.ptr()->data();
    writeU32(pos + 0x00u, readU32(srcInfo + 0x0cu));
    writeU32(pos + 0x04u, readU32(srcInfo + 0x1cu));
    writeU32(pos + 0x08u, readU32(srcInfo + 0x2cu));

    if (callS32(0x0389cadcu, self, pos, readGuestF32(0x1032f5d4u)) != 0) {
        return;
    }

    u8* actor = readPtr(srcInfo + 0x94u);
    if (actor != nullptr) {
        callVoid(0x0389d92cu, self, readPtr(self + 0x18u), pos, srcInfo, 0u, 0u, 0u);
        actor = readPtr(srcInfo + 0x94u);
    }

    u64 handlePair = 0ull;
    if (actor == nullptr || readU8(actor + 0x437u) == 0u) {
        handlePair = callU64(0x031abb78u, readPtr(self + 0x18u), guestPtr(0x1032f714u));
        u8* const handleNode = pairPtr(handlePair);
        const u8* const actor2 = readPtr(srcInfo + 0x94u);
        if (actor2 != nullptr) {
            const u8* const sub = vcallAt<u8*>(actor2, 0xe8u, 0x41cu);
            if (sub != nullptr && (readU32(sub + 0x100u) & 0xffu) == 1u) {
                if (handleNode == nullptr) {
                    return;
                }
                if (readU32(handleNode + 0x0cu) == static_cast<u32>(handlePair)) {
                    writeU32(handleNode + 0xd8u, readU32(srcInfo + 0x48u));
                    writeU32(handleNode + 0xdcu, readU32(srcInfo + 0x4cu));
                    writeU32(handleNode + 0x138u, readU32(handleNode + 0x138u) | 0x4000u);
                    writeU32(handleNode + 0xe0u, readU32(srcInfo + 0x50u));
                }
            }
        }
    } else {
        writeU32(pos + 0x04u, readU32(actor + 0x474u));
        handlePair = callU64(0x031abb78u, readPtr(self + 0x18u), guestPtr(0x1032f700u));
    }

    u8* const handleNode = pairPtr(handlePair);
    if (handleNode == nullptr || readU32(handleNode + 0x0cu) != static_cast<u32>(handlePair)) {
        return;
    }

    writeU32(handleNode + 0x64u, readU32(pos + 0x00u));
    writeU32(handleNode + 0x68u, readU32(pos + 0x04u));
    writeU32(handleNode + 0x6cu, readU32(pos + 0x08u));
    writeU32(handleNode + 0x70u, readU32(srcInfo + 0x3cu));
    writeU32(handleNode + 0x74u, readU32(srcInfo + 0x40u));
    writeU32(handleNode + 0x138u, readU32(handleNode + 0x138u) | 4u);
    writeU32(handleNode + 0x78u, readU32(srcInfo + 0x44u));
}

u8* constructParamObject035dc9e0(u8* owner, u8* heap) {
    u8* const self = callPtr(0x0308e5a0u, 0x100u, heap, 4u);
    if (self == nullptr) {
        return nullptr;
    }

    writePtr(self + 0x04u, owner);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x48u, 0x102ee468u);
    callVoid(0x03ad4ed0u, self + 0x08u);
    writeU32(self + 0x20u, 0x102eda58u);
    callVoid(0x03ad417cu, self + 0x24u);
    writeU32(self + 0x44u, 0x102eda10u);

    writeU32(self + 0x48u, 0x102ee540u);
    callVoid(0x035e0dc8u, self + 0x4cu);

    callVoid(0x03acfe58u, self + 0xa0u);
    writeU32(self + 0xa8u, 0x102ed860u);

    writeU32(self + 0x48u, 0x102ee5a0u);

    callVoid(0x03acfe58u, self + 0xb0u);
    writeU32(self + 0xb8u, 0x102ed860u);

    callVoid(0x03acfe58u, self + 0xc0u);
    writeU32(self + 0xc8u, 0x102ed8f0u);

    callVoid(0x03acfe58u, self + 0xd0u);
    writeU32(self + 0xd8u, 0x102ed8f0u);

    callVoid(0x03acfe58u, self + 0xe0u);
    writeU32(self + 0xe8u, 0x102ed860u);

    callVoid(0x03acfe58u, self + 0xf0u);
    writeU32(self + 0xf8u, 0x102ed8f0u);

    return self;
}

u8* constructResourcePathObj0384b3ac(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x170u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x10326548u);
    initFixedSafeString(self + 0x14u, 0x40u, 0x103264d0u, 0x10326500u);
    initFixedSafeString(self + 0x60u, 0x100u, 0x10326558u, 0x10326588u);
    writeU32(self + 0x16cu, 0u);
    return self;
}

void shutdownAllSubsystems034152ec() {
    if (u8* const g = readGuestPtr(0x1046f428u); g != nullptr) {
        callVoid(0x0340c3acu, g);
    }
    if (u8* const g = readGuestPtr(0x1047c318u); g != nullptr) {
        callVoid(0x037c1d08u, g);
    }
    if (u8* const g = readGuestPtr(0x1047c728u); g != nullptr) {
        callVoid(0x03853f18u, g);
    }
    if (u8* const g = readGuestPtr(0x1046d6c0u); g != nullptr) {
        callVoid(0x032bbfc8u, g);
    }
    if (u8* const g = readGuestPtr(0x1046d3acu); g != nullptr) {
        callVoid(0x031c9d00u, g);
    }
    if (u8* const g = readGuestPtr(0x1046d6c8u); g != nullptr) {
        callVoid(0x032bc9d0u, g);
    }
    if (u8* const g = readGuestPtr(0x1047be88u); g != nullptr) {
        callVoid(0x03677ca8u, g);
    }
    if (u8* const g = readGuestPtr(0x1046ce60u); g != nullptr) {
        callVoid(0x03179f00u, g);
    }
    if (u8* const g = readGuestPtr(0x1047c210u); g != nullptr) {
        callVoid(0x03783ec4u, g);
    }
    if (u8* const g = readGuestPtr(0x1046dd70u); g != nullptr) {
        callVoid(0x0336ecfcu, g);
    }
    if (u8* const g = readGuestPtr(0x1047c390u); g != nullptr) {
        callVoid(0x037dd9f4u, g);
    }
    if (u8* const g = readGuestPtr(0x1047c6e0u); g != nullptr) {
        callVoid(0x0383b1a4u, g);
    }
    if (u8* const g = readGuestPtr(0x1047c258u); g != nullptr) {
        callVoid(0x037934f8u, g);
    }
    if (u8* const g = readGuestPtr(0x1046d5b0u); g != nullptr) {
        writeU32(g + 0x730u, readU32(g + 0x730u) | 0x10u);
    }
    if (u8* const g = readGuestPtr(0x1046cd60u); g != nullptr) {
        callVoid(0x03165448u, g);
    }
    if (u8* const g = readGuestPtr(0x1046e118u); g != nullptr) {
        callVoid(0x0338f680u, g);
    }

    u8* const gfxMgr = readGuestPtr(0x1047bf14u);
    if (((readU32(gfxMgr + 0x944u) >> 1u) & 1u) != 0u) {
        callVoid(0x036ff3e8u, callPtr(0x036f3c04u, gfxMgr));
        callVoid(0x036ff48cu, callPtr(0x036f3c04u, readGuestPtr(0x1047bf14u)));
    }

    callVoid(0x0333b1e0u, 1u);
    writeGuestU8(0x1046f588u, 1u);
}

u8* constructSaveLoadEntry034f2720(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xe8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0xe4u, 0x102d020cu);
    writeU8(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x0cu, 0u);

    initFixedSafeString(self + 0x10u, 0x80u, 0x102cffd4u, 0x102d0004u);

    writeU8(self + 0x9cu, 1u);
    initSafeString(self + 0xa0u, kNullCharAddr);
    writeU32(self + 0xa8u, 0u);

    callVoid(0x037e5ec0u, self + 0xacu);
    writeU32(self + 0xdcu, 0u);
    writeU32(self + 0xe0u, 0u);
    return self;
}

u8* constructDualStringEntry0310ace4(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x21cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    initFixedSafeString(self + 0x00u, 0x100u, 0x1027ec70u, 0x1027eca0u);
    initFixedSafeString(self + 0x10cu, 0x100u, 0x1027ec70u, 0x1027eca0u);
    writeU32(self + 0x218u, 0u);
    return self;
}

u32 activateStateTransition03458e5c(u8* self, u32 usePending) {
    u8* stateA = readPtr(self + 0x14u);
    if (usePending != 0u && readPtr(self + 0x1cu) != nullptr) {
        stateA = readPtr(self + 0x1cu);
    }
    u8* stateB = readPtr(self + 0x18u);
    if (usePending != 0u && readPtr(self + 0x20u) != nullptr) {
        stateB = readPtr(self + 0x20u);
    }

    if (stateB == readPtr(readGuestPtr(0x1047c3d8u) + 0x10cu)) {
        return 0u;
    }
    if ((readU32(stateA + 0x50u) & 1u) != 0u) {
        return 0u;
    }
    if (stateB != nullptr && (readU32(stateB + 0x50u) & 1u) != 0u) {
        return 0u;
    }
    if (callS32(0x03485c18u, stateA) == 0) {
        return 0u;
    }
    if (stateB != nullptr && callS32(0x03485c18u, stateB) == 0) {
        return 0u;
    }

    const u32 activeFlag = static_cast<u32>(readU16(self + 0x24u)) & 1u;
    if (activeFlag != 0u) {
        return 0u;
    }

    callVoid(0x034584e8u, self, activeFlag);
    if (usePending != 0u) {
        if (readPtr(self + 0x1cu) != nullptr) {
            callVoid(0x03458604u, self, readPtr(self + 0x14u), stateA);
            writePtr(self + 0x1cu, nullptr);
        }
        if (readPtr(self + 0x20u) != nullptr) {
            callVoid(0x03458604u, self, readPtr(self + 0x18u), stateB);
            writePtr(self + 0x20u, nullptr);
        }
    }

    u8* const cb = readPtr(self + 0x6cu);
    if (cb != nullptr) {
        vcallAt<void>(cb, 0x00u, 0x0cu, self, 0u);
    }
    callVoid(0x034585a0u, self, readU32(self + 0x00u));
    callVoid(0x03458748u, self, activeFlag);
    return 1u;
}

u8* constructEightParamObj0365c884(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x9cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    for (u32 off = 0u; off < 0x80u; off += 0x10u) {
        callVoid(0x03acfe58u, self + off);
        writeU32(self + off + 0x08u, 0x10300be0u);
    }
    callVoid(0x03ad4ed0u, self + 0x80u);
    writeU32(self + 0x98u, 0x10300c70u);
    return self;
}

u8* constructRenderColorState035bcdbc(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x40u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU8(self + 0x00u, 0u);
    callVoid(kGhsArrayConstructAddr, self + 0x01u, 4u, 1u, 0x035bcd80u);
    writeU8(self + 0x0au, 0u);
    for (u32 off = 0x0cu; off <= 0x14u; off += 2u) {
        writeU16(self + off, 0u);
    }

    writeU8(self + 0x25u, 0u);
    writeU8(self + 0x16u, 0u);
    writeU8(self + 0x24u, 0u);
    writeU8(self + 0x27u, 0u);
    writeU8(self + 0x26u, 0u);

    writeU8(self + 0x28u, 0u);
    writeU8(self + 0x29u, 0u);
    writeU8(self + 0x2au, 0u);
    writeU8(self + 0x2bu, 0xffu);

    writeU8(self + 0x2cu, 0u);
    writeU8(self + 0x2du, 0u);
    writeU8(self + 0x2eu, 0u);
    writeU8(self + 0x2fu, 0xffu);

    writeU8(self + 0x3eu, 0u);
    return self;
}

u8* constructActorControlState0313f174(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x40u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    for (u32 off = 0x00u; off <= 0x14u; off += 4u) {
        writeU32(self + off, 0u);
    }
    writeU8(self + 0x1bu, 0u);
    writeU8(self + 0x1du, 0u);
    const u32 defaultVal = readGuestU32(0x10285988u);
    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x28u, 0u);
    writeU32(self + 0x20u, 0u);
    writeU8(self + 0x1cu, 0u);
    writeU8(self + 0x1fu, 0u);
    writeU16(self + 0x18u, 0u);
    writeU32(self + 0x2cu, 0u);
    writeU8(self + 0x1eu, 0u);
    writeU8(self + 0x1au, 0u);
    writeU32(self + 0x30u, defaultVal);
    writeU32(self + 0x34u, 0u);
    writeU32(self + 0x38u, 0u);
    writeU32(self + 0x3cu, 0u);
    return self;
}

u8* constructSyncQueueState036305f4(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x74u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x70u, 0x102fe6a4u);
    callVoid(0x030bb49cu, self);
    writeU32(self + 0x3cu, 0u);
    writeU32(self + 0x40u, 0u);
    for (u32 off = 0x44u; off <= 0x5cu; off += 0x0cu) {
        writeU32(self + off + 0x00u, 0u);
        writeU32(self + off + 0x04u, 0u);
        writeU32(self + off + 0x08u, 0u);
    }
    writeU32(self + 0x6cu, 0u);
    writeU32(self + 0x68u, 0u);
    return self;
}

void syncLinkedActorParam0379eeb8(const u8* self, s32 detachSelf, s32 attachToTarget) {
    u8* const modelComp = readPtr(self + 0x330u);
    if (modelComp == nullptr) {
        return;
    }

    u8* const modelSlot =
        (readU32(modelComp + 0x1cu) != 0u) ? readPtr(readPtr(modelComp + 0x24u)) : nullptr;
    u8* model = readPtr(modelSlot);
    u8* const rtti = getGuardedRtti(0x10486344u, 0x10486b2cu, 0x1031a2b8u);
    if (model == nullptr || vcallAt<u32>(model, 0x74u, 0x0cu, rtti) == 0u) {
        model = nullptr;
    }

    const u32 idx = static_cast<u32>(readU16(readPtr(self + 0x4fcu) + 0x04u));
    u8* slot = readPtr(readGuestPtr(0x1047c318u) + 0x11cu) + 0x2d0u;
    if (idx < 6000u) {
        slot += idx * 0x124u;
    }
    u8* linkedModel = nullptr;
    if (readU8(slot + 0x09u) == 0u) {
        linkedModel = readPtr(slot + 0x0cu);
    }

    if (model != nullptr && linkedModel != nullptr && model != linkedModel) {
        u8* const paramA = readPtr(model + 0xd4u);
        u8* const paramB = readPtr(linkedModel + 0xd4u);
        if (paramA != nullptr && paramB != nullptr) {
            if (detachSelf == 0) {
                if (attachToTarget != 0) {
                    callVoid(0x0398f35cu, paramB, paramA);
                }
            } else {
                callVoid(0x0398f35cu, paramA, paramB);
            }
        }
    }
}

u32 queryActorWaterState03903c48(u8* ctx, u8* outState, u8* actorWrapper, u32 extraArg) {
    if (actorWrapper == nullptr) {
        return 0u;
    }
    u8* const actor = readPtr(actorWrapper + 0x04u);
    if (actor == nullptr) {
        return 0u;
    }

    u8* const res = vcallAt<u8*>(actor, 0xe8u, 0x30cu);
    if (res != nullptr) {
        const u8* const sub = readPtr(actor + 0x450u);
        if (sub != nullptr && readU16(sub + 0x52u) > 1u) {
            writeU8(outState, static_cast<u8>((readU16(res + 0x84u) >> 8u) & 1u));
            return 1u;
        }
    }

    const u32 flags90 = readU32(actorWrapper + 0x90u);
    if (((flags90 >> 17u) & 1u) != 0u) {
        writeU8(outState, static_cast<u8>((flags90 >> 18u) & 1u));
        return 1u;
    }

    if (callS32(0x03903bf0u, ctx, outState, extraArg) != 0) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> posBuf{};
    u8* const pos = posBuf.ptr()->data();
    writeU32(pos + 0x00u, readU32(actor + 0x204u));
    writeU32(pos + 0x04u, readU32(actor + 0x214u));
    writeU32(pos + 0x08u, readU32(actor + 0x224u));
    if (callS32(0x03903a18u, ctx, outState, pos) != 0) {
        callVoid(0x0382cb08u, actorWrapper, readU8(outState));
        return 1u;
    }
    return 0u;
}

void getLinkedActorPosition0339f404(u8* outPos, const u8* handleSpec) {
    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    initZeroHandle(handle);

    if (readS32(handleSpec + 0x04u) == -1) {
        callVoid(0x031f9dc0u, handle, nullptr);
    } else {
        u8* const lock = callPtr(0x0378d87cu, readPtr(handleSpec + 0x00u));
        u8* actor = callPtr(0x0378d8dcu, readPtr(handleSpec + 0x00u), readU32(handleSpec + 0x04u),
                            readU8(handleSpec + 0x08u));
        if (actor != nullptr) {
            u8* const rtti = getGuardedRtti(0x10485cd8u, 0x10485cdcu, 0x102b9304u);
            if (vcallAt<u32>(actor, 0xe8u, 0x0cu, rtti) == 0u) {
                actor = nullptr;
            }
            callVoid(0x031f9dc0u, handle, actor);
        }
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
            const u8* const xform = callPtr(0x030e3a9cu, handle);
            writeU32(outPos + 0x00u, readU32(xform + 0x0cu));
            writeU32(outPos + 0x04u, readU32(xform + 0x1cu));
            writeU32(outPos + 0x08u, readU32(xform + 0x2cu));
            callVoid(0x031f9d70u, handle, 2u);
            return;
        }
    }

    const u8* const xform = callPtr(0x030e3a9cu, handle);
    writeU32(outPos + 0x00u, readU32(xform + 0x0cu));
    writeU32(outPos + 0x04u, readU32(xform + 0x1cu));
    writeU32(outPos + 0x08u, readU32(xform + 0x2cu));
    callVoid(0x031f9d70u, handle, 2u);
}

u8* acquireOrReleaseResource037d93b8(u8* self, u8* resPtrSlot) {
    bool newlyAcquired = false;
    if (readPtr(resPtrSlot) == nullptr) {
        if (callS32(0x030bb670u, self + 0x08u) == 0) {
            return nullptr;
        }
        u8* const loaded = callPtr(0x037d90f4u, self, resPtrSlot, 0u);
        callVoid(0x030bb69cu, self + 0x08u);
        if (loaded == nullptr) {
            return nullptr;
        }
        newlyAcquired = true;
    }

    if (readPtr(resPtrSlot) == nullptr) {
        return nullptr;
    }

    u8* const result = callPtr(0x037d8e18u, self, resPtrSlot);
    if (result == nullptr) {
        u8* const resObj = readPtr(resPtrSlot);
        u8* const rtti = getGuardedRtti(0x10486280u, 0x10492664u, 0x1031db74u);
        if (resObj != nullptr && vcallAt<u32>(resObj, 0x70u, 0x0cu, rtti) != 0u) {
            callVoid(0x037d7b60u, resObj, 0u, 0u);
            if (newlyAcquired) {
                callVoid(0x037d91fcu, self, resObj);
                writePtr(resPtrSlot, nullptr);
            }
            return nullptr;
        }
    }

    if (newlyAcquired) {
        writePtr(resPtrSlot, nullptr);
    }
    return result;
}

u32 getPrimaryLinkedActorState03290720(u8* self) {
    return getLinkedActorState<0x08u, 0x0328bcdcu>(self);
}

u32 getSecondaryLinkedActorState032909b0(u8* self) {
    return getLinkedActorState<0x14u, 0x0328bd08u>(self);
}

u32 queueActorCommand033b58f0(u8* self, const u8* vec3, u8 flagC, u8 flagA, u32 unusedArg,
                              u8 flagB) {
    (void)unusedArg;
    u8* const lock = self + 0x53cu;
    callVoid(0x030bb668u, lock);
    if (readU8(self + 0x5fdu) != 0u) {
        callVoid(0x030bb69cu, lock);
        return 0u;
    }

    u8* const cmd = self + 0x578u;
    callVoid(0x0378da14u, cmd);
    writeU32(self + 0x5f4u, 0xffffffffu);
    writeU8(self + 0x5f8u, 2u);
    writeU32(self + 0x5e8u, readU32(vec3 + 0x00u));
    writeU32(self + 0x5ecu, readU32(vec3 + 0x04u));
    writeU32(self + 0x5f0u, readU32(vec3 + 0x08u));
    writeU8(self + 0x5fbu, flagB);
    writeU8(self + 0x5fcu, flagC);
    writeU8(self + 0x5fau, flagA);

    u8* const targetHandle = self + 0x628u;
    if (callS32(0x0378da88u, targetHandle) != 0) {
        u8* const targetActor = callPtr(0x0378de50u, targetHandle, 0u, 0u);
        u8* const rtti = getGuardedRtti(0x1048823cu, 0x10488240u, 0x102ba8e8u);
        if (targetActor != nullptr && vcallAt<u32>(targetActor, 0xe8u, 0x0cu, rtti) != 0u) {
            callVoid(0x033af364u, targetActor);
        }
        callVoid(0x0378da14u, self + 0x584u);
    }
    callVoid(0x030bb69cu, lock);
    return 1u;
}

void queryPlayerOverlayFlags031a8ca4(const u8* self, u8* outMask, u8* outBool, u8* outPair,
                                     u8* outModeA, u8* outModeB) {
    u8* const player = callPtr(0x031a8ed8u, readGuestPtr(0x1046c928u), 0u);
    if (player == nullptr || vcallAt<u32>(player, 0x130u, 0x2cu) == 0u) {
        return;
    }

    const u32 flags10c = readU32(player + 0x10cu);
    writeU32(outMask, readU32(outMask) | (flags10c & 0x8000u));
    if ((readU32(player + 0x0cu) & 1u) != 0u) {
        writeU8(outBool, 1u);
    }
    if (readS32(self + 0x18u) == 2) {
        return;
    }

    const u32 selfFlags = readU32(self + 0x04u);
    if (((selfFlags >> 6u) & 1u) == 0u && ((selfFlags >> 5u) & 1u) == 1u &&
        !(readF32(player + 0x114u) > readGuestF32(0x1028d588u))) {
        writeU32(outPair + 0x00u, readU32(self + 0x48u));
        writeU32(outPair + 0x04u, readU32(self + 0x4cu));
        if ((readU32(player + 0x0cu) & 1u) != 0u) {
            writeU32(outModeA, 2u);
        }
        if ((readU32(player + 0x10cu) & 0x8000u) != 0u) {
            writeU32(outModeB, 2u);
        }
        return;
    }

    writeU32(outPair + 0x00u, readU32(self + 0x40u));
    writeU32(outPair + 0x04u, readU32(self + 0x44u));
    if ((readU32(player + 0x0cu) & 1u) != 0u) {
        writeU32(outModeA, 1u);
    }
    if ((readU32(player + 0x10cu) & 0x8000u) != 0u) {
        writeU32(outModeB, 1u);
    }
}

void updateModelSlotMasks032a9b5c(u8* self) {
    const u8* state = readPtr(self + 0x10u);
    if (state == nullptr) {
        return;
    }

    if ((readU32(state + 0x04u) & 1u) != 0u ||
        (readPtr(self + 0x04u) != nullptr && readPtr(state + 0x0cu) != nullptr &&
         readU32(readPtr(state + 0x0cu) + 0x0cu) == readU32(state + 0x10u))) {
        callVoid(0x032a5508u, self, 0u, 0u);
        state = readPtr(self + 0x10u);
        if (state == nullptr) {
            return;
        }
    }

    if ((readU32(state + 0x04u) & 0x80000u) != 0u ||
        (readPtr(self + 0x04u) != nullptr && readPtr(state + 0x13cu) != nullptr &&
         readU32(readPtr(state + 0x13cu) + 0x0cu) == readU32(state + 0x140u))) {
        callVoid(0x032a5508u, self, 0x13u, 0u);
        state = readPtr(self + 0x10u);
        if (state == nullptr) {
            return;
        }
    }

    const u32 slotState = readU32(state + 0x08u);
    if ((slotState == 0u || slotState == 0x13u) &&
        ((readU32(state + 0x04u) & 0x100000u) != 0u ||
         (readPtr(self + 0x04u) != nullptr && readPtr(state + 0x14cu) != nullptr &&
          readU32(readPtr(state + 0x14cu) + 0x0cu) == readU32(state + 0x150u)))) {
        callVoid(0x032a5508u, self, 0x14u, 0u);
    }
}

u8* constructFileTaskNode037fc7a4(u8* self, u32 valA, u32 valB, u32 valC) {
    if (self == nullptr) {
        const u8* const tls = callPtr(kOsTlsGetValueAddr, guestPtr(0x1045cc14u));
        u8* const alloc = readPtr(readPtr(tls) + 0x2cu);
        self = vcallAt<u8*>(alloc, 0x00u, 0x14u, 0x180u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x040315c0u, self);
    writeU32(self + 0x104u, valC);
    writeU32(self + 0x100u, valB);
    writeU32(self + 0x10u, 0x1032083cu);
    writeU32(self + 0x14u, 0x10320854u);
    writeU8(self + 0x10cu, 0u);
    writeU32(self + 0x08u, 0x103207fcu);
    writeU32(self + 0x108u, valA);
    writeU32(self + 0x0cu, 0x10320814u);
    writeU32(self + 0x00u, 0x10320724u);
    callVoid(kGhsArrayConstructAddr, self + 0x110u, 2u, 0x10u, 0x037fc9a0u);
    callVoid(0x030bb49cu, self + 0x130u);

    u8* const listNode = self + 0x16cu;
    writePtr(listNode + 0x04u, listNode);
    writeU32(listNode + 0x08u, 0u);
    writePtr(listNode + 0x00u, listNode);
    writeU32(listNode + 0x0cu, 0xffffffffu);
    return self;
}

f32 getGridCellFloat03441d14(const u8* self, u32 row, u32 col, u32 fieldIdx) {
    if (fieldIdx > 5u) {
        return readGuestF32(0x102c6e6cu);
    }

    const u8* cell = self + 0xbe4u;
    if (row < 4u) {
        cell += row * 0x180u;
    }
    if (col < 4u) {
        cell += col * 0x60u;
    }
    return readF32(cell + 0x0cu + fieldIdx * 0x10u);
}

u32 readIndexedNodeParams0344eef0(const u8* self, u8* outA, u8* outB, u8* outC, u8* outD,
                                  u8* outVec3, u32 idx) {
    const u8* const arrInfo = readPtr(self + 0x18u);
    const u32 count = readU32(arrInfo + 0x00u);
    const u8* slot = readPtr(arrInfo + 0x04u);
    if (idx < count) {
        slot += idx * 0x24u;
    }

    const u8* const node = readPtr(slot + 0x04u);
    if (node == nullptr) {
        return 0u;
    }

    u8* const rtti = getGuardedRtti(0x10493c44u, 0x10493c40u, 0x102c7cc4u);
    if (vcallAt<u32>(node, 0x00u, 0x0cu, rtti) == 0u) {
        return 0u;
    }

    if (outA != nullptr) {
        writeU32(outA, readU32(node + 0x08u));
    }
    if (outB != nullptr) {
        writeU32(outB, readU32(node + 0x14u));
    }
    if (outC != nullptr) {
        writeU32(outC, readU32(node + 0x10u));
    }
    if (outD != nullptr) {
        writeU32(outD, readU32(node + 0x0cu));
    }
    if (outB != nullptr) {
        writeU32(outB, readU32(node + 0x14u));
    }
    if (outVec3 != nullptr) {
        writeU32(outVec3 + 0x00u, readU32(node + 0x18u));
        writeU32(outVec3 + 0x04u, readU32(node + 0x1cu));
        writeU32(outVec3 + 0x08u, readU32(node + 0x20u));
    }
    return 1u;
}

u32 dispatchLinkedActorCall0339a6f8(const u8* handleSpec, u32 val_1, u32 val_2, u32 val_3) {
    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    initZeroHandle(handle);

    const u32 res = resolveActorHandle(handleSpec, handle, 0x102b9304u);
    (void)res;
    const u32 result = callU32(0x0339a394u, handle, val_1, val_2, val_3);
    callVoid(0x031f9d70u, handle, 2u);
    return result;
}

} // namespace ksys

BOTW_EXPORT(0x03559710, &ksys::triggerTimedEffectBySpeed03559710);
BOTW_EXPORT(0x032a4790, &ksys::initActorModelAndAnim032a4790);
BOTW_EXPORT(0x0389fcb4, &ksys::setupEffectBoundingBox0389fcb4);
BOTW_EXPORT(0x03586580, &ksys::resetSoundHandleParams03586580);
BOTW_EXPORT(0x03376528, &ksys::applyMaterialSpeedEffect03376528);
BOTW_EXPORT(0x037f9984, &ksys::finalizeResourceLoad037f9984);
BOTW_EXPORT(0x036026d0, &ksys::constructSoundController036026d0);
BOTW_EXPORT(0x034b69d0, &ksys::enqueueSoundRequest034b69d0);
BOTW_EXPORT(0x03831c50, &ksys::updateContactPointState03831c50);
BOTW_EXPORT(0x035ee960, &ksys::constructSfxEmitter035ee960);
BOTW_EXPORT(0x0392edec, &ksys::constructParamEntry0392edec);
BOTW_EXPORT(0x0389dcdc, &ksys::updateEffectTransform0389dcdc);
BOTW_EXPORT(0x035dc9e0, &ksys::constructParamObject035dc9e0);
BOTW_EXPORT(0x0384b3ac, &ksys::constructResourcePathObj0384b3ac);
BOTW_EXPORT(0x034152ec, &ksys::shutdownAllSubsystems034152ec);
BOTW_EXPORT(0x034f2720, &ksys::constructSaveLoadEntry034f2720);
BOTW_EXPORT(0x0310ace4, &ksys::constructDualStringEntry0310ace4);
BOTW_EXPORT(0x03458e5c, &ksys::activateStateTransition03458e5c);
BOTW_EXPORT(0x0365c884, &ksys::constructEightParamObj0365c884);
BOTW_EXPORT(0x035bcdbc, &ksys::constructRenderColorState035bcdbc);
BOTW_EXPORT(0x0313f174, &ksys::constructActorControlState0313f174);
BOTW_EXPORT(0x036305f4, &ksys::constructSyncQueueState036305f4);
BOTW_EXPORT(0x0379eeb8, &ksys::syncLinkedActorParam0379eeb8);
BOTW_EXPORT(0x03903c48, &ksys::queryActorWaterState03903c48);
BOTW_EXPORT(0x0339f404, &ksys::getLinkedActorPosition0339f404);
BOTW_EXPORT(0x037d93b8, &ksys::acquireOrReleaseResource037d93b8);
BOTW_EXPORT(0x03290720, &ksys::getPrimaryLinkedActorState03290720);
BOTW_EXPORT(0x032909b0, &ksys::getSecondaryLinkedActorState032909b0);
BOTW_EXPORT(0x033b58f0, &ksys::queueActorCommand033b58f0);
BOTW_EXPORT(0x031a8ca4, &ksys::queryPlayerOverlayFlags031a8ca4);
BOTW_EXPORT(0x032a9b5c, &ksys::updateModelSlotMasks032a9b5c);
BOTW_EXPORT(0x037fc7a4, &ksys::constructFileTaskNode037fc7a4);
BOTW_EXPORT(0x03441d14, &ksys::getGridCellFloat03441d14);
BOTW_EXPORT(0x0344eef0, &ksys::readIndexedNodeParams0344eef0);
BOTW_EXPORT(0x0339a6f8, &ksys::dispatchLinkedActorCall0339a6f8);
