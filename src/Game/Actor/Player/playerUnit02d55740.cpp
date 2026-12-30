#include <array>
#include <bit>
#include <utility>

#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_playerUnit02d55740 {

constexpr u32 kOSGetCoreIdAddr = 0x04005070u;

struct GuestVec3 {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};

struct GuestStrPair {
    botw::be<u32> first;
    botw::be<u32> second;
};

u8* ptrAt(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

u8 readU8(u8* base, u32 offset) { return *ptrAt(base, offset); }

void writeU8(u8* base, u32 offset, u8 value) { *ptrAt(base, offset) = value; }

u16 readU16(u8* base, u32 offset) { return *reinterpret_cast<botw::be<u16>*>(ptrAt(base, offset)); }

void writeU16(u8* base, u32 offset, u16 value) {
    *reinterpret_cast<botw::be<u16>*>(ptrAt(base, offset)) = value;
}

u32 readU32(u8* base, u32 offset) { return *reinterpret_cast<botw::be<u32>*>(ptrAt(base, offset)); }

void writeU32(u8* base, u32 offset, u32 value) {
    *reinterpret_cast<botw::be<u32>*>(ptrAt(base, offset)) = value;
}

f32 readF32(u8* base, u32 offset) { return *reinterpret_cast<botw::be<f32>*>(ptrAt(base, offset)); }

void writeF32(u8* base, u32 offset, f32 value) {
    *reinterpret_cast<botw::be<f32>*>(ptrAt(base, offset)) = value;
}

u32 readGlobalU32(u32 addr) { return *reinterpret_cast<botw::be<u32>*>(guestPtr(addr)); }

void writeGlobalU32(u32 addr, u32 value) {
    *reinterpret_cast<botw::be<u32>*>(guestPtr(addr)) = value;
}

f32 readGlobalF32(u32 addr) { return *reinterpret_cast<botw::be<f32>*>(guestPtr(addr)); }

f64 readGlobalF64(u32 addr) { return *reinterpret_cast<botw::be<f64>*>(guestPtr(addr)); }

template <typename Ret, typename... Args> Ret vcallSlot(u8* obj, u32 vtableOffset, Args&&... args) {
    const u32 vtable = readU32(obj, 0xe8u);
    const u32 fnAddr = readGlobalU32(vtable + vtableOffset);
    return botw::abi::call<Ret>(fnAddr, obj, std::forward<Args>(args)...);
}

u8* readParamBlock(u8* paramHolder) {
    u8* entry = guestPtr(readU32(paramHolder, 0x78u));
    const u32 count = readU32(entry, 0x240u);
    u32 ptrAddr = readU32(entry, 0x244u);
    if (count > 21u)
        ptrAddr += 0x54u;
    return guestPtr(readGlobalU32(ptrAddr));
}

f32 getCoreDeltaTime() {
    const u32 mgr = readGlobalU32(0x1047c258u);
    const u32 coreId = botw::abi::call<u32>(kOSGetCoreIdAddr);
    const u32 idx = readGlobalU32(0x1054aba0u + (coreId << 2));
    u32 slotAddr = mgr + 0xc0u;
    if (idx < 3u)
        slotAddr += (idx << 2);
    const u32 dtPtr = readGlobalU32(slotAddr);
    return readGlobalF32(dtPtr);
}

u32 resolveRttiActor(u8* player) {
    const u32 linkAddr = vcallSlot<u32>(player, 0x414u);
    u8* linkObj = guestPtr(linkAddr + 8u);
    if (botw::abi::call<u32>(0x0378dbbcu, linkObj, readGlobalU32(linkAddr)) != 0u)
        return 0u;
    const u32 actorAddr = botw::abi::call<u32>(0x0378de50u, linkObj, 0u, readGlobalU32(linkAddr));
    if (readGlobalU32(0x10485cd8u) == 0u) {
        writeGlobalU32(0x10485cd8u, 1u);
        writeGlobalU32(0x10485cdcu, 0x101e4914u);
    }
    if (actorAddr == 0u)
        return 0u;
    if (vcallSlot<u32>(guestPtr(actorAddr), 0x0cu, guestPtr(0x10485cdcu)) == 0u)
        return 0u;
    return actorAddr;
}

bool checkManagerStates(u8* mgr) {
    if ((readU32(mgr, 0x4cu) & (1u << 4)) != 0u &&
        botw::abi::call<u32>(0x02a2d920u, mgr, 2u) != 0u) {
        return true;
    }
    if ((readU32(mgr, 0x4cu) & (1u << 4)) == 0u)
        return false;
    if (botw::abi::call<u32>(0x02a2d920u, mgr, 3u) != 0u)
        return true;
    if ((readU32(mgr, 0x4cu) & (1u << 4)) == 0u)
        return false;
    return botw::abi::call<u32>(0x02a2d920u, mgr, 4u) != 0u;
}

void writeLookAtTargetAndStore(u8* player, u8* modelCtrl, u8* holderPtr, f32 xVal, f32 yVal,
                               f32 zVal) {
    const u32 targetPtr = botw::abi::call<u32>(0x030e3c50u, holderPtr);
    botw::abi::call<void>(0x03188bd0u, modelCtrl, guestPtr(targetPtr));
    writeF32(player, 0x1874u, xVal);
    writeF32(player, 0x1878u, yVal);
    writeF32(player, 0x187cu, zVal);
    const u32 posPtr = botw::abi::call<u32>(0x030e3c50u, holderPtr);
    writeF32(player, 0x1d08u, readGlobalF32(posPtr));
    writeF32(player, 0x1d0cu, readGlobalF32(posPtr + 4u));
    writeF32(player, 0x1d10u, readGlobalF32(posPtr + 8u));
}

void setLookAtDirect(u8* player, u8* modelCtrl, GuestVec3* pos, f32 zeroVal, f32 zVal) {
    botw::abi::call<void>(0x03188c04u, modelCtrl);
    botw::abi::call<void>(0x03188bd0u, modelCtrl, pos);
    writeF32(player, 0x1874u, zeroVal);
    writeF32(player, 0x1878u, zeroVal);
    writeF32(player, 0x187cu, zVal);
    writeF32(player, 0x1d08u, pos->x);
    writeF32(player, 0x1d0cu, pos->y);
    writeF32(player, 0x1d10u, pos->z);
}

} // namespace detail_playerUnit02d55740
#endif

