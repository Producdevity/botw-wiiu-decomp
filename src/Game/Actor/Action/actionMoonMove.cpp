// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoonMove.h"

namespace uking::action {

bool MoonMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ad4u, 0x10489ad8u, 0x1007c970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007c960u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007c950u>>(type);
}

BOTW_EXPORT(0x022f781c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022f819c, &MoonMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
