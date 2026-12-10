// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterFloatBase.h"

namespace uking::action {

void WaterFloatBase::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mFloatRadius_s, "FloatRadius");
    getStaticParam(&mFloatCycleTime_s, "FloatCycleTime");
    getStaticParam(&mChangeDepthSpeed_s, "ChangeDepthSpeed");
    getStaticParam(&mIsCheckWaterFall_s, "IsCheckWaterFall");
}

bool WaterFloatBase::init_(sead::Heap* heap) { return true; }

bool WaterFloatBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100baebcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100baeacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bae9cu>>(type);
}

void WaterFloatBase::calc_() { botw::abi::tail_call<void>(0x0245cb20u, this); }

BOTW_EXPORT(0x0245cc44, &WaterFloatBase::calc_);
BOTW_EXPORT(0x0245cc9c, &WaterFloatBase::loadParams_);

BOTW_EXPORT(0x0245ca08, &WaterFloatBase::init_);
BOTW_EXPORT(0x0245cf74, &WaterFloatBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
