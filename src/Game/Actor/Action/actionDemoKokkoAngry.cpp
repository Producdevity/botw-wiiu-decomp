// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoKokkoAngry.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void DemoKokkoAngry::loadParams_() { getStaticParam(&mWaitTime_s, "WaitTime"); }

bool DemoKokkoAngry::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e50u, 0x10487e54u, 0x10030788u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10030778u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10030768u>>(type);
}

void DemoKokkoAngry::calc_() {
    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x14));
    f32 fval_1 = detail::readField<f32>(this, 0x14);
    if (fval_1 > 1.1920929e-07f) {
        return;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x02158ff8, &DemoKokkoAngry::calc_);
BOTW_EXPORT(0x02158e0c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02159060, &DemoKokkoAngry::loadParams_);
BOTW_EXPORT(0x02159368, &DemoKokkoAngry::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
