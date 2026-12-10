// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEatWithAS.h"

namespace uking::action {

bool EatWithAS::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488120u, 0x10488124u, 0x10037774u>,
        sead::RuntimeTypeInfo::TypeNode<0x104880f8u, 0x104880fcu, 0x10037764u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10037754u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10037744u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10037734u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10037724u>>(type);
}

void EatWithAS::loadParams_() {
    botw::abi::call<void>(0x0217c274u, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x0217dc1c, &EatWithAS::loadParams_);
BOTW_EXPORT(0x0217dbc8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0217bfd0u>);
BOTW_EXPORT(0x0217ddb4, &EatWithAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
