// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiForestGiantClosestAttackSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool ForestGiantClosestAttackSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c008u, 0x1048c004u, 0x100f8c3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f8c2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f8c1cu>>(type);
}

bool ForestGiantClosestAttackSelect::init_(sead::Heap* heap) { return true; }

void ForestGiantClosestAttackSelect::leave_() {}

void ForestGiantClosestAttackSelect::loadParams_() {
    getStaticParam(&mHipDropRate_s, "HipDropRate");
    getStaticParam(&mHipDropRateFar_s, "HipDropRateFar");
    getStaticParam(&mFarDist_s, "FarDist");
}

bool ForestGiantClosestAttackSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool ForestGiantClosestAttackSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0261fe58, &ForestGiantClosestAttackSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0261f808, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0261f85c, &ForestGiantClosestAttackSelect::init_);
BOTW_EXPORT(0x0261fcf0, &ForestGiantClosestAttackSelect::leave_);
BOTW_EXPORT(0x0261fcf4, &ForestGiantClosestAttackSelect::loadParams_);

BOTW_EXPORT(0x0261ff14, &ForestGiantClosestAttackSelect::isFinished);
BOTW_EXPORT(0x0261ff50, &ForestGiantClosestAttackSelect::isFailed);

} // namespace uking::ai
