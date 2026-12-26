// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBoxWaterRoot.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool BoxWaterRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b6e0u, 0x1048b6e4u, 0x100d6ea4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d6e94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d6e84u>>(type);
}

void BoxWaterRoot::loadParams_() {
    getMapUnitParam(&mWaterMaterial_m, "WaterMaterial");
    getMapUnitParam(&mFlowSpeedFactor_m, "FlowSpeedFactor");
    getMapUnitParam(&mWaterfallRadius_m, "WaterfallRadius");
    getMapUnitParam(&mWaterfallLength_m, "WaterfallLength");
    getMapUnitParam(&mWaterfallThickness_m, "WaterfallThickness");
    getMapUnitParam(&mWaterfallAngle_m, "WaterfallAngle");
    getMapUnitParam(&mSoundInDoorType_m, "SoundInDoorType");
}

void BoxWaterRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kInitWater = 0x0252c91cu;
    constexpr u32 kGetWaterSoundMgr = 0x0252bf5cu;
    constexpr u32 kRegisterWater = 0x03559594u;
    constexpr s32 kActorScale = 0x274;
    enum WaterMaterial : s32 { WaterMaterial_Water = 0, WaterMaterial_ClearWater = 3 };
    enum InDoorType : s32 { InDoorType_Default = 0 };
    (void)params;
    botw::abi::call<void>(kInitWater, this);
    auto* water = detail::ptrOf(mWater);
    if (water == nullptr)
        return;
    const auto* in_door_type = detail::ptrOf(mSoundInDoorType_m);
    if (in_door_type != nullptr && *in_door_type != InDoorType_Default)
        return;
    const s32 material = *mWaterMaterial_m;
    if (material != WaterMaterial_Water && material != WaterMaterial_ClearWater)
        return;
    if (auto* mgr = botw::abi::call<void*>(kGetWaterSoundMgr)) {
        const auto* actor = detail::ptrOf(mActor);
        const f32 scale = actor != nullptr ? detail::readField<f32>(actor, kActorScale) : 0.0f;
        botw::abi::call<void>(kRegisterWater, mgr, water, scale);
    }
}

BOTW_EXPORT(0x0252ddf0, &BoxWaterRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0252da9c, &BoxWaterRoot::loadParams_);
BOTW_EXPORT(0x0252d830, &BoxWaterRoot::enter_);

} // namespace uking::ai
