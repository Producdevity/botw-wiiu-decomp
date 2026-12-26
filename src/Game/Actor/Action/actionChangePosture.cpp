// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangePosture.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ChangePosture::loadParams_() { getDynamicParam(&mPosture_d, "Posture"); }

bool ChangePosture::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487bacu, 0x10487bb0u, 0x1002a084u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002a074u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002a064u>>(type);
}

bool ChangePosture::oneShot_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    botw::abi::call<void>(0x0370ee34u, val_1, 0x3bu, &mPosture_d, 0x0u);
    return true;
}

BOTW_EXPORT(0x02137224, &ChangePosture::oneShot_);
BOTW_EXPORT(0x021371d0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02137264, &ChangePosture::loadParams_);
BOTW_EXPORT(0x02137668, &ChangePosture::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
