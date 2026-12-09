// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonStunRecover.h"

namespace uking::action {

bool GanonStunRecover::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488fb8u, 0x10488fbcu, 0x10060414u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10060404u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100603f4u>>(type);
}

BOTW_EXPORT(0x022467f4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02246ea0, &GanonStunRecover::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
