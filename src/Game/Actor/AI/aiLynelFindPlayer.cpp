#include "Game/Actor/AI/aiLynelFindPlayer.h"

namespace uking::ai {

bool LynelFindPlayer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02591bd4u, this, heap);
}

void LynelFindPlayer::leave_() { botw::abi::call<void>(0x02592d54u, this); }

bool LynelFindPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048caecu, 0x1048caf0u, 0x10122330u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x10122320u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10122310u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10122300u>>(type);
}

BOTW_EXPORT(0x027432f0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02743344, &LynelFindPlayer::init_);
BOTW_EXPORT(0x02743350, &LynelFindPlayer::leave_);
BOTW_EXPORT(0x02743498, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027434d4, &aiPostLeave);
BOTW_EXPORT(0x0274354c, &LynelFindPlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
