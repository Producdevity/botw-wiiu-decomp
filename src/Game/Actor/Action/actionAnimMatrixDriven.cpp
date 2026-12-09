// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimMatrixDriven.h"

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

BOTW_EXPORT(0x020ca270, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020cab04, &AnimMatrixDriven::loadParams_);
BOTW_EXPORT(0x020cba20, &AnimMatrixDriven::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
