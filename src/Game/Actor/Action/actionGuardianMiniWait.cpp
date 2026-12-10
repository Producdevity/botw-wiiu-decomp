// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool GuardianMiniWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489310u, 0x10489314u, 0x100698b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489308u, 0x1048930cu, 0x100698a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104876f0u, 0x104876f4u, 0x10069898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10069888u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10069878u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10069868u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10069858u>>(type);
}

void GuardianMiniWait::loadParams_() {
    botw::abi::call<void>(0x024468d0u, this);
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mASSlotRight_s, "ASSlotRight");
    getStaticParam(&mASSlotLeft_s, "ASSlotLeft");
    getStaticParam(&mASSlotBack_s, "ASSlotBack");
    getDynamicParam(&mDynRightWeaponIdx_d, "DynRightWeaponIdx");
    getDynamicParam(&mDynLeftWeaponIdx_d, "DynLeftWeaponIdx");
    getDynamicParam(&mDynBackWeaponIdx_d, "DynBackWeaponIdx");
}

void GuardianMiniWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02446560u, this);
    detail::vcallAt<void>(this, 0xc, 0x104);
}

BOTW_EXPORT(0x02274808, &GuardianMiniWait::enter_);
BOTW_EXPORT(0x022749f0, &GuardianMiniWait::loadParams_);
BOTW_EXPORT(0x022747b4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02275640, &GuardianMiniWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
