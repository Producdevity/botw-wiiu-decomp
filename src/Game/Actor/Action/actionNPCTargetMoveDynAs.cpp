// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTargetMoveDynAs.h"

namespace uking::action {

bool NPCTargetMoveDynAs::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489e94u, 0x10489e98u, 0x10086ea0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489e44u, 0x10489e40u, 0x10086e90u>,
        sead::RuntimeTypeInfo::TypeNode<0x104881d4u, 0x104881d0u, 0x10086e80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10086e70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10086e60u>>(type);
}

void NPCTargetMoveDynAs::loadParams_() {
    botw::abi::call<void>(0x0232f5c8u, this);
    getDynamicParam(&mDynASKeyName_d, "DynASKeyName");
}

BOTW_EXPORT(0x0233003c, &NPCTargetMoveDynAs::loadParams_);
BOTW_EXPORT(0x0232ffe8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0232c30cu>);
BOTW_EXPORT(0x0233053c, &NPCTargetMoveDynAs::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
