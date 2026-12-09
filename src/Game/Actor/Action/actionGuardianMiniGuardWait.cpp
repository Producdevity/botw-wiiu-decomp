// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniGuardWait.h"

namespace uking::action {

void GuardianMiniGuardWait::loadParams_() {
    botw::abi::call<void>(0x022749f0u, this); // base::loadParams_
    getStaticParam(&mGuardASName_s, "GuardASName");
}

bool GuardianMiniGuardWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489318u, 0x1048931cu, 0x100691a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489310u, 0x10489314u, 0x10069198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489308u, 0x1048930cu, 0x10069188u>,
        sead::RuntimeTypeInfo::TypeNode<0x104876f0u, 0x104876f4u, 0x10069178u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10069168u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10069158u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10069148u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10069138u>>(type);
}

BOTW_EXPORT(0x02272140, &GuardianMiniGuardWait::loadParams_);

BOTW_EXPORT(0x022720ec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022747b4u>);
BOTW_EXPORT(0x02272940, &GuardianMiniGuardWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
