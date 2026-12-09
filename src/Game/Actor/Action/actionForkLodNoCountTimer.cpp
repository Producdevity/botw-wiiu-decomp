// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkLodNoCountTimer.h"

namespace uking::action {

bool ForkLodNoCountTimer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488be8u, 0x10488becu, 0x10055470u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10055460u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10055450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10055440u>>(type);
}

void ForkLodNoCountTimer::leave_() { botw::abi::tail_call<void>(0x0221da18u, this); }

void ForkLodNoCountTimer::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this); // base::loadParams_
    getStaticParam(&mWaitFrame_s, "WaitFrame");
    getStaticParam(&mWaitFrameRand_s, "WaitFrameRand");
    getStaticParam(&mCamDist_s, "CamDist");
    getStaticParam(&mIsTrgStart_s, "IsTrgStart");
}

BOTW_EXPORT(0x02211348, &ForkLodNoCountTimer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02210f58, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221d998u>);
BOTW_EXPORT(0x022111a8, &ForkLodNoCountTimer::leave_);
BOTW_EXPORT(0x022111ac, &ForkLodNoCountTimer::loadParams_);

} // namespace uking::action
