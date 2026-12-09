// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHangedLamp.h"

namespace uking::ai {

bool HangedLamp::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c54cu, 0x1048c550u, 0x1010d660u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010d628u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010d618u>>(type);
}

bool HangedLamp::init_(sead::Heap* heap) { return true; }

void HangedLamp::loadParams_() {
    getStaticParam(&mDisableImpulseByArrow_s, "DisableImpulseByArrow");
}

BOTW_EXPORT(0x026a6964, &HangedLamp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026a64d4, &HangedLamp::init_);
BOTW_EXPORT(0x026a661c, &HangedLamp::loadParams_);

} // namespace uking::ai
