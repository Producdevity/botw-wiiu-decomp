// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimMatrixDriven.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AnimMatrixDriven::loadParams_() {
    getDynamicParam(&mASSlot_d, "ASSlot");
    getDynamicParam(&mSequenceBank_d, "SequenceBank");
    getDynamicParam(&mStartFrame_d, "StartFrame");
    getDynamicParam(&mIsIgnoreSame_d, "IsIgnoreSame");
    getDynamicParam(&mIsChangeable_d, "IsChangeable");
    getDynamicParam(&mASName_d, "ASName");
}

bool AnimMatrixDriven::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874f8u, 0x104874fcu, 0x100187b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100187a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10018798u>>(type);
}

void AnimMatrixDriven::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x2c);
    if (val_1 == 0) {
        return;
    }
    detail::writeField<u8>(this, 0x2c, static_cast<u8>(0u));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    botw::abi::tail_call<void>(0x0370ebdcu, val_2);
}

BOTW_EXPORT(0x020caae4, &AnimMatrixDriven::leave_);
BOTW_EXPORT(0x020ca270, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020cab04, &AnimMatrixDriven::loadParams_);
BOTW_EXPORT(0x020cba20, &AnimMatrixDriven::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
