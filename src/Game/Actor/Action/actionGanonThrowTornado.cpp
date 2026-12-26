// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonThrowTornado.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void GanonThrowTornado::loadParams_() {
    getStaticParam(&mInitVelocity_s, "InitVelocity");
    getStaticParam(&mCreateHeight_s, "CreateHeight");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mAppearOffset_s, "AppearOffset");
    getDynamicParam(&mThrowPartsName_d, "ThrowPartsName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool GanonThrowTornado::init_(sead::Heap* heap) { return true; }

void GanonThrowTornado::leave_() {}

bool GanonThrowTornado::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488fd4u, 0x10488fd8u, 0x10060c18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10060bf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10060be8u>>(type);
}

bool GanonThrowTornado::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u);
}

void GanonThrowTornado::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c, params);
    u32 val_1 = detail::readField<u32>(this, 0x18);
    botw::abi::call<void>(0x037946f0u, this, val_1, 0u, 0u, 0u, -1.0f);
    detail::writeField<u32>(this, 0x34, static_cast<u32>(0u));
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x38), detail::ptrOf(mActor));
}

BOTW_EXPORT(0x0224a09c, &GanonThrowTornado::isFinished);
BOTW_EXPORT(0x0224a2f0, &GanonThrowTornado::enter_);
BOTW_EXPORT(0x0224aa50, &GanonThrowTornado::loadParams_);

BOTW_EXPORT(0x0224a294, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0224a2e8, &GanonThrowTornado::init_);
BOTW_EXPORT(0x0224aa4c, &GanonThrowTornado::leave_);
BOTW_EXPORT(0x0224b768, &GanonThrowTornado::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
