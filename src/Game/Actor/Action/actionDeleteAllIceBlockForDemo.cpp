// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDeleteAllIceBlockForDemo.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DeleteAllIceBlockForDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487dd0u, 0x10487dd4u, 0x1002f1c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002f1b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002f1a8u>>(type);
}

BOTW_EXPORT(0x02151c10, &constructAction<DeleteAllIceBlockForDemo, 0x1002f1e0u>);
BOTW_EXPORT(0x02151c74, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02151dec, &DeleteAllIceBlockForDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
