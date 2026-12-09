#include "Game/Actor/AI/aiMasterSwordRoot.h"

namespace uking::ai {

bool MasterSwordRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc10u, 0x1048cc14u, 0x101269b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b520u, 0x1048b524u, 0x10126970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10126960u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10126950u>>(type);
}

BOTW_EXPORT(0x02760a0c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02760a48, &aiPostLeave);
BOTW_EXPORT(0x02760ae8, &MasterSwordRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
