#include <array>
#include <cstring>

#include "botw/abi.h"
#include "botw/types.h"

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_02b25470 {

constexpr u32 kSegmentStride = 0x238u;
constexpr u32 kMtxSize = 48u;
constexpr u32 kSegmentCount = 35u;
constexpr u32 kRingCapacity = 420u;
constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kIdentityMtxAddr = 0x10549864u;
constexpr u32 kDefaultVecAddr = 0x10549e00u;
constexpr u32 kBoneCtrlVtableAddr = 0x101ac01cu;
constexpr u32 kSafeStringDtorAddr = 0x02b2555cu;
constexpr u32 kHeapMgrGlobalAddr = 0x1046c8b0u;

constexpr u32 kOneAltConstAddr = 0x101abdc8u;
constexpr u32 kBoneMtxPairBAddr = 0x101abdd4u;
constexpr u32 kBoneMtxPairAAddr = 0x101abddcu;
constexpr u32 kBoneMtxPairCAddr = 0x101abde4u;
constexpr u32 kSampleStepDivAddr = 0x101abfd4u;

constexpr u32 kHeadBoneNameAddr = 0x101abfa4u;
constexpr u32 kNeckBoneNameAddr = 0x101abe64u;
constexpr u32 kTailBoneNameAddr = 0x101abe18u;

constexpr std::array<u32, kSegmentCount> kSegmentBoneNameAddrs = {
    0x101abe20u, 0x101abe28u, 0x101abe30u, 0x101abe38u, 0x101abe40u, 0x101abe48u, 0x101abe50u,
    0x101abe58u, 0x101abe6cu, 0x101abe78u, 0x101abe84u, 0x101abe90u, 0x101abe9cu, 0x101abea8u,
    0x101abeb4u, 0x101abec0u, 0x101abeccu, 0x101abed8u, 0x101abee4u, 0x101abef0u, 0x101abefcu,
    0x101abf08u, 0x101abf14u, 0x101abf20u, 0x101abf2cu, 0x101abf38u, 0x101abf44u, 0x101abf50u,
    0x101abf5cu, 0x101abf68u, 0x101abf74u, 0x101abf80u, 0x101abf8cu, 0x101abf98u, 0x101abe60u,
};

struct Vec3fGuest {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};

struct Mtx34Guest {
    std::array<botw::be<u32>, 12> words;
};

struct SafeStringGuest {
    botw::be<u32> cstr;
    botw::be<u32> vtable;
};

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline void writeGuestU8(u8* ptr, u8 val) { *ptr = val; }

inline u16 readGuestU16(const u8* ptr) {
    return reinterpret_cast<const botw::be<u16>*>(ptr)->get();
}

inline void writeGuestU16(u8* ptr, u16 val) { reinterpret_cast<botw::be<u16>*>(ptr)->set(val); }

inline s16 readGuestS16(const u8* ptr) {
    return reinterpret_cast<const botw::be<s16>*>(ptr)->get();
}

inline u32 readGuestU32(const u8* ptr) {
    return reinterpret_cast<const botw::be<u32>*>(ptr)->get();
}

inline u32 readGuestU32(u32 addr) { return botw::guest_to_host<const botw::be<u32>>(addr)->get(); }

inline void writeGuestU32(u8* ptr, u32 val) { reinterpret_cast<botw::be<u32>*>(ptr)->set(val); }

inline s32 readGuestS32(const u8* ptr) {
    return reinterpret_cast<const botw::be<s32>*>(ptr)->get();
}

inline void writeGuestS32(u8* ptr, s32 val) { reinterpret_cast<botw::be<s32>*>(ptr)->set(val); }

inline f32 readGuestF32(const u8* ptr) {
    return reinterpret_cast<const botw::be<f32>*>(ptr)->get();
}

inline f32 readGuestF32(u32 addr) { return botw::guest_to_host<const botw::be<f32>>(addr)->get(); }

inline void writeGuestF32(u8* ptr, f32 val) { reinterpret_cast<botw::be<f32>*>(ptr)->set(val); }

inline u8* readGuestPtr(const u8* ptr) { return botw::guest_to_host<u8>(readGuestU32(ptr)); }

inline u8* readGuestPtr(u32 addr) { return botw::guest_to_host<u8>(readGuestU32(addr)); }

inline void writeGuestPtr(u8* ptr, const void* val) {
    writeGuestU32(ptr, botw::host_to_guest(val));
}

inline u8* getSegmentPtr(u8* self, u32 index, u32 byteOffset) {
    const u32 count = readGuestU32(addGuestOffset(self, 0x768u));
    u8* base = readGuestPtr(addGuestOffset(self, 0x76cu));
    return (index < count) ? addGuestOffset(base, byteOffset) : base;
}

inline void writeBoneMatrixPreset(u8* dst) {
    const u8* pairA = botw::guest_to_host<const u8>(kBoneMtxPairAAddr);
    const u8* pairB = botw::guest_to_host<const u8>(kBoneMtxPairBAddr);
    const u8* pairC = botw::guest_to_host<const u8>(kBoneMtxPairCAddr);
    std::memcpy(dst, pairA, 8u);
    std::memcpy(addGuestOffset(dst, 8u), pairB, 8u);
    std::memcpy(addGuestOffset(dst, 16u), pairC, 8u);
    std::memcpy(addGuestOffset(dst, 24u), pairB, 8u);
    std::memcpy(addGuestOffset(dst, 32u), pairB, 8u);
    std::memcpy(addGuestOffset(dst, 40u), pairA, 8u);
}

inline void pushRingMatrix(u8* self, const Mtx34Guest* mtx) {
    const s32 count = readGuestS32(addGuestOffset(self, 0x10u));
    const s32 cap = readGuestS32(addGuestOffset(self, 0x08u));
    if (count > 0) {
        s32 lastIdx = readGuestS32(addGuestOffset(self, 0x0cu)) + count - 1;
        if (lastIdx >= cap)
            lastIdx -= cap;
        u8* ringBuf = readGuestPtr(addGuestOffset(self, 0x04u));
        u8* lastElem = addGuestOffset(ringBuf, static_cast<u32>(lastIdx * 48));
        if (botw::abi::call<s32>(0x02b25578u, lastElem, mtx) != 0)
            return;
    }

    if (count < cap) {
        const s32 head = readGuestS32(addGuestOffset(self, 0x0cu));
        const s32 capNow = readGuestS32(addGuestOffset(self, 0x08u));
        s32 writeIdx = head + count;
        writeGuestS32(addGuestOffset(self, 0x10u), count + 1);
        if (writeIdx >= capNow)
            writeIdx -= capNow;
        u8* ringBuf = readGuestPtr(addGuestOffset(self, 0x04u));
        botw::abi::call<void>(0x03c6fe5cu, mtx,
                              addGuestOffset(ringBuf, static_cast<u32>(writeIdx * 48)));
        return;
    }

    if (count > 0) {
        const s32 nextHead = readGuestS32(addGuestOffset(self, 0x0cu)) + 1;
        const s32 capNow = readGuestS32(addGuestOffset(self, 0x08u));
        writeGuestS32(addGuestOffset(self, 0x0cu), nextHead);
        const s32 countNow = readGuestS32(addGuestOffset(self, 0x10u));
        if (nextHead >= capNow)
            writeGuestS32(addGuestOffset(self, 0x0cu), 0);
        const s32 newCount = countNow - 1;
        writeGuestS32(addGuestOffset(self, 0x10u), newCount);
        if (newCount < capNow) {
            const s32 head2 = readGuestS32(addGuestOffset(self, 0x0cu));
            const s32 cap2 = readGuestS32(addGuestOffset(self, 0x08u));
            s32 writeIdx = head2 + newCount;
            writeGuestS32(addGuestOffset(self, 0x10u), newCount + 1);
            if (writeIdx >= cap2)
                writeIdx -= cap2;
            u8* ringBuf = readGuestPtr(addGuestOffset(self, 0x04u));
            botw::abi::call<void>(0x03c6fe5cu, mtx,
                                  addGuestOffset(ringBuf, static_cast<u32>(writeIdx * 48)));
        }
    }
}

} // namespace detail_02b25470
#endif

