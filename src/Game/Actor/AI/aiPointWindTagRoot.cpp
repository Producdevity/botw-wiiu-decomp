#include "Game/Actor/AI/aiPointWindTagRoot.h"

namespace uking::ai {

bool PointWindTagRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d038u, 0x1048d03cu, 0x10137334u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10137324u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10137314u>>(type);
}

BOTW_EXPORT(0x027e9e78, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027e9eb4, &aiPostLeave);
BOTW_EXPORT(0x027e9ec0, &PointWindTagRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027e9f7c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
