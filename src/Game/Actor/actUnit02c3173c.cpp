#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_02c3173c {

constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtableAddr = 0x10263950u;
constexpr u32 kEmptyStringAddr = 0x10263a00u;

constexpr u32 kFixedStr256OuterVtableAddr = 0x101c14c4u;

constexpr u32 kConstHalfF32Addr = 0x101c1e54u;
constexpr u32 kConstProjNearAddr = 0x101c1e60u;
constexpr u32 kConstProjFarAddr = 0x101c1e64u;
constexpr u32 kConstCamZOffsetAddr = 0x101c1e68u;
constexpr u32 kConstFadeThreshAddr = 0x101c1fb0u;

constexpr u32 kStrLayerSetupMarkerAddr = 0x101c1e6cu;
constexpr u32 kStrFadeEmptyAddr = 0x101c1fb4u;
constexpr u32 kStrFadeWaitAddr = 0x101c1fb8u;
constexpr u32 kStrFadeStartAddr = 0x101c1fe8u;
constexpr u32 kStrStageCheckAddr = 0x101c1874u;
constexpr u32 kStrBloodMoonKeyAddr = 0x101c272cu;
constexpr u32 kStrBloodMoonValAddr = 0x101c2738u;
constexpr u32 kStageTickPayloadAddr = 0x101c1434u;

constexpr u32 kRttiLayer24TypeAddr = 0x101c1664u;
constexpr u32 kRttiLayer1TypeAddr = 0x101c1694u;
constexpr u32 kRttiFadeActorATypeAddr = 0x101c1674u;
constexpr u32 kRttiFadeActorBTypeAddr = 0x101c1684u;
constexpr u32 kRttiFadeLayerTypeAddr = 0x101c1584u;

constexpr u32 kGlobalSceneStateAddr = 0x10463de0u;
constexpr u32 kGlobalWaitCntAAddr = 0x10463de4u;
constexpr u32 kGlobalWaitCntBAddr = 0x10463de8u;
constexpr u32 kGlobalWaitCntCAddr = 0x10463decu;
constexpr u32 kGlobalWaitFlagAddr = 0x10463df0u;
constexpr u32 kGlobalBloodMoonPendingAddr = 0x10463e04u;
constexpr u32 kGlobalBloodMoonLoggedAddr = 0x10463e05u;
constexpr u32 kGlobalSceneModeAddr = 0x10463e64u;
constexpr u32 kGlobalSavePosFlagAddr = 0x10463e6fu;
constexpr u32 kGlobalPauseStopFlagAddr = 0x10463e7cu;
constexpr u32 kGlobalFadeMgrPtrAddr = 0x10463eb0u;
constexpr u32 kGlobalPlayerMgrPtrAddr = 0x10463f38u;
constexpr u32 kGlobalSysFlagsPtrAddr = 0x104640c0u;
constexpr u32 kGlobalGfxMgrPtrAddr = 0x104640d8u;
constexpr u32 kGlobalDispMgrPtrAddr = 0x1046419cu;
constexpr u32 kGlobalSoundMgrPtrAddr = 0x104636b0u;
constexpr u32 kGlobalUiMgrPtrAddr = 0x10467c34u;
constexpr u32 kGlobalUiSubMgrPtrAddr = 0x10467cacu;
constexpr u32 kGlobalCameraMgrPtrAddr = 0x10467e08u;
constexpr u32 kGlobalHeapMgrPtrAddr = 0x1046c8b0u;
constexpr u32 kGlobalActorMgrPtrAddr = 0x1046cd00u;
constexpr u32 kGlobalStageMgrPtrAddr = 0x1046d3acu;
constexpr u32 kGlobalPerfMgrPtrAddr = 0x1046d594u;
constexpr u32 kGlobalOverlayMgrPtrAddr = 0x1046f428u;
constexpr u32 kGlobalPlayReportPtrAddr = 0x1046fefcu;
constexpr u32 kGlobalWorldMgrPtrAddr = 0x1047be88u;
constexpr u32 kGlobalResourceSystemPtrAddr = 0x1047c244u;
constexpr u32 kGlobalEffectMgrPtrAddr = 0x1047c318u;
constexpr u32 kGlobalAudioMgrPtrAddr = 0x1047c3d8u;
constexpr u32 kGlobalRenderLayerMgrPtrAddr = 0x1047e650u;
constexpr u32 kGlobalLayerListMgrPtrAddr = 0x1047ec78u;

constexpr u32 kRttiGuardFadeActorAAddr = 0x10486348u;
constexpr u32 kRttiGuardFadeActorBAddr = 0x10486440u;
constexpr u32 kRttiSlotFadeActorBAddr = 0x104864a4u;
constexpr u32 kRttiSlotFadeActorAAddr = 0x104864bcu;
constexpr u32 kRttiGuardFadeLayerAddr = 0x10486f70u;
constexpr u32 kRttiSlotFadeLayerAddr = 0x10486f74u;
constexpr u32 kRttiGuardLayer1Addr = 0x10490b3cu;
constexpr u32 kRttiSlotLayer1Addr = 0x10490b40u;
constexpr u32 kRttiGuardLayer24Addr = 0x10490b44u;
constexpr u32 kRttiSlotLayer24Addr = 0x10490b48u;

constexpr u32 kSmRootIdObjAddr = 0x10512794u;
constexpr u32 kGlobalFadeBufPtrAddr = 0x10512abcu;
constexpr u32 kGlobalStageFlagAddr = 0x10512cd4u;

constexpr u32 kMaxStrLen = 0x80000u;

inline u8* addOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 loadU8(const u8* base, u32 offset) { return *addOffset(base, offset); }

inline void storeU8(u8* base, u32 offset, u8 value) { *addOffset(base, offset) = value; }

