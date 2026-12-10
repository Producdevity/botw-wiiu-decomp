// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossBowHoldTurn.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SiteBossBowHoldTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6c8u, 0x1048a6c4u, 0x100a0678u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489210u, 0x1048920cu, 0x100a0668u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a0658u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a0648u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a0638u>>(type);
}

void SiteBossBowHoldTurn::leave_() { botw::abi::tail_call<void>(0x02438dfcu, this); }

void SiteBossBowHoldTurn::loadParams_() {
    botw::abi::call<void>(0x0243800cu, this);
    getStaticParam(&mSpineControlOffsetAngleLR_s, "SpineControlOffsetAngleLR");
    getStaticParam(&mSpineControlOffsetAngleUD_s, "SpineControlOffsetAngleUD");
    getStaticParam(&mASName_s, "ASName");
}

void SiteBossBowHoldTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02438238u, this);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x68);
    botw::abi::call<void>(0x037946f0u, this, val_1, 0u, 0u, 0u, -1.0f);
}

void SiteBossBowHoldTurn::calc_() {
    botw::abi::call<void>(0x024384e0u, this);
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mSpineControlOffsetAngleLR_s), 0x0);
    botw::abi::call<void>(0x02950aa0u, detail::ptrOf(mActor), 1u, fval_1);
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mSpineControlOffsetAngleUD_s), 0x0);
    botw::abi::call<void>(0x02950ad8u, detail::ptrOf(mActor), 1u, fval_2);
}

BOTW_EXPORT(0x023beb98, &SiteBossBowHoldTurn::enter_);
BOTW_EXPORT(0x023bebf8, &SiteBossBowHoldTurn::calc_);
BOTW_EXPORT(0x023bec50, &SiteBossBowHoldTurn::loadParams_);
BOTW_EXPORT(0x023bec4c, &SiteBossBowHoldTurn::leave_);
BOTW_EXPORT(0x023bee4c, &SiteBossBowHoldTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
