// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAnimDriveFreeMoving.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkAnimDriveFreeMoving::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048884cu, 0x10488850u, 0x1004c4d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004c4c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004c4b4u>>(type);
}

void ForkAnimDriveFreeMoving::calc_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (val_1 == 0) {
        detail::setFailed(this);
        return;
    }
    if (res_2 != 0) {
        botw::abi::call<void>(0x03309ca0u, val_1, res_2, 1.0f);
        return;
    }
    detail::setFailed(this);
}

void ForkAnimDriveFreeMoving::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x18);
    if (val_1 == 0) {
        return;
    }
    detail::writeField<u8>(this, 0x18, static_cast<u8>(0u));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    botw::abi::tail_call<void>(0x0370ebdcu, val_2);
}

BOTW_EXPORT(0x021e86c0, &ForkAnimDriveFreeMoving::calc_);
BOTW_EXPORT(0x021e8740, &ForkAnimDriveFreeMoving::leave_);
BOTW_EXPORT(0x021e846c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e8854, &ForkAnimDriveFreeMoving::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
