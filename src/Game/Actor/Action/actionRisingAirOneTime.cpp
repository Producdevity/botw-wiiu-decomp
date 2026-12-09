// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRisingAirOneTime.h"

namespace uking::action {

bool RisingAirOneTime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a368u, 0x1048a36cu, 0x1009672cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d68u, 0x10486d6cu, 0x1009671cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009670cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100966fcu>>(type);
}

BOTW_EXPORT(0x0238d5ac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020ea5bcu>);
BOTW_EXPORT(0x0238dad8, &RisingAirOneTime::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
