// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCSaleAppReception.h"

namespace uking::action {

bool NPCSaleAppReception::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489dd8u, 0x10489ddcu, 0x10085548u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10085538u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10085528u>>(type);
}

BOTW_EXPORT(0x0231e844, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231ee40, &NPCSaleAppReception::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
