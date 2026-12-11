// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonThrowMultiIce.h"

namespace uking::action {

bool GanonThrowMultiIce::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488fccu, 0x10488fd0u, 0x10060864u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488fc0u, 0x10488fc4u, 0x10060854u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10060844u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10060834u>>(type);
}

bool GanonThrowMultiIce::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022471a8u, this, heap);
}
void GanonThrowMultiIce::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02247508u, this, params);
    mIcePhase = 1;
    mIceCount = 0;
    mIsThrowing = true;
}
void GanonThrowMultiIce::leave_() { botw::abi::tail_call<void>(0x0224781cu, this); }

void GanonThrowMultiIce::loadParams_() {
    botw::abi::call<void>(0x02247820u, this);
    getStaticParam(&mThrowNumAtSameTiming_s, "ThrowNumAtSameTiming");
    getDynamicParam(&mThrowPartsName1_d, "ThrowPartsName1");
    getDynamicParam(&mThrowPartsName2_d, "ThrowPartsName2");
    getDynamicParam(&mThrowPartsName3_d, "ThrowPartsName3");
    getDynamicParam(&mThrowPartsName4_d, "ThrowPartsName4");
    getDynamicParam(&mThrowPartsName5_d, "ThrowPartsName5");
    getDynamicParam(&mThrowPartsName6_d, "ThrowPartsName6");
    getDynamicParam(&mThrowPartsName7_d, "ThrowPartsName7");
    getDynamicParam(&mThrowPartsName8_d, "ThrowPartsName8");
}

BOTW_EXPORT(0x02248904, &GanonThrowMultiIce::init_);
BOTW_EXPORT(0x02248908, &GanonThrowMultiIce::enter_);
BOTW_EXPORT(0x02248a50, &GanonThrowMultiIce::leave_);
BOTW_EXPORT(0x02248a54, &GanonThrowMultiIce::loadParams_);
BOTW_EXPORT(0x022488b0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02247144u>);
BOTW_EXPORT(0x0224978c, &GanonThrowMultiIce::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
