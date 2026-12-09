// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCSellHorse.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCSellHorse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489e00u, 0x10489e04u, 0x10085ce4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10085cd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10085cc4u>>(type);
}

BOTW_EXPORT(0x023213ac, &constructAction<NPCSellHorse, 0x10085d34u>);
BOTW_EXPORT(0x02321410, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023217b8, &NPCSellHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