inline u32 loadU32(const u8* base, u32 offset) {
    return botw::guest_to_host<const botw::be<u32>>(botw::host_to_guest(base) + offset)->get();
}

inline s32 loadS32(const u8* base, u32 offset) {
    return botw::guest_to_host<const botw::be<s32>>(botw::host_to_guest(base) + offset)->get();
}

inline void storeU32(u8* base, u32 offset, u32 value) {
    botw::guest_to_host<botw::be<u32>>(botw::host_to_guest(base) + offset)->set(value);
}

inline f32 loadF32(const u8* base, u32 offset) {
    return botw::guest_to_host<const botw::be<f32>>(botw::host_to_guest(base) + offset)->get();
}

inline void storeF32(u8* base, u32 offset, f32 value) {
    botw::guest_to_host<botw::be<f32>>(botw::host_to_guest(base) + offset)->set(value);
}

inline u8* loadPtr(const u8* base, u32 offset) {
    const u32 addr = loadU32(base, offset);
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
}

inline u8* loadGlobalPtr(u32 addr) {
    const u32 ptr = botw::guest_to_host<const botw::be<u32>>(addr)->get();
    return ptr != 0u ? botw::guest_to_host<u8>(ptr) : nullptr;
}

inline u8 loadGlobalU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline void storeGlobalU8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }

inline u32 loadGlobalU32(u32 addr) { return botw::guest_to_host<const botw::be<u32>>(addr)->get(); }

inline s32 loadGlobalS32(u32 addr) { return botw::guest_to_host<const botw::be<s32>>(addr)->get(); }

inline void storeGlobalU32(u32 addr, u32 value) {
    botw::guest_to_host<botw::be<u32>>(addr)->set(value);
}

inline f32 loadConstF32(u32 addr) { return botw::guest_to_host<const botw::be<f32>>(addr)->get(); }

inline void assureTermination(u8* safeStr) {
    const u32 vtableAddr = loadU32(safeStr, 4u);
    const u32 vfn = botw::guest_to_host<const botw::be<u32>>(vtableAddr + 28u)->get();
    botw::abi::call<void>(vfn, safeStr);
}

inline u8* getRenderLayerEntry(u8* layerListMgr, u32 idx) {
    const u32 count = loadU32(layerListMgr, 32u);
    u8* arr = loadPtr(layerListMgr, 36u);
    if (count > idx)
        arr = addOffset(arr, idx * 4u);
    return loadPtr(arr, 0u);
}

inline void registerLayerWithCam(u8* self, u8* layer, u32 listIdx, u32 flag) {
    storeU32(layer, 72u, loadU32(self, 620u));
    storeU32(layer, 76u, loadU32(self, 616u));
    botw::abi::call<void>(0x037d3f54u, addOffset(self, 624u), listIdx, layer, flag);
}

inline u8* queryRideActor(u8* player) {
    const u32 getRideFn = loadU32(loadPtr(player, 232u), 788u);
    u8* rideComp = botw::abi::call<u8*>(getRideFn, player);
    u8* obj = botw::abi::call<u8*>(0x0378de50u, rideComp, 0u, 0u);

    if (loadGlobalU32(kRttiGuardFadeActorAAddr) == 0u) {
        storeGlobalU32(kRttiGuardFadeActorAAddr, 1u);
        storeGlobalU32(kRttiSlotFadeActorAAddr, kRttiFadeActorATypeAddr);
    }
    if (obj != nullptr) {
        const u32 rttiFn = loadU32(loadPtr(obj, 232u), 12u);
        if (botw::abi::call<u32>(rttiFn, obj, botw::guest_to_host<u8>(kRttiSlotFadeActorAAddr)) ==
            0u)
            obj = nullptr;
    }

    if (loadGlobalU32(kRttiGuardFadeActorBAddr) == 0u) {
        storeGlobalU32(kRttiGuardFadeActorBAddr, 1u);
        storeGlobalU32(kRttiSlotFadeActorBAddr, kRttiFadeActorBTypeAddr);
    }
    if (obj != nullptr) {
        const u32 rttiFn = loadU32(loadPtr(obj, 232u), 12u);
        if (botw::abi::call<u32>(rttiFn, obj, botw::guest_to_host<u8>(kRttiSlotFadeActorBAddr)) ==
            0u)
            obj = nullptr;
    }
    return obj;
}

inline u8* getWorldSubMgr(u8* worldMgr, u32 idx) {
    if (loadU32(worldMgr, 1116u) > idx)
        return loadPtr(loadPtr(worldMgr, 1124u), idx * 4u);
    return nullptr;
}

} // namespace detail_02c3173c
#endif

