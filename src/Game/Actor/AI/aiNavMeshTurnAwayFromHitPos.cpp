// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNavMeshTurnAwayFromHitPos.h"

namespace uking::ai {

bool NavMeshTurnAwayFromHitPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cd8cu, 0x1048cd88u, 0x1012b2f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012b2e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012b2d0u>>(type);
}

bool NavMeshTurnAwayFromHitPos::init_(sead::Heap* heap) { return true; }

void NavMeshTurnAwayFromHitPos::leave_() {}

void NavMeshTurnAwayFromHitPos::loadParams_() {
    getStaticParam(&mNumLOSCheckMax_s, "NumLOSCheckMax");
    getStaticParam(&mLOSCheckLength_s, "LOSCheckLength");
    getStaticParam(&mMoveToSafePosAfterTurn_s, "MoveToSafePosAfterTurn");
    getDynamicParam(&mHitPos_d, "HitPos");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0277e66c, &NavMeshTurnAwayFromHitPos::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0277d65c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0277d6b0, &NavMeshTurnAwayFromHitPos::init_);
BOTW_EXPORT(0x0277dfe0, &NavMeshTurnAwayFromHitPos::leave_);
BOTW_EXPORT(0x0277dfe4, &NavMeshTurnAwayFromHitPos::loadParams_);

} // namespace uking::ai
