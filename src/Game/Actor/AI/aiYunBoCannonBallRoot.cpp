#include "Game/Actor/AI/aiYunBoCannonBallRoot.h"

namespace uking::ai {

bool YunBoCannonBallRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02532850u, this, heap);
}

void YunBoCannonBallRoot::leave_() { botw::abi::call<void>(0x025329c4u, this); }

bool YunBoCannonBallRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e3b0u, 0x1048e3b4u, 0x10177798u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b714u, 0x1048b718u, 0x10177788u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10177778u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10177768u>>(type);
}

BOTW_EXPORT(0x029a45e8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025327fcu>);
BOTW_EXPORT(0x029a463c, &YunBoCannonBallRoot::init_);
BOTW_EXPORT(0x029a46c8, &YunBoCannonBallRoot::leave_);
BOTW_EXPORT(0x029a47ac, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029a47e8, &aiPostLeave);
BOTW_EXPORT(0x029a47f4, &YunBoCannonBallRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x029a457c, (&constructAiZero<YunBoCannonBallRoot, 0x02532798u, 0x101777e4u, 0x4u>));

} // namespace uking::ai
