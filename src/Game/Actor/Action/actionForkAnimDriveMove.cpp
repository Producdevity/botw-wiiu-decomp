// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAnimDriveMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkAnimDriveMove::loadParams_() { getStaticParam(&mTargetBone_s, "TargetBone"); }

bool ForkAnimDriveMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488854u, 0x10488858u, 0x1004c61cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004c60cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004c5fcu>>(type);
}

void ForkAnimDriveMove::calc_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (val_1 == 0) {
        detail::setFailed(this);
        return;
    }
    if (res_2 != 0) {
        botw::abi::call<void>(0x0330970cu, val_1, res_2, 1.0f);
        return;
    }
    detail::setFailed(this);
}

void ForkAnimDriveMove::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x18);
    if (val_1 == 0) {
        return;
    }
    detail::writeField<u8>(this, 0x18, static_cast<u8>(0u));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    botw::abi::tail_call<void>(0x0370ebdcu, val_2);
}

BOTW_EXPORT(0x021e8c00, &ForkAnimDriveMove::calc_);
BOTW_EXPORT(0x021e8c80, &ForkAnimDriveMove::leave_);
BOTW_EXPORT(0x021e89ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e8ca0, &ForkAnimDriveMove::loadParams_);
BOTW_EXPORT(0x021e8dd0, &ForkAnimDriveMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
