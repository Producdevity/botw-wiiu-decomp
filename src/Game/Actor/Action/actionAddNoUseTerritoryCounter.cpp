// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAddNoUseTerritoryCounter.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AddNoUseTerritoryCounter::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (botw::abi::call<u32>(0x030ea2f4u, this) != 0u) {
        const u32 min_v = static_cast<u32>(mRandMin);
        const u32 max_v = static_cast<u32>(mRandMax);
        s32 chosen = 0;
        if (min_v == max_v) {
            chosen = static_cast<s32>(min_v);
        } else {
            const u32 r = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
            const u32 span = max_v - min_v;
            const u32 hi = static_cast<u32>((static_cast<u64>(r) * static_cast<u64>(span)) >> 32);
            chosen = static_cast<s32>(hi + min_v);
        }
        mTimerValue = static_cast<f32>(chosen);
        auto* timer_state = reinterpret_cast<be<s32>*>(mTimerObj);
        if (static_cast<s32>(*timer_state) == 2) {
            *timer_state = 0;
        }
        if (static_cast<f32>(*detail::ptrOf(mTerritoryArea_m)) >
            detail::readGlobal<f32>(0x10015098u)) {
            *detail::ptrOf(mIsUseTerritory_a) = true;
        }
    }
    mFlags.set(Flag_Changeable);
}

void AddNoUseTerritoryCounter::calc_() {
    if (!detail::readBool(*mIsUseTerritory_a))
        return;
    const f32 threshold = detail::readGlobal<f32>(0x10015098u);
    const bool was_below = static_cast<f32>(mTimerValue) < threshold;
    botw::abi::call<void>(0x02b33194u, mTimerObj);
    if (!was_below && static_cast<f32>(mTimerValue) < threshold)
        *mIsUseTerritory_a = false;
}

void AddNoUseTerritoryCounter::loadParams_() {
    getStaticParam(&mCounter_s, "Counter");
    getStaticParam(&mCamDist_s, "CamDist");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
    getAITreeVariable(&mIsUseTerritory_a, "IsUseTerritory");
}

bool AddNoUseTerritoryCounter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487284u, 0x10487288u, 0x10015088u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10015078u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10015068u>>(type);
}

BOTW_EXPORT(0x020b46f8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020b47f4, &AddNoUseTerritoryCounter::enter_);
BOTW_EXPORT(0x020b4904, &AddNoUseTerritoryCounter::calc_);
BOTW_EXPORT(0x020b49a0, &AddNoUseTerritoryCounter::loadParams_);
BOTW_EXPORT(0x020b4b34, &AddNoUseTerritoryCounter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
