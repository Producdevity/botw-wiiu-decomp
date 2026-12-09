// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkEmitChmFieldByContact.h"

namespace uking::action {

bool ForkEmitChmFieldByContact::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a64u, 0x10488a68u, 0x10051250u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888d4u, 0x104888d8u, 0x10051240u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888ccu, 0x104888d0u, 0x10051230u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10051220u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10051210u>>(type);
}

BOTW_EXPORT(0x021fefd0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022264f8u>);
BOTW_EXPORT(0x021ff2dc, &ForkEmitChmFieldByContact::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
