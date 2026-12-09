// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionApplyMoveTrigger.h"

namespace uking::action {

bool ApplyMoveTrigger::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048760cu, 0x10487610u, 0x1001b4e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001b4d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001b4c0u>>(type);
}

bool ApplyMoveTrigger::init_(sead::Heap* heap) { return true; }

void ApplyMoveTrigger::leave_() {}

void ApplyMoveTrigger::loadParams_() {
    getStaticParam(&mIsOnDebugDraw_s, "IsOnDebugDraw");
    getMapUnitParam(&mTriggerType_m, "TriggerType");
    getMapUnitParam(&mForceType_m, "ForceType");
    getMapUnitParam(&mApplyForceValue_m, "ApplyForceValue");
}

BOTW_EXPORT(0x020dc758, &ApplyMoveTrigger::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020dc09c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020dc0f0, &ApplyMoveTrigger::init_);
BOTW_EXPORT(0x020dc5a0, &ApplyMoveTrigger::leave_);
BOTW_EXPORT(0x020dc5a4, &ApplyMoveTrigger::loadParams_);

} // namespace uking::action
