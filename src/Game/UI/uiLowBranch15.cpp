#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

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
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u32 guestAddrOf(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return *ptr;
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
#else
    (void)ptr;
    return 0;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
#else
    (void)ptr;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
#else
    (void)ptr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

[[maybe_unused]] inline void writeU8(u8* ptr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *ptr = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u16>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<s32>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* ptr, const u8* val) { writeU32(ptr, guestAddrOf(val)); }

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

[[maybe_unused]] inline void initBufferedSafeString128(u8* buf, u32 finalVtblAddr) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, kBufferedSafeStringVtblAddr);
    writeU32(buf + 0x08u, 0x80u);
    callVoid(0x030b0fbcu, buf);
    writeU8(readPtr(buf + 0x00u), readGuestU8(kNullCharAddr));
    writeU32(buf + 0x04u, finalVtblAddr);
}

[[maybe_unused]] inline u8* resolveActorLinkHandle(u8* outHandle, const u8* link3Words,
                                                   u32 rttiStrAddr, u8** outLock) {
    writeU8(outHandle + 0x00u, 0u);
    writeU32(outHandle + 0x04u, 0u);
    writeU8(outHandle + 0x08u, 0u);
    *outLock = nullptr;

    if (readS32(link3Words + 0x04u) == -1) {
        return callPtr(0x031f9dc0u, outHandle, nullptr);
    }

    *outLock = callPtr(0x0378d87cu, readU32(link3Words + 0x00u));
    u8* actor = callPtr(0x0378d8dcu, readU32(link3Words + 0x00u), readU32(link3Words + 0x04u),
                        readU8(link3Words + 0x08u));
    u8* res = nullptr;
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, rttiStrAddr);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            actor = nullptr;
        }
        res = callPtr(0x031f9dc0u, outHandle, actor);
    }
    return res;
}

[[maybe_unused]] inline bool checkActorLinkRtti(u8* linkNode, u32 rttiStrAddr) {
    if (readGuestU32(0x104865b4u) == 0u) {
        writeGuestU32(0x104865b4u, 1u);
        writeGuestU32(0x10486c48u, rttiStrAddr);
    }
    if (linkNode == nullptr) {
        return false;
    }
    if (vcallAt<s32>(linkNode, 0x00u, 0x0cu, guestPtr(0x10486c48u)) == 0) {
        return false;
    }
    return linkNode != nullptr;
}

[[maybe_unused]] inline u8* getGlobalUiScreen(u32 slotIndex, u32 initFlagAddr, u32 rttiPtrAddr,
                                              u32 rttiStrAddr) {
    u8* const mgr = readGuestPtr(0x1047e650u);
    u8* slotPtr = readPtr(mgr + 0x18u);
    if (slotIndex < readU32(mgr + 0x14u)) {
        slotPtr += slotIndex * 4u;
    }
    u8* const screen = readPtr(slotPtr);
    if (readGuestU32(initFlagAddr) == 0u) {
        writeGuestU32(initFlagAddr, 1u);
        writeGuestU32(rttiPtrAddr, rttiStrAddr);
    }
    if (screen != nullptr && vcallAt<s32>(screen, 0x0cu, 0x14u, guestPtr(rttiPtrAddr)) != 0) {
        return screen;
    }
    return nullptr;
}

[[maybe_unused]] inline void rebindListNode(u8* self, u32 nodeOff, u32 ptrOff, u32 flagOff,
                                            u8* targetList, u32 countOff) {
    if (readU8(self + flagOff) != 0u) {
        u8* const prev = readPtr(self + ptrOff);
        if (prev != nullptr) {
            writeU32(self + ptrOff, 0u);
            callVoid(0x0308e808u, self + nodeOff);
            writeS32(prev + 0x08u, readS32(prev + 0x08u) - 1);
        }
        writeU8(self + flagOff, 0u);
    }
    u8* const cur = readPtr(self + ptrOff);
    if (cur != nullptr) {
        writeU32(self + ptrOff, 0u);
        callVoid(0x0308e808u, self + nodeOff);
        writeS32(cur + 0x08u, readS32(cur + 0x08u) - 1);
    }
    writePtr(self + ptrOff, targetList);
    callVoid(0x0308e7e8u, targetList, self + nodeOff);
    writeS32(targetList + countOff, readS32(targetList + countOff) + 1);
    writeU8(self + flagOff, 1u);
}

[[maybe_unused]] inline void fetchActorVecParam(u8* self, u32 argFnAddr, u32 loWordAddr,
                                                u32 hiWordAddr, u32 outOff) {
    botw::GuestLocal<std::array<u8, 0x18>> bufs;
    u8* const keyBuf = bufs.ptr()->data();
    u8* const vecBuf = bufs.ptr()->data() + 0x08u;
    writeU32(keyBuf + 0x00u, readGuestU32(loWordAddr));
    writeU32(keyBuf + 0x04u, readGuestU32(hiWordAddr));
    callVoid(argFnAddr, vecBuf, self, keyBuf);
    writeU32(self + outOff + 0x00u, readU32(vecBuf + 0x04u));
    writeU32(self + outOff + 0x04u, readU32(vecBuf + 0x08u));
    writeU32(self + outOff + 0x08u, readU32(vecBuf + 0x0cu));
}

} // namespace

