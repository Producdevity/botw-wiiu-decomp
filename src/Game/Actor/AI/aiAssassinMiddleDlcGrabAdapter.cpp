#include "Game/Actor/AI/aiAssassinMiddleDlcGrabAdapter.h"

namespace uking::ai {

bool AssassinMiddleDlcGrabAdapter::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0291893cu, this, heap);
}

bool AssassinMiddleDlcGrabAdapter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b4d8u, 0x1048b4dcu, 0x100d0d78u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4d0u, 0x1048b4d4u, 0x100d0d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d0d58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d0d48u>>(type);
}

bool AssassinMiddleDlcGrabAdapter::isFinished() const {
    return forwardOrFlagBool<0x01u, 0x2cu>(this);
}

bool AssassinMiddleDlcGrabAdapter::isFailed() const {
    return forwardOrFlagBool<0x02u, 0x24u>(this);
}

BOTW_EXPORT(0x024ff484, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029188e8u>);
BOTW_EXPORT(0x024ff4d8, &AssassinMiddleDlcGrabAdapter::init_);
BOTW_EXPORT(0x024fffd4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02500010, &aiPostLeave);
BOTW_EXPORT(0x025000e4, &AssassinMiddleDlcGrabAdapter::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0250001c, &AssassinMiddleDlcGrabAdapter::isFinished);
BOTW_EXPORT(0x02500080, &AssassinMiddleDlcGrabAdapter::isFailed);

} // namespace uking::ai
