// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipedQuiver.h"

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

BOTW_EXPORT(0x02190ce4, &EquipedQuiver::calc_);
BOTW_EXPORT(0x02191188, &EquipedQuiver::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021908b0, &constructActionWithPad<EquipedQuiver, 0x1003afecu, 0x03268698u, 0x7cu>);

} // namespace uking::action
