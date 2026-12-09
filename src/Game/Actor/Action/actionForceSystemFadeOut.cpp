// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForceSystemFadeOut.h"

namespace uking::action {

bool ForceSystemFadeOut::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486f84u, 0x10486f88u, 0x1000e008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000dff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000dfe8u>>(type);
}

BOTW_EXPORT(0x0207bbc8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0207bee4, &ForceSystemFadeOut::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
