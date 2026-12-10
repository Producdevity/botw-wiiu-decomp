// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCLerpDynAS.h"

namespace uking::action {

bool NPCLerpDynAS::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d58u, 0x10489d5cu, 0x10084224u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489d50u, 0x10489d54u, 0x10084214u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10084204u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100841f4u>>(type);
}

void NPCLerpDynAS::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x03324f50u, this, params);
}
void NPCLerpDynAS::calc_() { botw::abi::tail_call<void>(0x03325260u, this); }
void NPCLerpDynAS::leave_() { botw::abi::tail_call<void>(0x033255b8u, this); }

void NPCLerpDynAS::loadParams_() {
    botw::abi::call<void>(0x033255f0u, this);
    getDynamicParam(&mDynASName_d, "DynASName");
}

BOTW_EXPORT(0x023191c0, &NPCLerpDynAS::loadParams_);
BOTW_EXPORT(0x023191b4, &NPCLerpDynAS::enter_);
BOTW_EXPORT(0x023191b8, &NPCLerpDynAS::calc_);
BOTW_EXPORT(0x023191bc, &NPCLerpDynAS::leave_);
BOTW_EXPORT(0x023195c4, &NPCLerpDynAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
