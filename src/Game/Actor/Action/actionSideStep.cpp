// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSideStep.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SideStep::loadParams_() {
    getStaticParam(&mRotSpeedRatio_s, "RotSpeedRatio");
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mStopRotSpeedRatio_s, "StopRotSpeedRatio");
    getStaticParam(&mGravity_s, "Gravity");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SideStep::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a660u, 0x1048a65cu, 0x1009ed44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009ed0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009ecfcu>>(type);
}

bool SideStep::isChangeable() const { return false; }

void SideStep::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023b6db4u, this);
    f32 fres_1 = botw::abi::call<f32>(0x023b6e04u, this);
    detail::writeField<f32>(this, 0x94, fres_1);
    f32 fres_2 = botw::abi::call<f32>(0x023b6e6cu, this);
    detail::writeField<f32>(this, 0x98, fres_2);
    botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 4u, detail::fieldPtr(this, 0x58));
}

void SideStep::leave_() {
    f32 fval_1 = detail::readField<f32>(this, 0x94);
    botw::abi::call<void>(0x023b720cu, this, fval_1);
    f32 fval_2 = detail::readField<f32>(this, 0x98);
    botw::abi::call<void>(0x023b7308u, this, fval_2);
    botw::abi::call<void>(0x0294f828u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x58));
}

BOTW_EXPORT(0x023b6eb4, &SideStep::enter_);
BOTW_EXPORT(0x023b7664, &SideStep::leave_);
BOTW_EXPORT(0x023b76ac, &SideStep::loadParams_);

BOTW_EXPORT(0x023b7b74, &SideStep::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b7c30, &SideStep::isChangeable);

} // namespace uking::action
