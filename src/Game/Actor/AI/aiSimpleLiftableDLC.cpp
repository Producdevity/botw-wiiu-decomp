// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSimpleLiftableDLC.h"

namespace uking::ai {

bool SimpleLiftableDLC::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da80u, 0x1048da84u, 0x10153d54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10153d44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10153d34u>>(type);
}

void SimpleLiftableDLC::leave_() {}

void SimpleLiftableDLC::loadParams_() { getStaticParam(&mScaleToLiftUp_s, "ScaleToLiftUp"); }

BOTW_EXPORT(0x028a6024, &SimpleLiftableDLC::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028a5d10, &SimpleLiftableDLC::leave_);
BOTW_EXPORT(0x028a5d14, &SimpleLiftableDLC::loadParams_);

} // namespace uking::ai
