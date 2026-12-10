// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyLost.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void EnemyLost::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mRailCheckInterval_s, "RailCheckInterval");
    getStaticParam(&mSealForceReturn_s, "SealForceReturn");
    getStaticParam(&mForceReturnNoCameraRad_s, "ForceReturnNoCameraRad");
}

bool EnemyLost::init_(sead::Heap* heap) { return true; }

void EnemyLost::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* state = actorState(rawPtr(mActor));
    state->mActorFlags2 = static_cast<u32>(state->mActorFlags2) & ~0x03000000u;
    vcallSelf<void, 0x114u>(this, params);
}

void EnemyLost::leave_() {}

bool EnemyLost::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd44u, 0x1048bd48u, 0x100ec918u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ec908u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ec8f8u>>(type);
}

bool EnemyLost::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyLost::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool EnemyLost::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x025baa68, &EnemyLost::loadParams_);

BOTW_EXPORT(0x025ba678, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025ba6cc, &EnemyLost::init_);
BOTW_EXPORT(0x025ba6d4, &EnemyLost::enter_);
BOTW_EXPORT(0x025baa64, &EnemyLost::leave_);
BOTW_EXPORT(0x025bb2cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025bb314, &EnemyLost::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02883c80, &EnemyLost::isChangeable);

BOTW_EXPORT(0x02883cbc, &EnemyLost::isFinished);
BOTW_EXPORT(0x02883d20, &EnemyLost::isFailed);

} // namespace uking::ai
