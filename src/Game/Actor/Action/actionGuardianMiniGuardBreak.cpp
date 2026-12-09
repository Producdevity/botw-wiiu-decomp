// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniGuardBreak.h"

namespace uking::action {

void GuardianMiniGuardBreak::loadParams_() {
    botw::abi::call<void>(0x0226c240u, this); // uking::action::GuardBreak::loadParams_
    getStaticParam(&mASSlot_s, "ASSlot");
    getStaticParam(&mGuardBreakASName_s, "GuardBreakASName");
    getStaticParam(&mOtherASName_s, "OtherASName");
}

bool GuardianMiniGuardBreak::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104892c0u, 0x104892c4u, 0x10068adcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489260u, 0x1048925cu, 0x10068accu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10068abcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10068aacu>>(type);
}

BOTW_EXPORT(0x02270bdc, &GuardianMiniGuardBreak::loadParams_);

BOTW_EXPORT(0x02270b88, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02271044, &GuardianMiniGuardBreak::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
