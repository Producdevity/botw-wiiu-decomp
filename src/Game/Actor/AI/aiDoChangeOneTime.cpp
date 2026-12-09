#include "Game/Actor/AI/aiDoChangeOneTime.h"

namespace uking::ai {

bool DoChangeOneTime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ba68u, 0x1048ba6cu, 0x100e1460u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e1450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e1440u>>(type);
}

BOTW_EXPORT(0x02566bfc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02566c38, &aiPostLeave);
BOTW_EXPORT(0x02566c48, &DoChangeOneTime::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
