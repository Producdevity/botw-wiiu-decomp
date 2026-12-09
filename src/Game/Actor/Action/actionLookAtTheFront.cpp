// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLookAtTheFront.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void LookAtTheFront::loadParams_() { getDynamicParam(&mIsValid_d, "IsValid"); }

bool LookAtTheFront::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104899c4u, 0x104899c8u, 0x1007a770u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007a760u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007a750u>>(type);
}

BOTW_EXPORT(0x022e92cc, &constructAction<LookAtTheFront, 0x1007a7c0u>);
BOTW_EXPORT(0x022e9338, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022e9454, &LookAtTheFront::loadParams_);
BOTW_EXPORT(0x022e9874, &LookAtTheFront::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
