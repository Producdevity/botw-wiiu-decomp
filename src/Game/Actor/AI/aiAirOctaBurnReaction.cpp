// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAirOctaBurnReaction.h"

namespace uking::ai {

bool AirOctaBurnReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b1c4u, 0x1048b1c8u, 0x100c7e24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c7e14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c7e04u>>(type);
}

bool AirOctaBurnReaction::init_(sead::Heap* heap) { return true; }

void AirOctaBurnReaction::leave_() {}

void AirOctaBurnReaction::loadParams_() {
    getStaticParam(&mDisconnectTime_s, "DisconnectTime");
    getStaticParam(&mDisconnectRandTime_s, "DisconnectRandTime");
    getStaticParam(&mSingleBurnTime_s, "SingleBurnTime");
    getStaticParam(&mChangeRandTime_s, "ChangeRandTime");
    getAITreeVariable(&mAirOctaDataMgr_a, "AirOctaDataMgr");
}

BOTW_EXPORT(0x024c45b8, &AirOctaBurnReaction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024c3c94, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024c3ce8, &AirOctaBurnReaction::init_);
BOTW_EXPORT(0x024c43f8, &AirOctaBurnReaction::leave_);
BOTW_EXPORT(0x024c43fc, &AirOctaBurnReaction::loadParams_);

} // namespace uking::ai
