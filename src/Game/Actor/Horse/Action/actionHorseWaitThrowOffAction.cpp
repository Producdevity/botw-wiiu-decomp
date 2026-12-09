// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseWaitThrowOffAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool HorseWaitThrowOffAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe00u, 0x10492d14u, 0x102a9950u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a9940u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a9930u>>(type);
}

bool HorseWaitThrowOffAction::init_(sead::Heap* heap) { return true; }

void HorseWaitThrowOffAction::loadParams_() {
    getStaticParam(&mSucceedGear_s, "SucceedGear");
    getStaticParam(&mSetRideAttentionInvalid_s, "SetRideAttentionInvalid");
}

BOTW_EXPORT(0x032d5c1c, &HorseWaitThrowOffAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032d572c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032d5780, &HorseWaitThrowOffAction::init_);
BOTW_EXPORT(0x032d5ac8, &HorseWaitThrowOffAction::loadParams_);

BOTW_EXPORT(0x032d56bc, &constructAction<HorseWaitThrowOffAction, 0x102a999cu>);

} // namespace uking::action
