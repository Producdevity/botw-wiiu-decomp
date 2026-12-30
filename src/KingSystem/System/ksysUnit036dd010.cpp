#include <array>

#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_ksysUnit036dd010 {

constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;

struct GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};

struct GuestBufferedSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
    botw::be<s32> bufSize;
};

template <u32 N> struct GuestFixedSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
    botw::be<s32> bufSize;
    std::array<u8, N> buf;
};

struct GuestPendingOut {
    botw::be<u32> ptr;
    u8 flag;
    std::array<u8, 3> pad;
};

u8* ptrAt(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

u8 readU8(u8* base, u32 offset) { return *ptrAt(base, offset); }

u16 readU16(u8* base, u32 offset) { return *reinterpret_cast<botw::be<u16>*>(ptrAt(base, offset)); }

u32 readU32(u8* base, u32 offset) { return *reinterpret_cast<botw::be<u32>*>(ptrAt(base, offset)); }

void writeU32(u8* base, u32 offset, u32 value) {
    *reinterpret_cast<botw::be<u32>*>(ptrAt(base, offset)) = value;
}

s32 readS32(u8* base, u32 offset) { return *reinterpret_cast<botw::be<s32>*>(ptrAt(base, offset)); }

void writeS32(u8* base, u32 offset, s32 value) {
    *reinterpret_cast<botw::be<s32>*>(ptrAt(base, offset)) = value;
}

u8 readGlobalU8(u32 addr) { return *guestPtr(addr); }

void writeGlobalU8(u32 addr, u8 value) { *guestPtr(addr) = value; }

u16 readGlobalU16(u32 addr) { return *reinterpret_cast<botw::be<u16>*>(guestPtr(addr)); }

u32 readGlobalU32(u32 addr) { return *reinterpret_cast<botw::be<u32>*>(guestPtr(addr)); }

void writeGlobalU32(u32 addr, u32 value) {
    *reinterpret_cast<botw::be<u32>*>(guestPtr(addr)) = value;
}

f64 readGlobalF64(u32 addr) { return *reinterpret_cast<botw::be<f64>*>(guestPtr(addr)); }

void vcallSafeStrTerm(u8* strObj) {
    const u32 vtbl = readU32(strObj, 4u);
    const u32 fnAddr = readGlobalU32(vtbl + 0x1cu);
    botw::abi::call<void>(fnAddr, strObj);
}

u32 resolveSlot(u32 entryAddr, u16 type, u16 subId, bool mutableGetter) {
    if (type == 0u)
        return entryAddr + 0x2cu;
    if (type == 1u)
        return entryAddr + 0x40u;
    if (type == 2u) {
        const u32 sentinel = entryAddr + 0x58u;
        const u32 getterAddr = mutableGetter ? 0x03693c9cu : 0x03693c94u;
        for (u32 node = readGlobalU32(entryAddr + 0x5cu); node != sentinel;
             node = readGlobalU32(node + 4u)) {
            const u32 item = readGlobalU32(node + 8u);
            const u32 desc = botw::abi::call<u32>(0x03693c24u, guestPtr(item));
            const u32 idPtr = readGlobalU32(desc + 4u);
            if (readGlobalU16(idPtr) == subId)
                return botw::abi::call<u32>(getterAddr, guestPtr(item));
        }
        return botw::abi::call<u32>(getterAddr, guestPtr(0u));
    }
    if (type == 3u) {
        const u32 sentinel = entryAddr + 0x64u;
        for (u32 node = readGlobalU32(entryAddr + 0x68u); node != sentinel;
             node = readGlobalU32(node + 4u)) {
            const u32 item = readGlobalU32(node + 8u);
            if (static_cast<u16>(readGlobalU8(item + 0x25u)) == subId)
                return item;
        }
        return 0u;
    }
    return 0u;
}

void processPendingListPass(u8* mgr, u32 listBaseOff, u32 freePoolOff, u32 doUnload, u32 doLoad) {
    const u32 mgrAddr = botw::host_to_guest(mgr);
    if (doUnload != 0u) {
        const u32 nodeOff = readU32(mgr, listBaseOff + 0x0cu);
        u32 cur = readU32(mgr, listBaseOff + 4u) - nodeOff;
        const u32 end = (mgrAddr + listBaseOff) - nodeOff;
        u32 nextNode = readGlobalU32(cur + nodeOff + 4u);
        while (cur != end) {
            const u32 state = readGlobalU32(cur + 0x10u);
            if (state == 0u || state == 2u) {
                if (state == 0u) {
                    const u32 ok = botw::abi::call<u32>(0x03929c98u, guestPtr(cur + 0x28u),
                                                        ptrAt(mgr, 0x4238u),
                                                        guestPtr(readGlobalU32(cur + 0x1cu)),
                                                        static_cast<u32>(readU16(mgr, 0x428cu)));
                    if (ok != 0u) {
                        const u16 type = readGlobalU16(cur + 0x20u);
                        const u16 subId = readGlobalU16(cur + 0x22u);
                        const u32 entry = readGlobalU32(cur + 0x1cu);
                        if (type <= 3u) {
                            const u32 slot = resolveSlot(entry, type, subId, false);
                            if (slot != 0u && ((readGlobalU32(slot) >> 1) & 1u) != 0u) {
                                const u16 type2 = readGlobalU16(cur + 0x20u);
                                const u16 subId2 = readGlobalU16(cur + 0x22u);
                                const u32 entry2 = readGlobalU32(cur + 0x1cu);
                                if (type2 <= 3u) {
                                    const u32 mutSlot = resolveSlot(entry2, type2, subId2, true);
                                    if (mutSlot != 0u)
                                        writeGlobalU32(mutSlot,
                                                       readGlobalU32(mutSlot) & 0xfffffffdu);
                                }
                            }
                        }
                        botw::abi::call<void>(0x036ae180u, guestPtr(readGlobalU32(cur + 0x18u)),
                                              0u);
                    }
                }
                botw::abi::call<void>(0x0308e808u,
                                      guestPtr(cur + readU32(mgr, listBaseOff + 0x0cu)));
                writeS32(mgr, listBaseOff + 8u, readS32(mgr, listBaseOff + 8u) - 1);
                botw::abi::call<void>(0x036de2e8u, ptrAt(mgr, freePoolOff), guestPtr(cur));
                botw::abi::call<void>(0x036d2cf4u, mgr, guestPtr(cur));
            }
            cur = nextNode - nodeOff;
            nextNode = readGlobalU32(nextNode + 4u);
        }
    }

    if (doLoad != 0u) {
        const u32 nodeOff = readU32(mgr, listBaseOff + 0x0cu);
        u32 cur = readU32(mgr, listBaseOff + 4u) - nodeOff;
        const u32 end = (mgrAddr + listBaseOff) - nodeOff;
        u32 nextNode = readGlobalU32(cur + nodeOff + 4u);
        while (cur != end) {
            const u32 state = readGlobalU32(cur + 0x10u);
            if (state == 1u || state == 3u) {
                if (state == 1u) {
                    const u32 ok = botw::abi::call<u32>(0x03929c98u, guestPtr(cur + 0x28u),
                                                        ptrAt(mgr, 0x4238u),
                                                        guestPtr(readGlobalU32(cur + 0x1cu)),
                                                        static_cast<u32>(readU16(mgr, 0x428cu)));
                    if (ok != 0u) {
                        const u16 type = readGlobalU16(cur + 0x20u);
                        const u16 subId = readGlobalU16(cur + 0x22u);
                        const u32 entry = readGlobalU32(cur + 0x1cu);
                        const u32 slot = (type <= 3u) ? resolveSlot(entry, type, subId, false) : 0u;
                        if (slot == 0u || ((readGlobalU32(slot) >> 1) & 1u) == 0u) {
                            const u16 type2 = readGlobalU16(cur + 0x20u);
                            const u16 subId2 = readGlobalU16(cur + 0x22u);
                            const u32 entry2 = readGlobalU32(cur + 0x1cu);
                            if (type2 <= 3u) {
                                const u32 mutSlot = resolveSlot(entry2, type2, subId2, true);
                                if (mutSlot != 0u)
                                    writeGlobalU32(mutSlot, readGlobalU32(mutSlot) | 2u);
                            }
                            const u16 type3 = readGlobalU16(cur + 0x20u);
                            const u16 subId3 = readGlobalU16(cur + 0x22u);
                            const u32 entry3 = readGlobalU32(cur + 0x1cu);
                            if (type3 <= 3u) {
                                const u32 chkSlot = resolveSlot(entry3, type3, subId3, false);
                                if (chkSlot != 0u && ((readGlobalU32(chkSlot) >> 3) & 1u) != 0u) {
                                    const u16 type4 = readGlobalU16(cur + 0x20u);
                                    const u16 subId4 = readGlobalU16(cur + 0x22u);
                                    const u32 entry4 = readGlobalU32(cur + 0x1cu);
                                    if (type4 <= 3u) {
                                        const u32 mutSlot2 =
                                            resolveSlot(entry4, type4, subId4, true);
                                        if (mutSlot2 != 0u)
                                            botw::abi::call<void>(0x036a02ccu, guestPtr(mutSlot2),
                                                                  1u);
                                    }
                                }
                            }
                            botw::abi::call<void>(0x03694ed8u, guestPtr(readGlobalU32(cur + 0x1cu)),
                                                  guestPtr(cur + 0x20u));
                        }
                        botw::abi::call<void>(0x036ae180u, guestPtr(readGlobalU32(cur + 0x18u)),
                                              0u);
                    }
                }
                botw::abi::call<void>(0x0308e808u,
                                      guestPtr(cur + readU32(mgr, listBaseOff + 0x0cu)));
                writeS32(mgr, listBaseOff + 8u, readS32(mgr, listBaseOff + 8u) - 1);
                botw::abi::call<void>(0x036de2e8u, ptrAt(mgr, freePoolOff), guestPtr(cur));
                botw::abi::call<void>(0x036d2cf4u, mgr, guestPtr(cur));
            }
            cur = nextNode - nodeOff;
            nextNode = readGlobalU32(nextNode + 4u);
        }
    }
}

} // namespace detail_ksysUnit036dd010
#endif