void updatePlayerEyeLookAt_02d51c34(u8* player) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_playerUnit02d55740;

    const u32 modelHolderAddr = readU32(player, 0x3b4u);
    const u32 modelCtrlAddr = readGlobalU32(modelHolderAddr);
    u8* modelCtrl = guestPtr(modelCtrlAddr);
    const u32 flagCheckAddr = modelCtrlAddr + 12u;
    if (flagCheckAddr != 0u && botw::abi::call<u32>(0x0318ada0u, guestPtr(flagCheckAddr)) != 0u) {
        return;
    }

    const f32 zeroVal = readGlobalF32(0x101e4b5cu);
    const f32 zWeight = readGlobalF32(0x101e4b64u);

    const u32 subPtr = readU32(player, 0x4fcu);
    const bool demoOverride = (readU32(player, 0xfcu) != 0u) ||
                              (subPtr != 0u && (readGlobalU32(subPtr) & (1u << 17)) != 0u);

    if (!demoOverride) {
        if (readU8(player, 0x2408u) != 0u)
            writeU8(player, 0x2408u, 0u);

        const bool canUseAttention =
            ((readU32(player, 0x8e0u) & (1u << 9)) != 0u) &&
            (vcallSlot<u32>(player, 0xb3cu) != 0u || vcallSlot<u32>(player, 0x59cu) == 0u ||
             (readU32(player, 0x83cu) & (1u << 30)) != 0u) &&
            ((readU32(player, 0x840u) & (1u << 8)) == 0u || readU8(player, 0x901u) != 0u) &&
            vcallSlot<u32>(player, 0xc04u) == 0u && ((readU32(player, 0x854u) & 0x400000u) == 0u);

        if (canUseAttention) {
            botw::abi::call<void>(0x03188c04u, modelCtrl);
            writeU16(modelCtrl, 0x6cu, static_cast<u16>(readU16(modelCtrl, 0x6cu) & 0xffcfu));
            u8* attentionMgr = guestPtr(readGlobalU32(0x1046ce48u));
            botw::GuestLocal<std::array<u8, 12>> holder;
            u8* holderPtr = holder.ptr()->data();
            writeU8(holderPtr, 0u, 0u);
            writeU32(holderPtr, 4u, 0u);
            writeU8(holderPtr, 8u, 0u);

            if (botw::abi::call<u32>(0x03172584u, attentionMgr, holderPtr) != 0u) {
                writeLookAtTargetAndStore(player, modelCtrl, holderPtr, zeroVal, zeroVal, zWeight);
                botw::abi::call<void>(0x030e005cu, holderPtr, ptrAt(player, 0xa5cu));
                botw::abi::call<void>(0x031f9d70u, holderPtr, 2u);
                return;
            }
            if (botw::abi::call<u32>(0x03172cc0u, attentionMgr, holderPtr) != 0u &&
                botw::abi::call<u32>(0x03172d90u, attentionMgr) != 0u) {
                writeLookAtTargetAndStore(player, modelCtrl, holderPtr, zeroVal, zeroVal, zWeight);
                botw::abi::call<void>(0x030e005cu, holderPtr, ptrAt(player, 0xa5cu));
                botw::abi::call<void>(0x031f9d70u, holderPtr, 2u);
                return;
            }
            if (botw::abi::call<u32>(0x031726fcu, attentionMgr, 1u) == 0u) {
                if (botw::abi::call<u32>(0x031727e4u, attentionMgr, 1u, 0u, holderPtr) != 0u) {
                    const u32 targetPtr = botw::abi::call<u32>(0x030e3c50u, holderPtr);
                    botw::abi::call<void>(0x03188bd0u, modelCtrl, guestPtr(targetPtr));
                    const s32 stateVal = botw::abi::call<s32>(0x030e1c50u, holderPtr);
                    const u64 bits =
                        (0x43300000ull << 32) | (static_cast<u32>(stateVal) ^ 0x80000000u);
                    const f32 stateF =
                        static_cast<f32>(std::bit_cast<f64>(bits) - readGlobalF64(0x101e4be0u));
                    f32 weight = zeroVal;
                    if (stateF != zeroVal) {
                        u8* paramBlock = readParamBlock(guestPtr(readU32(player, 0x39cu)));
                        weight = readF32(paramBlock, 0x80cu);
                    }
                    writeF32(player, 0x1874u, weight);
                    writeF32(player, 0x1878u, weight);
                    writeF32(player, 0x187cu, zWeight);
                    const u32 posPtr = botw::abi::call<u32>(0x030e3c50u, holderPtr);
                    writeF32(player, 0x1d08u, readGlobalF32(posPtr));
                    writeF32(player, 0x1d0cu, readGlobalF32(posPtr + 4u));
                    writeF32(player, 0x1d10u, readGlobalF32(posPtr + 8u));
                    botw::abi::call<void>(0x031f9d70u, holderPtr, 2u);
                    return;
                }
            } else if (botw::abi::call<u32>(0x031726fcu, attentionMgr, 2u) == 0u) {
                if (botw::abi::call<u32>(0x031727e4u, attentionMgr, 2u, 0u, holderPtr) != 0u) {
                    writeLookAtTargetAndStore(player, modelCtrl, holderPtr, zeroVal, zeroVal,
                                              zWeight);
                    botw::abi::call<void>(0x031f9d70u, holderPtr, 2u);
                    return;
                }
            } else if (botw::abi::call<u32>(0x031726fcu, attentionMgr, 7u) == 0u) {
                if (botw::abi::call<u32>(0x031727e4u, attentionMgr, 7u, 0u, holderPtr) != 0u) {
                    writeLookAtTargetAndStore(player, modelCtrl, holderPtr, zeroVal, zeroVal,
                                              zWeight);
                    botw::abi::call<void>(0x031f9d70u, holderPtr, 2u);
                    return;
                }
            } else {
                botw::abi::call<void>(0x02d5059cu, player);
            }
            botw::abi::call<void>(0x031f9d70u, holderPtr, 2u);
            return;
        }

        if ((readU32(player, 0x8dcu) & (1u << 17)) == 0u) {
            botw::abi::call<void>(0x03188c30u, modelCtrl);
            return;
        }

        botw::GuestLocal<std::array<u8, 12>> holder;
        u8* holderPtr = holder.ptr()->data();
        writeU8(holderPtr, 0u, 0u);
        writeU32(holderPtr, 4u, 0u);
        writeU8(holderPtr, 8u, 0u);

        if (static_cast<s32>(readU32(player, 0xa54u)) == -1) {
            botw::abi::call<void>(0x031f9dc0u, holderPtr, 0u);
        } else {
            const u32 lockHandle =
                botw::abi::call<u32>(0x0378d87cu, guestPtr(readU32(player, 0xa50u)));
            u32 actorAddr = botw::abi::call<u32>(0x0378d8dcu, guestPtr(readU32(player, 0xa50u)),
                                                 readU32(player, 0xa54u),
                                                 static_cast<u32>(readU8(player, 0xa58u)));
            if (actorAddr != 0u) {
                if (readGlobalU32(0x10485cd8u) == 0u) {
                    writeGlobalU32(0x10485cd8u, 1u);
                    writeGlobalU32(0x10485cdcu, 0x101e4914u);
                }
                if (vcallSlot<u32>(guestPtr(actorAddr), 0x0cu, guestPtr(0x10485cdcu)) == 0u)
                    actorAddr = 0u;
                botw::abi::call<void>(0x031f9dc0u, holderPtr, guestPtr(actorAddr));
            }
            if (lockHandle != 0u)
                botw::abi::call<void>(0x030bb69cu, guestPtr(lockHandle));
        }

        botw::abi::call<void>(0x03188c04u, modelCtrl);
        writeLookAtTargetAndStore(player, modelCtrl, holderPtr, zeroVal, zeroVal, zWeight);
        botw::abi::call<void>(0x031f9d70u, holderPtr, 2u);
        return;
    }

    botw::GuestLocal<GuestVec3> targetPos;
    targetPos.ptr()->x = readGlobalF32(0x10549dd0u);
    targetPos.ptr()->y = readGlobalF32(0x10549dd4u);
    targetPos.ptr()->z = readGlobalF32(0x10549dd8u);

    if (readU8(player, 0x2408u) == 0u) {
        if (botw::abi::call<u32>(0x02de09e0u) != 0u) {
            botw::abi::call<void>(0x03188c30u, modelCtrl);
            writeF32(player, 0x1874u, zeroVal);
            writeF32(player, 0x1878u, zeroVal);
            writeF32(player, 0x187cu, zWeight);
            return;
        }
        const u32 camMgr = readGlobalU32(0x1046407cu);
        if (botw::abi::call<u32>(0x032bd5dcu, guestPtr(camMgr + 0x74u), targetPos.ptr()) == 0u) {
            botw::abi::call<void>(0x02d5059cu, player);
            return;
        }
        setLookAtDirect(player, modelCtrl, targetPos.ptr(), zeroVal, zWeight);
        return;
    }

    const u32 mode = readU32(player, 0x240cu);
    if (mode == 0u) {
        botw::abi::call<void>(0x03188c30u, modelCtrl);
    } else if (mode == 1u) {
        if (botw::abi::call<u32>(0x02d5039cu, player, targetPos.ptr()) != 0u)
            setLookAtDirect(player, modelCtrl, targetPos.ptr(), zeroVal, zWeight);
        else
            botw::abi::call<void>(0x02d5059cu, player);
    } else if (mode == 2u) {
        targetPos.ptr()->x = readF32(player, 0x2428u);
        targetPos.ptr()->y = readF32(player, 0x242cu);
        targetPos.ptr()->z = readF32(player, 0x2430u);
        setLookAtDirect(player, modelCtrl, targetPos.ptr(), zeroVal, zWeight);
    } else if (mode == 3u) {
        targetPos.ptr()->x = readF32(player, 0x2428u) + readF32(player, 0x204u);
        targetPos.ptr()->y = readF32(player, 0x242cu) + readF32(player, 0x214u);
        targetPos.ptr()->z = readF32(player, 0x2430u) + readF32(player, 0x224u);
        setLookAtDirect(player, modelCtrl, targetPos.ptr(), zeroVal, zWeight);
    } else if (mode == 4u) {
        const u32 camMgr = readGlobalU32(0x1046407cu);
        botw::abi::call<void>(0x032bd5dcu, guestPtr(camMgr + 0x74u), targetPos.ptr());
        setLookAtDirect(player, modelCtrl, targetPos.ptr(), zeroVal, zWeight);
    } else {
        botw::abi::call<void>(0x03188c30u, modelCtrl);
    }

    if (readU8(player, 0x2434u) != 0u) {
        botw::abi::call<void>(0x03188b74u, modelCtrl);
        writeU8(player, 0x2434u, 0u);
    }
