// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMarkPositionFromGameData.h"

namespace uking::action {

void MarkPositionFromGameData::loadParams_() {
    getDynamicParam(&mPinColorIdx_d, "PinColorIdx");
    getDynamicParam(&mGameDataVec3_d, "GameDataVec3");
}

bool MarkPositionFromGameData::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a50u, 0x10489a54u, 0x1007bfa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007bf90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007bf80u>>(type);
}

BOTW_EXPORT(0x022f5070, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022f5120, &MarkPositionFromGameData::loadParams_);
BOTW_EXPORT(0x022f59e8, &MarkPositionFromGameData::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
