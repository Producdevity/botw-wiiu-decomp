// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterUpDownAnmDrivenMove.h"

namespace uking::action {

void WaterUpDownAnmDrivenMove::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mTargetDepth_s, "TargetDepth");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mASName_s, "ASName");
}

bool WaterUpDownAnmDrivenMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048afa8u, 0x1048afacu, 0x100bbec0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bbeb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bbea0u>>(type);
}

BOTW_EXPORT(0x02461918, &WaterUpDownAnmDrivenMove::loadParams_);
BOTW_EXPORT(0x02461b10, &WaterUpDownAnmDrivenMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
