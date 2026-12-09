// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAnimalASPlay.h"

namespace uking::action {

void ForkAnimalASPlay::loadParams_() {
    getStaticParam(&mAllowChangeableFrame_s, "AllowChangeableFrame");
    getStaticParam(&mSelectNextGearType_s, "SelectNextGearType");
    getStaticParam(&mSelectNextGear_s, "SelectNextGear");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

bool ForkAnimalASPlay::init_(sead::Heap* heap) { return true; }

void ForkAnimalASPlay::leave_() {}

bool ForkAnimalASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x1004c318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004c308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004c2f8u>>(type);
}

BOTW_EXPORT(0x021e810c, &ForkAnimalASPlay::loadParams_);

BOTW_EXPORT(0x021e7c20, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e7c74, &ForkAnimalASPlay::init_);
BOTW_EXPORT(0x021e8108, &ForkAnimalASPlay::leave_);
BOTW_EXPORT(0x021e8314, &ForkAnimalASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
