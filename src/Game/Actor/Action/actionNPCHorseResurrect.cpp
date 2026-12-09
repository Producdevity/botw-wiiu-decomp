// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCHorseResurrect.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCHorseResurrect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d28u, 0x10489d2cu, 0x10083b9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10083b8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10083b7cu>>(type);
}

BOTW_EXPORT(0x02317560, &constructAction<NPCHorseResurrect, 0x10083bc8u>);
BOTW_EXPORT(0x023175c4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02317854, &NPCHorseResurrect::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
