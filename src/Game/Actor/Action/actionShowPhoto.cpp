// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShowPhoto.h"

namespace uking::action {

void ShowPhoto::loadParams_() { getDynamicParam(&mActorName_d, "ActorName"); }

bool ShowPhoto::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a604u, 0x1048a608u, 0x1009e2ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009e2dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009e2ccu>>(type);
}

BOTW_EXPORT(0x023b3f30, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023b3fcc, &ShowPhoto::loadParams_);
BOTW_EXPORT(0x023b45a4, &ShowPhoto::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
