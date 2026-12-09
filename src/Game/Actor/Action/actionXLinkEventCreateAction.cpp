// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionXLinkEventCreateAction.h"

namespace uking::action {

void XLinkEventCreateAction::loadParams_() {
    getDynamicParam(&mIsTargetDemoSLinkUser_d, "IsTargetDemoSLinkUser");
    getDynamicParam(&mELinkKey_d, "ELinkKey");
    getDynamicParam(&mSLinkKey_d, "SLinkKey");
}

bool XLinkEventCreateAction::init_(sead::Heap* heap) { return true; }

bool XLinkEventCreateAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049014cu, 0x10492600u, 0x10282c74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10282c64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10282c54u>>(type);
}

BOTW_EXPORT(0x0311b5ac, &XLinkEventCreateAction::loadParams_);

BOTW_EXPORT(0x0311b214, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0311b5a4, &XLinkEventCreateAction::init_);
BOTW_EXPORT(0x0311c4cc, &XLinkEventCreateAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
