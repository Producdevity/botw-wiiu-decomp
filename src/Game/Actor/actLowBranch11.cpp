#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtable = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
[[maybe_unused]] constexpr u32 kEmptyStringAddr = 0x10263a00u;
[[maybe_unused]] constexpr u32 kVec3ZeroAddr = 0x10549dd0u;
[[maybe_unused]] constexpr u32 kEmptyCStringAddr = 0x10549fecu;

struct RttiEntry {
    u32 guardAddr;
    u32 slotAddr;
    u32 vtblAddr;
};

[[maybe_unused]] inline u8 readU8(const u8* ptr) { return *ptr; }

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(ptr));
}

[[maybe_unused]] inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(ptr) = val;
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeU64(u8* ptr, u64 val) {
    *reinterpret_cast<botw::be<u64>*>(ptr) = val;
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
}

[[maybe_unused]] inline void writePtr(u8* ptr, u8* val) {
    *reinterpret_cast<botw::gptr<u8>*>(ptr) = val;
}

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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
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

[[maybe_unused]] inline const u8* getRttiSlot(const RttiEntry& entry) {
#if BOTW_GUEST_LAYOUT
    if (readGuestU32(entry.guardAddr) == 0u) {
        writeGuestU32(entry.guardAddr, 1u);
        writeGuestU32(entry.slotAddr, entry.vtblAddr);
    }
    return guestPtr(entry.slotAddr);
#else
    (void)entry;
    static const u8 nativeSlot = 0u;
    return &nativeSlot;
#endif
}

[[maybe_unused]] inline bool checkActorRtti(u8* actor, const RttiEntry& rtti) {
    const u8* rttiSlot = getRttiSlot(rtti);
    return actor != nullptr &&
           callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) != 0u;
}

[[maybe_unused]] inline bool checkObjRtti(u8* obj, const RttiEntry& rtti) {
    const u8* rttiSlot = getRttiSlot(rtti);
    return obj != nullptr && callU32(readU32(readPtr(obj + 0x0cu) + 0x14u), obj, rttiSlot) != 0u;
}

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr + 0x00u, cstrAddr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
}

[[maybe_unused]] inline void copyVec3(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
}

[[maybe_unused]] inline void copyGuestVec3(u8* dst, u32 srcAddr) {
    writeU32(dst + 0x00u, readGuestU32(srcAddr + 0x00u));
    writeU32(dst + 0x04u, readGuestU32(srcAddr + 0x04u));
    writeU32(dst + 0x08u, readGuestU32(srcAddr + 0x08u));
}

[[maybe_unused]] inline void copyMatrixPos(u8* dst, const u8* mtx) {
    writeU32(dst + 0x00u, readU32(mtx + 0x0cu));
    writeU32(dst + 0x04u, readU32(mtx + 0x1cu));
    writeU32(dst + 0x08u, readU32(mtx + 0x2cu));
}

[[maybe_unused]] inline void copyActorPos(u8* dst, const u8* actor) {
    writeU32(dst + 0x00u, readU32(actor + 0x204u));
    writeU32(dst + 0x04u, readU32(actor + 0x214u));
    writeU32(dst + 0x08u, readU32(actor + 0x224u));
}

[[maybe_unused]] inline f32 ppcS32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline void initActorBaseLink(u8* linkBuf) {
    writeU8(linkBuf + 0x00u, 0u);
    writeU32(linkBuf + 0x04u, 0u);
    writeU8(linkBuf + 0x08u, 0u);
}

