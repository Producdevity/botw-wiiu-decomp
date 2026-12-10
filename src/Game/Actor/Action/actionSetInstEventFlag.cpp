// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetInstEventFlag.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SetInstEventFlag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a514u, 0x1048a518u, 0x1009b9d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009b9c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009b9b0u>>(type);
}

bool SetInstEventFlag::oneShot_() {
    if (detail::ptrOf(mActor) == nullptr) {
        return false;
    }
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x364, static_cast<u32>((val_1 | 8u)));
    return false;
}

BOTW_EXPORT(0x023a6fbc, &SetInstEventFlag::oneShot_);
BOTW_EXPORT(0x023a6f04, &constructAction<SetInstEventFlag, 0x1009b9e8u>);
BOTW_EXPORT(0x023a6f68, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a70cc, &SetInstEventFlag::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
