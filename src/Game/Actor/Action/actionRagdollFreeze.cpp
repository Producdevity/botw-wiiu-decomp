// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRagdollFreeze.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool RagdollFreeze::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a1b4u, 0x1048a1b0u, 0x10090d80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487b40u, 0x10487b44u, 0x10090d70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10090d50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10090d40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10090d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10090d20u>>(type);
}

bool RagdollFreeze::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02231b00u, this, heap);
}
void RagdollFreeze::leave_() { botw::abi::tail_call<void>(0x022321ecu, this); }

void RagdollFreeze::loadParams_() {
    botw::abi::call<void>(0x02232514u, this);
    getStaticParam(&mDownFrontCtrlOffset_s, "DownFrontCtrlOffset");
    getStaticParam(&mDownBackCtrlOffset_s, "DownBackCtrlOffset");
}

BOTW_EXPORT(0x0236a568, &RagdollFreeze::loadParams_);
BOTW_EXPORT(0x0236a258, &RagdollFreeze::init_);
BOTW_EXPORT(0x0236a564, &RagdollFreeze::leave_);
BOTW_EXPORT(0x0236a204, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022319d8u>);
BOTW_EXPORT(0x0236a8cc, &RagdollFreeze::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0236a194, &constructActionWithPad<RagdollFreeze, 0x10090e18u, 0x02231908u, 0x30u>);

} // namespace uking::action
