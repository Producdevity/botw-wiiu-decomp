// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDieHomeRun.h"

namespace uking::action {

void DieHomeRun::loadParams_() {
    botw::abi::call<void>(0x0215faccu, this); // base::loadParams_
    getStaticParam(&mToStarHeight_s, "ToStarHeight");
    getStaticParam(&mFallHeight_s, "FallHeight");
}

bool DieHomeRun::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ee8u, 0x10487eecu, 0x10032010u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487ec8u, 0x10487eccu, 0x10032000u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048710cu, 0x10487110u, 0x10031ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487104u, 0x10487108u, 0x10031fe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10031fd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10031fc0u>>(type);
}

bool DieHomeRun::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0215fa58u, this, heap);
}
void DieHomeRun::leave_() { botw::abi::tail_call<void>(0x0215fa94u, this); }

BOTW_EXPORT(0x02160bfc, &DieHomeRun::init_);
BOTW_EXPORT(0x02160d14, &DieHomeRun::leave_);
BOTW_EXPORT(0x02160d18, &DieHomeRun::loadParams_);

BOTW_EXPORT(0x02160ba8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0215fa04u>);
BOTW_EXPORT(0x02160e7c, &DieHomeRun::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
