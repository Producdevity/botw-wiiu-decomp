// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseDie.h"

namespace uking::action {

bool HorseDie::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489420u, 0x10489424u, 0x1006bb10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006bb00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006baf0u>>(type);
}

bool HorseDie::init_(sead::Heap* heap) { return true; }

void HorseDie::loadParams_() {
    getStaticParam(&mDyingFrames_s, "DyingFrames");
    getStaticParam(&mCheckIfStable_s, "CheckIfStable");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x0227f64c, &HorseDie::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0227f708, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0227ed4c, &HorseDie::init_);
BOTW_EXPORT(0x0227f458, &HorseDie::loadParams_);

} // namespace uking::action
