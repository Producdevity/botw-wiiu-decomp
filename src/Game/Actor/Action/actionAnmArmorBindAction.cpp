// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmArmorBindAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AnmArmorBindAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fbc4u, 0x104928fcu, 0x1029952cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbc0u, 0x104928f8u, 0x1029951cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029950cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102994fcu>>(type);
}

bool AnmArmorBindAction::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0325f59cu, this, heap);
}
void AnmArmorBindAction::calc_() { botw::abi::tail_call<void>(0x0325fbecu, this); }
void AnmArmorBindAction::leave_() { botw::abi::tail_call<void>(0x0325fd38u, this); }
void AnmArmorBindAction::loadParams_() { botw::abi::tail_call<void>(0x0325ff5cu, this); }

BOTW_EXPORT(0x0325f068, &AnmArmorBindAction::init_);
BOTW_EXPORT(0x0325f15c, &AnmArmorBindAction::calc_);
BOTW_EXPORT(0x0325f160, &AnmArmorBindAction::leave_);
BOTW_EXPORT(0x0325f164, &AnmArmorBindAction::loadParams_);
BOTW_EXPORT(0x0325f014, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0325f420u>);
BOTW_EXPORT(0x0325f21c, &AnmArmorBindAction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0325efb0,
            &constructActionWithPad<AnmArmorBindAction, 0x10299560u, 0x0325f3b0u, 0x8u>);

} // namespace uking::action