void setupGameSceneLayers(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02c3173c;

    botw::abi::call<void>(0x0361dffcu, botw::guest_to_host<const u8>(kStrLayerSetupMarkerAddr));
    u32 prevHeap = 1u;
    if (loadPtr(self, 496u) != nullptr) {
        prevHeap = botw::abi::call<u32>(0x030aa420u, loadGlobalPtr(kGlobalHeapMgrPtrAddr),
                                        loadPtr(self, 496u));
    }

    u8* fbSize = botw::abi::call<u8*>(0x02de64f4u, loadGlobalPtr(kGlobalDispMgrPtrAddr));
    const s32 width = loadS32(fbSize, 0u);
    const s32 height = loadS32(fbSize, 4u);

    u8* orthoProj = botw::abi::call<u8*>(0x0308e5a0u, 172u, loadPtr(self, 496u), 4u);
    if (orthoProj != nullptr) {
        const f32 half = loadConstF32(kConstHalfF32Addr);
        const f32 nearVal = loadConstF32(kConstProjNearAddr);
        const f32 farVal = loadConstF32(kConstProjFarAddr);
        const s32 negHeight = static_cast<s32>(0u - static_cast<u32>(height));
        const s32 negWidth = static_cast<s32>(0u - static_cast<u32>(width));
        const f32 top = static_cast<f32>(static_cast<f64>(height)) * half;
        const f32 bottom = static_cast<f32>(static_cast<f64>(negHeight)) * half;
        const f32 left = static_cast<f32>(static_cast<f64>(negWidth)) * half;
        const f32 right = static_cast<f32>(static_cast<f64>(width)) * half;
        orthoProj =
            botw::abi::call<u8*>(0x030c1bbcu, orthoProj, nearVal, farVal, top, bottom, left, right);
    }
    storeU32(self, 616u, botw::host_to_guest(orthoProj));

    u8* cam = botw::abi::call<u8*>(0x0308e5a0u, 88u, loadPtr(self, 496u), 4u);
    if (cam != nullptr)
        cam = botw::abi::call<u8*>(0x030bf55cu, cam, loadPtr(self, 616u));
    storeU32(self, 620u, botw::host_to_guest(cam));

    const u32 camX = loadU32(cam, 52u);
    const u32 camY = loadU32(cam, 56u);
    const f32 camZ = loadF32(cam, 60u);
    storeU32(cam, 52u, camX);
    storeU32(cam, 56u, camY);
    storeF32(cam, 60u, camZ + loadConstF32(kConstCamZOffsetAddr));

    u8* camNow = loadPtr(self, 620u);
    const u32 camUpdateFn = loadU32(loadPtr(camNow, 48u), 36u);
    botw::abi::call<void>(camUpdateFn, camNow, camNow);

    u8* layer1 = getRenderLayerEntry(loadGlobalPtr(kGlobalLayerListMgrPtrAddr), 1u);
    if (loadGlobalU32(kRttiGuardLayer1Addr) == 0u) {
        storeGlobalU32(kRttiGuardLayer1Addr, 1u);
        storeGlobalU32(kRttiSlotLayer1Addr, kRttiLayer1TypeAddr);
    }
    if (layer1 != nullptr) {
        const u32 rttiFn = loadU32(loadPtr(layer1, 12u), 20u);
        if (botw::abi::call<u32>(rttiFn, layer1, botw::guest_to_host<u8>(kRttiSlotLayer1Addr)) ==
            0u)
            layer1 = nullptr;
    }
    botw::abi::call<void>(0x0340a864u, loadGlobalPtr(kGlobalOverlayMgrPtrAddr), layer1);

    if (u8* layer8 = getRenderLayerEntry(loadGlobalPtr(kGlobalLayerListMgrPtrAddr), 8u)) {
        registerLayerWithCam(self, layer8, 0u, 1u);
        storeU32(layer8, 96u, 20u);
    }
    if (u8* layer9 = getRenderLayerEntry(loadGlobalPtr(kGlobalLayerListMgrPtrAddr), 9u))
        registerLayerWithCam(self, layer9, 0u, 1u);
    if (u8* layer12 = getRenderLayerEntry(loadGlobalPtr(kGlobalLayerListMgrPtrAddr), 12u))
        registerLayerWithCam(self, layer12, 0u, 1u);
    if (u8* layer13 = getRenderLayerEntry(loadGlobalPtr(kGlobalLayerListMgrPtrAddr), 13u))
        registerLayerWithCam(self, layer13, 0u, 1u);
    if (u8* layer22 = getRenderLayerEntry(loadGlobalPtr(kGlobalLayerListMgrPtrAddr), 22u))
        registerLayerWithCam(self, layer22, 2u, 0u);
    if (u8* layer23 = getRenderLayerEntry(loadGlobalPtr(kGlobalLayerListMgrPtrAddr), 23u))
        registerLayerWithCam(self, layer23, 2u, 0u);

    u8* layer24 = getRenderLayerEntry(loadGlobalPtr(kGlobalLayerListMgrPtrAddr), 24u);
    if (loadGlobalU32(kRttiGuardLayer24Addr) == 0u) {
        storeGlobalU32(kRttiGuardLayer24Addr, 1u);
        storeGlobalU32(kRttiSlotLayer24Addr, kRttiLayer24TypeAddr);
    }
    if (layer24 != nullptr) {
        const u32 rttiFn = loadU32(loadPtr(layer24, 12u), 20u);
        if (botw::abi::call<u32>(rttiFn, layer24, botw::guest_to_host<u8>(kRttiSlotLayer24Addr)) ==
            0u)
            layer24 = nullptr;
    }
    if (layer24 != nullptr) {
        storeU32(layer24, 72u, loadU32(self, 620u));
        storeU32(layer24, 76u, loadU32(self, 616u));
        storeU32(layer24, 96u, 9u);
        botw::abi::call<void>(0x037d3f54u, addOffset(self, 624u), 0u, layer24, 1u);
    }

    if (u8* layer25 = getRenderLayerEntry(loadGlobalPtr(kGlobalLayerListMgrPtrAddr), 25u))
        registerLayerWithCam(self, layer25, 0u, 1u);

    u8* listMgr = loadGlobalPtr(kGlobalLayerListMgrPtrAddr);
    for (s32 i = 0; i < loadS32(listMgr, 32u); ++i) {
        const u32 cnt = loadU32(listMgr, 32u);
        u8* arr = loadPtr(listMgr, 36u);
        if (static_cast<u32>(i) < cnt)
            arr = addOffset(arr, static_cast<u32>(i) * 4u);
        if (u8* layer = loadPtr(arr, 0u))
            botw::abi::call<void>(0x037d3f80u, addOffset(self, 624u), 1u, layer);
        listMgr = loadGlobalPtr(kGlobalLayerListMgrPtrAddr);
    }

    {
        u8* layer8 = getRenderLayerEntry(loadGlobalPtr(kGlobalLayerListMgrPtrAddr), 8u);
        u8* slot0 = (loadU32(self, 624u) != 0u) ? loadPtr(loadPtr(self, 632u), 0u) : nullptr;
        storeU32(slot0, 28u, 1u);
        botw::abi::call<void>(0x037d3f54u, addOffset(self, 624u), 0u, layer8, 1u);
    }
    {
        u8* layer9 = getRenderLayerEntry(loadGlobalPtr(kGlobalLayerListMgrPtrAddr), 9u);
        u8* slot0 = (loadU32(self, 624u) != 0u) ? loadPtr(loadPtr(self, 632u), 0u) : nullptr;
        storeU32(slot0, 28u, 1u);
        botw::abi::call<void>(0x037d3f54u, addOffset(self, 624u), 0u, layer9, 1u);
    }
    {
        u8* layer24Now = getRenderLayerEntry(loadGlobalPtr(kGlobalLayerListMgrPtrAddr), 24u);
        botw::abi::call<void>(0x037d3f54u, addOffset(self, 624u), 0u, layer24Now, 0u);
        botw::abi::call<void>(0x037d3f54u, addOffset(self, 624u), 0u, layer24Now, 1u);
    }
    {
        u8* layer25Now = getRenderLayerEntry(loadGlobalPtr(kGlobalLayerListMgrPtrAddr), 25u);
        botw::abi::call<void>(0x037d3f54u, addOffset(self, 624u), 0u, layer25Now, 0u);
        botw::abi::call<void>(0x037d3f54u, addOffset(self, 624u), 0u, layer25Now, 1u);
    }

    if (prevHeap != 1u)
        botw::abi::call<void>(0x030aa420u, loadGlobalPtr(kGlobalHeapMgrPtrAddr), prevHeap);
    botw::abi::call<void>(0x0361e0e0u, botw::guest_to_host<const u8>(kStrLayerSetupMarkerAddr));
#else
    (void)self;
#endif
}

