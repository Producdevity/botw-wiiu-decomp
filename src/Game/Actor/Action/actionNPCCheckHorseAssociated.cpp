// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCCheckHorseAssociated.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCCheckHorseAssociated::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489cb4u, 0x10489cb0u, 0x10082304u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100822f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100822e4u>>(type);
}

BOTW_EXPORT(0x0230f818, &constructAction<NPCCheckHorseAssociated, 0x10082354u>);
BOTW_EXPORT(0x0230f87c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0230fe28, &NPCCheckHorseAssociated::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
