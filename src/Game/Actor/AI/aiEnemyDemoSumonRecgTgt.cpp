#include "Game/Actor/AI/aiEnemyDemoSumonRecgTgt.h"

namespace uking::ai {

bool EnemyDemoSumonRecgTgt::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025df300u, this, heap);
}

void EnemyDemoSumonRecgTgt::leave_() { botw::abi::call<void>(0x025e0accu, this); }

bool EnemyDemoSumonRecgTgt::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyDemoSumonRecgTgt::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc90u, 0x1048bc94u, 0x100e9c4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bc88u, 0x1048bc8cu, 0x100e9bfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e9becu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e9bdcu>>(type);
}

BOTW_EXPORT(0x025a2aa0, &EnemyDemoSumonRecgTgt::init_);
BOTW_EXPORT(0x025a2bbc, &EnemyDemoSumonRecgTgt::leave_);
BOTW_EXPORT(0x025a3854, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025a3890, &aiPostLeave);
BOTW_EXPORT(0x025a38e4, &EnemyDemoSumonRecgTgt::isChangeable);
BOTW_EXPORT(0x025a3920, &EnemyDemoSumonRecgTgt::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
