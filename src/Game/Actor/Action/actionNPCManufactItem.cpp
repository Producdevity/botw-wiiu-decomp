// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCManufactItem.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCManufactItem::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d70u, 0x10489d74u, 0x10084680u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10084670u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10084660u>>(type);
}

BOTW_EXPORT(0x0231aac8, &constructAction<NPCManufactItem, 0x100846a4u>);
BOTW_EXPORT(0x0231ab2c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231ae94, &NPCManufactItem::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