bool initDragonBodySegments(u8* self, u8* actor, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02b25470;
    const u16 initFlags = readGuestU16(addGuestOffset(self, 0x840u));
    if (((initFlags >> 2) & 1u) != 0u)
        return false;

    botw::GuestLocal<SafeStringGuest> tailName;
    tailName.ptr()->cstr.set(kTailBoneNameAddr);
    tailName.ptr()->vtable.set(kSafeStringVtable);

    botw::GuestLocal<std::array<SafeStringGuest, kSegmentCount>> boneNames;
    for (u32 i = 0; i < kSegmentCount; ++i) {
        boneNames.ptr()->at(i).cstr.set(kSegmentBoneNameAddrs[i]);
        boneNames.ptr()->at(i).vtable.set(kSafeStringVtable);
    }

    writeGuestPtr(self, actor);

    u8* segHeap = heap;
    if (segHeap == nullptr)
        segHeap = botw::abi::call<u8*>(0x030aa1acu, readGuestPtr(kHeapMgrGlobalAddr));
    u8* segHeapVtable = readGuestPtr(addGuestOffset(segHeap, 0x0cu));
    u8* segBuf = botw::abi::call<u8*>(readGuestU32(addGuestOffset(segHeapVtable, 0x34u)), segHeap,
                                      kSegmentCount * kSegmentStride, 4u);

    if (segBuf != nullptr) {
        const f32 oneVal = readGuestF32(kOneAltConstAddr);
        const u8* identMtx = botw::guest_to_host<const u8>(kIdentityMtxAddr);
        const u8* defaultVec = botw::guest_to_host<const u8>(kDefaultVecAddr);
        for (u32 i = 0; i < kSegmentCount; ++i) {
            u8* seg = addGuestOffset(segBuf, i * kSegmentStride);
            if (seg != nullptr) {
                botw::abi::call<void>(0x02b84574u, seg);
                writeGuestU32(addGuestOffset(seg, 0x0cu), kBoneCtrlVtableAddr);
                std::memcpy(addGuestOffset(seg, 0x6cu), identMtx, kMtxSize);
                std::memcpy(addGuestOffset(seg, 0x9cu), defaultVec, 12u);
                std::memcpy(addGuestOffset(seg, 0xa8u), identMtx, kMtxSize);
                std::memcpy(addGuestOffset(seg, 0xd8u), identMtx, kMtxSize);
                std::memcpy(addGuestOffset(seg, 0x108u), identMtx, kMtxSize);
                writeGuestF32(addGuestOffset(seg, 0x13cu), oneVal);
                writeGuestF32(addGuestOffset(seg, 0x138u), oneVal);
                writeGuestU8(addGuestOffset(seg, 0x68u), 1u);
                botw::abi::call<void>(0x039886b4u, addGuestOffset(seg, 0x140u));
            }
        }
        writeGuestPtr(addGuestOffset(self, 0x76cu), segBuf);
        writeGuestU32(addGuestOffset(self, 0x768u), kSegmentCount);
    } else {
        segBuf = readGuestPtr(addGuestOffset(self, 0x76cu));
    }

    if (segBuf != nullptr) {
        u8* model = readGuestPtr(addGuestOffset(actor, 0x330u));
        if (model != nullptr) {
            botw::GuestLocal<SafeStringGuest> lookupName;
            botw::GuestLocal<SafeStringGuest> bindName;

            lookupName.ptr()->cstr.set(kHeadBoneNameAddr);
            lookupName.ptr()->vtable.set(kSafeStringVtable);
            if (botw::abi::call<s32>(0x0398863cu, addGuestOffset(self, 0x1ecu), model,
                                     lookupName.ptr()) != 0) {
                bindName.ptr()->cstr.set(kHeadBoneNameAddr);
                bindName.ptr()->vtable.set(kSafeStringVtable);
                botw::abi::call<void>(0x02b846c8u, addGuestOffset(self, 0x0a8u), bindName.ptr());
                writeBoneMatrixPreset(addGuestOffset(self, 0x208u));
            }

            botw::abi::call<void>(0x02b1e2e8u, self, botw::guest_to_host<u8>(kIdentityMtxAddr));

            lookupName.ptr()->cstr.set(kNeckBoneNameAddr);
            lookupName.ptr()->vtable.set(kSafeStringVtable);
            if (botw::abi::call<s32>(0x0398863cu, addGuestOffset(self, 0x424u), model,
                                     lookupName.ptr()) != 0) {
                bindName.ptr()->cstr.set(kNeckBoneNameAddr);
                bindName.ptr()->vtable.set(kSafeStringVtable);
                botw::abi::call<void>(0x02b846c8u, addGuestOffset(self, 0x2e0u), bindName.ptr());
                writeBoneMatrixPreset(addGuestOffset(self, 0x440u));
            }

            if (botw::abi::call<s32>(0x0398863cu, addGuestOffset(self, 0x674u), model,
                                     tailName.ptr()) != 0) {
                botw::abi::call<void>(0x02b846c8u, addGuestOffset(self, 0x530u), tailName.ptr());
                writeBoneMatrixPreset(addGuestOffset(self, 0x690u));
            }

            for (u32 i = 0; i < kSegmentCount; ++i) {
                const u32 byteOffset = i * kSegmentStride;
                SafeStringGuest* namePtr = &boneNames.ptr()->at(i);
                u8* seg = getSegmentPtr(self, i, byteOffset);
                if (botw::abi::call<s32>(0x0398863cu, addGuestOffset(seg, 0x144u), model,
                                         namePtr) != 0) {
                    u8* segBind = getSegmentPtr(self, i, byteOffset);
                    botw::abi::call<void>(0x02b846c8u, segBind, namePtr);
                    u8* segMtx = getSegmentPtr(self, i, byteOffset);
                    writeBoneMatrixPreset(addGuestOffset(segMtx, 0x160u));
                }
            }

            botw::abi::call<void>(0x02b1f138u, self);

            u8* ringHeap = heap;
            if (ringHeap == nullptr)
                ringHeap = botw::abi::call<u8*>(0x030aa1acu, readGuestPtr(kHeapMgrGlobalAddr));
            u8* ringHeapVtable = readGuestPtr(addGuestOffset(ringHeap, 0x0cu));
            u8* ringBuf = botw::abi::call<u8*>(readGuestU32(addGuestOffset(ringHeapVtable, 0x34u)),
                                               ringHeap, kRingCapacity * kMtxSize, 4u);
            if (ringBuf != nullptr) {
                writeGuestPtr(addGuestOffset(self, 0x04u), ringBuf);
                writeGuestU32(addGuestOffset(self, 0x0cu), 0u);
                writeGuestU32(addGuestOffset(self, 0x08u), kRingCapacity);
                writeGuestU32(addGuestOffset(self, 0x10u), 0u);
                const u16 flags = readGuestU16(addGuestOffset(self, 0x840u));
                writeGuestU16(addGuestOffset(self, 0x840u), static_cast<u16>(flags | 4u));
                botw::abi::call<void>(0x0420cd64u, boneNames.ptr()->data(), kSegmentCount, 8u,
                                      kSafeStringDtorAddr, 0u, 0u);
                return true;
            }
        }
    }

    botw::abi::call<void>(0x0420cd64u, boneNames.ptr()->data(), kSegmentCount, 8u,
                          kSafeStringDtorAddr, 0u, 0u);
    return false;
#else
    (void)self;
    (void)actor;
    (void)heap;
    return false;
#endif
}

