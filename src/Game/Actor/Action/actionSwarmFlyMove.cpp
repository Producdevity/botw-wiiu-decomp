// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwarmFlyMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SwarmFlyMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa48u, 0x1048aa4cu, 0x100abf70u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879acu, 0x104879a8u, 0x100abf60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100abf50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100abf40u>>(type);
}

bool SwarmFlyMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021da624u, this, heap);
}
void SwarmFlyMove::leave_() { botw::abi::tail_call<void>(0x021db090u, this); }

void SwarmFlyMove::loadParams_() {
    botw::abi::call<void>(0x021db0e8u, this);
    getStaticParam(&mIgnoreSensorTime_s, "IgnoreSensorTime");
    getStaticParam(&mSubAccRateMin_s, "SubAccRateMin");
    getStaticParam(&mSubAccRateMax_s, "SubAccRateMax");
    getStaticParam(&mMaterialAnimFrame_s, "MaterialAnimFrame");
    getStaticParam(&mMaterialAnimName_s, "MaterialAnimName");
}

void SwarmFlyMove::calc_() {
    botw::abi::call<void>(0x021db02cu, this);
    u32 res_1 = botw::abi::call<u32>(0x02409c8cu, this);
    if (res_1 != 0) {
        return;
    }
    detail::setFailed(this);
}

BOTW_EXPORT(0x0240a0c8, &SwarmFlyMove::calc_);
BOTW_EXPORT(0x0240a110, &SwarmFlyMove::loadParams_);
BOTW_EXPORT(0x02409a08, &SwarmFlyMove::init_);
BOTW_EXPORT(0x0240a10c, &SwarmFlyMove::leave_);
BOTW_EXPORT(0x0240a50c, &SwarmFlyMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
