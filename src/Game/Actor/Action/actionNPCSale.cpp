// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCSale.h"

namespace uking::action {

bool NPCSale::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489dd0u, 0x10489dd4u, 0x10085404u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100853e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100853d4u>>(type);
}

BOTW_EXPORT(0x0231e33c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231e708, &NPCSale::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
