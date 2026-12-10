// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMoveToTarget.h"

namespace uking::action {

bool GuardianMoveToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489350u, 0x1048934cu, 0x10069cfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048926cu, 0x10489270u, 0x10069cecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10069cdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10069cccu>>(type);
}

bool GuardianMoveToTarget::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0226c884u, this, heap);
}

void GuardianMoveToTarget::loadParams_() {
    botw::abi::call<void>(0x0226ca64u, this);
    getStaticParam(&mSpeed_s, "Speed");
}

BOTW_EXPORT(0x02277938, &GuardianMoveToTarget::loadParams_);
BOTW_EXPORT(0x022774d0, &GuardianMoveToTarget::init_);
BOTW_EXPORT(0x02277c5c, &GuardianMoveToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
