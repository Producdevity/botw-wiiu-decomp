// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCWaitAction.h"

namespace uking::action {

void NPCWaitAction::loadParams_() {
    getStaticParam(&mIsIgnoreSameKey_s, "IsIgnoreSameKey");
    getStaticParam(&mASName_s, "ASName");
}

bool NPCWaitAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489dc0u, 0x10489dc4u, 0x102b1374u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102b1364u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102b1354u>>(type);
}

BOTW_EXPORT(0x03329040, &NPCWaitAction::loadParams_);
BOTW_EXPORT(0x033291b0, &NPCWaitAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03329274, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
