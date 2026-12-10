// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOnMUAssignSaveForUsed.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool OnMUAssignSaveForUsed::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489facu, 0x10489fb0u, 0x1008b1d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008b1c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008b1b4u>>(type);
}

bool OnMUAssignSaveForUsed::oneShot_() {
    botw::abi::call<void>(0x0379a9fcu, detail::ptrOf(mActor), 1u);
    return true;
}

BOTW_EXPORT(0x023462dc, &OnMUAssignSaveForUsed::oneShot_);
BOTW_EXPORT(0x02346224, &constructAction<OnMUAssignSaveForUsed, 0x1008b1ecu>);
BOTW_EXPORT(0x02346288, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023463f8, &OnMUAssignSaveForUsed::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
