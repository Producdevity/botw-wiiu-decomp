// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gsys {

namespace detail_gsysUnit039b9ed4 {

#if BOTW_GUEST_LAYOUT

constexpr u32 kFloatZeroSceneAddr = 0x1034bd6cu;
constexpr u32 kFloatZeroAreaAddr = 0x1034c278u;
constexpr u32 kFloatNegMaxAddr = 0x1034c5d0u;
constexpr u32 kFloatPosMaxAddr = 0x1034c5d4u;
constexpr u32 kFloatHalfAddr = 0x1034c5d8u;

constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kPassNameDepthSilhouetteAddr = 0x1034be28u;
constexpr u32 kPassNameXluDepthFillAddr = 0x1034be44u;
constexpr u32 kPassNameMainModelAddr = 0x1034be58u;
constexpr u32 kPassNameAfterDepthSilhouetteAddr = 0x1034be70u;
constexpr u32 kPassNameXluSealAddr = 0x1034be9cu;

constexpr u32 kEnvRttiBaseAddr = 0x1034bcbcu;
constexpr u32 kGlobalDrawMgrAddr = 0x1047e3f0u;
constexpr u32 kEnvRttiCacheAAddr = 0x104973c8u;
constexpr u32 kEnvRttiInitAAddr = 0x104973ccu;
constexpr u32 kEnvRttiCacheBAddr = 0x104973d0u;
constexpr u32 kEnvRttiInitBAddr = 0x104973d4u;
constexpr u32 kEnvTypeIdxPtrAAddr = 0x10597824u;
constexpr u32 kEnvTypeIdxPtrBAddr = 0x10597828u;

constexpr u32 kFaceCandCtorAddr = 0x039afdd4u;
constexpr u32 kFaceCandCompareAddr = 0x039b000cu;

u32 toGuestAddr(const void* ptr) { return botw::host_to_guest(ptr); }

u8* toHostPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

u32 readGuestU32(u32 addr) { return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr)); }

s32 readGuestS32(u32 addr) { return static_cast<s32>(readGuestU32(addr)); }

u16 readGuestU16(u32 addr) { return static_cast<u16>(*botw::guest_to_host<botw::be<u16>>(addr)); }

s16 readGuestS16(u32 addr) { return static_cast<s16>(readGuestU16(addr)); }

u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

void writeGuestU32(u32 addr, u32 value) { *botw::guest_to_host<botw::be<u32>>(addr) = value; }

void writeGuestF32(u32 addr, f32 value) { writeGuestU32(addr, std::bit_cast<u32>(value)); }

u32 negF32Bits(u32 bits) { return bits ^ 0x80000000u; }

u32 ppcSlw(u32 value, u32 shift) {
    return ((shift & 0x20u) != 0u) ? 0u : (value << (shift & 0x1fu));
}

u32 lookupEnvObject(u32 selfAddr, s32 envIndex, u32 typeIdxPtrAddr, u32 rttiCacheAddr,
                    u32 rttiInitAddr) {
    const u32 typeIdx = static_cast<u32>(static_cast<s32>(readGuestS16(typeIdxPtrAddr)));
    u32 objAddr = 0u;
    if (envIndex >= 0) {
        const u32 groupCount = readGuestU32(selfAddr + 0x41fcu);
        const u32 groupTable = readGuestU32(selfAddr + 0x4200u);
        const u32 groupEntry = (typeIdx < groupCount) ? (groupTable + typeIdx * 4u) : groupTable;
        const u32 groupSize = static_cast<u32>(readGuestU16(groupEntry + 2u));
        if (envIndex < static_cast<s32>(groupSize)) {
            const u32 groupStart = static_cast<u32>(readGuestU16(groupEntry));
            const u32 flatIdx = groupStart + static_cast<u32>(envIndex);
            u32 slotAddr = 0u;
            if (flatIdx < readGuestU32(selfAddr + 0x4204u)) {
                slotAddr = readGuestU32(selfAddr + 0x4208u) + flatIdx * 4u;
            }
            objAddr = readGuestU32(slotAddr);
        }
    }

    if (readGuestU32(rttiInitAddr) == 0u) {
        writeGuestU32(rttiCacheAddr, kEnvRttiBaseAddr);
        writeGuestU32(rttiInitAddr, 1u);
    }

    if (objAddr != 0u) {
        const u32 vtable = readGuestU32(objAddr + 0x18u);
        const u32 rttiFn = readGuestU32(vtable + 0x4cu);
        if (botw::abi::call<u32>(rttiFn, toHostPtr(objAddr), toHostPtr(rttiCacheAddr)) == 0u) {
            objAddr = 0u;
        }
    }
    return objAddr;
}

#endif

} // namespace detail_gsysUnit039b9ed4

void renderSceneView039a9d8c(u8* self, u8* drawCtx, u32 viewIdx) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)drawCtx;
    (void)viewIdx;
