#include "Game/Actor/AI/aiWillBallFollowAttackWithDynAng.h"

namespace uking::ai {

bool WillBallFollowAttackWithDynAng::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x029756b4u, this, heap);
}

void WillBallFollowAttackWithDynAng::leave_() { botw::abi::call<void>(0x02975fd8u, this); }

bool WillBallFollowAttackWithDynAng::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e2acu, 0x1048e2b0u, 0x10172640u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048e2a8u, 0x1048e2a4u, 0x10172630u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10172620u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10172610u>>(type);
}

BOTW_EXPORT(0x02976990, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02975660u>);
BOTW_EXPORT(0x029769e4, &WillBallFollowAttackWithDynAng::init_);
BOTW_EXPORT(0x029769f0, &WillBallFollowAttackWithDynAng::leave_);
BOTW_EXPORT(0x02976e0c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02976e48, &aiPostLeave);
BOTW_EXPORT(0x02976e54, &WillBallFollowAttackWithDynAng::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
