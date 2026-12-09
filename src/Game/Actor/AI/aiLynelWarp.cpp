#include "Game/Actor/AI/aiLynelWarp.h"

namespace uking::ai {

bool LynelWarp::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb88u, 0x1048cb8cu, 0x10124910u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10124900u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101248f0u>>(type);
}

BOTW_EXPORT(0x02755c0c, (&constructAiZero<LynelWarp, kAiCtor, 0x1012498cu>));
BOTW_EXPORT(0x02755c70, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0275611c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02756158, &aiPostLeave);
BOTW_EXPORT(0x02756164, &LynelWarp::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
