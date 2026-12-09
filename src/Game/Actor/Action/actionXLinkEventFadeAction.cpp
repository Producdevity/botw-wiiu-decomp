// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionXLinkEventFadeAction.h"

namespace uking::action {

void XLinkEventFadeAction::loadParams_() {
    getDynamicParam(&mELinkKey_d, "ELinkKey");
    getDynamicParam(&mSLinkKey_d, "SLinkKey");
}

bool XLinkEventFadeAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490150u, 0x1049261cu, 0x10282ff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10282fe8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10282fd8u>>(type);
}

BOTW_EXPORT(0x0311c6b4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0311c9a8, &XLinkEventFadeAction::loadParams_);
BOTW_EXPORT(0x0311d5b8, &XLinkEventFadeAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