u32 updateGameSceneFadeOrReset(u8* self, u32 skipClear, u32 doReset, u32 demoId, u32 waitSceneReady,
                               u32 waitFadeComplete) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02c3173c;

    const s32 step = loadGlobalS32(kGlobalSceneStateAddr);
    if (step == 0) {
        if (botw::abi::call<u32>(0x02c34d48u, demoId) != 0u &&
            botw::abi::call<u32>(0x02b71a48u) == 0u) {
            if (u8* playerMgr = loadGlobalPtr(kGlobalPlayerMgrPtrAddr)) {
                if (u8* player = botw::abi::call<u8*>(0x02d497c4u, playerMgr)) {
                    if (queryRideActor(player) != nullptr) {
                        botw::GuestLocal<std::array<u8, 8>> rideNameStr;
                        storeU32(rideNameStr.ptr()->data(), 0u, kStrFadeEmptyAddr);
                        storeU32(rideNameStr.ptr()->data(), 4u, kSafeStringVtableAddr);
                        u8* rideObj = queryRideActor(player);
                        botw::abi::call<void>(0x030b0cb8u, rideNameStr.ptr()->data(),
                                              addOffset(rideObj, 4u));
                        if (loadU8(loadPtr(rideNameStr.ptr()->data(), 0u), 0u) !=
                                loadGlobalU8(kEmptyStringAddr) &&
                            botw::abi::call<u32>(0x02b71a98u, rideNameStr.ptr()->data()) != 0u) {
                            const u32 getRideFn = loadU32(loadPtr(player, 232u), 788u);
                            u8* rideComp = botw::abi::call<u8*>(getRideFn, player);
                            botw::abi::call<void>(0x033bcdb0u, rideComp, 0u);
                            botw::abi::call<void>(0x02b78780u, rideNameStr.ptr()->data());
                        }
                    }
                }
            }
        }

        botw::abi::call<void>(0x02c4f8a0u, loadGlobalPtr(kGlobalFadeMgrPtrAddr),
                              loadConstF32(kConstProjNearAddr));

        if (u8* renderMgr = loadGlobalPtr(kGlobalRenderLayerMgrPtrAddr)) {
            u8* arr = loadPtr(renderMgr, 24u);
            if (loadU32(renderMgr, 20u) > 78u)
                arr = addOffset(arr, 312u);
            u8* fadeLayer = loadPtr(arr, 0u);
            if (loadGlobalU32(kRttiGuardFadeLayerAddr) == 0u) {
                storeGlobalU32(kRttiGuardFadeLayerAddr, 1u);
                storeGlobalU32(kRttiSlotFadeLayerAddr, kRttiFadeLayerTypeAddr);
            }
            if (fadeLayer != nullptr) {
                const u32 rttiFn = loadU32(loadPtr(fadeLayer, 12u), 20u);
                if (botw::abi::call<u32>(rttiFn, fadeLayer,
                                         botw::guest_to_host<u8>(kRttiSlotFadeLayerAddr)) != 0u) {
                    if (botw::abi::call<u32>(0x03a3e880u, fadeLayer) != 0u &&
                        loadU8(fadeLayer, 532u) != 0u && waitFadeComplete != 0u) {
                        const f32 alpha =
                            botw::abi::call<f32>(0x02c4f8b4u, loadGlobalPtr(kGlobalFadeMgrPtrAddr));
                        if (loadConstF32(kConstFadeThreshAddr) > alpha)
                            return 0u;
                    }
                }
            }
        }
        storeGlobalU32(kGlobalSceneStateAddr,
                       static_cast<u32>(loadGlobalS32(kGlobalSceneStateAddr) + 1));
        return 0u;
    }

    if (step == 1) {
        botw::GuestLocal<std::array<u8, 8>> tagStr;
        storeU32(tagStr.ptr()->data(), 0u, kStrFadeStartAddr);
        storeU32(tagStr.ptr()->data(), 4u, kSafeStringVtableAddr);
        botw::abi::call<void>(0x03622b7cu, addOffset(self, 864u), tagStr.ptr()->data());
        if (doReset != 0u) {
            botw::abi::call<void>(0x02c3456cu);
            botw::abi::call<void>(0x02c3457cu, 1u);
            botw::abi::call<void>(0x02e35b70u, loadGlobalPtr(kGlobalUiMgrPtrAddr), 1u);
        }
        if (waitFadeComplete != 0u)
            botw::abi::call<void>(0x02c24eccu);
        if (skipClear == 0u) {
            storeU32(loadGlobalPtr(kGlobalResourceSystemPtrAddr), 296u, 0u);
            botw::abi::call<void>(0x0378f1c0u, loadGlobalPtr(kGlobalResourceSystemPtrAddr), 127u);
            botw::abi::call<void>(0x0378f1d0u, loadGlobalPtr(kGlobalResourceSystemPtrAddr));
            if (u8* player =
                    botw::abi::call<u8*>(0x02d497c4u, loadGlobalPtr(kGlobalPlayerMgrPtrAddr))) {
                botw::abi::call<void>(0x02d387a0u, player, 1u);
            }
        }
        storeGlobalU32(kGlobalSceneStateAddr,
                       static_cast<u32>(loadGlobalS32(kGlobalSceneStateAddr) + 1));
        return 0u;
    }

    if (step == 2) {
        const s32 cnt = loadGlobalS32(kGlobalWaitCntAAddr) + 1;
        if (cnt > 3) {
            storeGlobalU32(kGlobalWaitCntAAddr, 0u);
            storeGlobalU32(kGlobalSceneStateAddr, 3u);
        } else {
            storeGlobalU32(kGlobalWaitCntAAddr, static_cast<u32>(cnt));
        }
        return 0u;
    }

    if (step == 3) {
        if (waitSceneReady == 0u) {
            botw::abi::call<void>(0x02c3457cu, 0u);
            storeGlobalU32(kGlobalSceneStateAddr,
                           static_cast<u32>(loadGlobalS32(kGlobalSceneStateAddr) + 1));
            return 0u;
        }
        u8* subObj = loadPtr(loadPtr(loadGlobalPtr(kGlobalResourceSystemPtrAddr), 264u), 12u);
        if (botw::abi::call<u32>(0x03627accu, subObj) == 0u)
            return 0u;

        botw::GuestLocal<std::array<u8, 12 + 256>> tmpStr;
        storeU32(tmpStr.ptr()->data(), 0u,
                 botw::host_to_guest(addOffset(tmpStr.ptr()->data(), 12u)));
        storeU32(tmpStr.ptr()->data(), 4u, kBufferedSafeStringVtableAddr);
        storeU32(tmpStr.ptr()->data(), 8u, 256u);
        botw::abi::call<void>(0x030b0fbcu, tmpStr.ptr()->data());
        storeU8(loadPtr(tmpStr.ptr()->data(), 0u), 0u, loadGlobalU8(kEmptyStringAddr));
        storeU32(tmpStr.ptr()->data(), 4u, kFixedStr256OuterVtableAddr);

        if (botw::abi::call<u32>(0x03418858u, tmpStr.ptr()->data(), skipClear) == 0u)
            return 0u;

        botw::abi::call<void>(0x02c3457cu, 0u);
        botw::abi::call<void>(0x034190c4u);
        if (botw::abi::call<u32>(0x02e35b5cu, loadGlobalPtr(kGlobalUiMgrPtrAddr)) == 0u) {
            storeU32(loadGlobalPtr(kGlobalResourceSystemPtrAddr), 296u, 0u);
            botw::abi::call<void>(0x0378f1c0u, loadGlobalPtr(kGlobalResourceSystemPtrAddr), 127u);
            botw::abi::call<void>(0x0378f1d0u, loadGlobalPtr(kGlobalResourceSystemPtrAddr));
            botw::abi::call<void>(0x037ffec0u, loadGlobalPtr(kGlobalAudioMgrPtrAddr), 0u, 0u);
            botw::abi::call<void>(0x03411304u, 0u);
        }
        storeGlobalU32(kGlobalSceneStateAddr,
                       static_cast<u32>(loadGlobalS32(kGlobalSceneStateAddr) + 1));
        return 0u;
    }

    if (step == 4) {
        const s32 cnt = loadGlobalS32(kGlobalWaitCntBAddr) + 1;
        if (cnt <= 3) {
            storeGlobalU32(kGlobalWaitCntBAddr, static_cast<u32>(cnt));
            return 0u;
        }
        storeGlobalU32(kGlobalWaitCntBAddr, 0u);
        u8* actorMgr = loadGlobalPtr(kGlobalActorMgrPtrAddr);
        botw::abi::call<void>(0x03151004u, actorMgr);
        const u32 nodeOff = loadU32(actorMgr, 216u);
        const u32 endAddr = (botw::host_to_guest(actorMgr) + 204u) - nodeOff;
        u32 curAddr = loadU32(actorMgr, 208u) - nodeOff;
        while (curAddr != endAddr) {
            u8* actor = botw::guest_to_host<u8>(curAddr);
            if (loadPtr(actor, 944u) != nullptr &&
                (loadU32(loadPtr(actor, 944u), 12u) & 2u) != 0u &&
                loadPtr(actor, 928u) != nullptr) {
                botw::abi::call<void>(0x034bfb5cu, loadPtr(actor, 928u), 1u);
                botw::abi::call<void>(0x034bfb30u, loadPtr(actor, 928u));
            }
            curAddr = loadU32(botw::guest_to_host<u8>(curAddr + nodeOff), 4u) - nodeOff;
        }
        storeGlobalU32(kGlobalSceneStateAddr,
                       static_cast<u32>(loadGlobalS32(kGlobalSceneStateAddr) + 1));
        return 0u;
    }

    if (step == 5) {
        if (doReset != 0u) {
            const u8 flag = static_cast<u8>(botw::abi::call<u32>(0x02c24f84u));
            storeGlobalU8(kGlobalWaitFlagAddr, flag);
            storeU8(loadGlobalPtr(kGlobalFadeBufPtrAddr), 0u, loadGlobalU8(kEmptyStringAddr));
        }
        storeGlobalU32(kGlobalSceneStateAddr,
                       static_cast<u32>(loadGlobalS32(kGlobalSceneStateAddr) + 1));
        return 0u;
    }

    if (step == 6) {
        if (loadGlobalU8(kGlobalWaitFlagAddr) != 0u &&
            botw::abi::call<u32>(0x02c34d30u, demoId) == 0u) {
            botw::GuestLocal<std::array<u8, 8>> waitStr;
            storeU32(waitStr.ptr()->data(), 0u, kStrFadeWaitAddr);
            storeU32(waitStr.ptr()->data(), 4u, kSafeStringVtableAddr);
            botw::abi::call<void>(0x03622b7cu, addOffset(self, 864u), waitStr.ptr()->data());
            storeGlobalU32(kGlobalWaitCntCAddr,
                           static_cast<u32>(loadGlobalS32(kGlobalWaitCntCAddr) + 1));
            return 0u;
        }
        storeGlobalU8(kGlobalWaitFlagAddr, 0u);
        botw::abi::call<void>(0x02e35b70u, loadGlobalPtr(kGlobalUiMgrPtrAddr), 0u);
        if (u8* player = botw::abi::call<u8*>(0x02d497c4u, loadGlobalPtr(kGlobalPlayerMgrPtrAddr)))
            botw::abi::call<void>(0x02d387a0u, player, 0u);
        botw::abi::call<void>(0x0367a200u, loadGlobalPtr(kGlobalWorldMgrPtrAddr), 1u);
        botw::abi::call<void>(0x0367a254u, loadGlobalPtr(kGlobalWorldMgrPtrAddr));
        if (u8* camActor =
                botw::abi::call<u8*>(0x02e57d50u, loadGlobalPtr(kGlobalCameraMgrPtrAddr))) {
            const u32 camFn = loadU32(loadPtr(camActor, 232u), 1308u);
            botw::abi::call<void>(camFn, camActor);
        }
        if (u8* effMgr = loadGlobalPtr(kGlobalEffectMgrPtrAddr)) {
            if (u8* effSub = loadPtr(effMgr, 1596u))
                storeU32(effSub, 416u, loadU32(effSub, 416u) | 4u);
        }
        storeU8(loadGlobalPtr(kGlobalActorMgrPtrAddr), 238u, 1u);
        storeGlobalU32(kGlobalSceneStateAddr,
                       static_cast<u32>(loadGlobalS32(kGlobalSceneStateAddr) + 1));
    }

    botw::GuestLocal<std::array<u8, 8>> doneStr;
    storeU32(doneStr.ptr()->data(), 0u, kStrFadeEmptyAddr);
    storeU32(doneStr.ptr()->data(), 4u, kSafeStringVtableAddr);
    botw::abi::call<void>(0x03622b7cu, addOffset(self, 864u), doneStr.ptr()->data());
    botw::abi::call<void>(0x03411304u, 0u);
    storeGlobalU32(kGlobalSceneStateAddr, 0u);
    return 1u;
