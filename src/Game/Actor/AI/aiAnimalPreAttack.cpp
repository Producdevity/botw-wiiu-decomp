// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalPreAttack.h"

namespace uking::ai {

bool AnimalPreAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b2d8u, 0x1048b2d4u, 0x100ca3fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ca3ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ca3dcu>>(type);
}

bool AnimalPreAttack::init_(sead::Heap* heap) { return true; }

void AnimalPreAttack::leave_() {}

void AnimalPreAttack::loadParams_() {
    getStaticParam(&mForceEndTime_s, "ForceEndTime");
    getStaticParam(&mKeepDistCheckLength_s, "KeepDistCheckLength");
    getStaticParam(&mBackCliffCheckLength_s, "BackCliffCheckLength");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x024d7188, &AnimalPreAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024d608c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024d60e0, &AnimalPreAttack::init_);
BOTW_EXPORT(0x024d6a44, &AnimalPreAttack::leave_);
BOTW_EXPORT(0x024d6a48, &AnimalPreAttack::loadParams_);

} // namespace uking::ai