[[maybe_unused]] inline u32 resolveActorBaseLink(u8* linkBuf, const u8* handleSlot,
                                                 const RttiEntry& rtti) {
    initActorBaseLink(linkBuf);
    if (readS32(handleSlot + 0x04u) == -1) {
        callVoid(0x031f9dc0u, linkBuf, 0u);
        return 0u;
    }
    u32 ok = 0u;
    const u32 mgrId = readU32(handleSlot + 0x00u);
    u8* lock = callPtr(0x0378d87cu, mgrId);
    u8* actor =
        callPtr(0x0378d8dcu, mgrId, readU32(handleSlot + 0x04u), readU8(handleSlot + 0x08u));
    if (actor != nullptr) {
        if (!checkActorRtti(actor, rtti)) {
            actor = nullptr;
        }
        ok = callU32(0x031f9dc0u, linkBuf, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return ok;
}

[[maybe_unused]] inline void resolveActorBaseLinkToVec3(const u8* handleSlot, u8* outVec,
                                                        u32 rttiVtblAddr) {
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, handleSlot, {0x10485cd8u, 0x10485cdcu, rttiVtblAddr});
    const u8* mtx = callPtr(0x030e3a9cu, link);
    copyMatrixPos(outVec, mtx);
    callVoid(0x031f9d70u, link, 2u);
}

[[maybe_unused]] inline void clearHandleSlot(u8* slot) {
    writeU32(slot + 0x0cu, 0u);
    writeU32(slot + 0x10u, 0u);
    writeU32(slot + 0x08u, 0xffffffffu);
    writeU32(slot + 0x04u, 0xffffffffu);
    callVoid(0x0378da14u, slot);
}

[[maybe_unused]] inline void releaseTrackedHandle(u8* handleSlot, u32 tagAddr) {
    u8* handle = readPtr(handleSlot + 0x00u);
    if (handle != nullptr && readU32(handle + 0x0cu) == readU32(handleSlot + 0x04u)) {
        u8* owner = readPtr(handle + 0x10u);
        callVoid(0x03b9f470u, owner, guestPtr(tagAddr), readU32(readPtr(handle + 0x14u)));
        u8* cur = readPtr(handleSlot + 0x00u);
        callVoid(0x03ba12a8u, owner, cur, guestPtr(tagAddr), readU32(readPtr(cur + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(handleSlot + 0x00u), 0xffffffffu);
    }
}

[[maybe_unused]] inline void initCommonActionBase(u8* self, u8* ownerArg) {
    writeU32(self + 0x0cu, 0x101a9740u);
    writeU16(self + 0x00u, 0u);
    writeU8(self + 0x02u, 0u);
    writePtr(self + 0x04u, ownerArg);
    writeU32(self + 0x08u, 0xffffffffu);
}

[[maybe_unused]] inline void initCommonLinkHelper(u8* sub, u32 vtblBaseAddr, u32 vtblDerivedAddr) {
    writeU32(sub + 0x20u, vtblBaseAddr);
    callVoid(0x0378dca0u, sub);
    u8* slot = sub + 0x0cu;
    writeU32(slot + 0x08u, 0u);
    writeU32(slot + 0x0cu, 0u);
    writeU32(slot + 0x04u, 0xffffffffu);
    writeU32(slot + 0x00u, 0xffffffffu);
    writeU8(sub + 0x1cu, 0u);
    writeU32(sub + 0x20u, vtblDerivedAddr);
}

[[maybe_unused]] inline const u8* getActorParamEntry(const u8* actor, u32 idx) {
    const u8* holder = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    const u8* entries = readPtr(holder + 0x244u);
    if (idx < readU32(holder + 0x240u)) {
        entries += idx * 4u;
    }
    return readPtr(entries);
}

} // namespace

namespace uking {

u32 checkRayHitSpecialBody_026ce404(u8* unusedSelf, u8* world, u8* startPos, u8* endPos,
                                    u8* filterArg) {
    (void)unusedSelf;
    botw::GuestLocal<std::array<u8, 0xb0u>> stackBuf;
    u8* base = stackBuf.ptr()->data();
    u8* tmpLayer = base + 0x00u;
    u8* iterA = base + 0x10u;
    u8* iterB = base + 0x24u;
    u8* query = base + 0x38u;
    u8* vecTmp = base + 0x7cu;

    callVoid(0x034d1570u, query, world, 0x80u, 0u, guestPtr(kEmptyCStringAddr), 0u);
    callVoid(0x034d0640u, query, filterArg);
    callVoid(0x034d0170u, query, startPos, endPos);

    u8* queryObj = readPtr(query + 0x04u);
    if (queryObj != nullptr) {
        static constexpr std::array<u32, 4> kLayers = {8u, 9u, 2u, 12u};
        for (const u32 layer : kLayers) {
            writeU32(tmpLayer, layer);
            const u32 bit = callU32(0x0332ec0cu, tmpLayer);
            writeU32(tmpLayer, layer);
            const u32 wordIdx = callU32(0x0332ebe4u, tmpLayer);
            u8* orSlot = queryObj + 0x0cu + (wordIdx < 2u ? wordIdx * 4u : 0u);
            writeU32(orSlot, readU32(orSlot) | bit);
            u8* andSlot = queryObj + 0x14u + (wordIdx < 2u ? wordIdx * 4u : 0u);
            writeU32(andSlot, readU32(andSlot) & ~bit);
        }

        if (callU32(readU32(readPtr(query + 0x3cu) + 0x1cu), query, 1u) != 0u) {
            callVoid(0x034cefacu, iterA, queryObj + 0x34u, readU32(queryObj + 0x08u));
            writeU32(iterA + 0x10u, 0x102ccd20u);
            callVoid(0x034cf0b4u, iterB, queryObj + 0x34u, readU32(queryObj + 0x08u), 1u);
            writeU32(iterB + 0x10u, 0x102ccd20u);
            if (readPtr(iterA) != readPtr(iterB)) {
                callVoid(0x034c99ccu, iterA, vecTmp, 1u);
                u8* body = readPtr(readPtr(iterA) + 0x04u);
                if (body != nullptr && (callU32(0x0348609cu, body) != 0u ||
                                        (readU32(body + 0x50u) & 0x40000u) != 0u)) {
                    callVoid(0x034d16a0u, query, 2u);
                    return 1u;
                }
            }
        }
    }

    callVoid(0x034d16a0u, query, 2u);
    return 0u;
}

u32 tryPathFindToAnchor_02727b48(u8* self) {
    u8* anchorMgr = readPtr(readPtr(self + 0x00u) + 0x38cu);
    if (anchorMgr == nullptr || readU32(anchorMgr + 0x238u) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x30u>> stackBuf;
    u8* buf = stackBuf.ptr()->data();
    u8* startPos = buf + 0x00u;
    u8* goalPos = buf + 0x0cu;
    u8* anchorQuery = buf + 0x18u;

    writeU32(anchorQuery + 0x00u, 0xffffffffu);
    writeU32(anchorQuery + 0x04u, 0u);
    writeU32(anchorQuery + 0x08u, 0u);
    writeU32(anchorQuery + 0x0cu, 0u);
    writeU32(anchorQuery + 0x10u, 0x101b175cu);

    u8* anchor = callPtr(0x03180344u, anchorMgr + 0x04u, anchorQuery);
    if (anchor == nullptr || readU32(anchor + 0x94u) == 0u) {
        callVoid(0x03180688u, anchorQuery, 0u);
        return 0u;
    }

    writeU32(goalPos + 0x00u, readU32(anchor + 0x58u));
    writeU32(goalPos + 0x04u, readU32(anchor + 0x68u));
    writeU32(goalPos + 0x08u, readU32(anchor + 0x78u));

    u8* actor = readPtr(self + 0x00u);
    if (!checkActorRtti(actor, {0x10487aa4u, 0x10487aa0u, 0x1011e454u})) {
        actor = nullptr;
        callVoid(0x0379864cu, readPtr(self + 0x00u), startPos);
    } else {
        copyVec3(startPos, actor + 0x18d0u);
    }

    bool flag = false;
    u32 res = 0u;
    if (actor == nullptr || (flag = (readU32(actor + 0xedcu) - 4u < 4u),
                             ((readU32(actor + 0xf00u) >> 15u) & 1u) == 0u)) {
        res = callU32(0x02486054u, readPtr(self + 0x00u), startPos, goalPos, readU32(self + 0x28u),
                      readU32(self + 0x2cu), flag ? 1u : 0u);
    } else {
        res = callU32(0x02486054u, readPtr(self + 0x00u), startPos, goalPos, readU32(self + 0x30u),
                      readU32(self + 0x34u), flag ? 1u : 0u);
    }

    if (res == 0u) {
        callVoid(0x03180688u, anchorQuery, 0u);
        return 0u;
    }

    callVoid(0x0294e1d0u, readPtr(self + 0x00u), anchor + 0x04u, anchor + 0x4cu, 0u);
    callVoid(0x03180688u, anchorQuery, 0u);
    return 1u;
}

void updateVelocityXlinkAndSound_022a2b4c(u8* self) {
    if (readU8(self + 0x5eu) == 0u) {
        return;
    }

    u8* actor = readPtr(self + 0x00u);
    u8* xlink = readPtr(actor + 0x398u);
    if (xlink == nullptr) {
        return;
    }
    u8* userInst = readPtr(xlink + 0x44u);
    if (userInst == nullptr) {
        return;
    }

    const f32 posVal = readGuestF32(0x10070cf0u);
    const f32 negVal = readGuestF32(0x10070cdcu);
    const f32 eps = readGuestF32(0x10070cecu);

    auto signSelect = [posVal, negVal](f32 v) { return v >= 0.0f ? posVal : negVal; };

    bool velChanged = true;
    const f32 vx = readF32(actor + 0x25cu);
    const f32 px = readF32(self + 0x50u);
    if (signSelect(vx) == signSelect(px) || std::fabs(vx - px) < eps) {
        const f32 vy = readF32(actor + 0x260u);
        const f32 py = readF32(self + 0x54u);
        if (signSelect(vy) == signSelect(py) || std::fabs(vy - py) < eps) {
            const f32 vz = readF32(actor + 0x264u);
            const f32 pz = readF32(self + 0x58u);
            if (signSelect(vz) == signSelect(pz) || std::fabs(vz - pz) < eps) {
                velChanged = false;
            }
        }
    }

    u8* curActor = actor;
    if (readU8(self + 0x5du) != 0u || !velChanged) {
        callVoid(0x03b9fe0cu, userInst, 3u, readF32(actor + 0x260u));
        curActor = readPtr(self + 0x00u);
    }

    u8 activeFlag = 0u;
    const u8* stateObj = readPtr(curActor + 0x450u);
    if (stateObj == nullptr || static_cast<s8>(readU8(stateObj + 0x67u)) < 1) {
        if (readU8(self + 0x5cu) != 0u || readU8(self + 0x5du) != 0u) {
            writeU64(self + 0x48u, callU64(0x0359baa8u, curActor, guestPtr(0x10070cf4u), 0u));
        }
    } else {
        activeFlag = 1u;
        u8* handle = readPtr(self + 0x48u);
        if (handle != nullptr && readU32(handle + 0x0cu) == readU32(self + 0x4cu)) {
            releaseTrackedHandle(self + 0x48u, 0x10070cc0u);
            writeU8(self + 0x5cu, 1u);
            copyVec3(self + 0x50u, actor + 0x25cu);
            writeU8(self + 0x5du, 0u);
            return;
        }
    }

    writeU8(self + 0x5cu, activeFlag);
    copyVec3(self + 0x50u, actor + 0x25cu);
    writeU8(self + 0x5du, 0u);
}

void evalLinkedEnemyHazard_02673e08(u8* self, u8* outState) {
    botw::GuestLocal<std::array<u8, 8>> strBuf;
    writeSafeString(strBuf.ptr()->data(), 0x1010610cu);
    if (callU32(0x037b82e8u, self, strBuf.ptr()->data()) == 0u) {
        callVoid(0x026fb06cu, self, outState);
        return;
    }

    u8* linkSlot = self + 0x2c0u;
    if (callU32(0x0378db34u, linkSlot) == 0u) {
        writeU32(outState, 3u);
    }

    u8* subMgr = callPtr(0x0294f338u, readPtr(self + 0x00u));
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, linkSlot, {0x10485cd8u, 0x10485cdcu, 0x10105f88u});

    if (callU32(0x030e44e4u, link, 0x1eu) != 0u) {
        writeU32(outState, 3u);
        if (subMgr != nullptr) {
            callVoid(0x0249901cu, subMgr, 0x80u);
        }
    }
    if (callU32(0x030e832cu, link) != 0u) {
        writeU32(outState, 3u);
        if (subMgr != nullptr) {
            callVoid(0x0249901cu, subMgr, 0x80u);
        }
    }
    const f32 distA = readGuestF32(0x10106054u);
    const f32 distB = readGuestF32(0x10106058u);
    if (callU32(0x0295545cu, linkSlot, readPtr(self + 0x00u), distA, distA, distB) != 0u) {
        writeU32(outState, 3u);
        if (subMgr != nullptr) {
            callVoid(0x0249901cu, subMgr, 0x80u);
        }
    }

    callVoid(0x031f9d70u, link, 2u);
}

u8* createActionOrStub_02020170(u8* ownerArg, u8* heap) {
    if (callU32(0x02b052e4u, ownerArg) == 0u) {
        u8* fullObj = callPtr(0x0308e5a0u, 0xdcu, heap, 4u);
        if (fullObj != nullptr) {
            return callPtr(0x02ae07acu, fullObj, ownerArg);
        }
        return nullptr;
    }

    u8* obj = callPtr(0x0308e5a0u, 0x4cu, heap, 4u);
    if (obj == nullptr) {
        return nullptr;
    }

    initCommonActionBase(obj, ownerArg);
    const u32 initVal = readGuestU32(0x100040f4u);
    writeU32(obj + 0x0cu, 0x101aa314u);
    writeU32(obj + 0x10u, initVal);
    writeU32(obj + 0x1cu, initVal);
    writeU32(obj + 0x18u, initVal);
    writeU32(obj + 0x14u, initVal);

    u8* sub = obj + 0x20u;
    initCommonLinkHelper(sub, 0x10003ee4u, 0x101ad380u);
    writeU32(sub + 0x24u, 2u);
    writeU8(obj + 0x48u, 0u);
    return obj;
}

void updateGlobalSyncManager_0256e6dc(u8* self) {
    u8* mgr = readGuestPtr(0x10463c60u);
    if (mgr == nullptr) {
        return;
    }

    const u32 flagA = callU32(0x02e17694u, 0u);
    const u32 flagB = callU32(0x02e176a4u, 0u);
    if (callU32(0x0378da88u, mgr + 0x14u) == 0u && callU32(0x0256e348u, self) != 0u) {
        callVoid(0x0256e294u, self);
    }

    if (readU32(mgr + 0xd0u) == 0u) {
        u8* actor = readPtr(self + 0x00u);
        if (checkActorRtti(actor, {0x104867c4u, 0x104867c0u, 0x100e28f0u})) {
            const u32 mode = (((readU32(actor + 0x1804u) >> 28u) & 1u) != 0u) ? 2u : 1u;
            writeU32(mgr + 0xd0u, mode);
        }
    }

    callVoid(0x0256e4e0u, self);
    if (callU32(0x02b1ceecu, mgr, 0u) != 0u && (flagA != 0u || flagB != 0u)) {
        if (callU32(0x0256e348u, self) == 0u) {
            if (callU32(0x02b1ceecu, mgr, 1u) != 0u) {
                callVoid(0x0256e61cu, self);
                callVoid(0x0256e618u, self, 0u);
                callVoid(0x02b1cee4u, mgr, 1u);
            }
        } else if (callU32(0x02b1ceecu, mgr, 1u) == 0u) {
            callVoid(0x0256e5bcu, self);
            callVoid(0x0256e618u, self, 1u);
            callVoid(0x02b1cedcu, mgr, 1u);
        }
        if (flagB != 0u && callU32(0x02b1ceecu, mgr, 2u) == 0u) {
            callVoid(0x0256e68cu, self);
            callVoid(0x02b1cedcu, mgr, 2u);
        }
    }
}

u8* constructObj_02a028a4(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x668u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x0378dca0u, self);
    writeSafeString(self + 0x0cu, kEmptyStringAddr);
    callVoid(0x033a7b98u, self + 0x20u);
    writeU16(self + 0x634u, 0u);

    const u32 initVal = readGuestU32(0x10186840u);
    writeU32(self + 0x640u, 0xffffffffu);
    writeU8(self + 0x636u, 0xffu);
    writeU32(self + 0x638u, initVal);
    writeU32(self + 0x63cu, 0xffffffffu);
    writeU32(self + 0x644u, 0u);

    u8* cbA = self + 0x648u;
    writePtr(cbA + 0x04u, self);
    writeU32(cbA + 0x00u, 0x10186310u);
    writeU32(cbA + 0x08u, 0x0000ffffu);
    writeU32(cbA + 0x0cu, 0x02a046e0u);
    writeU32(cbA + 0x00u, 0x10186338u);

    u8* cbB = self + 0x658u;
    writePtr(cbB + 0x04u, self);
    writeU32(cbB + 0x00u, 0x101862c0u);
    writeU32(cbB + 0x08u, 0x0000ffffu);
    writeU32(cbB + 0x0cu, 0x02a0493cu);
    writeU32(cbB + 0x00u, 0x101862d8u);

    return self;
}

void updateMultiModeBehavior_02ae44ac(u8* self) {
    const u16 flags = readU16(self + 0x00u);
    if (readU8(readPtr(self + 0x04u) + 0x437u) == 0u && (flags & 0x780u) == 0u) {
        return;
    }

    if (callU32(0x02ae333cu, self) != 0u) {
        if (callU32(0x02ae2940u, self) != 0u && ((flags >> 7u) & 1u) == 0u) {
            callVoid(0x02af8f60u, self);
            callVoid(0x02ae2970u, self);
        }
        return;
    }
    if (callU32(0x02ae1af0u, self) != 0u) {
        if (callU32(0x02ae29d0u, self) != 0u && ((flags >> 8u) & 1u) == 0u) {
            callVoid(0x02af8f60u, self);
            callVoid(0x02ae2a00u, self);
        }
        return;
    }
    if (callU32(0x02ae1d68u, self) != 0u) {
        if (callU32(0x02ae2a60u, self) != 0u && ((flags >> 9u) & 1u) == 0u) {
            callVoid(0x02af8f60u, self);
            callVoid(0x02ae2ac0u, self);
        }
        return;
    }

    if (callU32(0x02ae2b60u, self) != 0u && callU32(0x02ae3464u, self) != 0u) {
        if (((flags >> 10u) & 1u) == 0u) {
            callVoid(0x02af8f60u, self);
            callVoid(0x02ae2cfcu, self);
            return;
        }
        if (callU32(0x02ae2b90u, self) != 0u) {
            callVoid(0x02ae2c74u, self);
        }
        return;
    }

    if (callU32(readU32(readPtr(self + 0x0cu) + 0x74u), self) == 0u &&
        ((readU8(self + 0x02u) >> 2u) & 1u) == 0u) {
        callVoid(0x02af8f60u, self);
    }
}

u32 checkLinkedTargetAlive_02202010(u8* self) {
    if (readS32(readPtr(self + 0x18u)) < 0) {
        if (readU8(self + 0x48u) != 0u) {
            return 0u;
        }
    } else if (readGuestF32(0x10051b78u) < readF32(self + 0x58u)) {
        return 0u;
    }

    if (callU32(0x02953518u, readPtr(self + 0x00u), 0u, 0u, 0u) == 0u &&
        callU32(0x02953484u, readPtr(self + 0x00u), 0u, 0u, 0u) == 0u) {
        return 0u;
    }

    const u8* linkSlot = callPtr(0x02201b18u, self);
    if (callU32(0x0378da88u, linkSlot) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, linkSlot, {0x10485cd8u, 0x10485cdcu, 0x10051a80u});
    const u32 alive = callU32(0x030e0f04u, link);
    callVoid(0x031f9d70u, link, 2u);
    return alive != 0u ? 1u : 0u;
}

u8* constructBreathAttackEnemyBattle_026a487c(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x160u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x0252deacu, self, arg);
    writeU32(self + 0x0cu, 0x1010d2d4u);

    u8* block = self + 0x60u;
    writeU32(block + 0x00u, 0u);
    writeU32(block + 0x04u, 0u);
    writeU32(block + 0x08u, 0u);
    writeSafeString(block + 0x0cu, kEmptyStringAddr);
    writeU32(block + 0x14u, 0u);
    writeU32(block + 0x18u, 0u);
    writeU32(block + 0x1cu, 0u);
    writeSafeString(block + 0x20u, kEmptyStringAddr);

    callVoid(0x02b12098u, self + 0x88u);

    u8* sub = self + 0x12cu;
    writeU32(sub + 0x00u, 0u);
    writeU32(sub + 0x04u, 0u);
    writeU32(sub + 0x08u, 0u);
    writeU32(sub + 0x0cu, 0u);
    writeU32(sub + 0x10u, 0x1010d110u);
    writeU8(sub + 0x14u, 0u);
    writeU32(sub + 0x10u, 0x101b21bcu);

    const u32 initVal = readGuestU32(0x1010d1a0u);
    writeU32(self + 0x144u, initVal);
    writeU32(self + 0x148u, initVal);
    writeU32(self + 0x14cu, initVal);

    callVoid(0x04211384u, self + 0x150u, 0x10u);
    writeU32(self + 0x150u, 0u);
    writeU32(self + 0x154u, 0u);
    writeU32(self + 0x158u, 0u);
    writeU32(self + 0x15cu, 0u);
    return self;
}

void configureEnemyAlertMode_027c4d04(u8* self, s32 altMode, s32 forceOverride) {
    u8* target = readPtr(self + 0x00u);
    if (!checkActorRtti(target, {0x104868f4u, 0x104868f8u, 0x1013194cu})) {
        target = nullptr;
    }
    const u8* cfg = readPtr(readPtr(self + 0x00u) + 0x404u);
    if (target == nullptr || cfg == nullptr) {
        return;
    }

    callVoid(0x0294c5ccu, readPtr(self + 0x00u), 1u);
    writeU8(target + 0xb84u, 1u);
    writeU32(target + 0xb34u, readU32(target + 0xb34u) & 0xfffffeffu);
    u8* anchorMgr = readPtr(readPtr(self + 0x00u) + 0x38cu);
    if (anchorMgr != nullptr) {
        callVoid(0x0317f700u, anchorMgr, 2u);
    }

    u32 nextMode = 0u;
    if (forceOverride == 0) {
        nextMode = (altMode == 0) ? readU32(cfg + 0xf4u) : readU32(cfg + 0xf0u);
    } else {
        nextMode = readU32(cfg + 0xf8u);
    }

    if (nextMode < 3u) {
        if (nextMode == 1u) {
            writeU8(target + 0xb84u, 0u);
            writeU32(target + 0xba4u, 1u);
            return;
        }
        if (nextMode != 2u) {
            writeU32(target + 0xba4u, nextMode);
            return;
        }
        callVoid(0x0294c5ccu, readPtr(self + 0x00u), 0u);
        writeU8(target + 0xb84u, 0u);
        if (anchorMgr != nullptr) {
            callVoid(0x0317f7bcu, anchorMgr, 2u);
            writeU32(target + 0xba4u, 2u);
            return;
        }
        writeU32(target + 0xba4u, 2u);
        return;
    }

    if (nextMode != 3u) {
        if (nextMode == 5u) {
            writeU32(target + 0xb34u, readU32(target + 0xb34u) & 0xffffff7fu);
            if (anchorMgr != nullptr) {
                callVoid(0x0317f7bcu, anchorMgr, 2u);
                writeU32(target + 0xba4u, 5u);
                return;
            }
            writeU32(target + 0xba4u, 5u);
            return;
        }
        if (nextMode != 6u) {
            writeU32(target + 0xba4u, nextMode);
            return;
        }
        writeU8(target + 0xb84u, 0u);
    }

    writeU32(target + 0xb34u, readU32(target + 0xb34u) | 0x100u);
    writeU32(target + 0xba4u, nextMode);
}

u8* createSimpleAction_020388f0(u8* ownerArg, u8* heap) {
    u8* obj = callPtr(0x0308e5a0u, 0x48u, heap, 4u);
    if (obj == nullptr) {
        return nullptr;
    }

    initCommonActionBase(obj, ownerArg);
    writeU32(obj + 0x0cu, 0x101a9d58u);
    writeU32(obj + 0x10u, readGuestU32(0x100072acu));
    writeU32(obj + 0x18u, 0u);
    writeU32(obj + 0x1cu, 0u);
    writeU32(obj + 0x14u, 0u);
    writeU32(obj + 0x20u, 0u);

    initCommonLinkHelper(obj + 0x24u, 0x100071e4u, 0x10007254u);
    return obj;
}

u32 checkTargetInRangeAndFlag_0289e7f4(u8* self) {
    u8* actor = readPtr(self + 0x00u);
    if (!checkActorRtti(actor, {0x104867bcu, 0x104867b8u, 0x101527d0u})) {
        return 0u;
    }

    u8* sub = callPtr(0x0294e3b8u, actor);
    if (sub == nullptr || callU32(0x03396390u, sub) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> posBuf;
    u8* pos = posBuf.ptr()->data();
    copyActorPos(pos, actor);
    u8* targetPos = callPtr(0x0294e940u, actor);
    const f32 dist = callF32(0x03c6fd44u, pos, targetPos);

    const u8* entry = getActorParamEntry(actor, 3u);
    if (entry != nullptr && readU8(entry + 0x4cu) != 0u && readF32(readPtr(self + 0xd4u)) <= dist &&
        dist <= readF32(readPtr(self + 0xd8u)) && callU32(0x0294f8a4u, actor, 0u) != 0u) {
        return 1u;
    }
    return 0u;
}

void resolveBehaviorSlotPtrs_02af31b8(u8* self, u8* outSlotA, u8* outSlotB, u32 filterArg) {
    const u16 activeFlags = readU16(self + 0x08u);
    u32 idx = 0u;
    u16 maskBit = 0u;

    if (((activeFlags >> 2u) & 1u) != 0u) {
        idx = 1u;
        maskBit = readU16(self + 0x0au) & 2u;
    } else if (((activeFlags >> 3u) & 1u) != 0u) {
        idx = 2u;
        maskBit = readU16(self + 0x0au) & 4u;
    } else if (((activeFlags >> 4u) & 1u) != 0u) {
        idx = 3u;
        maskBit = readU16(self + 0x0au) & 8u;
    } else if (((activeFlags >> 6u) & 1u) != 0u) {
        idx = 4u;
        maskBit = readU16(self + 0x0au) & 0x10u;
    } else if (((readU16(self + 0x0au) >> 6u) & 1u) != 0u &&
               callU32(0x03672a34u, readGuestPtr(0x1047be88u), filterArg) != 0u) {
        idx = 6u;
        maskBit = readU16(self + 0x0au) & 0x40u;
    } else {
        idx = 0u;
        if (callU32(readU32(readPtr(self + 0x04u) + 0x24u), self) == 0u) {
            maskBit = readU16(self + 0x0au) & 1u;
        } else {
            writePtr(outSlotB + 0x04u, self + 0x3ccu);
            writeU32(outSlotB + 0x00u, 0x10u);
            maskBit = readU16(self + 0x0au) & 1u;
        }
    }

    u8* resolved = self + 0x0cu;
    if (maskBit != 0u && idx < 7u) {
        resolved += idx * 0xc0u;
    }
    writePtr(outSlotA + 0x04u, resolved);
    writeU32(outSlotA + 0x00u, 0x10u);
}

u8* createActionWithIndices_0248fdbc(u8* ownerArg, u8* heap) {
    u8* obj = callPtr(0x0308e5a0u, 0x44u, heap, 4u);
    if (obj == nullptr) {
        return nullptr;
    }

    initCommonActionBase(obj, ownerArg);
    writeU32(obj + 0x18u, 0xffffffffu);
    writeU32(obj + 0x14u, 0xffffffffu);
    writeU32(obj + 0x0cu, 0x101ab248u);
    writeU32(obj + 0x10u, 0xffffffffu);
    writeU8(obj + 0x1cu, 0u);

    initCommonLinkHelper(obj + 0x20u, 0x100c28ccu, 0x100c28fcu);
    return obj;
}

u8* createActionWithFlagA_024756fc(u8* ownerArg, u8* heap) {
    u8* obj = callPtr(0x0308e5a0u, 0x48u, heap, 4u);
    if (obj == nullptr) {
        return nullptr;
    }

    initCommonActionBase(obj, ownerArg);
    writeU8(obj + 0x10u, 0u);
    writeU32(obj + 0x0cu, 0x101a9c34u);

    initCommonLinkHelper(obj + 0x14u, 0x100bf424u, 0x100bf494u);
    writeU32(obj + 0x3cu, 0u);
    writeU32(obj + 0x40u, 0u);
    writeU32(obj + 0x38u, 0u);
    writeU32(obj + 0x44u, 0u);
    return obj;
}

u8* createActionWithFlagB_02485c3c(u8* ownerArg, u8* heap) {
    u8* obj = callPtr(0x0308e5a0u, 0x48u, heap, 4u);
    if (obj == nullptr) {
        return nullptr;
    }

    initCommonActionBase(obj, ownerArg);
    writeU8(obj + 0x10u, 0u);
    writeU32(obj + 0x0cu, 0x101ab154u);

    initCommonLinkHelper(obj + 0x14u, 0x100c1d94u, 0x100c1e14u);
    writeU32(obj + 0x3cu, 0u);
    writeU32(obj + 0x40u, 0u);
    writeU32(obj + 0x38u, 0u);
    writeU32(obj + 0x44u, 0u);
    return obj;
}

u32 evaluateTargetBehavior_02ae0f6c(u8* self, u8* ctx) {
    u8* actor = readPtr(self + 0x04u);
    botw::GuestLocal<std::array<u8, 4>> flagBuf;
    u8* flagPtr = flagBuf.ptr()->data();
    writeU8(flagPtr, 0u);

    if (callU32(0x02ae0becu, self, ctx, flagPtr) == 0u) {
        writeU32(ctx + 0x0cu, 0u);
        return 0u;
    }

    u8* target = callPtr(readU32(readPtr(actor + 0xe8u) + 0x30cu), actor);
    const u32 mode = readU32(ctx + 0x00u);
    if (mode > 1u) {
        if (mode == 2u) {
            if (callU32(0x02ae0bbcu, self) != 0u ||
                (callU32(0x02ae0e1cu, self) != 0u &&
                 (readU32(readPtr(target + 0x14u) + 0x19cu) & 1u) != 0u &&
                 (readU8(target + 0x86u) & 1u) != 1u &&
                 (static_cast<s32>(readU8(target + 0x148u)) < readS32(ctx + 0x04u) ||
                  readU8(target + 0x148u) < 3u))) {
                if (readU8(flagPtr) == 0u) {
                    writeU32(ctx + 0x0cu, 3u);
                }
                return 1u;
            }
        } else if (mode < 4u) {
            if (callU32(0x02ae0e8cu, self) != 0u) {
                return 1u;
            }
        } else {
            if (mode != 4u) {
                return 1u;
            }
            if (callU32(0x02ae0efcu, self) != 0u &&
                ((readU32(readPtr(target + 0x14u) + 0x19cu) >> 3u) & 1u) != 0u &&
                ((readU8(target + 0x86u) >> 2u) & 1u) != 1u) {
                return 1u;
            }
        }
        writeU32(ctx + 0x0cu, 2u);
    }

    return 1u;
}

u32 checkActorCarryOrHitState_02425420(u8* self) {
    u8* actor = readPtr(self + 0x00u);
    if ((readU8(self + 0x54u) != 0u || readU8(self + 0x55u) == 0u) &&
        callU32(0x03394870u, actor, 0x72d6e7a4u) != 0u) {
        return 0u;
    }

    u8* holder = nullptr;
    u8* paramObj = callPtr(0x037966a8u, actor);
    if (paramObj == nullptr) {
        u8* sub = readPtr(actor + 0xf4u);
        if (sub != nullptr) {
            holder = readPtr(sub + 0x64u);
        }
    } else {
        holder = callPtr(0x0344e75cu, paramObj);
    }

    if (holder != nullptr && readU32(holder + 0x08u) != 0u) {
        botw::GuestLocal<std::array<u8, 0x10u>> iterBuf;
        u8* iter = iterBuf.ptr()->data();
        callVoid(0x034cefacu, iter, holder + 0x34u, readU32(holder + 0x08u));
        if (readPtr(iter + 0x00u) != readPtr(iter + 0x08u)) {
            return 1u;
        }
    }

    u8* subObj = callPtr(0x02b62bc8u, actor);
    if (subObj != nullptr) {
        u8* vres = callPtr(readU32(readPtr(subObj + 0x1cu) + 0x44u), subObj);
        if (callU32(0x02b726f0u, vres) != 0u) {
            return 1u;
        }
    }

    if (callU32(0x02c1b5c4u, actor, 0u) != 0u || callU32(0x02c1b6c0u, actor, 0u) != 0u ||
        callU32(0x02c1b38cu, actor, 0u) != 0u) {
        return 1u;
    }
    return 0u;
}

u32 checkActorPackFlags_0270bb40(u8* self) {
    u8* actor = readPtr(self + 0x00u);
    if (!checkActorRtti(actor, {0x104867bcu, 0x104867b8u, 0x1011ae08u})) {
        return 0u;
    }

    const u8* entryA = getActorParamEntry(actor, 3u);
    if (entryA != nullptr && readU8(entryA + 0x8cu) != 0u) {
        return 1u;
    }
    const u8* entryB = getActorParamEntry(actor, 3u);
    if (entryB != nullptr && readU8(entryB + 0x9cu) != 0u) {
        return 1u;
    }
    const u8* entryC = getActorParamEntry(actor, 3u);
    if (entryC != nullptr && readU8(entryC + 0x2cu) != 0u) {
        return 1u;
    }
    return 0u;
}

void triggerAttackBodyByMode_02829e68(u8* self, s32 altMode) {
    u8* actor = readPtr(self + 0x00u);
    u8* bodyKey = callPtr(0x02c1960cu);
    callVoid(readU32(readPtr(bodyKey + 0x04u) + 0x1cu), bodyKey);
    u8* body = callPtr(0x037a7f44u, actor, readPtr(bodyKey + 0x00u), guestPtr(0x1013fc40u));
    if (body == nullptr) {
        return;
    }

    if (callU32(0x03485c18u, body) == 0u) {
        callVoid(0x03486cd4u, body, actor + 0x1f8u, 1u);
    }

    const u8* subMgr = callPtr(0x027fe888u, self);
    s32 atkPower = (subMgr != nullptr) ? static_cast<s32>(readF32(subMgr + 0x34cu)) : 0;
    if (altMode != 0) {
        atkPower = (subMgr != nullptr) ? static_cast<s32>(readF32(subMgr + 0x350u)) : 0;
    }

    u8* atkMgr = callPtr(0x02c199c0u, actor);
    const u8* entry = getActorParamEntry(actor, 8u);
    callVoid(0x02c14f90u, atkMgr, 0x2000u, 2u, static_cast<u32>(atkPower), 1u, 1u,
             readU32(entry + 0x6cu), 0xffffffffu, 0u, 1u, 0xffffffffu, readGuestF32(0x1013fb58u));
    callVoid(0x02c199ecu, body, 0u);
    callVoid(0x02c19d74u, body, actor, 0u);
}

void releaseLinkedActor_027d9c50(u8* self) {
    const u8* linkSlot = self + 0x24u;
    if (callU32(0x0378da88u, linkSlot) != 0u) {
        botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
        u8* link = linkBuf.ptr()->data();
        resolveActorBaseLink(link, linkSlot, {0x10485cd8u, 0x10485cdcu, 0x10134110u});
        if (callU32(0x030e0f04u, link) != 0u) {
            callVoid(0x030e5958u, link, readPtr(self + 0x00u), 0u);
            callVoid(0x030e0c88u, link, 0u);
        }
        callVoid(0x031f9d70u, link, 2u);
    }
    callVoid(0x0378da14u, linkSlot);
}

void getSlot28ActorPos_025317e0(u8* self, u8* outVec) {
    resolveActorBaseLinkToVec3(readPtr(self + 0x28u), outVec, 0x100d7824u);
}

void getSlot38ActorPos_029771fc(u8* self, u8* outVec) {
    resolveActorBaseLinkToVec3(readPtr(self + 0x38u), outVec, 0x101727b0u);
}

u32 checkActorTagOrAlias_02aa6f40(u8* actor, u8* tag) {
    if (actor == nullptr) {
        return 0u;
    }
    if (callU32(0x033945f8u, actor, tag) != 0u) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 0x60u>> stackBuf;
    u8* base = stackBuf.ptr()->data();
    u8* resolvedNamePtr = base + 0x00u;
    u8* aliasStr = base + 0x04u;
    u8* strObj = base + 0x0cu;
    u8* strBuf = base + 0x18u;

    writePtr(strObj + 0x00u, strBuf);
    writeU32(strObj + 0x04u, kBufferedSafeStringVtable);
    writeU32(strObj + 0x08u, 0x40u);
    callVoid(0x030b0fbcu, strObj);
    writeU8(readPtr(strObj + 0x00u), readGuestU8(kEmptyStringAddr));
    writeU32(strObj + 0x04u, 0x101a0de4u);

    const u32 ok = callU32(0x0339c5c4u, strObj, actor + 0x04u);
    u8* mgr = readGuestPtr(0x1046ca84u);
    if (ok != 0u && mgr != nullptr) {
        writeU32(resolvedNamePtr, 0u);
        callVoid(readU32(readPtr(strObj + 0x04u) + 0x1cu), strObj);
        callVoid(0x0310f1a0u, mgr, resolvedNamePtr, readPtr(strObj + 0x00u));
        if (readU32(resolvedNamePtr) != 0u) {
            writeSafeString(aliasStr, readU32(resolvedNamePtr));
            return callU32(0x033947ccu, aliasStr, tag);
        }
    }
    return 0u;
}

void enterActionOff_02340264(u8* self) {
    u8* actor = readPtr(self + 0x00u);
    if (readU8(readPtr(self + 0x24u)) != readGuestU8(kEmptyStringAddr)) {
        callVoid(readU32(readPtr(self + 0x28u) + 0x1cu), self + 0x24u);
        callVoid(0x037946f0u, self, readPtr(self + 0x24u), readU8(readPtr(self + 0x20u)),
                 readU32(readPtr(self + 0x14u)), readU32(readPtr(self + 0x18u)),
                 readGuestF32(0x100894f4u));
    }

    const u32 mode = readU32(readPtr(self + 0x10u));
    if (mode == 0u) {
        callVoid(0x0339a0c4u, actor);
    } else if (mode == 1u) {
        callVoid(0x0339a1acu, actor);
    } else if (mode < 3u) {
        callVoid(0x0339a208u, actor);
    } else if (mode == 3u) {
        callVoid(0x0339a1acu, actor);
        callVoid(0x0339a208u, actor);
    }

    if (readU8(readPtr(self + 0x1cu)) != 0u) {
        callVoid(0x0379a9fcu, actor, 0u);
    }
    writeU8(self + 0x0bu, readU8(self + 0x0bu) | 4u);
}

u32 checkLinkedActorFlag_026c36e8(u8* self) {
    const u8* linkSlot = callPtr(0x0294e3b8u, readPtr(self + 0x00u));
    if (linkSlot == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, linkSlot, {0x10485cd8u, 0x10485cdcu, 0x101110a0u});
    const u32 res = callU32(0x030e7bf0u, link);
    callVoid(0x031f9d70u, link, 2u);
    return res;
}

void resetTrackedActorAtBf0_02488b20(u8* self, u32 arg) {
    if (self == nullptr) {
        return;
    }

    const u8* linkSlot = callPtr(0x031271f0u, self + 0xbf0u, arg);
    if (callU32(0x0378da88u, linkSlot) == 0u) {
        return;
    }

    const u8* resolvedSlot = callPtr(0x031271f0u, self + 0xbf0u, arg);
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, resolvedSlot, {0x10485cd8u, 0x10485cdcu, 0x100c1d4cu});
    callVoid(0x030e0bd0u, link, 0u);
    callVoid(0x031f9d70u, link, 2u);
}

void triggerAttackBodyDefault_02829cac(u8* self) {
    u8* actor = readPtr(self + 0x00u);
    u8* bodyKey = callPtr(0x02c1960cu);
    callVoid(readU32(readPtr(bodyKey + 0x04u) + 0x1cu), bodyKey);
    u8* body = callPtr(0x037a7f44u, actor, readPtr(bodyKey + 0x00u), guestPtr(0x1013fc28u));
    if (body == nullptr) {
        return;
    }

    if (callU32(0x03485c18u, body) == 0u) {
        callVoid(0x03486cd4u, body, actor + 0x1f8u, 1u);
    }

    u8* atkMgr = callPtr(0x02c199c0u, actor);
    const u8* entryA = getActorParamEntry(actor, 8u);
    const u8* entryB = getActorParamEntry(actor, 8u);
    const u8* entryC = getActorParamEntry(actor, 8u);
    callVoid(0x02c14f90u, atkMgr, 0x2000u, 2u, readU32(entryA + 0x2cu), readU32(entryB + 0x4cu), 0u,
             readU32(entryC + 0x6cu), 0xffffffffu, 0u, 1u, 0xffffffffu, readGuestF32(0x1013fb58u));
    callVoid(0x02c199ecu, body, 0u);
    callVoid(0x02c19d74u, body, actor, 0u);
}

u32 checkLinkedSlot7ccFlag_02050c74(u8* self) {
    if (callU32(0x0379f2a0u, self) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, self + 0x7ccu, {0x10485cd8u, 0x10485cdcu, 0x1000909cu});
    const u32 res = callU32(0x030e0facu, link);
    callVoid(0x031f9d70u, link, 2u);
    return res;
}

u8* getActorSubNameOrEmpty_0269b408(u8* actor, s32 idx) {
    if (checkActorRtti(actor, {0x104867bcu, 0x104867b8u, 0x1010bd20u})) {
        u8* subActor = callPtr(0x0294d734u, actor, idx);
        if (subActor != nullptr) {
            const u8* holder = readPtr(readPtr(subActor + 0x39cu) + 0x78u);
            const u8* entries = readPtr(holder + 0x244u);
            if (0x14u < readU32(holder + 0x240u)) {
                entries += 0x14u * 4u;
            }
            u8* entry = readPtr(entries);
            if (entry != nullptr) {
                if (idx == 0) {
                    return entry + 0x40u;
                }
                if (idx == 1) {
                    return entry + 0x54u;
                }
                if (idx == 2) {
                    return entry + 0x68u;
                }
            }
        }
    }
    return guestPtr(kEmptyCStringAddr);
}

void triggerTimedEventAndFlags_02afcbe4(u8* self) {
    if (callU32(0x02afcbb4u, self) == 0u || readU8(self + 0x10u) != 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x14u>> argBuf;
    u8* arg = argBuf.ptr()->data();
    writeU32(arg + 0x00u, 4u);
    writeU32(arg + 0x04u, callU32(0x02afcb80u, self));
    writeU32(arg + 0x08u, 4u);
    writeU32(arg + 0x0cu, 0x80u);
    writeU32(arg + 0x10u, 0xffffffffu);
    callVoid(0x02af8df4u, self, arg);

    u8* actor = readPtr(self + 0x04u);
    if (checkActorRtti(actor, {0x10488f34u, 0x10488f38u, 0x101a9c00u}) &&
        ((readU16(actor + 0xec8u) >> 4u) & 1u) == 0u) {
        const u32 flags = readU32(actor + 0xea4u);
        if (((flags >> 10u) & 1u) == 0u) {
            if (((flags >> 3u) & 1u) != 0u) {
                writeU32(actor + 0xea4u, flags | 0x40000u);
            } else {
                writeU16(actor + 0xec8u, readU16(actor + 0xec8u) | 0x300u);
            }
        }
    }

    if (callU32(0x0383f634u, self + 0x38u) == 0u) {
        callVoid(0x0383e968u, readPtr(self + 0x04u), guestPtr(0x101a9c10u), 2u, self + 0x38u);
    }
}

u32 bindModelCallbackAndParam_020515b0(u8* self) {
    u8* obj =
        callPtr(0x037a7f44u, readPtr(self + 0x00u), guestPtr(0x1000928cu), guestPtr(0x10009284u));
    if (!checkObjRtti(obj, {0x10486ce0u, 0x10486cdcu, 0x1000918cu})) {
        obj = nullptr;
    }
    writePtr(self + 0x24u, obj);
    callVoid(0x03798804u, readPtr(self + 0x00u), self + 0x08u);

    u8* mgr = readPtr(readPtr(self + 0x00u) + 0x3a0u);
    if (mgr != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> strBuf;
        writeSafeString(strBuf.ptr()->data(), 0x10009280u);
        const u32 idx = callU32(0x034bc874u, mgr, strBuf.ptr()->data());
        if (static_cast<s32>(idx) < 0) {
            return 1u;
        }
        u8* entry = nullptr;
        if (idx < readU32(mgr + 0x3cu)) {
            entry = readPtr(readPtr(mgr + 0x44u) + idx * 4u);
        }
        if (entry != nullptr) {
            writePtr(entry + 0x3cu, self + 0x28u);
        }
    }
    return 1u;
}

s32 calcMaxHp_0249f7c8(u8* actor) {
    s32 baseHp = 0;
    if (callU32(readU32(readPtr(actor + 0xe8u) + 0x6dcu), actor) == 0u) {
        const u8* entry = getActorParamEntry(actor, 8u);
        baseHp = readS32(entry + 0x2cu);
    } else if (callU32(0x0249f404u, actor) == 0u) {
        const u8* entry = getActorParamEntry(actor, 8u);
        baseHp = readS32(entry + 0x2cu) + callS32(0x02e1a1b0u, 0u);
    } else {
        const u8* entry = getActorParamEntry(actor, 0x13u);
        baseHp = readS32(entry + 0x3cu);
        if (baseHp < 1) {
            const u8* fallbackEntry = getActorParamEntry(actor, 8u);
            baseHp = readS32(fallbackEntry + 0x2cu) + callS32(0x02e1a1b0u, 0u);
        }
    }

    const s32 bonus = ((readU32(actor + 0xae0u) & 1u) != 0u) ? readS32(actor + 0xae4u) : 0;
    return baseHp + bonus;
}

u32 copyWeaponParamName_024a1978(u8* actor, u8* outStr) {
    if (callU32(readU32(readPtr(actor + 0xe8u) + 0x4ecu), actor) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x10u>> nameBuf;
    u8* name = nameBuf.ptr()->data();
    callVoid(0x0378dca0u, name);

    if (callU32(0x0317251cu, readGuestPtr(0x1046ce48u), name) != 0u &&
        callU32(0x033969b8u, name) != 0u) {
        u8* ownName = actor + 0x788u;
        if (callU32(0x0378da88u, ownName) != 0u) {
            if (callU32(0x0378daccu, ownName, name) != 0u) {
                callVoid(0x0378dc60u, outStr, name);
                callVoid(0x0378da14u, name);
                return 1u;
            }
            if (callU32(0x033969b8u, ownName) != 0u) {
                callVoid(0x0378dc60u, outStr, ownName);
                callVoid(0x0378da14u, name);
                return 1u;
            }
        }
    }

    callVoid(0x0378da14u, name);
    return 0u;
}

void deactivateLinkedActorAt1c_02a0e684(u8* self) {
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    const u8* linkSlot = self + 0x1cu;

    if (readS32(linkSlot + 0x04u) == -1) {
        initActorBaseLink(link);
        callVoid(0x031f9dc0u, link, 0u);
        callVoid(0x031f9d70u, link, 2u);
        return;
    }

    const u32 acquired =
        resolveActorBaseLink(link, linkSlot, {0x10485cd8u, 0x10485cdcu, 0x10186c50u});
    if (acquired != 0u && callU32(0x030e0facu, link) != 0u) {
        callVoid(0x030e0bd0u, link, 0u);
    }
    callVoid(0x031f9d70u, link, 2u);
}

} // namespace uking

BOTW_EXPORT(0x026ce404, &uking::checkRayHitSpecialBody_026ce404);
BOTW_EXPORT(0x02727b48, &uking::tryPathFindToAnchor_02727b48);
BOTW_EXPORT(0x022a2b4c, &uking::updateVelocityXlinkAndSound_022a2b4c);
BOTW_EXPORT(0x02673e08, &uking::evalLinkedEnemyHazard_02673e08);
BOTW_EXPORT(0x02020170, &uking::createActionOrStub_02020170);
BOTW_EXPORT(0x0256e6dc, &uking::updateGlobalSyncManager_0256e6dc);
BOTW_EXPORT(0x02a028a4, &uking::constructObj_02a028a4);
BOTW_EXPORT(0x02ae44ac, &uking::updateMultiModeBehavior_02ae44ac);
BOTW_EXPORT(0x02202010, &uking::checkLinkedTargetAlive_02202010);
BOTW_EXPORT(0x026a487c, &uking::constructBreathAttackEnemyBattle_026a487c);
BOTW_EXPORT(0x027c4d04, &uking::configureEnemyAlertMode_027c4d04);
BOTW_EXPORT(0x020388f0, &uking::createSimpleAction_020388f0);
BOTW_EXPORT(0x0289e7f4, &uking::checkTargetInRangeAndFlag_0289e7f4);
BOTW_EXPORT(0x02af31b8, &uking::resolveBehaviorSlotPtrs_02af31b8);
BOTW_EXPORT(0x0248fdbc, &uking::createActionWithIndices_0248fdbc);
BOTW_EXPORT(0x024756fc, &uking::createActionWithFlagA_024756fc);
BOTW_EXPORT(0x02485c3c, &uking::createActionWithFlagB_02485c3c);
BOTW_EXPORT(0x02ae0f6c, &uking::evaluateTargetBehavior_02ae0f6c);
BOTW_EXPORT(0x02425420, &uking::checkActorCarryOrHitState_02425420);
BOTW_EXPORT(0x0270bb40, &uking::checkActorPackFlags_0270bb40);
BOTW_EXPORT(0x02829e68, &uking::triggerAttackBodyByMode_02829e68);
BOTW_EXPORT(0x027d9c50, &uking::releaseLinkedActor_027d9c50);
BOTW_EXPORT(0x025317e0, &uking::getSlot28ActorPos_025317e0);
BOTW_EXPORT(0x029771fc, &uking::getSlot38ActorPos_029771fc);
BOTW_EXPORT(0x02aa6f40, &uking::checkActorTagOrAlias_02aa6f40);
BOTW_EXPORT(0x02340264, &uking::enterActionOff_02340264);
BOTW_EXPORT(0x026c36e8, &uking::checkLinkedActorFlag_026c36e8);
BOTW_EXPORT(0x02488b20, &uking::resetTrackedActorAtBf0_02488b20);
BOTW_EXPORT(0x02829cac, &uking::triggerAttackBodyDefault_02829cac);
BOTW_EXPORT(0x02050c74, &uking::checkLinkedSlot7ccFlag_02050c74);
BOTW_EXPORT(0x0269b408, &uking::getActorSubNameOrEmpty_0269b408);
BOTW_EXPORT(0x02afcbe4, &uking::triggerTimedEventAndFlags_02afcbe4);
BOTW_EXPORT(0x020515b0, &uking::bindModelCallbackAndParam_020515b0);
BOTW_EXPORT(0x0249f7c8, &uking::calcMaxHp_0249f7c8);
BOTW_EXPORT(0x024a1978, &uking::copyWeaponParamName_024a1978);
BOTW_EXPORT(0x02a0e684, &uking::deactivateLinkedActorAt1c_02a0e684);