namespace uking::ui {

void refreshShopCategoryItems_02fefb2c(u8* self) {
    if (readU32(self + 0x1b68u) == 0u) {
        return;
    }

    const u32 tabKey = callU32(0x03061154u, readU32(self + 0x1b8cu));
    callVoid(0x02fecdb8u, self, readU32(self + 0x1b84u));
    callVoid(0x02ebab2cu, readPtr(self + 0x1b68u), 0u);
    callVoid(0x02ebac4cu, readPtr(self + 0x1b68u), tabKey, 0u);
    callVoid(0x02feed6cu, self);

    botw::GuestLocal<botw::be<s32>> outIdx;
    *outIdx.ptr() = 0;
    if (callS32(0x02ebd21cu, readPtr(self + 0x1b68u), self + 0x1b8cu, outIdx.ptr()) == 0) {
        *outIdx.ptr() = 0;
        writeU32(self + 0x1b90u, 0u);
        writeU32(self + 0x1b8cu, 0u);
        callVoid(0x02fef21cu, self);
    } else {
        writeU32(self + 0x1b90u, readU32(self + 0x1b8cu));
        callVoid(0x02fef21cu, self);
    }

    u32 itemCount = 0u;
    if (readU32(self + 0x1bbcu) == 0u) {
        u8* basePtr = readGuestPtr(0x10543e00u);
        const u32 catIdx = readU8(self + 0x1dc8u);
        if (catIdx < readGuestU32(0x10543dfcu)) {
            basePtr += catIdx * 4u;
        }
        itemCount = static_cast<u32>(readS32(basePtr) + static_cast<s32>(*outIdx.ptr()));
        writeU32(self + 0x1b84u, itemCount);
        callVoid(0x03a403fcu, self);
        itemCount = readU32(self + 0x1b84u);
    } else {
        callVoid(0x02fef670u, self, static_cast<s32>(*outIdx.ptr()));
        if (readU8(self + 0x1ba9u) == 0u && readPtr(self + 0x84u) != nullptr) {
            itemCount = readU32(readPtr(readPtr(self + 0x84u) + 0x08u) + 0x28u);
            writeU32(self + 0x1b84u, itemCount);
        } else {
            itemCount = readU32(self + 0x1b84u);
        }
    }

    if (itemCount != 0u) {
        u8* listPtr = self + 0x1dbcu;
        writeU32(self + 0x1b80u, 0u);
        const u32 catIdx = readU8(self + 0x1dc8u);
        if (catIdx < 3u) {
            listPtr += catIdx * 4u;
        }
        if (callS32(0x02f06b58u, readPtr(listPtr), readU32(self + 0x1b84u)) > -1) {
            writeU32(self + 0x1b80u,
                     callU32(0x02ebb180u, readPtr(self + 0x1b68u), readU32(self + 0x1b8cu)));
        }
        u8* const subScreen = getGlobalUiScreen(0x2fu, 0x1049175cu, 0x10491760u, 0x1024ac64u);
        if (subScreen != nullptr) {
            callVoid(0x02fe1938u, subScreen, readU32(self + 0x1b80u), 1u);
        }
    }

    callVoid(0x02fef744u, self, readU32(self + 0x1b8cu));
    callVoid(0x02fef940u, self);
    callVoid(0x0308a0c8u, tabKey, 0u);
    vcallAt<void>(self, 0x0cu, 0x214u, guestPtr(0x1024ae6cu));
}

u32 isActorLinkValidTarget_02b870c4(u8* ctx, u8* linkNode) {
    if (!checkActorLinkRtti(linkNode, 0x101b0f2cu)) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> actorHandle;
    u8* const handle = actorHandle.ptr()->data();
    u8* lock = nullptr;
    resolveActorLinkHandle(handle, linkNode + 0x04u, 0x101b0f1cu, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    u32 valid = 0u;
    if (callS32(0x02b76104u, readPtr(ctx + 0x14u), linkNode + 0x04u, 0xffffffffu) != 0) {
        botw::GuestLocal<std::array<u8, 0x10>> keyPair;
        u8* const keyA = keyPair.ptr()->data();
        u8* const keyB = keyPair.ptr()->data() + 0x08u;
        writeU32(keyA + 0x00u, 0x101b0f44u);
        writeU32(keyA + 0x04u, kSafeStringVtblAddr);
        if (callS32(0x02b72174u, linkNode + 0x04u, keyA) != 0) {
            valid = 1u;
        } else {
            writeU32(keyB + 0x00u, 0x101b0f3cu);
            writeU32(keyB + 0x04u, kSafeStringVtblAddr);
            if (callS32(0x02b722a4u, linkNode + 0x04u, keyB) != 0 ||
                callS32(0x033976b4u, linkNode + 0x04u) != 0 ||
                callS32(0x030e44e4u, handle, 0x1au) != 0) {
                valid = 1u;
            }
        }
    }

    callVoid(0x031f9d70u, handle, 2u);
    return valid;
}

u32 queryActorLinkWorldPos_02c5ff5c(u8* ctx, u8* outVec3) {
    u8* const linkPtr = callPtr(0x031f6990u, readPtr(ctx + 0x00u));
    u8* const found = callPtr(0x0339a6f8u, linkPtr, ctx + 0x48u, ctx + 0x40u, 0u);
    if (found != nullptr) {
        writeU32(outVec3 + 0x00u, readU32(found + 0x38u));
        writeU32(outVec3 + 0x04u, readU32(found + 0x3cu));
        writeU32(outVec3 + 0x08u, readU32(found + 0x40u));
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 0x98>> bufs;
    u8* const actorHandle = bufs.ptr()->data();
    u8* const safeStr = bufs.ptr()->data() + 0x0cu;
    initBufferedSafeString128(safeStr, 0x101c82e0u);
    if (readU8(readPtr(ctx + 0x40u)) != readGuestU8(kNullCharAddr)) {
        vcallAt<void>(ctx + 0x40u, 0x04u, 0x1cu);
        callVoid(0x030b0f34u, safeStr, guestPtr(0x101c8370u), readPtr(ctx + 0x40u));
    }

    u8* lock = nullptr;
    resolveActorLinkHandle(actorHandle, linkPtr, 0x101c8318u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    u8* const actor = callPtr(0x030e3a9cu, actorHandle);
    writeU32(outVec3 + 0x00u, readU32(actor + 0x0cu));
    writeU32(outVec3 + 0x04u, readU32(actor + 0x1cu));
    writeU32(outVec3 + 0x08u, readU32(actor + 0x2cu));
    callVoid(0x031f9d70u, actorHandle, 2u);
    return 1u;
}

void updateDyeShopConfirmState_02f1715c(u8* self) {
    const s32 state = readS32(self + 0xecu);
    if (state == 0) {
        u8* const screenA = getGlobalUiScreen(0x3au, 0x104916ecu, 0x10491e9cu, 0x10224958u);
        if (screenA != nullptr && callS32(0x03a3e4dcu, screenA) == 0) {
            return;
        }
    } else if (state == 1) {
        if (callS32(0x03039fecu) != 0 && callS32(0x03039edcu) != -1) {
            if (readU8(self + 0x264u) == 0u) {
                u8* const player = callPtr(0x02d497c4u, readGuestPtr(0x10463f38u));
                if (player != nullptr) {
                    botw::GuestLocal<std::array<u8, 0x10>> strBufs;
                    u8* const strA = strBufs.ptr()->data();
                    u8* const strB = strBufs.ptr()->data() + 0x08u;
                    writeU32(strA + 0x00u, 0x10224c8cu);
                    writeU32(strA + 0x04u, kSafeStringVtblAddr);
                    writeU32(strB + 0x00u, 0x10224c8cu);
                    writeU32(strB + 0x04u, kSafeStringVtblAddr);
                    const u32 result =
                        callU32(0x02ddf834u, 0u, strA, strB, player + 0x1f8u, 0u, 1u);
                    writeU8(self + 0x264u, static_cast<u8>(result));
                }
            }
            callVoid(0x02c2b850u, callPtr(0x03039f9cu), 1u);
        }

        u8* const screenB = getGlobalUiScreen(0x39u, 0x10490e98u, 0x10491ec0u, 0x10224958u);
        if (screenB != nullptr && callS32(0x03a3e4dcu, screenB) == 0) {
            if ((readU8(screenB + 0x181u) & 0x04u) != 0u) {
                callVoid(0x02f16fb8u, self);
            }
            return;
        }
    }

    callVoid(0x03625e5cu, self + 0x40u, guestPtr(0x1052ed2cu));
}

void updateTitleSelectState_02ff3e0c(u8* self) {
    if (readU32(self + 0x1ed0u) == 0u) {
        return;
    }

    if (callS32(0x02f116bcu) == 0) {
        if (callS32(0x02fedad0u, self, 0u) != 0) {
            callVoid(0x02fedbe4u);
            writeU32(self + 0x1dd8u, 0u);
            callVoid(0x03625e5cu, self + 0xd0u, guestPtr(0x10544170u));
            return;
        }
        if (callS32(0x02fedc24u, self, 1u) == 0) {
            if (readU8(self + 0x1ed8u) != 0u) {
                writeU8(self + 0x1ed8u, 0u);
            }
        } else {
            callVoid(0x02e7377cu, self + 0x1ddcu);
            writeU8(self + 0x1ed8u, 1u);
            callVoid(0x02fedc6cu, self);
            writeU8(self + 0x1edcu, 0u);
        }
    }

    const u32 targetVal = readU32(readPtr(self + 0x1ed0u) + 0xc8u);
    if (targetVal != readU32(self + 0x1ed4u)) {
        writeU32(self + 0x1ed4u, targetVal);
        u8* const subA = getGlobalUiScreen(0x2fu, 0x1049175cu, 0x10491760u, 0x1024ac64u);
        if (subA != nullptr) {
            callVoid(0x02fe40f8u, subA, readU32(self + 0x1ed4u), 1u);
        }
    }

    if (readU8(self + 0x1f24u) != 0u && callS32(0x03060e78u, self + 0x1f28u) != 0) {
        writeU8(self + 0x1f24u, 0u);
        callVoid(0x03080a14u, 0x33u, 0u);
        u8* const subB = getGlobalUiScreen(0x33u, 0x1049201cu, 0x10492018u, 0x1024ac64u);
        if (subB != nullptr) {
            callVoid(0x02fd3034u, subB, 0u);
        }
    }
}

void updatePauseScrollBar_02fc86b4(u8* self) {
    u8* const anim = readPtr(self + 0x1bd0u);
    if (anim == nullptr) {
        return;
    }

    const u32 stepCount = callU32(0x03c457dcu, anim);
    const f64 stepD = std::bit_cast<f64>(0x4330000000000000ull | static_cast<u64>(stepCount)) -
                      readGuestF64(0x10243c88u);
    if (readF32(anim + 0x0cu) == static_cast<f32>(stepD)) {
        if (callS32(0x02fc84e8u, readU32(self + 0x1bd4u)) != 0) {
            const u32 nextState = callU32(0x02fc8534u, self, readU32(self + 0x1bd4u));
            callVoid(0x02f27ba0u, self + 0x1b7cu, nextState);
            writeU8(self + 0x1c00u, 0u);
            return;
        }
        if (readU8(self + 0x1c00u) == 0u) {
            u8* const pad = callPtr(0x03089ab0u, 0u);
            if (pad != nullptr && (readU32(pad + 0x8e4u) >> 21 & 1u) == 0u &&
                readS32(pad + 0x8dcu) >= 0 && (readU32(pad + 0x8e0u) >> 25 & 1u) == 0u) {
                writeU8(self + 0x1c00u, 1u);
                callVoid(0x03060c60u, self + 0x1be8u);
            }
            return;
        }
        if (callS32(0x03060e78u, self + 0x1be8u) != 0) {
            u8* const pad = callPtr(0x03089ab0u, 0u);
            if (pad == nullptr ||
                ((readU32(pad + 0x8e4u) >> 21 & 1u) == 0u && readS32(pad + 0x8dcu) >= 0 &&
                 (readU32(pad + 0x8e0u) >> 25 & 1u) == 0u)) {
                vcallAt<void>(readPtr(self + 0x1bd0u), 0x14u, 0xb4u, 0u, readGuestF32(0x10243ca0u));
                return;
            }
            writeU8(self + 0x1c00u, 0u);
        }
        return;
    }

    const u32 targetScroll = callU32(0x02fc7d1cu);
    callVoid(0x02fc85a4u, self, targetScroll);
    if (callS32(0x02fc84e8u, readU32(self + 0x1bd4u)) != 0) {
        vcallAt<void>(readPtr(self + 0x1bd0u), 0x14u, 0xb4u, 0u, readGuestF32(0x10243c80u));
        writeU8(self + 0x1c00u, 0u);
    }
}

void resolveSlotActorName_02bc2b78(u8* self, u32 slotIdx) {
    u8* stateSlot = self + 0xb8u;
    const s32 curState = readS32(slotIdx < 3u ? stateSlot + slotIdx * 4u : stateSlot);
    if (curState == 2 && vcallAt<s32>(self, 0x0cu, 0x204u, slotIdx) == 0) {
        return;
    }

    u8* reqSlot = self + 0xacu;
    if (slotIdx < 3u) {
        reqSlot += slotIdx * 4u;
    }
    if (readU32(reqSlot) != 2u) {
        return;
    }

    u8* linkArr = self + 0xc4u;
    if (callS32(0x0378da88u, slotIdx < 3u ? linkArr + slotIdx * 0x0cu : linkArr) == 0) {
        return;
    }

    if (slotIdx < 3u) {
        linkArr += slotIdx * 0x0cu;
    }
    botw::GuestLocal<std::array<u8, 0x0c>> actorHandle;
    u8* const handle = actorHandle.ptr()->data();
    u8* lock = nullptr;
    resolveActorLinkHandle(handle, linkArr, 0x101b8124u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    u8* const actor = callPtr(0x030e3a9cu, handle);
    if (callS32(0x037d1664u, actor) == 0) {
        u8* dst = self + 0xe8u;
        if (slotIdx < 3u) {
            dst += slotIdx * 0x30u;
        }
        callVoid(0x03c6fe5cu, actor, dst);
        if (slotIdx < 3u) {
            stateSlot += slotIdx * 4u;
        }
        writeS32(stateSlot, 2);
    }
    callVoid(0x031f9d70u, handle, 2u);
}

u32 isActorLinkArmedBow_02b8a034(u8* ctx, u8* linkNode) {
    if (!checkActorLinkRtti(linkNode, 0x101b13d4u) || callS32(0x033969b8u, linkNode + 0x04u) == 0) {
        return 0u;
    }
    u8* const mgr = readPtr(ctx + 0x14u);
    if (mgr != nullptr && callS32(0x02498f18u, mgr, linkNode + 0x04u, 0x20u, 0u) != 0) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> actorHandle;
    u8* const handle = actorHandle.ptr()->data();
    u8* lock = nullptr;
    resolveActorLinkHandle(handle, linkNode + 0x04u, 0x101b13c4u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    u32 res = 0u;
    if (callS32(0x030e44e4u, handle, 0x19u) != 0 && callS32(0x030e46b0u, handle) == 0) {
        res = 1u;
    }
    callVoid(0x031f9d70u, handle, 2u);
    return res;
}

void refreshTargetActorLink_02ba2024(u8* self) {
    const s32 state = readS32(self + 0x64u);
    if (state == 2 && callS32(0x02ba1f30u, self + 0xf6u, 1u) != 0) {
        if (callS32(0x0378da88u, self + 0x28u) != 0) {
            return;
        }
        writeS32(self + 0x64u, 0);
    } else if (state != 0) {
        return;
    }

    const u32 mode = vcallAt<u32>(self, 0x0cu, 0x1a4u);
    if (mode < 2u) {
        if (mode == 0u) {
            u8* const linkPtr = callPtr(0x031f6990u, readPtr(self + 0x00u));
            callVoid(0x0378dc60u, self + 0x28u, linkPtr);
            if (callS32(0x0378da88u, self + 0x28u) != 0) {
                writeS32(self + 0x64u, 2);
            }
            return;
        }
        botw::GuestLocal<std::array<u8, 0x0c>> actorHandle;
        u8* const handle = actorHandle.ptr()->data();
        writeU8(handle + 0x00u, 0u);
        writeU32(handle + 0x04u, 0u);
        writeU8(handle + 0x08u, 0u);
        callVoid(0x02e5688cu, handle);
        callVoid(0x030e005cu, handle, self + 0x28u);
        if (callS32(0x0378da88u, self + 0x28u) != 0) {
            writeS32(self + 0x64u, 2);
        }
        callVoid(0x031f9d70u, handle, 2u);
        return;
    }

    if (mode == 0xffffffffu) {
        writeS32(self + 0x64u, 1);
    } else if (mode == 3u) {
        callVoid(0x02ba1f48u, self);
    } else if (mode == 2u) {
        callVoid(0x0378dc60u, self + 0x28u, readGuestPtr(0x1046407cu) + 0x74u);
        if (callS32(0x0378da88u, self + 0x28u) != 0) {
            writeS32(self + 0x64u, 2);
        }
    }
}

u32 isActorLinkActiveEnemy_02b8cc18(u8* ctx, u8* linkNode) {
    (void)ctx;
    if (!checkActorLinkRtti(linkNode, 0x101b19e0u) || callS32(0x033976b4u, linkNode + 0x04u) == 0) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> actorHandle;
    u8* const handle = actorHandle.ptr()->data();
    u8* lock = nullptr;
    resolveActorLinkHandle(handle, linkNode + 0x04u, 0x101b19d0u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    u32 res = 0u;
    if (callS32(0x024b3170u, handle) == 0 && callS32(0x030e0790u, handle, 0x2b533845u) == 0 &&
        callS32(0x024b4250u, handle) == 0) {
        res = 1u;
    }
    callVoid(0x031f9d70u, handle, 2u);
    return res;
}

void updatePopupTipState_02fd4bc0(u8* self) {
    if (readS32(self + 0x1bb0u) == -1) {
        return;
    }

    if (callS32(0x03089a30u) != 0) {
        vcallAt<void>(self, 0x0cu, 0x34u, 0xfffffffcu);
        writeS32(self + 0x1bb0u, -1);
        return;
    }

    if (readS32(self + 0x1bb0u) == -1) {
        return;
    }

    if (callS32(0x03a3e880u, self) != 0) {
        if (callS32(0x03060e78u, self + 0x1bb8u) != 0) {
            vcallAt<void>(self, 0x0cu, 0x34u, 0xffffffffu);
        }
        if (readU8(self + 0x1bd0u) == 0u) {
            const f32 elapsed = callF32(0x03060d40u, self + 0x1bb8u);
            if (!(elapsed < readGuestF32(0x10542e28u))) {
                const u32 tipIdx = readU32(self + 0x1bb0u);
                const u32 tableLen = readGuestU32(0x10542e20u);
                u8* const tableBase = readGuestPtr(0x10542e24u);
                u8* entry = tableBase;
                if (tipIdx < tableLen) {
                    entry += tipIdx * 0x10u;
                }
                callVoid(0x02e1cb18u, 1u, entry + 0x08u, 0u);

                if (tipIdx > 0x11u) {
                    if (tipIdx == 0x12u) {
                        callVoid(0x02e1cb18u, 1u,
                                 (5u < tableLen ? tableBase + 0x50u : tableBase) + 0x08u, 0u);
                    } else if (tipIdx < 0x14u) {
                        callVoid(0x02e1cb18u, 1u,
                                 (6u < tableLen ? tableBase + 0x60u : tableBase) + 0x08u, 0u);
                    } else if (tipIdx == 0x14u) {
                        callVoid(0x02e1cb18u, 1u,
                                 (10u < tableLen ? tableBase + 0xa0u : tableBase) + 0x08u, 0u);
                    }
                }
                writeU8(self + 0x1bd0u, 1u);
            }
        }
    }

    if (callS32(0x02fd4820u, readU32(self + 0x1bb0u)) != 0) {
        callVoid(0x03076d7cu);
    }
}

u32 getBoundActorProfileId_02b7e1d4(u8* self) {
    callVoid(0x030b0cb8u, self + 0x48u, self + 0x14u);
    u8* const actor = readPtr(self + 0x40u);
    if (readGuestU32(0x104867bcu) == 0u) {
        writeGuestU32(0x104867bcu, 1u);
        writeGuestU32(0x104867b8u, 0x101b09f4u);
    }
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x104867b8u)) == 0) {
        return 0u;
    }

    u8* const linkPtr = callPtr(0x031271f0u, actor + 0xbf0u, self + 0x48u);
    if (callS32(0x0378da88u, linkPtr) == 0) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> actorHandle;
    u8* const handle = actorHandle.ptr()->data();
    u8* lock = nullptr;
    resolveActorLinkHandle(handle, linkPtr, 0x101b09c4u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    const u32 result = callU32(0x030e0f04u, handle);
    callVoid(0x031f9d70u, handle, 2u);
    return result;
}

void updateAmiiboMenuPrompt_02fc09c4(u8* self) {
    u8* const prompt = readPtr(self + 0x1bf0u);
    if (prompt == nullptr) {
        return;
    }

    if (callS32(0x0307c0b4u) != 0 && callS32(0x03089fb4u) != 0 && callS32(0x03089b3cu) == 0) {
        const s32 state = readS32(prompt + 0x8cu);
        if (state == 0 || state == 2 || state == 4 || state == 6) {
            vcallAt<void>(prompt, 0x10u, 0x2cu, 1u);
        }

        const u32 valA = callU32(0x0307bfa0u);
        const bool sameA = valA == readU32(self + 0x1bf4u);
        if (!sameA) {
            writeU32(self + 0x1bf4u, valA);
        }
        const u32 valB = callU32(0x0307bfdcu);
        if (valB == readU32(self + 0x1bf8u)) {
            if (sameA) {
                return;
            }
        } else {
            writeU32(self + 0x1bf8u, valB);
        }

        botw::GuestLocal<std::array<u8, 0x98>> bufs;
        u8* const keySafeStr = bufs.ptr()->data();
        u8* const bufSafeStr = bufs.ptr()->data() + 0x08u;
        initBufferedSafeString128(bufSafeStr, 0x10242b78u);
        callVoid(0x0307c0f4u, bufSafeStr);
        writeU32(keySafeStr + 0x00u, 0x10243124u);
        writeU32(keySafeStr + 0x04u, kSafeStringVtblAddr);
        callVoid(0x03082e18u, readPtr(prompt + 0x0cu), keySafeStr, bufSafeStr);
        return;
    }

    const s32 state = readS32(prompt + 0x8cu);
    if (state == 7 || state == 1 || state == 3 || state == 5) {
        vcallAt<void>(prompt, 0x10u, 0x34u, 0u);
        writeS32(self + 0x1bf8u, -1);
        writeS32(self + 0x1bf4u, -1);
    }
}

u32 checkActorLinkHasTag_02b8c3c8(u8* ctx, u8* linkNode) {
    (void)ctx;
    if (!checkActorLinkRtti(linkNode, 0x101b192cu) || callS32(0x0378da88u, linkNode + 0x04u) == 0) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> actorHandle;
    u8* const handle = actorHandle.ptr()->data();
    u8* lock = nullptr;
    resolveActorLinkHandle(handle, linkNode + 0x04u, 0x101b191cu, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    const u32 result = callU32(0x030e0790u, handle, 0x2b533845u);
    callVoid(0x031f9d70u, handle, 2u);
    return result;
}

u32 readBymlPairStrings_02c45764(u8* outA, u8* outB, u8* archiveRef, u8* keyStr) {
    u8* const resObj = callPtr(0x033217f4u, archiveRef);
    if (resObj != nullptr && callS32(0x037e6128u, resObj) != 0) {
        u8* const bymlRes = callPtr(0x037e61a8u, resObj);
        if (readGuestU32(0x10485eecu) == 0u) {
            writeGuestU32(0x10485eecu, 1u);
            writeGuestU32(0x104868ecu, 0x101c4e78u);
        }
        if (bymlRes != nullptr && vcallAt<s32>(bymlRes, 0x00u, 0x0cu, guestPtr(0x104868ecu)) != 0 &&
            bymlRes != nullptr) {
            botw::GuestLocal<std::array<u8, 0x18>> iterBufs;
            u8* const iterA = iterBufs.ptr()->data();
            u8* const iterB = iterBufs.ptr()->data() + 0x08u;
            u8* const rootIter = iterBufs.ptr()->data() + 0x10u;

            callVoid(0x0396bdd8u, rootIter, readPtr(bymlRes + 0x04u));
            callVoid(0x0396bd98u, iterA);
            callVoid(0x0396bd98u, iterB);
            vcallAt<void>(keyStr, 0x04u, 0x1cu);
            callVoid(0x0396c2bcu, rootIter, iterA, readPtr(keyStr + 0x00u));
            if (callS32(0x0396ce3cu, iterA) == 1) {
                if (callS32(0x0396c904u, iterA, iterB, 0u) != 0 &&
                    callS32(0x0396d888u, outA, iterB, guestPtr(0x101c525cu)) != 0 &&
                    callS32(0x0396d888u, outB, iterB, guestPtr(0x101c5254u)) != 0) {
                    return 1u;
                }
            } else {
                callVoid(0x0396ce3cu, iterA);
            }
        }
    }
    return 0u;
}

u32 bindActorModelBoneSlot_02b3c418(u8* self, u8* mgr, u8* modelRes, u8* keyStr) {
    callVoid(0x02b3c3d0u, self, keyStr);
    if ((readS16(self + 0x10u) == -1 || readS16(self + 0x12u) == -1) &&
        (callVoid(0x0398863cu, self + 0x14u, modelRes, self + 0x30u),
         readS16(self + 0x10u) == -1 || readS16(self + 0x12u) == -1)) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x18>> locals;
    u8* const lookupArg = locals.ptr()->data();
    u8* const outTmp = locals.ptr()->data() + 0x0cu;
    writeU8(lookupArg + 0x08u, 0u);
    writeU32(lookupArg + 0x00u, 0u);
    writeU32(lookupArg + 0x04u, 0u);
    vcallAt<void>(keyStr, 0x04u, 0x1cu);
    writeU32(lookupArg + 0x04u, readU32(keyStr + 0x00u));
    writePtr(lookupArg + 0x00u, modelRes);

    u8* const animObj = callPtr(0x034640e4u, mgr, lookupArg);
    writePtr(self + 0x3cu, animObj);
    if (animObj == nullptr) {
        return 0u;
    }

    callVoid(0x034641acu, animObj);
    const s16 boneGroupIdx = readS16(self + 0x10u);
    u8* holderPtr = nullptr;
    if (static_cast<u32>(static_cast<s32>(boneGroupIdx)) < readU32(modelRes + 0x1cu)) {
        holderPtr = readPtr(readPtr(modelRes + 0x24u) +
                            static_cast<u32>(static_cast<s32>(boneGroupIdx)) * 4u);
    }
    vcallAt<void>(readPtr(holderPtr), 0x74u, 0x64u, self + 0x40u, outTmp,
                  static_cast<s32>(readS16(self + 0x12u)));

    u8* const bound = readPtr(self + 0x3cu);
    const s32 lastIdx = readS32(bound + 0x04u) - 1;
    if (lastIdx < 0) {
        callVoid(0x03c6fe5cu, guestPtr(0x10549864u), self + 0x70u);
    } else {
        u8* entries = readPtr(bound + 0x08u);
        if (static_cast<u32>(lastIdx) < readU32(bound + 0x04u)) {
            entries += static_cast<u32>(lastIdx) * 0x8cu;
        }
        callVoid(0x03c6fe5cu, entries + 0x5cu, self + 0x70u);
    }
    return 1u;
}

u32 setupUiSceneTransition_02e6644c(u8* self, u8* flagPtr) {
    u32 lockState = 1u;
    if (readU32(flagPtr) != 0u) {
        lockState = callU32(0x030aa420u, readGuestPtr(0x1046c8b0u));
    }

    u8* target = nullptr;
    if (readU32(self + 0x30u) != 0u) {
        target = readPtr(readPtr(self + 0x38u));
    }

    u8* const delegate = guestPtr(guestAddrOf(target) + 0x24u);
    if (delegate != nullptr) {
        u8* const obj = delegate != nullptr ? delegate : callPtr(0x0308e578u, 0x10u);
        if (obj != nullptr) {
            writePtr(obj + 0x04u, self);
            writeU32(obj + 0x00u, 0x10216730u);
            writeU32(obj + 0x08u, 0xffffu);
            writeU32(obj + 0x0cu, 0x02e6779cu);
        }
        writeU32(delegate, 0x102167c8u);
    }

    botw::GuestLocal<std::array<u8, 0x10>> strBufs;
    u8* const strA = strBufs.ptr()->data();
    u8* const strB = strBufs.ptr()->data() + 0x08u;
    writeU32(strA + 0x00u, 0x102169bcu);
    writeU32(strA + 0x04u, kSafeStringVtblAddr);
    callVoid(0x030b0cb8u, target + 0x10u, strA);
    writeU32(target + 0x18u, 2u);

    writeU32(strA + 0x00u, 0x102169d4u);
    writeU32(strA + 0x04u, kSafeStringVtblAddr);
    u8* const mgr = callPtr(0x03bb14d8u);
    if (mgr != nullptr) {
        writeU32(strB + 0x00u, 0x102169b4u);
        writeU32(strB + 0x04u, kSafeStringVtblAddr);
        u8* const node = callPtr(0x03bbffb8u, mgr, strB);
        if (node != nullptr) {
            callVoid(0x03bab93cu, node + 0x9cu, readGuestF32(0x102169b0u));
        }
    }

    if (readU32(self + 0x1cu) != 0u) {
        u8* const sub = vcallAt<u8*>(readPtr(self + 0x18u), 0x00u, 0x14u);
        writePtr(self + 0x20u, sub);
        vcallAt<void>(sub, 0x00u, 0x1cu);
        writeU32(self + 0x1cu, 0u);
    }

    if (lockState != 1u) {
        callVoid(0x030aa420u, readGuestPtr(0x1046c8b0u), lockState);
    }
    return 1u;
}

u32 checkActorLinkDead_02b86d0c(u8* ctx, u8* linkNode) {
    (void)ctx;
    if (!checkActorLinkRtti(linkNode, 0x101b0ed0u)) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> actorHandle;
    u8* const handle = actorHandle.ptr()->data();
    u8* lock = nullptr;
    resolveActorLinkHandle(handle, linkNode + 0x04u, 0x101b0ec0u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    const u32 result = callU32(0x030e46b0u, handle);
    callVoid(0x031f9d70u, handle, 2u);
    return result;
}

u32 checkActorLinkActive_02b8a590(u8* ctx, u8* linkNode) {
    (void)ctx;
    if (!checkActorLinkRtti(linkNode, 0x101b147cu)) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> actorHandle;
    u8* const handle = actorHandle.ptr()->data();
    u8* lock = nullptr;
    resolveActorLinkHandle(handle, linkNode + 0x04u, 0x101b146cu, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    const u32 result = callU32(0x030e57acu, handle);
    callVoid(0x031f9d70u, handle, 2u);
    return result;
}

void cleanupUiSceneActorLink_02e2c854(u8* self) {
    u8* const ctrl = readPtr(self + 0x50u);
    if (ctrl != nullptr) {
        vcallAt<void>(ctrl, 0x00u, 0x0cu, 3u);
        writeU32(self + 0x50u, 0u);
    }

    if (readU32(self + 0x28u) != 0u) {
        callVoid(0x0378a374u, readPtr(self + 0x28u), 0u);
        writeU32(self + 0x28u, 0u);
    }

    if (callS32(0x0378da88u, self + 0x2cu) != 0) {
        botw::GuestLocal<std::array<u8, 0x0c>> actorHandle;
        u8* const handle = actorHandle.ptr()->data();
        u8* lock = nullptr;
        resolveActorLinkHandle(handle, self + 0x2cu, 0x1021310cu, &lock);
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
        }
        callVoid(0x030e0984u, handle, 0u);
        callVoid(0x0378da14u, self + 0x2cu);
        callVoid(0x031f9d70u, handle, 2u);
    }

    writeU8(self + 0x148u, 0u);
}

bool isHeldActorTypeEleven_02d33884(u8* self) {
    u8* const held = vcallAt<u8*>(self, 0xe8u, 0x414u);
    if (held != nullptr && (readU16(held + 0x18u) & 1u) != 0u) {
        botw::GuestLocal<std::array<u8, 0x0c>> actorHandle;
        u8* const handle = actorHandle.ptr()->data();
        writeU8(handle + 0x00u, 0u);
        writeU32(handle + 0x04u, 0u);
        writeU8(handle + 0x08u, 0u);

        if (readS32(held + 0x0cu) == -1) {
            callVoid(0x031f9dc0u, handle, nullptr);
            callVoid(0x031f9d70u, handle, 2u);
        } else {
            u8* lock = nullptr;
            u8* const res = resolveActorLinkHandle(handle, held + 0x08u, 0x101e28d4u, &lock);
            if (lock != nullptr) {
                callVoid(0x030bb69cu, lock);
            }
            if (res != nullptr) {
                const s32 kind = callS32(0x030e7e5cu, handle);
                callVoid(0x031f9d70u, handle, 2u);
                return kind == 0xbu;
            }
            callVoid(0x031f9d70u, handle, 2u);
        }
    }
    return false;
}

void toggleEquippedPageMode_02f041b4(u8* self) {
    const u8 nextVal = readU8(self + 0x870bu) ^ 8u;
    writeU8(self + 0x870bu, nextVal);

    botw::GuestLocal<botw::be<u32>> pageArg;
    if ((nextVal >> 3 & 1u) == 0u) {
        *pageArg.ptr() = 0u;
        callVoid(0x02ea7cf8u, readGuestPtr(0x104698f8u), pageArg.ptr());
        u8* const screen = getGlobalUiScreen(0x2cu, 0x104917d8u, 0x104917dcu, 0x1022145cu);
        if (screen != nullptr) {
            callVoid(0x02f4d618u, screen, 0u);
            callVoid(0x03a3fd18u, screen);
        }
        writeU32(self + 0x86b0u, 0x10u);
    } else {
        *pageArg.ptr() = 0x13u;
        callVoid(0x02ea7cf8u, readGuestPtr(0x104698f8u), pageArg.ptr());
        u8* const screen = getGlobalUiScreen(0x2cu, 0x104917d8u, 0x104917dcu, 0x1022145cu);
        if (screen != nullptr) {
            callVoid(0x02f4d618u, screen, 0u);
            callVoid(0x03a3fd18u, screen);
        }
        writeU32(self + 0x86b0u, 0x11u);
    }
}

u32 getHeldActorProfileKind_02d752f8(u8* self) {
    botw::GuestLocal<std::array<u8, 0x0c>> actorHandle;
    u8* const handle = actorHandle.ptr()->data();
    writeU8(handle + 0x00u, 0u);
    writeU32(handle + 0x04u, 0u);
    writeU8(handle + 0x08u, 0u);

    u8* const held = vcallAt<u8*>(self, 0xe8u, 0x414u);
    if (readS32(held + 0x0cu) == -1) {
        callVoid(0x031f9dc0u, handle, nullptr);
        callVoid(0x031f9d70u, handle, 2u);
        return 0u;
    }

    u8* lock = nullptr;
    u8* const res = resolveActorLinkHandle(handle, held + 0x08u, 0x101e4e08u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    if (res != nullptr) {
        const u32 kind = callU32(0x030e7e5cu, handle);
        callVoid(0x031f9d70u, handle, 2u);
        return kind;
    }
    callVoid(0x031f9d70u, handle, 2u);
    return 0u;
}

void applyActorEquipmentTag_03089c7c(u8* nameStr) {
    u8* const actor = callPtr(0x03089ab0u, 0u);
    if (actor != nullptr) {
        u8* const target = vcallAt<u8*>(actor, 0xe8u, 0x30cu);
        u8* const infoMgr = readGuestPtr(0x1046ca84u);
        if (target != nullptr) {
            if (readU8(readPtr(nameStr)) == readGuestU8(kNullCharAddr)) {
                callVoid(0x03198c50u, target, 0u, 0u);
                return;
            }
            botw::GuestLocal<std::array<u8, 0x0c>> tagBuf;
            callVoid(0x0396bd98u, tagBuf.ptr()->data());
            if (infoMgr != nullptr) {
                vcallAt<void>(nameStr, 0x04u, 0x1cu);
                if (callS32(0x0310e564u, infoMgr, tagBuf.ptr()->data(), readPtr(nameStr), 1u) !=
                    0) {
                    if (callS32(0x0310e678u, infoMgr, tagBuf.ptr()->data(), 0x8f5d0d55u) != 0) {
                        callVoid(0x03198c50u, target, 3u, 1u);
                        return;
                    }
                    if (callS32(0x0310e678u, infoMgr, tagBuf.ptr()->data(), 0x2813d81bu) != 0) {
                        callVoid(0x03198c50u, target, 2u, 1u);
                        return;
                    }
                    callVoid(0x03198c50u, target, 0u, 0u);
                    return;
                }
            }
        }
    }
    callVoid(0x0307bef0u);
}

u32 tryTriggerPlayerFallEvent_02d15560(u8* self) {
    botw::GuestLocal<std::array<u8, 0x18>> locals;
    u8* const outDepth = locals.ptr()->data();
    u8* const queryA = locals.ptr()->data() + 0x04u;
    u8* const queryB = locals.ptr()->data() + 0x08u;
    u8* const keyStr = locals.ptr()->data() + 0x0cu;

    writeU32(keyStr + 0x00u, 0x101e06d0u);
    writeU32(keyStr + 0x04u, kSafeStringVtblAddr);
    if (callS32(0x037b82e8u, self, keyStr) == 0) {
        u8* const actor = readPtr(self + 0x00u);
        if (callS32(0x02de4280u, readPtr(actor + 0x1298u), 0xdu) == 0 ||
            vcallAt<s32>(actor, 0xe8u, 0x654u) != 0 || (readU32(actor + 0x840u) >> 13 & 1u) != 0u ||
            vcallAt<s32>(actor, 0xe8u, 0x594u) != 0) {
            if (callS32(0x02d8a680u, readPtr(self + 0x00u)) == 0) {
                u8* const player = readPtr(self + 0x00u);
                if (readGuestF32(0x101e02f0u) < readF32(player + 0x1ac4u)) {
                    callVoid(0x02d5a5d8u, player, outDepth);
                    const u32 mask = readGuestU32(0x1031c9f4u);
                    writeU32(queryA,
                             static_cast<u32>(readS32(player + 0x16a0u) - readS32(outDepth)) &
                                 mask);
                    writeU32(queryB, mask & 0x20000000u);
                    if (callS32(0x02d69d4cu, player, queryA, queryB) == 1) {
                        callVoid(0x02d4ad40u, readPtr(self + 0x00u), guestPtr(0x101e06c8u), 1u,
                                 readGuestF32(0x101e0118u));
                        callVoid(0x02d0a544u, self, guestPtr(0x101e06d0u), 0u);
                        return 1u;
                    }
                }
            }
        }
    }
    return 0u;
}

u8* allocHeapBlock_030a5e24(u32 size, u8* namePtr, u8* heap, u32 align, s32 direction, u32 flags) {
    if (heap == nullptr) {
        heap = callPtr(0x030aa1acu, readGuestPtr(0x1046c8b0u));
        if (heap == nullptr) {
            return nullptr;
        }
    }

    u32 alignedSize;
    if (size == 0u) {
        alignedSize = vcallAt<u32>(heap, 0x0cu, 0x84u, align);
    } else {
        alignedSize = size + 3u;
    }
    alignedSize &= 0xfffffffcu;
    if (alignedSize < 0xc9u) {
        return nullptr;
    }

    const s32 sAlign = static_cast<s32>(align);
    const s32 signMask = sAlign >> 31;
    const u32 absAlign = static_cast<u32>((sAlign ^ signMask) - signMask);
    if (((absAlign - 1u) & absAlign) != 0u) {
        return nullptr;
    }

    u8* const rawMem =
        vcallAt<u8*>(heap, 0x0cu, 0x34u, alignedSize, align * static_cast<u32>(direction));
    if (rawMem == nullptr) {
        return nullptr;
    }

    if (readS32(heap + 0x50u) == -1) {
        direction = -direction;
    }

    if (direction == 1) {
        if (rawMem != nullptr) {
            u8* const obj =
                callPtr(0x030a5b2cu, rawMem, namePtr, heap, rawMem, alignedSize, 1, flags);
            callVoid(0x030a5dccu, obj, heap);
            return obj;
        }
    } else {
        u8* const blockPtr = guestPtr(guestAddrOf(rawMem) + (alignedSize - 0xb8u));
        if (blockPtr != nullptr) {
            u8* const obj = callPtr(0x030a5b2cu, blockPtr, namePtr, heap, rawMem, alignedSize,
                                    direction, flags);
            callVoid(0x030a5dccu, obj, heap);
            return obj;
        }
    }

    callVoid(0x030a5dccu, nullptr, heap);
    return nullptr;
}

void dispatchActorMessageEx_030e925c(u8* self, u32 msgA, u32 msgB, u32 msgC, u32 msgD, u32 msgE,
                                     u32 msgF, u32 msgG) {
    u8* const actor = readPtr(self + 0x04u);
    if (actor == nullptr) {
        return;
    }

    if (readGuestU32(0x10487028u) == 0u) {
        writeGuestU32(0x10487024u, 0x1027d3b0u);
        writeGuestU32(0x10487028u, 1u);
    }

    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10487024u)) == 0 || actor == nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cdcu, 0x1027d3b0u);
            writeGuestU32(0x10485cd8u, 1u);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 && actor != nullptr) {
            callVoid(0x03799f54u, actor, msgA, msgB, msgC, msgD, msgE, msgF, msgG);
        }
        return;
    }

    if (callS32(0x0379716cu, actor, msgA) != 0) {
        u8* const sub = readPtr(actor + 0x140u);
        if (sub != nullptr && readPtr(sub + 0x28u) != nullptr) {
            callVoid(0x0313e484u, readPtr(sub + 0x28u), msgA, msgB, msgC, msgD, msgE, msgF, msgG);
        }
    }
}

void waitDyeShopScreenReady_02f16e54(u8* self) {
    const s32 state = readS32(self + 0xecu);
    u8* screen = nullptr;
    if (state == 0) {
        screen = getGlobalUiScreen(0x3au, 0x104916ecu, 0x10491e9cu, 0x10224958u);
    } else if (state == 1) {
        screen = getGlobalUiScreen(0x39u, 0x10490e98u, 0x10491ec0u, 0x10224958u);
    }
    if (screen != nullptr && callS32(0x03a3e880u, screen) == 0) {
        return;
    }
    callVoid(0x03625e5cu, self + 0x40u, guestPtr(0x1052edecu));
}

void destroyPauseScreenBase_02f7ecf0(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0xa8u, 0x10233d2cu);
    writeU32(self + 0xa4u, 0x10233d44u);
    writeU32(self + 0x10u, 0x10233d1cu);
    writeU32(self + 0x0cu, 0x102337ccu);

    if (readU32(self + 0x1b80u) != 0u) {
        u8* const alloc = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        vcallAt<void>(alloc, 0x0cu, 0x3cu, readPtr(self + 0x1b80u));
        writeU32(self + 0x1b7cu, 0u);
        writeU32(self + 0x1b80u, 0u);
    }

    u8* const screen = getGlobalUiScreen(0x2cu, 0x104917d8u, 0x104917dcu, 0x102333ecu);
    if (screen != nullptr) {
        callVoid(0x02f4df08u, screen, 0u, 0u);
    }

    callVoid(0x0305d994u, self + 0x1b98u, 2u);
    callVoid(0x03008534u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void destroyLoadSaveScreen_02f4ca3c(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x0cu, 0x1022dcacu);
    writeU32(self + 0xa8u, 0x1022e18cu);
    writeU32(self + 0x10u, 0x1022e17cu);
    writeU32(self + 0xa4u, 0x1022e1a4u);

    callVoid(0x0308ead0u, self + 0x1cdcu);

    u8* const screen = getGlobalUiScreen(0x56u, 0x10486700u, 0x10486f80u, 0x1022d984u);
    if (screen != nullptr) {
        vcallAt<void>(screen, 0x0cu, 0x284u, 1u);
    }

    callVoid(0x0420cd64u, self + 0x1d60u, 4u, 0x1cu, 0x02e72c1cu, 0u, 0u);
    callVoid(0x02e72fd4u, self + 0x1cf4u, 2u);
    callVoid(0x02e6cc74u, self + 0x1bb0u, 2u);
    callVoid(0x03008534u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u32 dispatchActorSlotMessage_030e5bd4(u8* self, u32 msgId, u32 msgArg, s32 slotIdx) {
    u8* const actor = readPtr(self + 0x04u);
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x1027d3b0u);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 && actor != nullptr) {
            u8* const listInfo = readPtr(actor + 0x448u);
            if (listInfo != nullptr) {
                const s32 total = readS32(listInfo + 0x48u) + readS32(listInfo + 0x60u);
                if (0 < total) {
                    u8* const worldMgr = readGuestPtr(0x1047be88u);
                    u8* targetSys = nullptr;
                    if (8u < readU32(worldMgr + 0x45cu)) {
                        targetSys = readPtr(readPtr(worldMgr + 0x464u) + 0x20u);
                    }
                    if (slotIdx < 0 || total < slotIdx) {
                        u8* const res = vcallAt<u8*>(actor, 0xe8u, 0x30cu);
                        callVoid(0x03635dd0u, targetSys, res, msgId, msgArg);
                    } else {
                        u8* const res = callPtr(0x03799da8u, actor, slotIdx);
                        callVoid(0x03635dd0u, targetSys, res, msgId, msgArg);
                    }
                }
            }
        }
    }
    return 0u;
}

} // namespace uking::ui

BOTW_EXPORT(0x02fefb2c, &uking::ui::refreshShopCategoryItems_02fefb2c);
BOTW_EXPORT(0x02b870c4, &uking::ui::isActorLinkValidTarget_02b870c4);
BOTW_EXPORT(0x02c5ff5c, &uking::ui::queryActorLinkWorldPos_02c5ff5c);
BOTW_EXPORT(0x02f1715c, &uking::ui::updateDyeShopConfirmState_02f1715c);
BOTW_EXPORT(0x02ff3e0c, &uking::ui::updateTitleSelectState_02ff3e0c);
BOTW_EXPORT(0x02fc86b4, &uking::ui::updatePauseScrollBar_02fc86b4);
BOTW_EXPORT(0x02bc2b78, &uking::ui::resolveSlotActorName_02bc2b78);
BOTW_EXPORT(0x02b8a034, &uking::ui::isActorLinkArmedBow_02b8a034);
BOTW_EXPORT(0x02ba2024, &uking::ui::refreshTargetActorLink_02ba2024);
BOTW_EXPORT(0x02b8cc18, &uking::ui::isActorLinkActiveEnemy_02b8cc18);
BOTW_EXPORT(0x02fd4bc0, &uking::ui::updatePopupTipState_02fd4bc0);
BOTW_EXPORT(0x02b7e1d4, &uking::ui::getBoundActorProfileId_02b7e1d4);
BOTW_EXPORT(0x02fc09c4, &uking::ui::updateAmiiboMenuPrompt_02fc09c4);
BOTW_EXPORT(0x02b8c3c8, &uking::ui::checkActorLinkHasTag_02b8c3c8);
BOTW_EXPORT(0x02c45764, &uking::ui::readBymlPairStrings_02c45764);
BOTW_EXPORT(0x02b3c418, &uking::ui::bindActorModelBoneSlot_02b3c418);
BOTW_EXPORT(0x02e6644c, &uking::ui::setupUiSceneTransition_02e6644c);
BOTW_EXPORT(0x02b86d0c, &uking::ui::checkActorLinkDead_02b86d0c);
BOTW_EXPORT(0x02b8a590, &uking::ui::checkActorLinkActive_02b8a590);
BOTW_EXPORT(0x02e2c854, &uking::ui::cleanupUiSceneActorLink_02e2c854);
BOTW_EXPORT(0x02d33884, &uking::ui::isHeldActorTypeEleven_02d33884);
BOTW_EXPORT(0x02f041b4, &uking::ui::toggleEquippedPageMode_02f041b4);
BOTW_EXPORT(0x02d752f8, &uking::ui::getHeldActorProfileKind_02d752f8);
BOTW_EXPORT(0x03089c7c, &uking::ui::applyActorEquipmentTag_03089c7c);
BOTW_EXPORT(0x02d15560, &uking::ui::tryTriggerPlayerFallEvent_02d15560);
BOTW_EXPORT(0x030a5e24, &uking::ui::allocHeapBlock_030a5e24);
BOTW_EXPORT(0x030e925c, &uking::ui::dispatchActorMessageEx_030e925c);
BOTW_EXPORT(0x02f16e54, &uking::ui::waitDyeShopScreenReady_02f16e54);
BOTW_EXPORT(0x02f7ecf0, &uking::ui::destroyPauseScreenBase_02f7ecf0);
BOTW_EXPORT(0x02f4ca3c, &uking::ui::destroyLoadSaveScreen_02f4ca3c);
BOTW_EXPORT(0x030e5bd4, &uking::ui::dispatchActorSlotMessage_030e5bd4);
