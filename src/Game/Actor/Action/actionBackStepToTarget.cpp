// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackStepToTarget.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void BackStepToTarget::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mStopRotSpeedRatio_s, "StopRotSpeedRatio");
    getStaticParam(&mJumpGravity_s, "JumpGravity");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mCheckRotEvent_s, "CheckRotEvent");
}

bool BackStepToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048780cu, 0x10487810u, 0x10020394u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1002035cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002034cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002033cu>>(type);
}

bool BackStepToTarget::isChangeable() const { return false; }

void BackStepToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x037966a8u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x020fba88u, this);
    detail::writeField<u8>(this, 0x80, static_cast<u8>(0u));
    botw::abi::call<void>(0x02b816e8u, detail::fieldPtr(this, 0x30), detail::ptrOf(mActor));
    f32 fres_1 = botw::abi::call<f32>(0x020fbad8u, this);
    detail::writeField<f32>(this, 0x78, fres_1);
    f32 fres_2 = botw::abi::call<f32>(0x020fbb40u, this);
    detail::writeField<f32>(this, 0x7c, fres_2);
    botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 4u, detail::fieldPtr(this, 0x54));
}

BOTW_EXPORT(0x020fbb88, &BackStepToTarget::enter_);
BOTW_EXPORT(0x020fb878, &BackStepToTarget::loadParams_);

BOTW_EXPORT(0x020fc820, &BackStepToTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020fc9a4, &BackStepToTarget::isChangeable);

} // namespace uking::action
