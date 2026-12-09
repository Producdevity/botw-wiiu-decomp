// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStartMapOpenDemo.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void StartMapOpenDemo::loadParams_() { getDynamicParam(&mIsPlayerClose_d, "IsPlayerClose"); }

bool StartMapOpenDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a958u, 0x1048a95cu, 0x100a9104u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a90f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a90e4u>>(type);
}

BOTW_EXPORT(0x023f87d8, &constructAction<StartMapOpenDemo, 0x100a913cu>);
BOTW_EXPORT(0x023f8844, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023f893c, &StartMapOpenDemo::loadParams_);
BOTW_EXPORT(0x023f8f30, &StartMapOpenDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