void flushPendingSlots_036d4904(u8* mgr, u32 doUnload, u32 doLoad, u32 includeSecondary) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit036dd010;

    botw::abi::call<void>(0x030bb668u, ptrAt(mgr, 0x50u));
    processPendingListPass(mgr, 0x21c0u, 0x21d0u, doUnload, doLoad);
    if (includeSecondary != 0u)
        processPendingListPass(mgr, 0x31d0u, 0x31e0u, doUnload, doLoad);
    botw::abi::call<void>(0x030bb69cu, ptrAt(mgr, 0x50u));
#else
    (void)mgr;
    (void)doUnload;
    (void)doLoad;
    (void)includeSecondary;
#endif
}

void updateSlotLoadState_036d6050(u8* mgr, u8* req) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit036dd010;

    u8* lockPtr = ptrAt(mgr, 0x50u);
    botw::abi::call<void>(0x030bb668u, lockPtr);

    const u32 targetAddr = readU32(req, 0x60u);
    if (targetAddr == 0u && (readU32(mgr, 0x428cu) & 0x40u) == 0u) {
        const u32 ok = botw::abi::call<u32>(0x03929c98u, ptrAt(req, 0x28u), ptrAt(mgr, 0x4238u),
                                            guestPtr(readU32(req, 0x1cu)),
                                            static_cast<u32>(readU16(mgr, 0x428cu)));
        if (ok == 0u) {
            const u16 type = readU16(req, 0x20u);
            if (type <= 3u) {
                const u32 slot = resolveSlot(readU32(req, 0x1cu), type, readU16(req, 0x22u), true);
                if (slot != 0u)
                    writeGlobalU32(slot, readGlobalU32(slot) | 0x80000000u);
            }
        }
        botw::abi::call<void>(0x030bb69cu, lockPtr);
        return;
    }

    u32 notifyFlag = 0u;
    const u32 entry = readU32(req, 0x1cu);
    const u16 type = readU16(req, 0x20u);
    const u16 subId = readU16(req, 0x22u);
    if ((readGlobalU32(targetAddr + 0x2cu) & 0x10000000u) != 0u) {
        if (type <= 3u) {
            const u32 slot = resolveSlot(entry, type, subId, false);
            if (slot != 0u && ((readGlobalU32(slot) >> 1) & 1u) != 0u)
                notifyFlag = 1u;
        }
    }

    const u32 entry2 = readU32(req, 0x1cu);
    const u16 type2 = readU16(req, 0x20u);
    if (type2 <= 3u) {
        const u32 mutSlot = resolveSlot(entry2, type2, readU16(req, 0x22u), true);
        if (mutSlot != 0u)
            botw::abi::call<void>(0x036a02ccu, guestPtr(mutSlot), notifyFlag);
    }

    writeGlobalU32(targetAddr + 0x2cu, readGlobalU32(targetAddr + 0x2cu) | 0x08000000u);

    const u16 type3 = readU16(req, 0x20u);
    if (type3 <= 3u) {
        const u32 chkSlot = resolveSlot(readU32(req, 0x1cu), type3, readU16(req, 0x22u), false);
        if (chkSlot != 0u && ((readGlobalU32(chkSlot) >> 30) & 1u) != 0u) {
            const u16 type4 = readU16(req, 0x20u);
            if (type4 <= 3u) {
                const u32 mutSlot2 =
                    resolveSlot(readU32(req, 0x1cu), type4, readU16(req, 0x22u), true);
                if (mutSlot2 != 0u)
                    writeGlobalU32(mutSlot2, readGlobalU32(mutSlot2) & 0xbfffffffu);
            }
        }
    }

    botw::abi::call<void>(0x030bb69cu, lockPtr);
