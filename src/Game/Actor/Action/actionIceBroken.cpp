// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIceBroken.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool IceBroken::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489608u, 0x1048960cu, 0x100709acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007099cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007098cu>>(type);
}

void IceBroken::calc_() { botw::abi::tail_call<void>(0x030ea2ccu, this); }

BOTW_EXPORT(0x022a1cb0, &IceBroken::calc_);
BOTW_EXPORT(0x022a1bec, &constructAction<IceBroken, 0x100709bcu>);
BOTW_EXPORT(0x022a1c50, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022a1d5c, &IceBroken::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
