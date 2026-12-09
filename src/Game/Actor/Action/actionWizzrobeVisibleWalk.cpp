// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWizzrobeVisibleWalk.h"

namespace uking::action {

void WizzrobeVisibleWalk::loadParams_() {
    botw::abi::call<void>(0x022e139cu, this); // base::loadParams_
    getStaticParam(&mAddTargetDist_s, "AddTargetDist");
    getStaticParam(&mFailMoveTimer_s, "FailMoveTimer");
    getStaticParam(&mIsCheckAnmSeqCancel_s, "IsCheckAnmSeqCancel");
    getStaticParam(&mIsNoBrake_s, "IsNoBrake");
}

bool WizzrobeVisibleWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048adf0u, 0x1048adecu, 0x100be060u>,
        sead::RuntimeTypeInfo::TypeNode<0x104896a0u, 0x104896a4u, 0x100be050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489698u, 0x1048969cu, 0x100be040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100be030u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100be020u>>(type);
}

bool WizzrobeVisibleWalk::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022e1330u, this, heap);
}
void WizzrobeVisibleWalk::leave_() { botw::abi::tail_call<void>(0x022e1398u, this); }

BOTW_EXPORT(0x0246c710, &WizzrobeVisibleWalk::init_);
BOTW_EXPORT(0x0246c848, &WizzrobeVisibleWalk::leave_);
BOTW_EXPORT(0x0246c84c, &WizzrobeVisibleWalk::loadParams_);

BOTW_EXPORT(0x0246c6bc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022e176cu>);
BOTW_EXPORT(0x0246cd14, &WizzrobeVisibleWalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
