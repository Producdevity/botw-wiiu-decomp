#include "Game/Actor/AI/aiPrevASSkipSeq.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool PrevASSkipSeq::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d078u, 0x1048d07cu, 0x10137d04u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1b4u, 0x1048b1b8u, 0x10137cf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10137ce4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10137cd4u>>(type);
}

bool PrevASSkipSeq::isChangeable() const {
    if (*rawPtr(mIsNotChangeable_s) != 0u)
        return false;
    const auto* child = vcallSelf<const ksys::act::ai::ActionBase*, 0xd4u>(this);
    if (virtualCall<u32>(child, 0x0Cu, 5) != 0u)
        return true;
    if (*rawPtr(mIsEndChangeable_s) == 0u)
        return false;
    return virtualCall<u32>(child, 0x0Cu, 4) != 0u || virtualCall<u32>(child, 0x0Cu, 3) != 0u;
}

BOTW_EXPORT(0x027ebf00, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027ec150, &PrevASSkipSeq::isChangeable);
BOTW_EXPORT(0x027ec144, &aiPostLeave);
BOTW_EXPORT(0x027ec24c, &PrevASSkipSeq::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
