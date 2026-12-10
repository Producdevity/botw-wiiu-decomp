// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionControlBombEffect.h"

namespace uking::action {

bool ControlBombEffect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487cf8u, 0x10487cfcu, 0x1002d17cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1002d16cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002d15cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002d14cu>>(type);
}

void ControlBombEffect::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0327eeccu, this, params);
}
void ControlBombEffect::calc_() { botw::abi::tail_call<void>(0x0327eed4u, this); }

BOTW_EXPORT(0x02148b3c, &ControlBombEffect::enter_);
BOTW_EXPORT(0x02148b40, &ControlBombEffect::calc_);
BOTW_EXPORT(0x02148c34, &ControlBombEffect::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
