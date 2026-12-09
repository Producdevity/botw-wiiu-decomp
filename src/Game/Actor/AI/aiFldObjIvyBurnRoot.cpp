#include "Game/Actor/AI/aiFldObjIvyBurnRoot.h"

namespace uking::ai {

bool FldObjIvyBurnRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf9cu, 0x1048bfa0u, 0x100f7314u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f7304u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f72f4u>>(type);
}

BOTW_EXPORT(0x02615774, (&constructAiZero<FldObjIvyBurnRoot, kAiCtor, 0x100f7338u>));
BOTW_EXPORT(0x02615804, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02615be4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02615c20, &aiPostLeave);
BOTW_EXPORT(0x02615c2c, &FldObjIvyBurnRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
