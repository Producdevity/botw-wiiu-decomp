// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCArmorProcessing.h"

namespace uking::action {

bool NPCArmorProcessing::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489c78u, 0x10489c7cu, 0x10081a84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10081a74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10081a64u>>(type);
}

bool NPCArmorProcessing::init_(sead::Heap* heap) { return true; }

void NPCArmorProcessing::leave_() {}

void NPCArmorProcessing::loadParams_() {
    getDynamicParam(&mArmorProcessingRank_d, "ArmorProcessingRank");
}

BOTW_EXPORT(0x0230d94c, &NPCArmorProcessing::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0230d0fc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0230d150, &NPCArmorProcessing::init_);
BOTW_EXPORT(0x0230d344, &NPCArmorProcessing::leave_);
BOTW_EXPORT(0x0230d348, &NPCArmorProcessing::loadParams_);

} // namespace uking::action
