// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsFireYunBoFlagControl.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool RemainsFireYunBoFlagControl::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a260u, 0x1048a264u, 0x100933c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100933b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100933a4u>>(type);
}

bool RemainsFireYunBoFlagControl::init_(sead::Heap* heap) { return true; }

void RemainsFireYunBoFlagControl::leave_() {}

void RemainsFireYunBoFlagControl::loadParams_() {
    getMapUnitParam(&mRemainsFireYunBoFlagType_m, "RemainsFireYunBoFlagType");
}

void RemainsFireYunBoFlagControl::calc_() {}

BOTW_EXPORT(0x0237a86c, &RemainsFireYunBoFlagControl::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0237a520, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0237a574, &RemainsFireYunBoFlagControl::init_);
BOTW_EXPORT(0x0237a748, &RemainsFireYunBoFlagControl::leave_);
BOTW_EXPORT(0x0237a74c, &RemainsFireYunBoFlagControl::loadParams_);

BOTW_EXPORT(0x0237a4b4, &constructAction<RemainsFireYunBoFlagControl, 0x1009341cu>);
BOTW_EXPORT(0x0237a744, &RemainsFireYunBoFlagControl::calc_);

} // namespace uking::action
