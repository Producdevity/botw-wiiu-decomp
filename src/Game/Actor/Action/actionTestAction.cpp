// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTestAction.h"

namespace uking::action {

void TestAction::loadParams_() {
    getDynamicParam(&mFlag_d, "Flag");
    getDynamicParam(&mName_d, "Name");
}

bool TestAction::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490140u, 0x104925f8u, 0x102829e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102829d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102829c4u>>(type);
}

BOTW_EXPORT(0x0311a578, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0311a64c, &TestAction::loadParams_);
BOTW_EXPORT(0x0311ad3c, &TestAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