#else
    using namespace detail_gsysUnit039b9ed4;

    const u32 selfAddr = toGuestAddr(self);
    u32 viewAddr = readGuestU32(selfAddr + 0x9cu);
    if (viewIdx < readGuestU32(selfAddr + 0x98u)) {
        viewAddr += viewIdx * 0x244u;
    }
    if ((readGuestU8(viewAddr + 0x204u) & 1u) == 0u) {
        return;
    }

    u32 overrideCfgAddr = 0u;
    if (botw::abi::call<u32>(0x039a5f88u, toHostPtr(selfAddr)) != 0u) {
        overrideCfgAddr = readGuestU32(selfAddr + 0x41e4u);
    }
    botw::abi::call<void>(0x039b1200u, toHostPtr(selfAddr + 0x2b28u), drawCtx, toHostPtr(viewAddr),
                          toHostPtr(overrideCfgAddr));

    botw::GuestLocal<std::array<u8, 0x78>> stackBuf{};
    const u32 localBase = toGuestAddr(stackBuf.ptr()->data());
    bool didMainPass = false;
    bool didEnvPass = false;
    writeGuestU32(localBase + 0x00u, 0x20000000u);
    const u32 targetMgrAddr = readGuestU32(selfAddr + 0x2d18u);

    botw::abi::call<void>(0x0399c200u, toHostPtr(viewAddr), drawCtx, 0u);
    if (botw::abi::call<u32>(0x039b31e8u, toHostPtr(selfAddr + 0x2b28u), toHostPtr(viewAddr)) ==
        0u) {
        botw::abi::call<void>(0x039dfea0u, toHostPtr(selfAddr + 0x1240u), drawCtx,
                              toHostPtr(viewAddr));
    }
    botw::abi::call<void>(0x039d6e68u, toHostPtr(selfAddr + 0x3bd0u), drawCtx, toHostPtr(viewAddr));
    botw::abi::call<void>(0x039a9d28u, toHostPtr(selfAddr), drawCtx,
                          static_cast<u32>(readGuestU8(viewAddr)), 0u);

    if (botw::abi::call<u32>(0x039b13d8u, toHostPtr(selfAddr + 0x2b28u), drawCtx,
                             toHostPtr(viewAddr)) != 0u) {
        botw::abi::call<void>(0x039b1574u, toHostPtr(selfAddr + 0x2b28u), drawCtx,
                              toHostPtr(viewAddr));
        botw::abi::call<void>(0x039b16d0u, toHostPtr(selfAddr + 0x2b28u), drawCtx,
                              toHostPtr(viewAddr));
        botw::abi::call<void>(0x039a9d28u, toHostPtr(selfAddr), drawCtx,
                              static_cast<u32>(readGuestU8(viewAddr)), 2u);
        if (readGuestU8(readGuestU32(selfAddr + 0xa0u) + 0x5c0u) != 0u) {
            botw::abi::call<void>(0x039b17b4u, toHostPtr(selfAddr + 0x2b28u), drawCtx,
                                  toHostPtr(viewAddr));
        }
        botw::abi::call<void>(0x039b19e4u, toHostPtr(selfAddr + 0x2b28u), drawCtx,
                              toHostPtr(viewAddr));
        botw::abi::call<void>(0x039a9d28u, toHostPtr(selfAddr), drawCtx,
                              static_cast<u32>(readGuestU8(viewAddr)), 3u);

        if (botw::abi::call<u32>(0x039b31e8u, toHostPtr(selfAddr + 0x2b28u), toHostPtr(viewAddr)) !=
            0u) {
            if (readGuestU8(readGuestU32(selfAddr + 0xa0u) + 0x600u) != 0u) {
                botw::abi::call<void>(0x039b1bc4u, toHostPtr(selfAddr + 0x2b28u), drawCtx,
                                      toHostPtr(viewAddr));
            }
            botw::abi::call<void>(0x039b1f60u, toHostPtr(selfAddr + 0x2b28u), drawCtx,
                                  toHostPtr(viewAddr), toHostPtr(selfAddr + 0x3bd0u));
            botw::abi::call<void>(0x039a9d28u, toHostPtr(selfAddr), drawCtx,
                                  static_cast<u32>(readGuestU8(viewAddr)), 4u);
            botw::abi::call<void>(0x039dfea0u, toHostPtr(selfAddr + 0x1240u), drawCtx,
                                  toHostPtr(viewAddr));
            botw::abi::call<void>(0x039e03d4u, toHostPtr(selfAddr + 0x1240u), drawCtx,
                                  toHostPtr(viewAddr), toHostPtr(targetMgrAddr));
            didEnvPass = true;
            botw::abi::call<void>(0x039b2150u, toHostPtr(selfAddr + 0x2b28u), drawCtx,
                                  toHostPtr(viewAddr), toHostPtr(selfAddr + 0x1240u));
            botw::abi::call<void>(0x039e086cu, toHostPtr(selfAddr + 0x1240u), toHostPtr(viewAddr));
            botw::abi::call<void>(0x039a9d28u, toHostPtr(selfAddr), drawCtx,
                                  static_cast<u32>(readGuestU8(viewAddr)), 6u);
            botw::abi::call<void>(0x039b22a0u, toHostPtr(selfAddr + 0x2b28u), drawCtx,
                                  toHostPtr(viewAddr));

            const u32 globalDrawMgr = readGuestU32(kGlobalDrawMgrAddr);
            if (readGuestU8(readGuestU32(globalDrawMgr + 0x14u) + 5u) != 0u &&
                ((readGuestU8(viewAddr + 0x205u) >> 1u) & 1u) != 0u) {
                botw::abi::call<void>(0x039fdcd0u, toHostPtr(globalDrawMgr), drawCtx,
                                      toHostPtr(readGuestU32(viewAddr + 0x20cu)), 2u);
            }
            didMainPass = true;
        } else {
            botw::abi::call<void>(0x039a9d28u, toHostPtr(selfAddr), drawCtx,
                                  static_cast<u32>(readGuestU8(viewAddr)), 1u);
            if (readGuestU8(readGuestU32(selfAddr + 0xa0u) + 0x600u) != 0u) {
                botw::abi::call<void>(0x039b1ce8u, toHostPtr(selfAddr + 0x2b28u), drawCtx,
                                      toHostPtr(viewAddr), 0u);
            }
            botw::abi::call<void>(0x039a9d28u, toHostPtr(selfAddr), drawCtx,
                                  static_cast<u32>(readGuestU8(viewAddr)), 7u);
            botw::abi::call<void>(0x039b2480u, toHostPtr(selfAddr + 0x2b28u), drawCtx,
                                  toHostPtr(viewAddr));
            didMainPass = true;
        }
    } else if (botw::abi::call<u32>(0x039b1574u, toHostPtr(selfAddr + 0x2b28u), drawCtx,
                                    toHostPtr(viewAddr)) != 0u) {
        botw::abi::call<void>(0x039a9d28u, toHostPtr(selfAddr), drawCtx,
                              static_cast<u32>(readGuestU8(viewAddr)), 7u);
        botw::abi::call<void>(0x039b2480u, toHostPtr(selfAddr + 0x2b28u), drawCtx,
                              toHostPtr(viewAddr));
        didMainPass = true;
    }

    botw::abi::call<void>(0x039a9d28u, toHostPtr(selfAddr), drawCtx,
                          static_cast<u32>(readGuestU8(viewAddr)), 8u);

    if (didMainPass) {
        if (!didEnvPass) {
            botw::abi::call<void>(0x039cfa10u, toHostPtr(selfAddr + 0x28d8u), drawCtx,
                                  toHostPtr(viewAddr), toHostPtr(targetMgrAddr),
                                  toHostPtr(selfAddr + 0x1240u));
        }

        const u32 envViewId = static_cast<u32>(readGuestU8(viewAddr));
        if (botw::abi::call<u32>(0x039ddfc4u, toHostPtr(selfAddr + 0x1240u)) != 0u &&
            (readGuestU32(selfAddr + 0x1688u) & ppcSlw(1u, envViewId)) != 0u) {
            const u32 slotIdx = static_cast<u32>(readGuestU8(viewAddr));
            u32 slotAddr = readGuestU32(selfAddr + 0x15f8u);
            if (slotIdx < readGuestU32(selfAddr + 0x15f4u)) {
                slotAddr += slotIdx * 0x122cu;
            }
            botw::abi::call<void>(0x03b15768u, toHostPtr(slotAddr + 0x274u));
        }

        botw::abi::call<void>(0x039d74c8u, toHostPtr(selfAddr + 0x3bd0u), drawCtx,
                              toHostPtr(viewAddr), toHostPtr(targetMgrAddr));
        botw::abi::call<void>(0x039a9d28u, toHostPtr(selfAddr), drawCtx,
                              static_cast<u32>(readGuestU8(viewAddr)), 9u);
        botw::abi::call<void>(0x039d6434u, toHostPtr(selfAddr + 0x3bd0u), drawCtx,
                              toHostPtr(viewAddr), toHostPtr(targetMgrAddr));
        botw::abi::call<void>(0x03a05278u, toHostPtr(targetMgrAddr),
                              static_cast<u32>(readGuestU8(viewAddr)), 0x20000u);
        botw::abi::call<void>(0x039a9d28u, toHostPtr(selfAddr), drawCtx,
                              static_cast<u32>(readGuestU8(viewAddr)), 10u);

        if (botw::abi::call<u32>(0x039d3bbcu, toHostPtr(selfAddr + 0x3bd0u)) != 0u) {
            const u32 tableAddr = readGuestU32(selfAddr + 0x3f64u);
            const u32 slotIdx = static_cast<u32>(readGuestU8(viewAddr));
            u32 elemAddr = readGuestU32(tableAddr + 0x14u);
            if (slotIdx < readGuestU32(tableAddr + 0x10u)) {
                elemAddr += slotIdx * 0xc64u;
            }
            botw::abi::call<void>(0x039d6f24u, toHostPtr(selfAddr + 0x3bd0u), drawCtx,
                                  toHostPtr(viewAddr), toHostPtr(targetMgrAddr),
                                  toHostPtr(elemAddr + 0x30cu));
        }

        if (((readGuestU32(viewAddr + 0x228u) >> 9u) & 1u) == 0u) {
            botw::abi::call<void>(0x03a05278u, toHostPtr(targetMgrAddr),
                                  static_cast<u32>(readGuestU8(viewAddr)), 4u);
        }

        if (!didEnvPass) {
            botw::abi::call<void>(0x039e03d4u, toHostPtr(selfAddr + 0x1240u), drawCtx,
                                  toHostPtr(viewAddr), toHostPtr(targetMgrAddr));
        }
        botw::abi::call<void>(0x039e09b0u, toHostPtr(selfAddr + 0x1240u), drawCtx,
                              toHostPtr(viewAddr), toHostPtr(targetMgrAddr));

        if (readGuestU8(readGuestU32(selfAddr + 0xa0u) + 0x520u) != 0u) {
            botw::abi::call<void>(0x039d15f0u, toHostPtr(selfAddr + 0x28d8u), drawCtx,
                                  toHostPtr(viewAddr), toHostPtr(targetMgrAddr),
                                  toHostPtr(selfAddr + 0x1240u));
            const u32 slotIdx = static_cast<u32>(readGuestU8(viewAddr));
            const u32 objAddr = readGuestU32(selfAddr + 0x15c8u);
            u32 elemAddr = readGuestU32(objAddr + 0x194u);
            if (slotIdx < readGuestU32(objAddr + 0x190u)) {
                elemAddr += slotIdx * 0x1708u;
            }
            botw::abi::call<void>(0x039d1cbcu, toHostPtr(selfAddr + 0x28d8u), drawCtx, slotIdx,
                                  toHostPtr(targetMgrAddr), toHostPtr(objAddr),
                                  toHostPtr(elemAddr + 0x1610u));
        }

        botw::abi::call<void>(0x039d66c0u, toHostPtr(selfAddr + 0x3bd0u), drawCtx,
                              toHostPtr(viewAddr));
        botw::abi::call<void>(0x039a9d28u, toHostPtr(selfAddr), drawCtx,
                              static_cast<u32>(readGuestU8(viewAddr)), 11u);

        if (botw::abi::call<u32>(0x039b318cu, toHostPtr(selfAddr + 0x2b28u), toHostPtr(viewAddr)) !=
            0u) {
            botw::abi::call<void>(0x039b2528u, toHostPtr(selfAddr + 0x2b28u), drawCtx,
                                  toHostPtr(viewAddr));
            botw::abi::call<void>(0x039a9d28u, toHostPtr(selfAddr), drawCtx,
                                  static_cast<u32>(readGuestU8(viewAddr)), 12u);
            botw::abi::call<void>(0x039b2594u, toHostPtr(selfAddr + 0x2b28u), drawCtx,
                                  toHostPtr(viewAddr));
            botw::abi::call<void>(0x039a9d28u, toHostPtr(selfAddr), drawCtx,
                                  static_cast<u32>(readGuestU8(viewAddr)), 13u);
            botw::abi::call<void>(0x039b2600u, toHostPtr(selfAddr + 0x2b28u), drawCtx,
                                  toHostPtr(viewAddr));
        }
    }

    botw::abi::call<void>(0x0399c200u, toHostPtr(viewAddr), drawCtx, 0u);

    if (readGuestU8(readGuestU32(selfAddr + 0xa0u) + 0x590u) != 0u) {
        if (((readGuestU32(selfAddr + 0x46e8u) >> 16u) & 1u) != 0u) {
            writeGuestU32(localBase + 0x00u, readGuestU32(localBase + 0x00u) | 0x200u);
        }
        writeGuestU32(localBase + 0x18u, kSafeStringVtableAddr);
        writeGuestU32(localBase + 0x14u, kPassNameMainModelAddr);
        const u32 targetElem = botw::abi::call<u32>(0x039bd5ccu, toHostPtr(viewAddr), 0u);
        botw::abi::call<void>(0x0399c334u, toHostPtr(localBase + 0x3cu),
                              toHostPtr(localBase + 0x14u), targetElem,
                              toHostPtr(localBase + 0x00u), 0u, 0u, 0u, 0x20u, 0xffffu);
        writeGuestU32(localBase + 0x70u, 1u);
        botw::abi::call<void>(0x0399be9cu, toHostPtr(viewAddr), drawCtx,
                              toHostPtr(localBase + 0x3cu));
    }

    if (didEnvPass) {
        botw::abi::call<void>(0x039b2684u, toHostPtr(selfAddr + 0x2b28u), toHostPtr(viewAddr),
                              toHostPtr(selfAddr + 0x3bd0u));
    }
    botw::abi::call<void>(0x039b2800u, toHostPtr(selfAddr + 0x2b28u), drawCtx, toHostPtr(viewAddr));

    if (readGuestU8(readGuestU32(selfAddr + 0xa0u) + 0x5b0u) != 0u) {
        writeGuestU32(localBase + 0x20u, kSafeStringVtableAddr);
        writeGuestU32(localBase + 0x04u, 1u);
        writeGuestU32(localBase + 0x1cu, kPassNameDepthSilhouetteAddr);
        botw::abi::call<void>(0x039bd64cu, toHostPtr(viewAddr), drawCtx,
                              toHostPtr(localBase + 0x1cu), 0u, toHostPtr(localBase + 0x04u), 0u,
                              3u, 0u, 2u, 0xffffu);
    }

    if (readGuestU8(readGuestU32(selfAddr + 0xa0u) + 0x590u) != 0u) {
        writeGuestU32(localBase + 0x28u, kSafeStringVtableAddr);
        writeGuestU32(localBase + 0x08u, 3u);
        writeGuestU32(localBase + 0x24u, kPassNameAfterDepthSilhouetteAddr);
        botw::abi::call<void>(0x039bd64cu, toHostPtr(viewAddr), drawCtx,
                              toHostPtr(localBase + 0x24u), 0u, toHostPtr(localBase + 0x08u), 0u,
                              0u, 0u, 0x20u, 0xffffu);
    }

    if (readGuestU8(readGuestU32(selfAddr + 0xa0u) + 0x600u) != 0u) {
        writeGuestU32(localBase + 0x30u, kSafeStringVtableAddr);
        writeGuestU32(localBase + 0x0cu, 0x10u);
        writeGuestU32(localBase + 0x2cu, kPassNameXluDepthFillAddr);
        botw::abi::call<void>(0x039bd64cu, toHostPtr(viewAddr), drawCtx,
                              toHostPtr(localBase + 0x2cu), 1u, toHostPtr(localBase + 0x0cu), 0u,
                              0u, 0u, 0x20u, 0xffffu);
    }

    if (!didMainPass) {
        botw::abi::call<void>(0x039b2324u, toHostPtr(selfAddr + 0x2b28u), drawCtx,
                              toHostPtr(viewAddr));
    }

    if (readGuestU8(readGuestU32(selfAddr + 0xa0u) + 0x5c0u) != 0u) {
        writeGuestU32(localBase + 0x38u, kSafeStringVtableAddr);
        writeGuestU32(localBase + 0x34u, kPassNameXluSealAddr);
        writeGuestU32(localBase + 0x10u, 0x100u);
        botw::abi::call<void>(0x039bd64cu, toHostPtr(viewAddr), drawCtx,
                              toHostPtr(localBase + 0x34u), 1u, toHostPtr(localBase + 0x10u), 0u,
                              0u, 0u, 0x30u, 0xffffu);
    }

    if (botw::abi::call<u32>(0x039a5f88u, toHostPtr(selfAddr)) != 0u) {
        botw::abi::call<void>(0x039bda24u, toHostPtr(readGuestU32(selfAddr + 0x41e4u)), drawCtx,
                              toHostPtr(viewAddr));
    }

    botw::abi::call<void>(0x039b2750u, toHostPtr(selfAddr + 0x2b28u), toHostPtr(viewAddr));
    botw::abi::call<void>(0x039e0c10u, toHostPtr(selfAddr + 0x1240u), toHostPtr(viewAddr));
    botw::abi::call<void>(0x039e086cu, toHostPtr(selfAddr + 0x1240u), toHostPtr(viewAddr));
    botw::abi::call<void>(0x039a9d28u, toHostPtr(selfAddr), drawCtx,
                          static_cast<u32>(readGuestU8(viewAddr)), 0xeu);
    botw::abi::call<void>(0x039d7438u, toHostPtr(selfAddr + 0x3bd0u), drawCtx, toHostPtr(viewAddr),
                          toHostPtr(targetMgrAddr));
    botw::abi::call<void>(0x0399c200u, toHostPtr(viewAddr), drawCtx, 0u);
