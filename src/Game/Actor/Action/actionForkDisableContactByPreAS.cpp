// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkDisableContactByPreAS.h"

namespace uking::action {

bool ForkDisableContactByPreAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104889f8u, 0x104889fcu, 0x10050240u>,
        sead::RuntimeTypeInfo::TypeNode<0x104889f0u, 0x104889f4u, 0x10050230u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10050220u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10050210u>>(type);
}

BOTW_EXPORT(0x021fbc14, &ForkDisableContactByPreAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
