// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipedQuiver.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EquipedQuiver::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048824cu, 0x10488250u, 0x1003af90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488244u, 0x10488248u, 0x1003af80u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879f8u, 0x104879fcu, 0x1003af70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003af50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003aed8u>>(type);
}

void EquipedQuiver::calc_() { botw::abi::tail_call<void>(0x03261828u, this); }

void EquipedQuiver::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x03261774u, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x1003afd4u), 0u, 0u, 0u, -1.0f);
    botw::abi::call<void>(0x02190bbcu, this);
}

BOTW_EXPORT(0x02190c8c, &EquipedQuiver::enter_);
BOTW_EXPORT(0x02190ce4, &EquipedQuiver::calc_);
BOTW_EXPORT(0x02191188, &EquipedQuiver::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021908b0, &constructActionWithPad<EquipedQuiver, 0x1003afecu, 0x03268698u, 0x7cu>);

} // namespace uking::action