void rebuildDragonHistoryFromBones(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02b25470;
    u8* actor = readGuestPtr(self);
    u8* model = readGuestPtr(addGuestOffset(actor, 0x330u));
    if (model != nullptr) {
        const f32 baseX = readGuestF32(addGuestOffset(actor, 0x204u));
        const f32 baseY = readGuestF32(addGuestOffset(actor, 0x214u));
        const f32 baseZ = readGuestF32(addGuestOffset(actor, 0x224u));

        const s32 segCountInit = readGuestS32(addGuestOffset(self, 0x768u));
        if (segCountInit > 0) {
            for (u32 i = 0; i < static_cast<u32>(segCountInit); ++i) {
                u8* seg = getSegmentPtr(self, i, i * kSegmentStride);
                const s16 boneIdx = readGuestS16(addGuestOffset(seg, 0x140u));
                if (boneIdx != -1 && readGuestS16(addGuestOffset(seg, 0x142u)) != -1) {
                    const u32 boneIdxU = static_cast<u32>(static_cast<s32>(boneIdx));
                    u8* boneEntry = nullptr;
                    if (boneIdxU < readGuestU32(addGuestOffset(model, 0x1cu))) {
                        u8* boneTable = readGuestPtr(addGuestOffset(model, 0x24u));
                        boneEntry = readGuestPtr(addGuestOffset(boneTable, boneIdxU * 4u));
                    }
                    u8* boneObj = readGuestPtr(boneEntry);
                    u8* boneVtable = readGuestPtr(addGuestOffset(boneObj, 0x74u));
                    botw::abi::call<void>(readGuestU32(addGuestOffset(boneVtable, 0x74u)), boneObj,
                                          addGuestOffset(seg, 0x1c0u));
                }
            }
        }

        const u32 segCountU = readGuestU32(addGuestOffset(self, 0x768u));
        writeGuestU32(addGuestOffset(self, 0x10u), 0u);
        writeGuestU32(addGuestOffset(self, 0x0cu), 0u);

        const s32 lastSeg = static_cast<s32>(segCountU) - 1;
        if (lastSeg >= 0) {
            botw::GuestLocal<Vec3fGuest> endPos;
            botw::GuestLocal<Vec3fGuest> startPos;
            botw::GuestLocal<Vec3fGuest> interpPos;
            botw::GuestLocal<Mtx34Guest> ringMtx;

            s32 segIdx = lastSeg;
            u32 byteOffset = static_cast<u32>(lastSeg) * kSegmentStride;
            u32 prevIdx = static_cast<u32>(lastSeg - 1);
            for (u32 rem = segCountU; rem > 0u; --rem) {
                for (u32 step = 0; step < 30u; ++step) {
                    const f32 t = static_cast<f32>(static_cast<f64>(static_cast<s32>(step))) /
                                  readGuestF32(kSampleStepDivAddr);
                    const u32 curCount = readGuestU32(addGuestOffset(self, 0x768u));
                    u8* segBase = readGuestPtr(addGuestOffset(self, 0x76cu));

                    if (segIdx == 0) {
                        endPos.ptr()->x.set(baseX);
                        endPos.ptr()->y.set(baseY);
                        endPos.ptr()->z.set(baseZ);
                    } else {
                        u8* prevSeg = (prevIdx < curCount)
                                          ? addGuestOffset(segBase, byteOffset - kSegmentStride)
                                          : segBase;
                        endPos.ptr()->x.set(readGuestF32(addGuestOffset(prevSeg, 0x1ccu)));
                        endPos.ptr()->y.set(readGuestF32(addGuestOffset(prevSeg, 0x1dcu)));
                        endPos.ptr()->z.set(readGuestF32(addGuestOffset(prevSeg, 0x1ecu)));
                    }

                    u8* startSeg = (static_cast<u32>(segIdx) < curCount)
                                       ? addGuestOffset(segBase, byteOffset)
                                       : segBase;
                    startPos.ptr()->x.set(readGuestF32(addGuestOffset(startSeg, 0x1ccu)));
                    startPos.ptr()->y.set(readGuestF32(addGuestOffset(startSeg, 0x1dcu)));
                    startPos.ptr()->z.set(readGuestF32(addGuestOffset(startSeg, 0x1ecu)));

                    botw::abi::call<void>(0x02b1e438u, interpPos.ptr(), startPos.ptr(),
                                          endPos.ptr(), t);

                    u8* matSeg = getSegmentPtr(self, static_cast<u32>(segIdx), byteOffset);
                    std::memcpy(ringMtx.ptr(), addGuestOffset(matSeg, 0x1c0u), kMtxSize);
                    u8* mtxBytes = reinterpret_cast<u8*>(ringMtx.ptr());
                    writeGuestF32(addGuestOffset(mtxBytes, 12u), interpPos.ptr()->x.get());
                    writeGuestF32(addGuestOffset(mtxBytes, 28u), interpPos.ptr()->y.get());
                    writeGuestF32(addGuestOffset(mtxBytes, 44u), interpPos.ptr()->z.get());

                    pushRingMatrix(self, ringMtx.ptr());
                }

                byteOffset -= kSegmentStride;
                --segIdx;
                --prevIdx;
            }
        }

        botw::GuestLocal<Mtx34Guest> tailMtx;
        std::memcpy(tailMtx.ptr(), addGuestOffset(self, 0x690u), kMtxSize);
        pushRingMatrix(self, tailMtx.ptr());
    }

    writeGuestF32(addGuestOffset(self, 0x7acu), readGuestF32(kOneAltConstAddr));
    botw::abi::call<void>(0x02b1f024u, self);
#else
    (void)self;
#endif
}

} // namespace uking

BOTW_EXPORT(0x02b1f2e0, &uking::initDragonBodySegments);
BOTW_EXPORT(0x02b246c4, &uking::rebuildDragonHistoryFromBones);
