#include "Game/Actor/AI/aiArrow.h"

namespace uking::ai {

bool Arrow::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool Arrow::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c848u, 0x1048c844u, 0x1011a298u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011a278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011a268u>>(type);
}

BOTW_EXPORT(0x026fca08, &Arrow::isChangeable);
BOTW_EXPORT(0x027074ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02707528, &aiPostLeave);
BOTW_EXPORT(0x02707534, &Arrow::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
