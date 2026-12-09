#include "Game/Actor/AI/aiPlayerGrab.h"

namespace uking::ai {

bool PlayerGrab::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490204u, 0x104911acu, 0x101df480u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101df470u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101df460u>>(type);
}

BOTW_EXPORT(0x02d06148, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02d06184, &aiPostLeave);
BOTW_EXPORT(0x02d06190, &PlayerGrab::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d0624c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
