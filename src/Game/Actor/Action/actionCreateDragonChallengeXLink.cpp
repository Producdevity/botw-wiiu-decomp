// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCreateDragonChallengeXLink.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void CreateDragonChallengeXLink::loadParams_() {
    getDynamicParam(&mXLinkHandleIndex_d, "XLinkHandleIndex");
}

bool CreateDragonChallengeXLink::init_(sead::Heap* heap) { return true; }

bool CreateDragonChallengeXLink::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e60u, 0x10486e64u, 0x1000bf68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000bf58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000bf48u>>(type);
}

BOTW_EXPORT(0x02070f64, &CreateDragonChallengeXLink::loadParams_);

BOTW_EXPORT(0x02070e00, &constructAction<CreateDragonChallengeXLink, 0x1000bf94u>);
BOTW_EXPORT(0x02070e6c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02070f5c, &CreateDragonChallengeXLink::init_);
BOTW_EXPORT(0x02071384, &CreateDragonChallengeXLink::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
