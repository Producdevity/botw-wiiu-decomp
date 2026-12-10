// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwimGetUp.h"

#include "Game/Actor/Action/actionCommon.h"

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

void SwimGetUp::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022544d0u, this);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b6157cu, detail::fieldPtr(this, 0x118), res_1);
}

void SwimGetUp::calc_() {
    botw::abi::call<void>(0x0225450cu, this);
    u32 res_1 = botw::abi::call<u32>(0x0240f400u, this);
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0240f4b0u, this);
}

void SwimGetUp::leave_() {
    botw::abi::call<void>(0x02254510u, this);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x118), res_1);
}

BOTW_EXPORT(0x0240f3c0, &SwimGetUp::enter_);
BOTW_EXPORT(0x0240f5f4, &SwimGetUp::calc_);
BOTW_EXPORT(0x0240f638, &SwimGetUp::leave_);
BOTW_EXPORT(0x0240f678, &SwimGetUp::loadParams_);

BOTW_EXPORT(0x0240f870, &SwimGetUp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
