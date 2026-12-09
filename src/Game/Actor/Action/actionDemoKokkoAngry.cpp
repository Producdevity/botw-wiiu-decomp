// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoKokkoAngry.h"

namespace uking::action {

void DemoKokkoAngry::loadParams_() { getStaticParam(&mWaitTime_s, "WaitTime"); }

bool DemoKokkoAngry::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e50u, 0x10487e54u, 0x10030788u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10030778u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10030768u>>(type);
}

BOTW_EXPORT(0x02158e0c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02159060, &DemoKokkoAngry::loadParams_);
BOTW_EXPORT(0x02159368, &DemoKokkoAngry::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
