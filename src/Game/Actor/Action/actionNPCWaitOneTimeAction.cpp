// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCWaitOneTimeAction.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCWaitOneTimeAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489eecu, 0x10489ef0u, 0x100889fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489eccu, 0x10489ed0u, 0x100889ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100889dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100889ccu>>(type);
}

void NPCWaitOneTimeAction::calc_() {
    botw::abi::call<void>(0x0233ad30u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    u32 res_2 = botw::abi::call<u32>(0x0370e3bcu, val_1, 0x0u, 0x0u);
    if (res_2 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x0233c548, &NPCWaitOneTimeAction::calc_);
BOTW_EXPORT(0x0233c4f4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0233ab60u>);
BOTW_EXPORT(0x0233c680, &NPCWaitOneTimeAction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0233c490,
            &constructActionWithPad<NPCWaitOneTimeAction, 0x10088a14u, 0x0233aabcu, 0x10u>);

} // namespace uking::action
