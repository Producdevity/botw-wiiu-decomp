// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDelete.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void Delete::loadParams_() { getStaticParam(&mDeleteType_s, "DeleteType"); }

bool Delete::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487dc8u, 0x10487dccu, 0x1002f084u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002f074u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002f064u>>(type);
}

BOTW_EXPORT(0x02151810, &constructAction<Delete, 0x1002f0a8u>);
BOTW_EXPORT(0x021519bc, &Delete::loadParams_);
BOTW_EXPORT(0x02151af8, &Delete::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02151bbc, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