#endif
}

void applyEnvAreaBlend039ac09c(u8* self, u8* viewInfo) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)viewInfo;
#else
    using namespace detail_gsysUnit039b9ed4;

    const u32 selfAddr = toGuestAddr(self);
    const u32 viewAddr = toGuestAddr(viewInfo);
    if (readGuestU32(selfAddr + 0xebcu) == 0u) {
        return;
    }
    if (((readGuestU32(selfAddr + 0xec8u) >> 16u) & 1u) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x3c>> stackBuf{};
    const u32 localBase = toGuestAddr(stackBuf.ptr()->data());
    const u32 blendOutAddr = localBase + 0x00u;
    const u32 camPosAddr = localBase + 0x24u;
    const u32 camDirAddr = localBase + 0x30u;

    const u32 camAddr = readGuestU32(viewAddr + 0x0cu);
    writeGuestU32(camPosAddr + 0x00u, readGuestU32(camAddr + 0x9cu));
    writeGuestU32(camPosAddr + 0x04u, readGuestU32(camAddr + 0xacu));
    writeGuestU32(camPosAddr + 0x08u, readGuestU32(camAddr + 0xbcu));
    writeGuestU32(camDirAddr + 0x00u, negF32Bits(readGuestU32(camAddr + 0x98u)));
    writeGuestU32(camDirAddr + 0x04u, negF32Bits(readGuestU32(camAddr + 0xa8u)));
    writeGuestU32(camDirAddr + 0x08u, negF32Bits(readGuestU32(camAddr + 0xb8u)));

    const u32 cfgAddr = readGuestU32(viewAddr + 0x208u);
    s8 modeVal = static_cast<s8>(readGuestU8(cfgAddr + 0x59u));
    if (modeVal == -1) {
        modeVal = static_cast<s8>(readGuestU8(cfgAddr + 0x58u));
    }
    const u32 hasMode = (modeVal != 0) ? 1u : 0u;

    const s32 envSlot = botw::abi::call<s32>(0x039afb20u, toHostPtr(selfAddr + 0xcc8u), 2u);
    const u32 hasBlend =
        botw::abi::call<u32>(0x039afa90u, toHostPtr(selfAddr + 0xcc8u), toHostPtr(blendOutAddr),
                             toHostPtr(camPosAddr), toHostPtr(camDirAddr));

    u32 blendedValBits = 0u;
    if (hasBlend != 0u) {
        const u32 envA = botw::abi::call<u32>(0x039afbb4u, toHostPtr(selfAddr + 0xcc8u),
                                              readGuestU32(blendOutAddr + 0u), hasMode);
        const u32 envB = botw::abi::call<u32>(0x039afbb4u, toHostPtr(selfAddr + 0xcc8u),
                                              readGuestU32(blendOutAddr + 4u), hasMode);
        if (envSlot != -1) {
            botw::abi::call<void>(0x03a0a7e4u, toHostPtr(readGuestU32(viewAddr + 0x1a8u)),
                                  static_cast<u32>(envSlot), readGuestU32(envA + 8u),
                                  readGuestU32(envB + 8u), readGuestF32(blendOutAddr + 8u));
        }

        const u32 typePtrA = readGuestU32(kEnvTypeIdxPtrAAddr);
        const u32 objA1 = lookupEnvObject(selfAddr, readGuestS32(envA + 0u), typePtrA,
                                          kEnvRttiCacheAAddr, kEnvRttiInitAAddr);
        const u32 objB1 = lookupEnvObject(selfAddr, readGuestS32(envB + 0u), typePtrA,
                                          kEnvRttiCacheAAddr, kEnvRttiInitAAddr);
        const u32 mgrA = readGuestU32(selfAddr + 0x28a8u);
        if (mgrA != 0u && objA1 != 0u && objB1 != 0u) {
            botw::abi::call<void>(0x03abc14cu, toHostPtr(mgrA),
                                  static_cast<u32>(readGuestU8(viewAddr)), toHostPtr(objA1),
                                  toHostPtr(objB1), readGuestF32(blendOutAddr + 8u));
        }

        const u32 typePtrB = readGuestU32(kEnvTypeIdxPtrBAddr);
        const u32 objA2 = lookupEnvObject(selfAddr, readGuestS32(envA + 4u), typePtrB,
                                          kEnvRttiCacheBAddr, kEnvRttiInitBAddr);
        const u32 objB2 = lookupEnvObject(selfAddr, readGuestS32(envB + 4u), typePtrB,
                                          kEnvRttiCacheBAddr, kEnvRttiInitBAddr);
        const u32 mgrB = readGuestU32(selfAddr + 0x28b0u);
        if (mgrB != 0u && objA2 != 0u && objB2 != 0u) {
            botw::abi::call<void>(0x03abc14cu, toHostPtr(mgrB),
                                  static_cast<u32>(readGuestU8(viewAddr)), toHostPtr(objA2),
                                  toHostPtr(objB2), readGuestF32(blendOutAddr + 8u));
        }

        const f32 valA = readGuestF32(envA + 0x2cu);
        const f32 valB = readGuestF32(envB + 0x2cu);
        const f32 weight = readGuestF32(blendOutAddr + 8u);
        blendedValBits = std::bit_cast<u32>(std::fmaf(valB - valA, weight, valA));
    } else {
        const u32 envSingle =
            botw::abi::call<u32>(0x039afbe8u, toHostPtr(selfAddr + 0xcc8u), hasMode);
        const s32 id2 = readGuestS32(envSingle + 8u);
        if (id2 != -1 && envSlot != -1) {
            botw::abi::call<void>(0x03a0a7e4u, toHostPtr(readGuestU32(viewAddr + 0x1a8u)),
                                  static_cast<u32>(envSlot), static_cast<u32>(id2),
                                  static_cast<u32>(id2), readGuestF32(kFloatZeroSceneAddr));
        }

        const s32 idx0 = readGuestS32(envSingle + 0u);
        if (idx0 != -1) {
            const u32 obj0 = lookupEnvObject(selfAddr, idx0, readGuestU32(kEnvTypeIdxPtrAAddr),
                                             kEnvRttiCacheAAddr, kEnvRttiInitAAddr);
            const u32 mgrA = readGuestU32(selfAddr + 0x28a8u);
            if (mgrA != 0u && obj0 != 0u) {
                botw::abi::call<void>(0x03abc080u, toHostPtr(mgrA),
                                      static_cast<u32>(readGuestU8(viewAddr)), toHostPtr(obj0));
            }
        }

        const s32 idx1 = readGuestS32(envSingle + 4u);
        if (idx1 != -1) {
            const u32 obj1 = lookupEnvObject(selfAddr, idx1, readGuestU32(kEnvTypeIdxPtrBAddr),
                                             kEnvRttiCacheBAddr, kEnvRttiInitBAddr);
            const u32 mgrB = readGuestU32(selfAddr + 0x28b0u);
            if (mgrB != 0u && obj1 != 0u) {
                botw::abi::call<void>(0x03abc080u, toHostPtr(mgrB),
                                      static_cast<u32>(readGuestU8(viewAddr)), toHostPtr(obj1));
            }
        }

        blendedValBits = readGuestU32(envSingle + 0x2cu);
    }

    if (readGuestU8(selfAddr + 0x1184u) != 0u) {
        const u32 tableAddr = readGuestU32(selfAddr + 0x28c4u);
        if (tableAddr != 0u) {
            const u32 viewIdx = static_cast<u32>(readGuestU8(viewAddr));
            u32 elemAddr = readGuestU32(tableAddr + 8u);
            if (viewIdx < readGuestU32(tableAddr + 4u)) {
                elemAddr += viewIdx * 0x1a8u;
            }
            writeGuestU32(elemAddr + 0x190u, blendedValBits);
        }
    }
#endif
}

