// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterUpDownAnmDrivenMove.h"

#include "Game/Actor/Action/actionCommon.h"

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

void WaterUpDownAnmDrivenMove::leave_() {
    u32 res_1 =
        botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x2c), detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x2c), res_1);
}

BOTW_EXPORT(0x024618d8, &WaterUpDownAnmDrivenMove::leave_);
BOTW_EXPORT(0x02461918, &WaterUpDownAnmDrivenMove::loadParams_);
BOTW_EXPORT(0x02461b10, &WaterUpDownAnmDrivenMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
