// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLastBossRecognizeRoot.h"

namespace uking::ai {

void LastBossRecognizeRoot::loadParams_() {
    getStaticParam(&mAttackNum_s, "AttackNum");
    getStaticParam(&mAttackRandNum_s, "AttackRandNum");
    getStaticParam(&mWarpStartDist_s, "WarpStartDist");
    getStaticParam(&mForceWarpRetryDist_s, "ForceWarpRetryDist");
    getDynamicParam(&mIsAttackPatternFixed_d, "IsAttackPatternFixed");
}

bool LastBossRecognizeRoot::init_(sead::Heap* heap) { return true; }

void LastBossRecognizeRoot::leave_() {}

bool LastBossRecognizeRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c8d4u, 0x1048c8d8u, 0x1011d11cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011d10cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011d0fcu>>(type);
}

BOTW_EXPORT(0x0271dcc4, &LastBossRecognizeRoot::loadParams_);

BOTW_EXPORT(0x0271d534, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0271d588, &LastBossRecognizeRoot::init_);
BOTW_EXPORT(0x0271dcc0, &LastBossRecognizeRoot::leave_);
BOTW_EXPORT(0x0271eb1c, &LastBossRecognizeRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
