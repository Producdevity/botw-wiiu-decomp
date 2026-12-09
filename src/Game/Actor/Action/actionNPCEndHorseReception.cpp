// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCEndHorseReception.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCEndHorseReception::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ce8u, 0x10489cecu, 0x10082c6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10082c5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10082c4cu>>(type);
}

BOTW_EXPORT(0x02311f80, &constructAction<NPCEndHorseReception, 0x10082c90u>);
BOTW_EXPORT(0x02311fe4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02312340, &NPCEndHorseReception::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
