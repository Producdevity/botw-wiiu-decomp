#include "Game/Actor/AI/aiLastBossThunderRoot.h"

namespace uking::ai {

bool LastBossThunderRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c8fcu, 0x1048c900u, 0x1011e284u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011e274u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011e264u>>(type);
}

BOTW_EXPORT(0x027271a0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027271dc, &aiPostLeave);
BOTW_EXPORT(0x027271e8, &LastBossThunderRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
