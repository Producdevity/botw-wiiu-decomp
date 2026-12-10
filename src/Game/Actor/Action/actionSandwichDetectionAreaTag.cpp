// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwichDetectionAreaTag.h"

namespace uking::action {

bool SandwichDetectionAreaTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048717cu, 0x10487180u, 0x10011af0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x10011ae0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10011ad0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10011ac0u>>(type);
}

void SandwichDetectionAreaTag::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0327eeccu, this, params);
}
void SandwichDetectionAreaTag::calc_() { botw::abi::tail_call<void>(0x0327eed4u, this); }

BOTW_EXPORT(0x02091180, &SandwichDetectionAreaTag::enter_);
BOTW_EXPORT(0x02091184, &SandwichDetectionAreaTag::calc_);
BOTW_EXPORT(0x02091270, &SandwichDetectionAreaTag::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
