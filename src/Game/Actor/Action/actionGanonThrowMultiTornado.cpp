// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonThrowMultiTornado.h"

namespace uking::action {

void GanonThrowMultiTornado::loadParams_() {
    botw::abi::call<void>(0x0224aa50u, this); // uking::action::GanonThrowTornado::loadParams_
    getStaticParam(&mAppearOffset1_s, "AppearOffset1");
    getDynamicParam(&mThrowPartsName1_d, "ThrowPartsName1");
}

bool GanonThrowMultiTornado::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488fdcu, 0x10488fe0u, 0x10060a64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488fd4u, 0x10488fd8u, 0x10060a54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10060a34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10060a24u>>(type);
}

bool GanonThrowMultiTornado::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0224a2e8u, this, heap);
}
void GanonThrowMultiTornado::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0224a2f0u, this, params);
}
void GanonThrowMultiTornado::calc_() { botw::abi::tail_call<void>(0x0224a868u, this); }
void GanonThrowMultiTornado::leave_() { botw::abi::tail_call<void>(0x0224aa4cu, this); }

BOTW_EXPORT(0x0224997c, &GanonThrowMultiTornado::init_);
BOTW_EXPORT(0x02249980, &GanonThrowMultiTornado::enter_);
BOTW_EXPORT(0x02249984, &GanonThrowMultiTornado::calc_);
BOTW_EXPORT(0x02249988, &GanonThrowMultiTornado::leave_);
BOTW_EXPORT(0x0224998c, &GanonThrowMultiTornado::loadParams_);

BOTW_EXPORT(0x02249928, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0224a294u>);
BOTW_EXPORT(0x0224a0a8, &GanonThrowMultiTornado::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
