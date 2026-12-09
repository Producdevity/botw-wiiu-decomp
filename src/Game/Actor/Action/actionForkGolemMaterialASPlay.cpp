// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGolemMaterialASPlay.h"

namespace uking::action {

void ForkGolemMaterialASPlay::loadParams_() {
    getStaticParam(&mTargetPartType_s, "TargetPartType");
    getStaticParam(&mASName_s, "ASName");
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

bool ForkGolemMaterialASPlay::init_(sead::Heap* heap) { return true; }

void ForkGolemMaterialASPlay::calc_() {}

void ForkGolemMaterialASPlay::leave_() {}

bool ForkGolemMaterialASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b60u, 0x10488b64u, 0x100541c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100541b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100541a4u>>(type);
}

BOTW_EXPORT(0x0220cdc4, &ForkGolemMaterialASPlay::loadParams_);

BOTW_EXPORT(0x0220cbd8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0220cc2c, &ForkGolemMaterialASPlay::init_);
BOTW_EXPORT(0x0220cdbc, &ForkGolemMaterialASPlay::calc_);
BOTW_EXPORT(0x0220cdc0, &ForkGolemMaterialASPlay::leave_);
BOTW_EXPORT(0x0220cf38, &ForkGolemMaterialASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
