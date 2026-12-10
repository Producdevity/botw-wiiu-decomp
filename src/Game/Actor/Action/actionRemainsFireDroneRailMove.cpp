// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsFireDroneRailMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void RemainsFireDroneRailMove::loadParams_() {
    getStaticParam(&mNearDistance_s, "NearDistance");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mTargetSpeed_a, "TargetSpeed");
}

bool RemainsFireDroneRailMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a24cu, 0x1048a248u, 0x10092f54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10092f44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10092f34u>>(type);
}

void RemainsFireDroneRailMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mActor), 0x1fc);
    detail::writeField<f32>(this, 0x1c, fval_1);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mActor), 0x20c);
    detail::writeField<f32>(this, 0x20, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::ptrOf(mActor), 0x21c);
    mFlags.set(Flag_Changeable);
    detail::writeField<f32>(this, 0x24, fval_4);
}

BOTW_EXPORT(0x02377900, &RemainsFireDroneRailMove::enter_);
BOTW_EXPORT(0x023778a4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023785e4, &RemainsFireDroneRailMove::loadParams_);
BOTW_EXPORT(0x02378afc, &RemainsFireDroneRailMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
