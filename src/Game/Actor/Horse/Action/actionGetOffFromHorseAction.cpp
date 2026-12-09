// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionGetOffFromHorseAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GetOffFromHorseAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdbcu, 0x10492cd4u, 0x102a78bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a78acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a789cu>>(type);
}

bool GetOffFromHorseAction::init_(sead::Heap* heap) { return true; }

void GetOffFromHorseAction::loadParams_() {
    getDynamicParam(&mClearDemoMemberIfNotOwned_d, "ClearDemoMemberIfNotOwned");
}

BOTW_EXPORT(0x032c7118, &GetOffFromHorseAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032c6a64, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032c6cf0, &GetOffFromHorseAction::init_);
BOTW_EXPORT(0x032c6cf8, &GetOffFromHorseAction::loadParams_);

BOTW_EXPORT(0x032c69f8, &constructAction<GetOffFromHorseAction, 0x102a7900u>);

} // namespace uking::action
