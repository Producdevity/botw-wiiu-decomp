// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWizzrobeCombatMove.h"

namespace uking::ai {

bool WizzrobeCombatMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e2fcu, 0x1048e2f8u, 0x10173fe8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10173fd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10173fc8u>>(type);
}

bool WizzrobeCombatMove::init_(sead::Heap* heap) { return true; }

void WizzrobeCombatMove::leave_() { botw::abi::tail_call<void>(0x02984ca8u, this); }

void WizzrobeCombatMove::loadParams_() {
    getStaticParam(&mMoveCountMin_s, "MoveCountMin");
    getStaticParam(&mMoveCountMax_s, "MoveCountMax");
    getStaticParam(&mDistY_s, "DistY");
    getStaticParam(&mRetryLength_s, "RetryLength");
    getStaticParam(&mMaxDistXZ_s, "MaxDistXZ");
    getStaticParam(&mMinDistXZ_s, "MinDistXZ");
    getStaticParam(&mEscapeLength_s, "EscapeLength");
    getStaticParam(&mIgnoreHideActionASName_s, "IgnoreHideActionASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mAttPos_d, "AttPos");
    getAITreeVariable(&mIsWizzrobeInBattleAreaFlag_a, "IsWizzrobeInBattleAreaFlag");
}

bool WizzrobeCombatMove::isChangeable() const { return false; }

BOTW_EXPORT(0x02985d78, &WizzrobeCombatMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02983be4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02983c38, &WizzrobeCombatMove::init_);
BOTW_EXPORT(0x02985214, &WizzrobeCombatMove::leave_);
BOTW_EXPORT(0x02985218, &WizzrobeCombatMove::loadParams_);

BOTW_EXPORT(0x02985e34, &WizzrobeCombatMove::isChangeable);

} // namespace uking::ai
