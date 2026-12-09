// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionXLinkEventKillAction.h"

namespace uking::action {

void XLinkEventKillAction::loadParams_() {
    getDynamicParam(&mELinkKey_d, "ELinkKey");
    getDynamicParam(&mSLinkKey_d, "SLinkKey");
}

bool XLinkEventKillAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490154u, 0x10492620u, 0x10283364u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10283354u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10283344u>>(type);
}

BOTW_EXPORT(0x0311d778, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0311da68, &XLinkEventKillAction::loadParams_);
BOTW_EXPORT(0x0311e678, &XLinkEventKillAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
