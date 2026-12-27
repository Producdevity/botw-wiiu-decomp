// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiForestGiantChanceWait.h"

namespace uking::ai {

bool ForestGiantChanceWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c000u, 0x1048bffcu, 0x100f8a04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f89f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f89e4u>>(type);
}

bool ForestGiantChanceWait::init_(sead::Heap* heap) { return true; }

void ForestGiantChanceWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mIsChanceRolled = 0;
    const bool has_child = botw::abi::call<s32>(0x030e9a80u, this, 0u) != 0 ||
                           botw::abi::call<s32>(0x030e9a80u, this, 4u) != 0 ||
                           botw::abi::call<s32>(0x030e9a80u, this, 1u) != 0;
    if (botw::abi::call<s32>(0x0261e190u, this) != 0) {
        botw::abi::call<void>(0x0261e4a4u, this);
        return;
    }
    if (has_child) {
        botw::abi::call<void>(0x0261e56cu, this, 1u);
        return;
    }
    botw::abi::call<void>(0x0261e7b4u, this);
}

void ForestGiantChanceWait::loadParams_() {
    getStaticParam(&mChanceRate_s, "ChanceRate");
    getStaticParam(&mCorrectRate_s, "CorrectRate");
    getStaticParam(&mTurnStartAngle_s, "TurnStartAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0261f6bc, &ForestGiantChanceWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0261e134, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0261e188, &ForestGiantChanceWait::init_);
BOTW_EXPORT(0x0261e858, &ForestGiantChanceWait::enter_);
BOTW_EXPORT(0x0261ed14, &ForestGiantChanceWait::loadParams_);

} // namespace uking::ai
