// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsFireDroneRailStop.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void RemainsFireDroneRailStop::loadParams_() {
    getDynamicParam(&mDynStopTime_d, "DynStopTime");
    getDynamicParam(&mDynStopPos_d, "DynStopPos");
}

bool RemainsFireDroneRailStop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a254u, 0x1048a250u, 0x100930e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100930d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100930c8u>>(type);
}

void RemainsFireDroneRailStop::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mActor), 0x1fc);
    detail::writeField<f32>(this, 0x1c, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mActor), 0x20c);
    detail::writeField<f32>(this, 0x20, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::ptrOf(mActor), 0x21c);
    detail::writeField<f32>(this, 0x18, 0.0f);
    detail::writeField<f32>(this, 0x24, fval_4);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02378cac, &RemainsFireDroneRailStop::enter_);
BOTW_EXPORT(0x02378c50, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02379800, &RemainsFireDroneRailStop::loadParams_);
BOTW_EXPORT(0x02379f84, &RemainsFireDroneRailStop::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
