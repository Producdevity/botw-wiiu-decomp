// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangePostureWithAS.h"

namespace uking::action {

void ChangePostureWithAS::loadParams_() { getDynamicParam(&mPosture_d, "Posture"); }

bool ChangePostureWithAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487bb4u, 0x10487bb8u, 0x1002a1c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002a1b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002a1a4u>>(type);
}

BOTW_EXPORT(0x021377b8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021380a4, &ChangePostureWithAS::loadParams_);
BOTW_EXPORT(0x021384b8, &ChangePostureWithAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