u32 findEnvAreaBlend039af3ec(u8* self, u8* outResult, const u8* queryPos) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)outResult;
    (void)queryPos;
    return 0u;
#else
    using namespace detail_gsysUnit039b9ed4;

    const u32 selfAddr = toGuestAddr(self);
    const u32 outAddr = toGuestAddr(outResult);
    const u32 posAddr = toGuestAddr(queryPos);

    botw::GuestLocal<std::array<u8, 0xb0>> stackBuf{};
    const u32 arrAddr = toGuestAddr(stackBuf.ptr()->data());
    const u32 bufHdrAddr = arrAddr + 0xa8u;

    botw::abi::call<void>(0x0420cbd8u, toHostPtr(arrAddr), 6u, 0x14u, kFaceCandCtorAddr);

    const f32 negMax = readGuestF32(kFloatNegMaxAddr);
    const f32 posMax = readGuestF32(kFloatPosMaxAddr);

    writeGuestU32(bufHdrAddr + 0u, 6u);
    writeGuestU32(bufHdrAddr + 4u, arrAddr);

    for (u32 k = 0u; k < 6u; ++k) {
        const u32 entry = arrAddr + k * 0x14u;
        const f32 initBound = (k < 3u) ? posMax : negMax;
        writeGuestF32(entry + 0x00u, initBound);
        writeGuestU32(entry + 0x04u, 0xffffffffu);
        writeGuestU32(entry + 0x08u, 0xffffffffu);
        writeGuestF32(entry + 0x0cu, initBound);
        writeGuestU32(entry + 0x10u, k);
    }

    const u32 resAddr = readGuestU32(selfAddr + 0x1f4u);
    const u32 areaCount = static_cast<u32>(readGuestU16(resAddr + 0x22u));
    if (areaCount == 0u) {
        return 0u;
    }

    bool foundAny = false;
    for (u32 idx = 0u; idx < areaCount; ++idx) {
        const u32 off14 = readGuestU32(resAddr + 0x14u);
        const u32 listBase = (off14 != 0u) ? (resAddr + 0x14u + off14) : 0u;
        const u32 itemPtr = listBase + (idx << 4u);
        const u32 off24 = readGuestU32(itemPtr + 0x24u);
        const u32 nodePtr = (off24 != 0u) ? (itemPtr + 0x24u + off24) : 0u;
        const u32 off30 = readGuestU32(nodePtr + 0x30u);
        const u32 off24b = readGuestU32(nodePtr + 0x24u);
        const u32 aabbBase = (off30 != 0u) ? (nodePtr + 0x30u + off30) : 0u;
        const u32 idxObj = (off24b != 0u) ? (nodePtr + 0x24u + off24b) : 0u;
        const u32 aabbIdx = static_cast<u32>(readGuestU16(idxObj + 0x0cu));
        const u32 aabbPtr = aabbBase + aabbIdx * 24u;

        const f32 qx = readGuestF32(posAddr + 0u);
        const f32 cx = readGuestF32(aabbPtr + 0u);
        const f32 hx = readGuestF32(aabbPtr + 12u);
        if (std::fabs(qx - cx) > hx) {
            continue;
        }

        const f32 cz = readGuestF32(aabbPtr + 8u);
        const f32 qz = readGuestF32(posAddr + 8u);
        const f32 hz = readGuestF32(aabbPtr + 20u);
        if (std::fabs(qz - cz) > hz) {
            continue;
        }

        const f32 qy = readGuestF32(posAddr + 4u);
        const f32 cy = readGuestF32(aabbPtr + 4u);
        const f32 hy = readGuestF32(aabbPtr + 16u);
        if (std::fabs(qy - cy) > hy) {
            continue;
        }

        const f32 minBounds[3] = {cx - hx, cy - hy, cz - hz};
        const f32 maxBounds[3] = {cx + hx, cy + hy, cz + hz};
        const u32 areaId = static_cast<u32>(readGuestU16(nodePtr + 0x0eu));

        for (u32 axis = 0u; axis < 3u; ++axis) {
            const u32 entry = arrAddr + (axis + 3u) * 0x14u;
            const f32 val = minBounds[axis];
            const f32 curBest = readGuestF32(entry + 0x00u);
            const u32 curBestId = readGuestU32(entry + 0x04u);
            if (curBest < val) {
                writeGuestF32(entry + 0x00u, val);
                if (curBestId != areaId) {
                    writeGuestU32(entry + 0x08u, curBestId);
                    writeGuestU32(entry + 0x04u, areaId);
                }
            } else if (curBestId != areaId) {
                if (readGuestF32(entry + 0x0cu) < val) {
                    writeGuestU32(entry + 0x08u, areaId);
                    writeGuestF32(entry + 0x0cu, val);
                }
            }
        }

        for (u32 axis = 0u; axis < 3u; ++axis) {
            const u32 entry = arrAddr + axis * 0x14u;
            const f32 val = maxBounds[axis];
            const f32 curBest = readGuestF32(entry + 0x00u);
            const u32 curBestId = readGuestU32(entry + 0x04u);
            if (curBest > val) {
                writeGuestF32(entry + 0x00u, val);
                if (curBestId != areaId) {
                    writeGuestU32(entry + 0x08u, curBestId);
                    writeGuestU32(entry + 0x04u, areaId);
                }
            } else if (curBestId != areaId) {
                if (readGuestF32(entry + 0x0cu) > val) {
                    writeGuestU32(entry + 0x08u, areaId);
                    writeGuestF32(entry + 0x0cu, val);
                }
            }
        }

        foundAny = true;
    }

    if (!foundAny) {
        return 0u;
    }

    const f32 maxX = readGuestF32(arrAddr + 0u * 0x14u);
    const f32 maxY = readGuestF32(arrAddr + 1u * 0x14u);
    const f32 maxZ = readGuestF32(arrAddr + 2u * 0x14u);
    const f32 minX = readGuestF32(arrAddr + 3u * 0x14u);
    const f32 minY = readGuestF32(arrAddr + 4u * 0x14u);
    const f32 minZ = readGuestF32(arrAddr + 5u * 0x14u);

    writeGuestF32(outAddr + 0x0cu, minX);
    writeGuestF32(outAddr + 0x18u, maxX);
    writeGuestF32(outAddr + 0x10u, minY);
    writeGuestF32(outAddr + 0x20u, maxZ);
    writeGuestF32(outAddr + 0x1cu, maxY);
    writeGuestF32(outAddr + 0x14u, minZ);

    const f32 qx = readGuestF32(posAddr + 0u);
    const f32 qy = readGuestF32(posAddr + 4u);
    const f32 qz = readGuestF32(posAddr + 8u);

    writeGuestF32(arrAddr + 3u * 0x14u, qx - minX);
    writeGuestF32(arrAddr + 0u * 0x14u, maxX - qx);
    writeGuestF32(arrAddr + 1u * 0x14u, maxY - qy);
    writeGuestF32(arrAddr + 4u * 0x14u, qy - minY);
    writeGuestF32(arrAddr + 5u * 0x14u, qz - minZ);
    writeGuestF32(arrAddr + 2u * 0x14u, maxZ - qz);

    botw::abi::call<void>(0x039b02d0u, toHostPtr(bufHdrAddr), kFaceCandCompareAddr, 0u, 5u);

    const u32 sortedArr = readGuestU32(bufHdrAddr + 4u);
    const s32 secondId = readGuestS32(sortedArr + 8u);
    const f32 zeroF = readGuestF32(kFloatZeroAreaAddr);

    if (secondId == -1) {
        const u32 primaryId = readGuestU32(sortedArr + 4u);
        writeGuestU32(outAddr + 0u, primaryId);
        writeGuestU32(outAddr + 4u, primaryId);
        writeGuestF32(outAddr + 8u, zeroF);
        return 1u;
    }

    const u32 sortedCount = readGuestU32(bufHdrAddr + 0u);
    const f32 dist0 = readGuestF32(sortedArr + 0u);
    const f32 dist1 = (sortedCount > 1u) ? readGuestF32(sortedArr + 0x14u) : dist0;
    const f32 distSum = dist0 + dist1;

    writeGuestU32(outAddr + 0u, static_cast<u32>(secondId));
    writeGuestU32(outAddr + 4u, readGuestU32(sortedArr + 4u));
    if (distSum > zeroF) {
        writeGuestF32(outAddr + 8u, readGuestF32(sortedArr + 0u) / distSum);
    } else {
        writeGuestF32(outAddr + 8u, readGuestF32(kFloatHalfAddr));
    }
    return 1u;
#endif
}

} // namespace gsys

BOTW_EXPORT(0x039a9d8c, &gsys::renderSceneView039a9d8c);
BOTW_EXPORT(0x039ac09c, &gsys::applyEnvAreaBlend039ac09c);
BOTW_EXPORT(0x039af3ec, &gsys::findEnvAreaBlend039af3ec);
