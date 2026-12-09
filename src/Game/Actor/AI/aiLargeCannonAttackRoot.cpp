// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLargeCannonAttackRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void LargeCannonAttackRoot::loadParams_() { getStaticParam(&mAttackWaitTime_s, "AttackWaitTime"); }

bool LargeCannonAttackRoot::init_(sead::Heap* heap) { return true; }

void LargeCannonAttackRoot::leave_() {}

bool LargeCannonAttackRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c87cu, 0x1048c880u, 0x1011ba50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011ba40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011ba30u>>(type);
}

BOTW_EXPORT(0x02714cf8, &LargeCannonAttackRoot::loadParams_);

BOTW_EXPORT(0x02714b00, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02714b54, &LargeCannonAttackRoot::init_);
BOTW_EXPORT(0x02714cf4, &LargeCannonAttackRoot::leave_);
BOTW_EXPORT(0x02714d94, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02714ddc, &LargeCannonAttackRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