#else
    (void)player;
#endif
}

void updatePlayerWeaponLookOffset_02d529a4(u8* player) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_playerUnit02d55740;

    const u32 isActive = vcallSlot<u32>(player, 0x58cu);
    const f32 zeroVal = readGlobalF32(0x101e4b5cu);
    if (isActive == 0u) {
        if (readF32(player, 0x19f4u) == zeroVal && readF32(player, 0x19f8u) == zeroVal)
            return;
        writeF32(player, 0x19f4u, zeroVal);
        writeF32(player, 0x19f8u, zeroVal);
        botw::GuestLocal<std::array<u8, 52>> xform;
        botw::abi::call<void>(0x020225b4u, xform.ptr()->data(), guestPtr(0x10549dd0u));
        botw::abi::call<void>(0x03c6fe5cu, xform.ptr()->data(), ptrAt(player, 0x2470u));
        botw::abi::call<void>(0x03c6fe5cu, xform.ptr()->data(), ptrAt(player, 0x24e4u));
        return;
    }

    const u32 actorAddr = resolveRttiActor(player);
    if (actorAddr == 0u)
        return;
    const u32 subObjAddr = vcallSlot<u32>(guestPtr(actorAddr), 0x42cu);
    if (subObjAddr == 0u)
        return;
    const u32 weaponType = botw::abi::call<u32>(0x0331e3d0u, guestPtr(subObjAddr));
    if (weaponType != 6u && weaponType != 8u && weaponType != 10u)
        return;

    botw::GuestLocal<GuestStrPair> tagPair;
    tagPair.ptr()->first = readGlobalU32(0x101e48d4u);
    tagPair.ptr()->second = readGlobalU32(0x101e48d8u);
    const u32 tagActive = botw::abi::call<u32>(0x0370f324u, guestPtr(readU32(player, 0x394u)),
                                               0x1bu, 0u, 0u, 0u, tagPair.ptr(), 1u);

    u8* paramHolder = guestPtr(readU32(player, 0x39cu));
    if (tagActive != 0u) {
        const f32 pA = readF32(readParamBlock(paramHolder), 0xa7cu);
        const f32 pD = readF32(readParamBlock(paramHolder), 0xa9cu);
        const f32 dt1 = getCoreDeltaTime();
        botw::abi::call<void>(0x02034490u, ptrAt(player, 0x19f4u), zeroVal, (pA / pD) * dt1);

        u8* paramHolder2 = guestPtr(readU32(player, 0x39cu));
        const f32 pB = readF32(readParamBlock(paramHolder2), 0xa8cu);
        const f32 pD2 = readF32(readParamBlock(paramHolder2), 0xa9cu);
        const f32 dt2 = getCoreDeltaTime();
        botw::abi::call<void>(0x02034490u, ptrAt(player, 0x19f8u), zeroVal, (pB / pD2) * dt2);
    } else {
        const f32 targetA = readF32(readParamBlock(paramHolder), 0xa7cu);
        const f32 rateA = readF32(readParamBlock(paramHolder), 0xa7cu);
        const f32 divA = readF32(readParamBlock(paramHolder), 0xa9cu);
        const f32 dt1 = getCoreDeltaTime();
        botw::abi::call<void>(0x02034490u, ptrAt(player, 0x19f4u), targetA, (rateA / divA) * dt1);

        u8* paramHolder2 = guestPtr(readU32(player, 0x39cu));
        const f32 targetB = readF32(readParamBlock(paramHolder2), 0xa8cu);
        const f32 rateB = readF32(readParamBlock(paramHolder2), 0xa8cu);
        const f32 divB = readF32(readParamBlock(paramHolder2), 0xa9cu);
        const f32 dt2 = getCoreDeltaTime();
        botw::abi::call<void>(0x02034490u, ptrAt(player, 0x19f8u), targetB, (rateB / divB) * dt2);
    }

    const f32 scaleNum = readGlobalF32(0x101e4c90u);
    const f32 scaleDen = readGlobalF32(0x101e4c94u);
    botw::GuestLocal<GuestVec3> rotVec;
    rotVec.ptr()->x = (readF32(player, 0x19f4u) * scaleNum) / scaleDen;
    rotVec.ptr()->y = (readF32(player, 0x19f8u) * scaleNum) / scaleDen;
    rotVec.ptr()->z = zeroVal;

    botw::GuestLocal<std::array<u8, 52>> xform;
    botw::abi::call<void>(0x020225b4u, xform.ptr()->data(), rotVec.ptr());
    botw::abi::call<void>(0x03c6fe5cu, xform.ptr()->data(), ptrAt(player, 0x2470u));
    botw::abi::call<void>(0x03c6fe5cu, xform.ptr()->data(), ptrAt(player, 0x24e4u));