#else
    (void)mgr;
    (void)req;
#endif
}

u32 enqueueSlotRequest_036d6e1c(u8* mgr, u8* argObj, u8* entryPtr, u8* keyPtr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit036dd010;

    u8* lockPtr = ptrAt(mgr, 0x50u);
    botw::abi::call<void>(0x030bb668u, lockPtr);

    const u32 entryAddr = botw::host_to_guest(entryPtr);
    const u16 type = readU16(keyPtr, 0u);
    if (type <= 3u) {
        const u32 slot = resolveSlot(entryAddr, type, readU16(keyPtr, 2u), false);
        if (slot != 0u && ((readGlobalU32(slot) >> 1) & 1u) != 0u) {
            botw::abi::call<void>(0x030bb69cu, lockPtr);
            return 1u;
        }
    }

    const u32 nodeAddr = botw::abi::call<u32>(0x036d66acu, mgr, 0u);
    if (nodeAddr == 0u) {
        botw::abi::call<void>(0x030bb69cu, lockPtr);
        return 0u;
    }

    botw::abi::call<void>(0x036d694cu, mgr, guestPtr(nodeAddr), argObj, entryPtr, keyPtr);

    const u16 type2 = readU16(keyPtr, 0u);
    if (type2 <= 3u) {
        const u32 mutSlot = resolveSlot(entryAddr, type2, readU16(keyPtr, 2u), true);
        if (mutSlot != 0u)
            writeGlobalU32(mutSlot, readGlobalU32(mutSlot) | 2u);
    }

    const u32 res = botw::abi::call<u32>(0x036d6d54u, mgr, guestPtr(nodeAddr));
    if (res == 1u) {
        botw::abi::call<void>(0x0308e7e8u, ptrAt(mgr, 0x21b0u),
                              guestPtr(nodeAddr + readU32(mgr, 0x21bcu)));
        writeS32(mgr, 0x21b8u, readS32(mgr, 0x21b8u) + 1);
    } else if (res == 2u) {
        const u16 type3 = readU16(keyPtr, 0u);
        const u32 chkSlot =
            (type3 <= 3u) ? resolveSlot(entryAddr, type3, readU16(keyPtr, 2u), false) : 0u;
        if (chkSlot != 0u && ((readGlobalU32(chkSlot) >> 3) & 1u) != 0u) {
            const u16 type4 = readU16(keyPtr, 0u);
            if (type4 <= 3u) {
                const u32 mutSlot2 = resolveSlot(entryAddr, type4, readU16(keyPtr, 2u), true);
                if (mutSlot2 != 0u)
                    botw::abi::call<void>(0x036a02ccu, guestPtr(mutSlot2), 1u);
            }
            botw::abi::call<void>(0x03694ed8u, entryPtr, keyPtr);
        } else {
            const u16 type4 = readU16(keyPtr, 0u);
            if (type4 <= 3u) {
                const u32 mutSlot2 = resolveSlot(entryAddr, type4, readU16(keyPtr, 2u), true);
                if (mutSlot2 != 0u)
                    botw::abi::call<void>(0x036a02ccu, guestPtr(mutSlot2), 0u);
            }
        }
        botw::abi::call<void>(0x0308e7e8u, ptrAt(mgr, 0x21b0u),
                              guestPtr(nodeAddr + readU32(mgr, 0x21bcu)));
        writeS32(mgr, 0x21b8u, readS32(mgr, 0x21b8u) + 1);
    }

    botw::abi::call<void>(0x030bb69cu, lockPtr);
    return 1u;
#else
    (void)mgr;
    (void)argObj;
    (void)entryPtr;
    (void)keyPtr;
    return 0u;
#endif
}

