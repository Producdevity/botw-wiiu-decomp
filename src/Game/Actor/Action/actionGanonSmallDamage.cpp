// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonSmallDamage.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void GanonSmallDamage::loadParams_() {
    botw::abi::call<void>(0x022c4d7cu, this); // uking::action::KnockBackHitImpactForce::loadParams_
    getStaticParam(&mUpAS_s, "UpAS");
    getStaticParam(&mAS_s, "AS");
}

bool GanonSmallDamage::init_(sead::Heap* heap) { return true; }

void GanonSmallDamage::leave_() {}

bool GanonSmallDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488fb0u, 0x10488fb4u, 0x10060240u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487528u, 0x1048752cu, 0x10060230u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x10060220u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10060210u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10060200u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100601f0u>>(type);
}

void GanonSmallDamage::calc_() {
    botw::abi::call<void>(0x022c53a0u, this);
    u32 res_1 = botw::abi::call<u32>(0x03794838u, this);
    if (res_1 == 0) {
        return;
    }
    detail::setFinished(this);
}

bool GanonSmallDamage::isFinished() const { return botw::abi::tail_call<bool>(0x03794838u, this); }

void GanonSmallDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr actor::RuntimeType kGanonType{0x10488f34u, 0x10488f38u, 0x10060290u};
    constexpr u32 kPlayAS = 0x037946f0u;
    constexpr s32 kPosture = 0xea0;
    constexpr u32 kPostureUp = 1;
    botw::abi::call<void>(0x022c539cu, this, params);
    mFlags.reset(Flag_Changeable);
    const auto* ganon = actor::dynamicCast<void, kGanonType>(detail::ptrOf(mActor));
    if (ganon == nullptr)
        return;
    const auto& as_name = detail::readField<u32>(ganon, kPosture) == kPostureUp ? mUpAS_s : mAS_s;
    as_name.callAssureTermination();
    botw::abi::call<void>(kPlayAS, this, as_name.cstr(), 0, 0, 0, -1.0f);
}

BOTW_EXPORT(0x02246260, &GanonSmallDamage::calc_);
BOTW_EXPORT(0x0224677c, &GanonSmallDamage::isFinished);
BOTW_EXPORT(0x022462b0, &GanonSmallDamage::loadParams_);

BOTW_EXPORT(0x0224610c, &GanonSmallDamage::init_);
BOTW_EXPORT(0x022462ac, &GanonSmallDamage::leave_);
BOTW_EXPORT(0x022465fc, &GanonSmallDamage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02246114, &GanonSmallDamage::enter_);

} // namespace uking::action
