// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCalcVecLengthToGameData.h"

namespace uking::action {

void CalcVecLengthToGameData::loadParams_() {
    getDynamicParam(&mCalcY_d, "CalcY");
    getDynamicParam(&mGameDataVec3fSrcName_d, "GameDataVec3fSrcName");
    getDynamicParam(&mGameDataFloatToName_d, "GameDataFloatToName");
}

bool CalcVecLengthToGameData::init_(sead::Heap* heap) { return true; }

bool CalcVecLengthToGameData::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b10u, 0x10487b14u, 0x10028b08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10028af8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10028ae8u>>(type);
}

BOTW_EXPORT(0x02130850, &CalcVecLengthToGameData::loadParams_);

BOTW_EXPORT(0x02130710, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02130848, &CalcVecLengthToGameData::init_);
BOTW_EXPORT(0x0213103c, &CalcVecLengthToGameData::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
