// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMoveToPosition.h"

namespace uking::action {

void GuardianMoveToPosition::loadParams_() {
    botw::abi::call<void>(0x0226ca64u, this); // base::loadParams_
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mDecelerate_s, "Decelerate");
    getDynamicParam(&mDynTargetPos_d, "DynTargetPos");
    getDynamicParam(&mDynStartPos_d, "DynStartPos");
}

bool GuardianMoveToPosition::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489348u, 0x10489344u, 0x10069b34u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048926cu, 0x10489270u, 0x10069b24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10069b14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10069b04u>>(type);
}

bool GuardianMoveToPosition::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0226c884u, this, heap);
}

BOTW_EXPORT(0x02275f4c, &GuardianMoveToPosition::init_);
BOTW_EXPORT(0x02276660, &GuardianMoveToPosition::loadParams_);

BOTW_EXPORT(0x02276dac, &GuardianMoveToPosition::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
