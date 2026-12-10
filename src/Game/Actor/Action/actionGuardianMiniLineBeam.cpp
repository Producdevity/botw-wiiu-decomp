// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniLineBeam.h"

namespace uking::action {

void GuardianMiniLineBeam::loadParams_() {
    botw::abi::call<void>(0x023ba6f0u, this); // uking::action::SimpleLineBeam::loadParams_
    getStaticParam(&mIceBlockBreakTime_s, "IceBlockBreakTime");
}

bool GuardianMiniLineBeam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489320u, 0x10489324u, 0x10069358u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488f70u, 0x10488f6cu, 0x10069348u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10069338u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10069328u>>(type);
}

void GuardianMiniLineBeam::calc_() {
    botw::abi::call<void>(0x023ba4b4u, this);
    botw::abi::call<void>(0x02272cd0u, this);
    botw::abi::call<void>(0x02272f8cu, this);
}

BOTW_EXPORT(0x0227326c, &GuardianMiniLineBeam::calc_);
BOTW_EXPORT(0x022732a8, &GuardianMiniLineBeam::loadParams_);

BOTW_EXPORT(0x0227366c, &GuardianMiniLineBeam::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
