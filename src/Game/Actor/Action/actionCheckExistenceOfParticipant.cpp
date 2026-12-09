// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCheckExistenceOfParticipant.h"

namespace uking::action {

void CheckExistenceOfParticipant::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mInstanceName_d, "InstanceName");
}

bool CheckExistenceOfParticipant::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c14u, 0x10487c18u, 0x1002aed0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002aec0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002aeb0u>>(type);
}

BOTW_EXPORT(0x0213d8a0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0213da90, &CheckExistenceOfParticipant::loadParams_);
BOTW_EXPORT(0x0213e86c, &CheckExistenceOfParticipant::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
