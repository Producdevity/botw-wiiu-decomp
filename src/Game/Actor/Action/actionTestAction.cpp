// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTestAction.h"

#include "Game/Actor/Action/actionCommon.h"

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

void TestAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

void TestAction::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x0311a5d4, &TestAction::enter_);
BOTW_EXPORT(0x0311a5e4, &TestAction::calc_);
BOTW_EXPORT(0x0311a578, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0311a64c, &TestAction::loadParams_);
BOTW_EXPORT(0x0311ad3c, &TestAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
