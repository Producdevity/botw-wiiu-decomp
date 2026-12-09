// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangePosture.h"

namespace uking::action {

void ChangePosture::loadParams_() { getDynamicParam(&mPosture_d, "Posture"); }

bool ChangePosture::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487bacu, 0x10487bb0u, 0x1002a084u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002a074u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002a064u>>(type);
}

BOTW_EXPORT(0x021371d0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02137264, &ChangePosture::loadParams_);
BOTW_EXPORT(0x02137668, &ChangePosture::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
