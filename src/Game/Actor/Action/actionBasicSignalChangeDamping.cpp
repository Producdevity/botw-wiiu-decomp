// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBasicSignalChangeDamping.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BasicSignalChangeDamping::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487884u, 0x10487888u, 0x10021d9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10021d8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10021d7cu>>(type);
}

bool BasicSignalChangeDamping::init_(sead::Heap* heap) { return true; }

void BasicSignalChangeDamping::enter_(ksys::act::ai::InlineParamPack* params) {}

void BasicSignalChangeDamping::leave_() {}

void BasicSignalChangeDamping::loadParams_() {
    getStaticParam(&mLinearDamping_s, "LinearDamping");
    getStaticParam(&mAngularDamping_s, "AngularDamping");
}

BOTW_EXPORT(0x021066b8, &BasicSignalChangeDamping::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02106490, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021064e4, &BasicSignalChangeDamping::init_);
BOTW_EXPORT(0x021064ec, &BasicSignalChangeDamping::enter_);
BOTW_EXPORT(0x02106560, &BasicSignalChangeDamping::leave_);
BOTW_EXPORT(0x02106564, &BasicSignalChangeDamping::loadParams_);

BOTW_EXPORT(0x02106420, &constructAction<BasicSignalChangeDamping, 0x10021dd4u>);

} // namespace uking::action
