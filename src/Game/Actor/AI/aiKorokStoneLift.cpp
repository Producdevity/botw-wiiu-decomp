#include "Game/Actor/AI/aiKorokStoneLift.h"

namespace uking::ai {

bool KorokStoneLift::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c818u, 0x1048c814u, 0x10118f0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b260u, 0x1048b25cu, 0x10118efcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10118eecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10118edcu>>(type);
}

BOTW_EXPORT(0x026f1ce4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026f1d20, &aiPostLeave);
BOTW_EXPORT(0x026f1d30, &KorokStoneLift::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