#else
    (void)self;
    (void)skipClear;
    (void)doReset;
    (void)demoId;
    (void)waitSceneReady;
    (void)waitFadeComplete;
    return 0u;
#endif
}

void updateGameScene(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02c3173c;

    u8* pauseObj = botw::abi::call<u8*>(0x0341d94cu);
    const u32 fn348 = loadU32(loadPtr(pauseObj, 0u), 348u);
    if (botw::abi::call<u32>(fn348, pauseObj) != 0u) {
        u8* pauseObj2 = botw::abi::call<u8*>(0x0341d94cu);
        const u32 fn356 = loadU32(loadPtr(pauseObj2, 0u), 356u);
        if (botw::abi::call<u32>(fn356, pauseObj2) == 0u) {
            botw::GuestLocal<botw::be<u32>> uiId;
            uiId.ptr()->set(6u);
            if (botw::abi::call<u32>(0x02e35b78u, loadGlobalPtr(kGlobalUiMgrPtrAddr), uiId.ptr()) ==
                0u) {
                botw::abi::call<void>(0x0307224cu);
                botw::GuestLocal<botw::be<u32>> uiId2;
                uiId2.ptr()->set(6u);
                botw::abi::call<void>(0x02e34e28u, loadGlobalPtr(kGlobalUiMgrPtrAddr), uiId2.ptr(),
                                      1u);
            } else if (loadGlobalU8(kGlobalPauseStopFlagAddr) == 0u &&
                       botw::abi::call<u32>(0x0307237cu) != 0u) {
                u8* pauseObj3 = botw::abi::call<u8*>(0x0341d94cu);
                storeU8(pauseObj3, 885u, 0u);
                storeGlobalU8(kGlobalPauseStopFlagAddr, 1u);
            }
        }
    }

    botw::abi::call<void>(0x02c4f7b8u, loadGlobalPtr(kGlobalFadeMgrPtrAddr));
    botw::abi::call<void>(0x02e4fbf4u, loadGlobalPtr(kGlobalUiSubMgrPtrAddr));
    botw::abi::call<void>(0x03414828u, static_cast<u32>(loadGlobalU8(kGlobalPauseStopFlagAddr)));
    u8* pauseObjEnd = botw::abi::call<u8*>(0x0341d94cu);
    const u32 fn356End = loadU32(loadPtr(pauseObjEnd, 0u), 356u);
    if (botw::abi::call<u32>(fn356End, pauseObjEnd) != 0u)
        storeGlobalU8(kGlobalPauseStopFlagAddr, 0u);

    if (loadU8(self, 1366u) == 0u && loadPtr(self, 512u) != nullptr)
        botw::abi::call<void>(0x02c51048u);

    botw::abi::call<void>(0x02c23ef4u, self);

    if (loadU8(self, 1779u) != 0u) {
        botw::abi::call<void>(0x031fba24u, loadGlobalPtr(kGlobalPerfMgrPtrAddr));
        u32 waitReady = 1u;
        if (u8* stage = loadPtr(self, 512u)) {
            const u32 stageFn36 = loadU32(loadPtr(stage, 4u), 36u);
            waitReady = (botw::abi::call<u32>(stageFn36, stage) != 3u) ? 1u : 0u;
        }
        if (updateGameSceneFadeOrReset(self, 1u, 0u, 0u, waitReady, 0u) != 0u)
            storeU8(self, 1779u, 0u);
    } else if (loadS32(self, 1360u) == 1) {
        botw::abi::call<void>(0x031fba24u, loadGlobalPtr(kGlobalPerfMgrPtrAddr));
        if (loadU32(self, 1968u) != 0u)
            botw::abi::call<void>(0x0306c60cu, addOffset(self, 1948u));
        botw::abi::call<void>(0x02c268d0u, self);
    } else if (loadS32(self, 1360u) == 2) {
        botw::abi::call<void>(0x031fba24u, loadGlobalPtr(kGlobalPerfMgrPtrAddr));
        if (loadU32(self, 1968u) != 0u)
            botw::abi::call<void>(0x0306c60cu, addOffset(self, 1948u));
        if (loadGlobalU8(kGlobalStageFlagAddr) == 0u ||
            botw::abi::call<u8*>(0x031cb9ecu, loadGlobalPtr(kGlobalStageMgrPtrAddr)) == nullptr) {
            botw::abi::call<void>(0x02c2a30cu, self, 1u);
        } else {
            u8* stageInfo =
                botw::abi::call<u8*>(0x031cb9ecu, loadGlobalPtr(kGlobalStageMgrPtrAddr));
            botw::GuestLocal<std::array<u8, 8>> checkStr;
            storeU32(checkStr.ptr()->data(), 0u, kStrStageCheckAddr);
            storeU32(checkStr.ptr()->data(), 4u, kSafeStringVtableAddr);
            u8* stageNameStr = addOffset(stageInfo, 8u);
            assureTermination(stageNameStr);
            assureTermination(stageNameStr);
            const u32 lhsAddr = loadU32(stageNameStr, 0u);
            assureTermination(checkStr.ptr()->data());
            const u32 rhsAddr = loadU32(checkStr.ptr()->data(), 0u);
            bool eq = (lhsAddr == rhsAddr);
            if (!eq) {
                const u8* lhs = loadPtr(stageNameStr, 0u);
                const u8* rhs = loadPtr(checkStr.ptr()->data(), 0u);
                const u8 nullCh = loadGlobalU8(kEmptyStringAddr);
                for (u32 k = 0u; k <= kMaxStrLen; ++k) {
                    if (lhs[k] != rhs[k])
                        break;
                    if (lhs[k] == nullCh) {
                        eq = true;
                        break;
                    }
                }
            }
            botw::abi::call<void>(0x02c2a30cu, self, eq ? 0u : 1u);
        }
    }

    if (u8* stage = loadPtr(self, 512u)) {
        if (loadGlobalS32(kGlobalSceneModeAddr) != 2) {
            if (u8* stageSub = botw::abi::call<u8*>(0x02c4fad4u, stage)) {
                botw::GuestLocal<std::array<u8, 8>> payload;
                storeU32(payload.ptr()->data(), 0u, kStageTickPayloadAddr);
                storeU32(payload.ptr()->data(), 4u, 0u);
                botw::abi::call<void>(0x03415584u);
                const u32 tickFn = loadU32(loadPtr(stageSub, 0u), 60u);
                botw::abi::call<void>(tickFn, stageSub, payload.ptr()->data());
            }
        }
    }

    botw::abi::call<void>(0x02a11ea0u, loadGlobalPtr(kGlobalSoundMgrPtrAddr));
    botw::abi::call<void>(0x031fba24u, loadGlobalPtr(kGlobalPerfMgrPtrAddr));

    u8* curState = botw::abi::call<u8*>(0x03625f14u, addOffset(self, 400u));
    const u32 curIdFn = loadU32(loadPtr(curState, 8u), 20u);
    const u32 curId = botw::abi::call<u32>(curIdFn, curState);
    u8* targetState = botw::guest_to_host<u8>(kSmRootIdObjAddr);
    const u32 targetIdFn = loadU32(loadPtr(targetState, 8u), 20u);
    const u32 targetId = botw::abi::call<u32>(targetIdFn, targetState);
    if (curId != targetId)
        return;

    if (botw::abi::call<u32>(0x02de6594u, loadGlobalPtr(kGlobalDispMgrPtrAddr)) != 0u) {
        bool ready = true;
        if (loadGlobalU8(kGlobalBloodMoonPendingAddr) == 0u) {
            const u32 res = botw::abi::call<u32>(0x02de09ecu);
            storeGlobalU8(kGlobalBloodMoonPendingAddr, static_cast<u8>(res));
            ready = (res != 0u);
        }
        if (ready && botw::abi::call<u32>(0x02de09ecu) == 0u) {
            botw::abi::call<void>(0x02de659cu, loadGlobalPtr(kGlobalDispMgrPtrAddr), 0u);
            botw::abi::call<void>(0x02c2b980u, self);
            botw::GuestLocal<botw::be<u32>> a1;
            botw::GuestLocal<botw::be<u32>> b1;
            a1.ptr()->set(1u);
            b1.ptr()->set(2u);
            botw::abi::call<void>(0x02de355cu, loadGlobalPtr(kGlobalGfxMgrPtrAddr), a1.ptr(), 0u,
                                  b1.ptr());
            botw::GuestLocal<botw::be<u32>> a2;
            botw::GuestLocal<botw::be<u32>> b2;
            a2.ptr()->set(3u);
            b2.ptr()->set(2u);
            botw::abi::call<void>(0x02de355cu, loadGlobalPtr(kGlobalGfxMgrPtrAddr), a2.ptr(), 0u,
                                  b2.ptr());
        }
    }

    u8* worldMgr = loadGlobalPtr(kGlobalWorldMgrPtrAddr);
    u8* sub6 = getWorldSubMgr(worldMgr, 6u);
    if (loadU8(sub6, 0x3cf12u) != 0u) {
        if (botw::abi::call<u32>(0x02c2be1cu) != 0u) {
            u8* timeMgr = getWorldSubMgr(loadGlobalPtr(kGlobalWorldMgrPtrAddr), 0u);
            botw::abi::call<void>(0x0365f194u, timeMgr);
            storeGlobalU8(kGlobalBloodMoonPendingAddr, 0u);
            storeGlobalU8(kGlobalBloodMoonLoggedAddr, 0u);
            botw::abi::call<void>(0x02de659cu, loadGlobalPtr(kGlobalDispMgrPtrAddr), 1u);
            u8* sub6Now = getWorldSubMgr(loadGlobalPtr(kGlobalWorldMgrPtrAddr), 6u);
            storeU8(sub6Now, 0x3cf19u, 1u);
        }
        if (loadGlobalU8(kGlobalSavePosFlagAddr) != 0u) {
            if (u8* reportMgr = loadGlobalPtr(kGlobalPlayReportPtrAddr)) {
                if (u8* camObj = loadPtr(reportMgr, 28u)) {
                    const u32 getMatFn = loadU32(loadPtr(camObj, 0u), 668u);
                    u8* mat = botw::abi::call<u8*>(getMatFn, camObj);
                    botw::GuestLocal<std::array<u8, 12>> posVec;
                    storeU32(posVec.ptr()->data(), 0u, loadU32(mat, 516u));
                    storeU32(posVec.ptr()->data(), 4u, loadU32(mat, 532u));
                    storeU32(posVec.ptr()->data(), 8u, loadU32(mat, 548u));
                    botw::abi::call<void>(0x0306a1b8u, posVec.ptr()->data());
                    storeGlobalU8(kGlobalSavePosFlagAddr, 0u);
                }
            }
        }
        worldMgr = loadGlobalPtr(kGlobalWorldMgrPtrAddr);
    }

    u8* sub6Update = getWorldSubMgr(worldMgr, 6u);
    const u32 canBloodMoon = botw::abi::call<u32>(0x02c2be1cu);
    botw::abi::call<void>(0x0364c3e8u, sub6Update, (canBloodMoon ^ 1u) & 0xffu);

    const u32 condA = botw::abi::call<u32>(0x037fbbe8u);
    const u32 condB = botw::abi::call<u32>(0x03800724u, loadGlobalPtr(kGlobalAudioMgrPtrAddr));
    const u32 condC = botw::abi::call<u32>(0x03150044u, loadGlobalPtr(kGlobalActorMgrPtrAddr));
    if ((condA | condB | condC) == 0u)
        return;
    if (loadU8(loadGlobalPtr(kGlobalSysFlagsPtrAddr), 790u) != 0u)
        return;
    if (botw::abi::call<u32>(0x02de6594u, loadGlobalPtr(kGlobalDispMgrPtrAddr)) != 0u)
        return;

    if (u8* reportMgr = loadGlobalPtr(kGlobalPlayReportPtrAddr)) {
        if (u8* bits = loadPtr(reportMgr, 20u)) {
            if (condA != 0u)
                storeU32(bits, 0u, loadU32(bits, 0u) | 1u);
            if (condB != 0u) {
                u8* bitsB = loadPtr(loadGlobalPtr(kGlobalPlayReportPtrAddr), 20u);
                storeU32(bitsB, 0u, loadU32(bitsB, 0u) | 2u);
            }
            if (condC != 0u) {
                u8* bitsC = loadPtr(loadGlobalPtr(kGlobalPlayReportPtrAddr), 20u);
                storeU32(bitsC, 0u, loadU32(bitsC, 0u) | 4u);
            }
        }
    }

    if (loadGlobalU8(kGlobalBloodMoonLoggedAddr) == 0u) {
        if (u8* reportMgr = loadGlobalPtr(kGlobalPlayReportPtrAddr)) {
            botw::GuestLocal<std::array<u8, 8>> valStr;
            botw::GuestLocal<std::array<u8, 8>> keyStr;
            storeU32(valStr.ptr()->data(), 0u, kStrBloodMoonValAddr);
            storeU32(valStr.ptr()->data(), 4u, kSafeStringVtableAddr);
            storeU32(keyStr.ptr()->data(), 0u, kStrBloodMoonKeyAddr);
            storeU32(keyStr.ptr()->data(), 4u, kSafeStringVtableAddr);
            botw::abi::call<void>(0x034de3d0u, reportMgr, valStr.ptr()->data(),
                                  keyStr.ptr()->data());
        }
        storeGlobalU8(kGlobalBloodMoonLoggedAddr, 1u);
    }

    if (botw::abi::call<u32>(0x02c2be1cu) != 0u) {
        u8* sub6Final = getWorldSubMgr(loadGlobalPtr(kGlobalWorldMgrPtrAddr), 6u);
        botw::abi::call<void>(0x0364c2d0u, sub6Final);
    }
#else
    (void)self;
#endif
}

} // namespace uking

BOTW_EXPORT(0x02c22c40, &uking::setupGameSceneLayers);
BOTW_EXPORT(0x02c25074, &uking::updateGameSceneFadeOrReset);
BOTW_EXPORT(0x02c2c080, &uking::updateGameScene);
