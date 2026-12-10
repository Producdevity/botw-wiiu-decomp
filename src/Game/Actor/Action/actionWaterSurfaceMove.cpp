// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterSurfaceMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void WaterSurfaceMove::loadParams_() {
    getDynamicParam(&mSpeed_d, "Speed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool WaterSurfaceMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048afa0u, 0x1048afa4u, 0x100bbd5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bbd4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bbd3cu>>(type);
}

void WaterSurfaceMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mSpeed_d), 0x0);
    detail::writeField<f32>(this, 0x1c, (fval_1 / 30.0f));
    detail::writeField<f32>(this, 0x18, (fval_1 / 30.0f));
}

BOTW_EXPORT(0x02460670, &WaterSurfaceMove::enter_);
BOTW_EXPORT(0x02460888, &WaterSurfaceMove::loadParams_);
BOTW_EXPORT(0x02460f7c, &WaterSurfaceMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02461038, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
