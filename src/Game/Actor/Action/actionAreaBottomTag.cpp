// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaBottomTag.h"

namespace uking::action {

bool AreaBottomTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487634u, 0x10487638u, 0x1001bc60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1001bc50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001bc40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001bc30u>>(type);
}

void AreaBottomTag::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0327eeccu, this, params);
}
void AreaBottomTag::calc_() { botw::abi::tail_call<void>(0x0327eed4u, this); }

BOTW_EXPORT(0x020ddc7c, &AreaBottomTag::enter_);
BOTW_EXPORT(0x020ddc80, &AreaBottomTag::calc_);
BOTW_EXPORT(0x020ddd74, &AreaBottomTag::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
