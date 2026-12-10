// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTeleportForceApperPosition.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void TeleportForceApperPosition::loadParams_() {
    botw::abi::call<void>(0x02421aa8u, this); // uking::action::TeleportBase::loadParams_
    getStaticParam(&mArriveAtTargetTimeOut_s, "ArriveAtTargetTimeOut");
    getStaticParam(&mArriveAtTargetRange_s, "ArriveAtTargetRange");
    getStaticParam(&mIsArriveAtTarget_s, "IsArriveAtTarget");
    getStaticParam(&mHideEffectName_s, "HideEffectName");
    getDynamicParam(&mAppearPosition_d, "AppearPosition");
}

bool TeleportForceApperPosition::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048abd8u, 0x1048abd4u, 0x100b0b10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487038u, 0x10487034u, 0x100b0b00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b0af0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b0ae0u>>(type);
}

bool TeleportForceApperPosition::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x024211f4u, this, heap);
}
void TeleportForceApperPosition::leave_() { botw::abi::tail_call<void>(0x02421a50u, this); }

bool TeleportForceApperPosition::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) == 0u) {
        return ((0u & 0xffu)) != 0;
    }
    u8 val_2 = detail::readField<u8>(this, 0x6c);
    if (val_2 != 0) {
        return ((0u & 0xffu)) != 0;
    }
    return ((1u & 0xffu)) != 0;
}

BOTW_EXPORT(0x02422a04, &TeleportForceApperPosition::isFinished);
BOTW_EXPORT(0x02422588, &TeleportForceApperPosition::init_);
BOTW_EXPORT(0x02422814, &TeleportForceApperPosition::leave_);
BOTW_EXPORT(0x02422818, &TeleportForceApperPosition::loadParams_);

BOTW_EXPORT(0x02422534, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024211a0u>);
BOTW_EXPORT(0x02422d20, &TeleportForceApperPosition::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
