// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCWaitDynAS.h"

namespace uking::action {

bool NPCWaitDynAS::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ed4u, 0x10489ed8u, 0x100885a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489eccu, 0x10489ed0u, 0x10088594u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10088584u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10088574u>>(type);
}

void NPCWaitDynAS::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0233ac44u, this, params);
}

void NPCWaitDynAS::loadParams_() {
    botw::abi::call<void>(0x0233aeccu, this);
    getDynamicParam(&mDynASName_d, "DynASName");
}

BOTW_EXPORT(0x0233b1e4, &NPCWaitDynAS::loadParams_);
BOTW_EXPORT(0x0233b1e0, &NPCWaitDynAS::enter_);
BOTW_EXPORT(0x0233b18c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0233ab60u>);
BOTW_EXPORT(0x0233b5e8, &NPCWaitDynAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
