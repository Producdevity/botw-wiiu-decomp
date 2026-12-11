// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonBattleOnFloorRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct GanonFloorActorView {
    BOTW_PAD(0x00, 0xea4);
    be<u32> mFlagsEA4{};
};
BOTW_CHECK_OFFSET(GanonFloorActorView, mFlagsEA4, 0xea4);

} // namespace

bool GanonBattleOnFloorRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c0b4u, 0x1048c0b8u, 0x100fba84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fba74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fba64u>>(type);
}

void GanonBattleOnFloorRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mField30 = static_cast<f32>(static_cast<f64>(static_cast<f32>(mField2C)));
    mField34 = -1.0f;
    using GanonType = sead::RuntimeTypeInfo::TypeNode<0x10488f34u, 0x10488f38u, 0x100fbad4u>;
    if (auto* ganon =
            reinterpret_cast<GanonFloorActorView*>(dynamicCast<GanonType>(rawPtr(mActor), 0xe8u))) {
        if ((static_cast<u32>(ganon->mFlagsEA4) & 0x2000u) != 0u) {
            botw::abi::call<void>(0x026317ccu, this, 1u);
            ganon->mFlagsEA4 = static_cast<u32>(ganon->mFlagsEA4) & ~0x2000u;
            return;
        }
    }
    u8 no_wait_raw{};
    if (!botw::abi::call<bool>(0x030e9a80u, this, 0u)) {
        std::memcpy(&no_wait_raw, rawPtr(mIsNoWait_d), sizeof(no_wait_raw));
        if (no_wait_raw == 0u) {
            botw::abi::call<void>(0x026317ccu, this, 0u);
            return;
        }
    }
    botw::abi::call<void>(0x026317ccu, this, 1u);
}

void GanonBattleOnFloorRoot::leave_() {}

void GanonBattleOnFloorRoot::loadParams_() {
    getStaticParam(&mFarAttackDist_s, "FarAttackDist");
    getDynamicParam(&mIsNoWait_d, "IsNoWait");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x026329a4, &GanonBattleOnFloorRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026315a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02631a04, &GanonBattleOnFloorRoot::enter_);
BOTW_EXPORT(0x02631e00, &GanonBattleOnFloorRoot::leave_);
BOTW_EXPORT(0x02631e04, &GanonBattleOnFloorRoot::loadParams_);

} // namespace uking::ai
