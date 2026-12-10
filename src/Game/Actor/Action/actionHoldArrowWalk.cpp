// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHoldArrowWalk.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool HoldArrowWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489400u, 0x10489404u, 0x1006b50cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x1006b4fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006b4ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006b4dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006b4ccu>>(type);
}

void HoldArrowWalk::loadParams_() {
    botw::abi::call<void>(0x022f9758u, this);
    getStaticParam(&mHoldWeaponIdx_s, "HoldWeaponIdx");
}

BOTW_EXPORT(0x0227d124, &HoldArrowWalk::loadParams_);
BOTW_EXPORT(0x0227d274, &HoldArrowWalk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0227cdec, &constructActionWithPad<HoldArrowWalk, 0x1006b554u, 0x022f88ccu, 0x80u>);

} // namespace uking::action
