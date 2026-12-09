// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBlownOff.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void BlownOff::loadParams_() {
    getStaticParam(&mDrownDepth_s, "DrownDepth");
    getStaticParam(&mIsForceGetUp_s, "IsForceGetUp");
    getStaticParam(&mIsIceBreak_s, "IsIceBreak");
}

bool BlownOff::init_(sead::Heap* heap) { return true; }

void BlownOff::leave_() {}

bool BlownOff::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b64cu, 0x1048b650u, 0x100d4e04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d4df4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d4de4u>>(type);
}

BOTW_EXPORT(0x02515b88, &BlownOff::loadParams_);

BOTW_EXPORT(0x02514fc4, &BlownOff::init_);
BOTW_EXPORT(0x02515b84, &BlownOff::leave_);
BOTW_EXPORT(0x02515eb4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02515efc, &BlownOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02515fb8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

BOTW_EXPORT(0x02514f38, (&constructAiZero<BlownOff, kAiCtor, 0x100d4f20u>));

} // namespace uking::ai
