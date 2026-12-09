// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterFloatWait.h"

namespace uking::action {

void WaterFloatWait::loadParams_() {
    botw::abi::call<void>(0x0245f138u, this); // uking::action::WaterFloatImmobile::loadParams_
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mIsEndWhenASFinished_s, "IsEndWhenASFinished");
    getStaticParam(&mASName_s, "ASName");
}

bool WaterFloatWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af90u, 0x1048af94u, 0x100bb9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488744u, 0x10488748u, 0x100bb9c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100bb9b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bb9a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bb998u>>(type);
}

bool WaterFloatWait::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0245f004u, this, heap);
}
void WaterFloatWait::leave_() { botw::abi::tail_call<void>(0x0245f134u, this); }

BOTW_EXPORT(0x0245f5e4, &WaterFloatWait::init_);
BOTW_EXPORT(0x0245f7c0, &WaterFloatWait::leave_);
BOTW_EXPORT(0x0245f7c4, &WaterFloatWait::loadParams_);

BOTW_EXPORT(0x0245f980, &WaterFloatWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