void saveCacheEntry_036d877c(u8* mgr, u8* item, u8* overrideName) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit036dd010;

    if ((readU32(mgr, 0x428cu) & 0x80u) == 0u)
        return;

    const u32 ok = botw::abi::call<u32>(0x03929c98u, ptrAt(item, 0x10u), ptrAt(mgr, 0x4238u),
                                        guestPtr(readU32(item, 0x24u)),
                                        static_cast<u32>(readU16(mgr, 0x428cu)));
    if (ok == 0u)
        return;

    const u16 type = readU16(item, 0x28u);
    if (type > 3u)
        return;
    const u32 slot = resolveSlot(readU32(item, 0x24u), type, readU16(item, 0x2au), false);
    if (slot == 0u || ((readGlobalU32(slot) >> 5) & 1u) == 0u)
        return;

    botw::abi::call<void>(0x036d7ec0u, mgr, item);

    const u32 dataOff = readU32(item, 0x54u);
    const u32 dataEnd = readU32(item, 0x58u);
    const u32 extraSize = readU32(item, 0x60u);
    const u32 totalSize = (dataEnd - dataOff) + extraSize;
    u8* dataSrc = ptrAt(item, dataOff);

    botw::GuestLocal<GuestFixedSafeString<256>> pathStr;
    u8* pathStrPtr = reinterpret_cast<u8*>(pathStr.ptr());
    pathStr.ptr()->cstr = botw::host_to_guest(pathStr.ptr()->buf.data());
    pathStr.ptr()->vtbl = 0x10263950u;
    pathStr.ptr()->bufSize = 256;
    botw::abi::call<void>(0x030b0fbcu, pathStrPtr);
    const u8 emptyChar = readGlobalU8(0x10263a00u);
    writeGlobalU8(pathStr.ptr()->cstr, emptyChar);
    pathStr.ptr()->vtbl = 0x103063f0u;

    botw::GuestLocal<std::array<u8, 80>> effectData;
    u8* effectDataPtr = effectData.ptr()->data();
    botw::abi::call<void>(0x0392a784u, effectDataPtr);

    const u32 ownerAddr = readU32(item, 0x20u);
    if (!overrideName) {
        botw::abi::call<void>(0x036d83c8u, mgr, pathStrPtr, guestPtr(ownerAddr),
                              guestPtr(readU32(item, 0x24u)), ptrAt(item, 0x28u), 1u);
    } else {
        vcallSafeStrTerm(guestPtr(ownerAddr + 0xfb4u));
        botw::GuestLocal<GuestSafeString> ownerName;
        ownerName.ptr()->cstr = readGlobalU32(ownerAddr + 0xfb4u);
        ownerName.ptr()->vtbl = 0x10263910u;
        botw::abi::call<void>(0x036d7d1cu, mgr, pathStrPtr, ownerName.ptr(), overrideName, 1u);
    }

    writeU32(effectDataPtr, 0x34u, totalSize);
    writeU32(effectDataPtr, 0x38u, 1u);
    writeU32(effectDataPtr, 0x3cu, 1u);
    writeU32(effectDataPtr, 0x40u, 1u);
    writeU32(effectDataPtr, 0x48u, readU32(effectDataPtr, 0x48u) | 2u);

    vcallSafeStrTerm(pathStrPtr);
    const u32 opened =
        botw::abi::call<u32>(0x0392aa84u, effectDataPtr, guestPtr(pathStr.ptr()->cstr), 1u);
    if (opened == 0u) {
        const u32 sysMgr = readGlobalU32(readGlobalU32(0x1047bf14u) + 0x940u);
        if (sysMgr != 0u) {
            vcallSafeStrTerm(pathStrPtr);
            botw::GuestLocal<GuestPendingOut> out;
            botw::abi::call<void>(0x036dd2f0u, guestPtr(sysMgr + 0x58u), out.ptr(),
                                  guestPtr(0x10306788u), guestPtr(pathStr.ptr()->cstr));
            const u32 entryPtr = out.ptr()->ptr;
            if (entryPtr != 0u) {
                const f64 ticks = botw::abi::call<f64>(0x04211484u, readGlobalU32(0x1054ab18u),
                                                       readGlobalU32(0x1054ab1cu));
                const u64 scaled =
                    botw::abi::call<u64>(0x04211720u, readGlobalF64(0x10306630u) * ticks);
                writeGlobalU32(entryPtr + 0x20u, static_cast<u32>(scaled >> 32));
                writeGlobalU32(entryPtr + 0x24u, static_cast<u32>(scaled));
                if (out.ptr()->flag != 0u)
                    writeGlobalU8(entryPtr + 0x2cu, 1u);
            }
        }
    } else {
        botw::abi::call<void>(0x0392aa90u, effectDataPtr, dataSrc, totalSize, 0u, 0u);
        const u16 type2 = readU16(item, 0x28u);
        if (type2 <= 3u) {
            const u32 mutSlot =
                resolveSlot(readU32(item, 0x24u), type2, readU16(item, 0x2au), true);
            if (mutSlot != 0u)
                writeGlobalU32(mutSlot, readGlobalU32(mutSlot) & 0xffffffdfu);
        }
        const u16 type3 = readU16(item, 0x28u);
        if (type3 <= 3u) {
            const u32 mutSlot2 =
                resolveSlot(readU32(item, 0x24u), type3, readU16(item, 0x2au), true);
            if (mutSlot2 != 0u)
                writeGlobalU32(mutSlot2, readGlobalU32(mutSlot2) | 0x40u);
        }
    }

    const u32 sysMgr = readGlobalU32(readGlobalU32(0x1047bf14u) + 0x940u);
    if (readGlobalU8(sysMgr + 0x148u) != 0u) {
        botw::GuestLocal<GuestFixedSafeString<64>> tagStr;
        u8* tagStrPtr = reinterpret_cast<u8*>(tagStr.ptr());
        tagStr.ptr()->cstr = botw::host_to_guest(tagStr.ptr()->buf.data());
        tagStr.ptr()->vtbl = 0x10263950u;
        tagStr.ptr()->bufSize = 64;
        botw::abi::call<void>(0x030b0fbcu, tagStrPtr);
        writeGlobalU8(tagStr.ptr()->cstr, emptyChar);
        tagStr.ptr()->vtbl = 0x10306478u;

        const u16 tagType = readU16(item, 0x28u);
        const u32 entryAddr = readU32(item, 0x24u);
        bool hasEntry = false;
        if (tagType == 0u) {
            hasEntry = ((entryAddr + 0x2cu) != 0u);
        } else if (tagType == 1u) {
            hasEntry = ((entryAddr + 0x40u) != 0u);
        } else if (tagType <= 3u) {
            hasEntry = (resolveSlot(entryAddr, tagType, readU16(item, 0x2au), false) != 0u);
        }

        if (hasEntry) {
            vcallSafeStrTerm(tagStrPtr);
            u32 dstAddr = tagStr.ptr()->cstr;
            const u32 nameLen = static_cast<u32>(readGlobalU8(entryAddr + 0x7bu));
            botw::GuestLocal<GuestSafeString> entryName;
            entryName.ptr()->cstr = entryAddr + 0x70u;
            entryName.ptr()->vtbl = 0x10263910u;
            botw::abi::call<void>(readGlobalU32(0x1026392cu), entryName.ptr());
            botw::abi::call<void>(kOSBlockMoveAddr, guestPtr(dstAddr),
                                  guestPtr(entryName.ptr()->cstr), nameLen, 0u);

            const u16 suffixType = readU16(item, 0x28u);
            const s32 rem = static_cast<s32>(tagStr.ptr()->bufSize) - static_cast<s32>(nameLen);
            dstAddr += nameLen;
            if (suffixType == 0u) {
                botw::abi::call<void>(kOSBlockMoveAddr, guestPtr(dstAddr), guestPtr(0x1030635cu),
                                      6u, 0u);
            } else if (suffixType == 1u) {
                botw::abi::call<void>(kOSBlockMoveAddr, guestPtr(dstAddr), guestPtr(0x10306364u),
                                      6u, 0u);
            } else if (suffixType == 2u) {
                botw::GuestLocal<GuestBufferedSafeString> subStr;
                subStr.ptr()->vtbl = 0x10263950u;
                s32 written = 0;
                if (rem < 1) {
                    subStr.ptr()->cstr = 0u;
                    subStr.ptr()->bufSize = 0;
                    written = botw::abi::call<s32>(0x030b0e10u, subStr.ptr(), guestPtr(0x10306348u),
                                                   static_cast<u32>(readU16(item, 0x2au)));
                } else {
                    subStr.ptr()->cstr = dstAddr;
                    subStr.ptr()->bufSize = rem;
                    botw::abi::call<void>(0x030b0fbcu, subStr.ptr());
                    written = botw::abi::call<s32>(0x030b0e10u, subStr.ptr(), guestPtr(0x10306348u),
                                                   static_cast<u32>(readU16(item, 0x2au)));
                }
                botw::abi::call<void>(kOSBlockMoveAddr,
                                      guestPtr(dstAddr + static_cast<u32>(written)),
                                      guestPtr(0x10306374u), 6u, 0u);
            } else if (suffixType == 3u) {
                const u16 subKind = readU16(item, 0x2au);
                writeGlobalU8(dstAddr, 0x2eu);
                dstAddr += 1u;
                if (subKind == 0u) {
                    botw::abi::call<void>(kOSBlockMoveAddr, guestPtr(dstAddr),
                                          guestPtr(0x1030634cu), 5u, 0u);
                    botw::abi::call<void>(kOSBlockMoveAddr, guestPtr(dstAddr + 5u),
                                          guestPtr(0x1030636cu), 6u, 0u);
                } else {
                    const u32 midStr = (subKind == 1u) ? 0x10306354u : 0x10306384u;
                    const u32 midLen = (subKind == 1u) ? 5u : 0u;
                    botw::abi::call<void>(kOSBlockMoveAddr, guestPtr(dstAddr), guestPtr(midStr),
                                          midLen, 0u);
                    botw::abi::call<void>(kOSBlockMoveAddr, guestPtr(dstAddr + midLen),
                                          guestPtr(0x1030636cu), 6u, 0u);
                }
            }
            vcallSafeStrTerm(tagStrPtr);
        }

        const u32 sysMgr2 = readGlobalU32(readGlobalU32(0x1047bf14u) + 0x940u);
        if (sysMgr2 != 0u) {
            vcallSafeStrTerm(tagStrPtr);
            botw::GuestLocal<GuestPendingOut> out2;
            botw::abi::call<void>(0x036dd2f0u, guestPtr(sysMgr2 + 0xd8u), out2.ptr(),
                                  guestPtr(0x103067a0u), guestPtr(tagStr.ptr()->cstr));
            const u32 entryPtr = out2.ptr()->ptr;
            if (entryPtr != 0u) {
                writeGlobalU32(entryPtr + 0x1cu, 0u);
                const f64 ticks = botw::abi::call<f64>(0x04211484u, readGlobalU32(0x1054ab18u),
                                                       readGlobalU32(0x1054ab1cu));
                const u64 doubled = botw::abi::call<u64>(0x04211720u, ticks + ticks);
                writeGlobalU32(entryPtr + 0x20u, static_cast<u32>(doubled >> 32));
                writeGlobalU32(entryPtr + 0x24u, static_cast<u32>(doubled));
                if (out2.ptr()->flag != 0u)
                    writeGlobalU8(entryPtr + 0x2cu, 1u);
            }
        }
    }

    botw::abi::call<void>(0x0392a958u, effectDataPtr, 2u);
#else
    (void)mgr;
    (void)item;
    (void)overrideName;
#endif
}

BOTW_EXPORT(0x036d4904, &flushPendingSlots_036d4904);
BOTW_EXPORT(0x036d6050, &updateSlotLoadState_036d6050);
BOTW_EXPORT(0x036d6e1c, &enqueueSlotRequest_036d6e1c);
BOTW_EXPORT(0x036d877c, &saveCacheEntry_036d877c);

} // namespace ksys
