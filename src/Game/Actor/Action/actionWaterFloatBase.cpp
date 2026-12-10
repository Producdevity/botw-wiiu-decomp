// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterFloatBase.h"

#include "Game/Actor/Action/actionCommon.h"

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

void WaterFloatBase::leave_() {
    botw::abi::call<void>(0x02b616f0u, detail::fieldPtr(this, 0x2c), detail::ptrOf(mActor));
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x2c), res_1);
}

BOTW_EXPORT(0x0245cc48, &WaterFloatBase::leave_);
BOTW_EXPORT(0x0245cc44, &WaterFloatBase::calc_);
BOTW_EXPORT(0x0245cc9c, &WaterFloatBase::loadParams_);

BOTW_EXPORT(0x0245ca08, &WaterFloatBase::init_);
BOTW_EXPORT(0x0245cf74, &WaterFloatBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
