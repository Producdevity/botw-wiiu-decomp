// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCDyeGoods.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCDyeGoods::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489cc8u, 0x10489cccu, 0x10082724u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10082714u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10082704u>>(type);
}

BOTW_EXPORT(0x023109cc, &constructAction<NPCDyeGoods, 0x10082748u>);
BOTW_EXPORT(0x02310a30, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02310d98, &NPCDyeGoods::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