#else
    (void)player;
#endif
}

void updatePlayerAlpha_02d530c0(u8* player) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_playerUnit02d55740;

    if ((readU32(player, 0x844u) & (1u << 23)) != 0u) {
        botw::abi::call<void>(0x02d530bcu, player, readGlobalF32(0x101e4b5cu));
        return;
    }

    if (readU8(player, 0x11c0u) != 0u) {
        writeU8(player, 0x11c0u, 0u);
        u8* stateMgr = guestPtr(readGlobalU32(0x10463798u));
        const f32 targetAlpha = readF32(player, 0x11c4u);
        if (checkManagerStates(stateMgr)) {
            u8* paramHolder = guestPtr(readU32(player, 0x39cu));
            const f32 clampAlpha = readF32(readParamBlock(paramHolder), 0x82cu);
            if (targetAlpha > clampAlpha) {
                const f32 outAlpha = readF32(readParamBlock(paramHolder), 0x82cu);
                botw::abi::call<void>(0x02d530bcu, player, outAlpha);
                return;
            }
        }
        botw::GuestLocal<botw::be<f32>> curAlpha;
        *curAlpha.ptr() = vcallSlot<f32>(player, 0x45cu);
        const f32 rate = readF32(player, 0x11c8u) * readF32(player, 0x1b14u);
        const f32 dt = getCoreDeltaTime();
        botw::abi::call<void>(0x02034490u, curAlpha.ptr(), readF32(player, 0x11c4u), rate * dt);
        botw::abi::call<void>(0x02d530bcu, player, static_cast<f32>(*curAlpha.ptr()));
        return;
    }

    if ((readU32(player, 0x8d4u) & (1u << 1)) != 0u) {
        botw::GuestLocal<std::array<u8, 12>> holder;
        u8* holderPtr = holder.ptr()->data();
        writeU8(holderPtr, 0u, 0u);
        writeU32(holderPtr, 4u, 0u);
        writeU8(holderPtr, 8u, 0u);
        botw::abi::call<void>(0x02e65ca0u, holderPtr);
        const f32 linkedParam = botw::abi::call<f32>(0x02c0e34cu, holderPtr);
        const f32 targetAlpha = readGlobalF32(0x101e42a4u) * linkedParam;
        botw::GuestLocal<botw::be<f32>> curAlpha;
        *curAlpha.ptr() = vcallSlot<f32>(player, 0x45cu);
        const f32 rate = readGlobalF32(0x101e42acu) * readF32(player, 0x1b14u);
        const f32 dt = getCoreDeltaTime();
        botw::abi::call<void>(0x02034490u, curAlpha.ptr(), targetAlpha, rate * dt);
        botw::abi::call<void>(0x02d530bcu, player, static_cast<f32>(*curAlpha.ptr()));
        botw::abi::call<void>(0x031f9d70u, holderPtr, 2u);
        return;
    }

    u8* stateMgr = guestPtr(readGlobalU32(0x10463798u));
    if (checkManagerStates(stateMgr)) {
        u8* paramHolder = guestPtr(readU32(player, 0x39cu));
        const f32 clampAlpha = readF32(readParamBlock(paramHolder), 0x82cu);
        const f32 curAlpha = vcallSlot<f32>(player, 0x45cu);
        if (curAlpha != clampAlpha) {
            u8* paramHolder2 = guestPtr(readU32(player, 0x39cu));
            const f32 outAlpha = readF32(readParamBlock(paramHolder2), 0x82cu);
            botw::abi::call<void>(0x02d530bcu, player, outAlpha);
        }
        return;
    }

    botw::GuestLocal<botw::be<f32>> curAlpha;
    *curAlpha.ptr() = vcallSlot<f32>(player, 0x45cu);
    const f32 oneVal = readGlobalF32(0x101e4b54u);
    if (static_cast<f32>(*curAlpha.ptr()) < oneVal) {
        const f32 rate = readGlobalF32(0x101e42a8u) * readF32(player, 0x1b14u);
        const f32 dt = getCoreDeltaTime();
        botw::abi::call<void>(0x02034490u, curAlpha.ptr(), oneVal, rate * dt);
        botw::abi::call<void>(0x02d530bcu, player, static_cast<f32>(*curAlpha.ptr()));
    }
#else
    (void)player;
#endif
}

BOTW_EXPORT(0x02d51c34, &updatePlayerEyeLookAt_02d51c34);
BOTW_EXPORT(0x02d529a4, &updatePlayerWeaponLookOffset_02d529a4);
BOTW_EXPORT(0x02d530c0, &updatePlayerAlpha_02d530c0);

} // namespace uking
