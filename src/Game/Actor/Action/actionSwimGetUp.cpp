// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwimGetUp.h"

namespace uking::action {

void SwimGetUp::loadParams_() {
    botw::abi::call<void>(0x02254514u, this); // base::loadParams_
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mFloatRadius_s, "FloatRadius");
    getStaticParam(&mFloatCycleTime_s, "FloatCycleTime");
    getStaticParam(&mChangeDepthSpeed_s, "ChangeDepthSpeed");
    getStaticParam(&mUnderWaterDepth_s, "UnderWaterDepth");
}

bool SwimGetUp::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aaa4u, 0x1048aaa8u, 0x100acf38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489094u, 0x10489090u, 0x100acf28u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048908cu, 0x10489088u, 0x100acf18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100acf08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100acef8u>>(type);
}

BOTW_EXPORT(0x0240f678, &SwimGetUp::loadParams_);

BOTW_EXPORT(0x0240f870, &SwimGetUp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
