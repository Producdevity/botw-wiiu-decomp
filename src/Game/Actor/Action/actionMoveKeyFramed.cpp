// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveKeyFramed.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void MoveKeyFramed::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mAxisY_d, "AxisY");
    getDynamicParam(&mAxisZ_d, "AxisZ");
}

bool MoveKeyFramed::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489b10u, 0x10489b0cu, 0x1007d710u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007d700u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007d6f0u>>(type);
}

void MoveKeyFramed::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0348609cu, val_1);
        if (static_cast<s32>(res_3) == 2) {
            mFlags.set(Flag_Changeable);
            return;
        } else {
            botw::abi::call<void>(0x03489294u, val_1, 2u);
            mFlags.set(Flag_Changeable);
            return;
        }
    }
}

BOTW_EXPORT(0x022fd200, &MoveKeyFramed::enter_);
BOTW_EXPORT(0x022fd118, &constructAction<MoveKeyFramed, 0x1007d754u>);
BOTW_EXPORT(0x022fd1a4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022fd43c, &MoveKeyFramed::loadParams_);
BOTW_EXPORT(0x022fda68, &MoveKeyFramed::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
