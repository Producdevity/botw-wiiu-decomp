// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossSlowWarpMove.h"

namespace uking::ai {

void PriestBossSlowWarpMove::loadParams_() {
    getStaticParam(&mAfterImage0AppearFrame_s, "AfterImage0AppearFrame");
    getStaticParam(&mAfterImage1AppearFrame_s, "AfterImage1AppearFrame");
    getStaticParam(&mAppearFrame_s, "AppearFrame");
    getStaticParam(&mTurnFirst_s, "TurnFirst");
    getDynamicParam(&mCurrentFrame_d, "CurrentFrame");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveDstPos_d, "MoveDstPos");
    getDynamicParam(&mAfterImage0Pos_d, "AfterImage0Pos");
    getDynamicParam(&mAfterImage1Pos_d, "AfterImage1Pos");
}

bool PriestBossSlowWarpMove::init_(sead::Heap* heap) { return true; }

void PriestBossSlowWarpMove::leave_() {}

bool PriestBossSlowWarpMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d53cu, 0x1048d538u, 0x101432f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101432e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101432d4u>>(type);
}

BOTW_EXPORT(0x0283f9a8, &PriestBossSlowWarpMove::loadParams_);

BOTW_EXPORT(0x0283ee6c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0283eec0, &PriestBossSlowWarpMove::init_);
BOTW_EXPORT(0x0283f9a4, &PriestBossSlowWarpMove::leave_);
BOTW_EXPORT(0x02840748, &PriestBossSlowWarpMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
