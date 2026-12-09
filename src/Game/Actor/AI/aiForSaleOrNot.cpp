#include "Game/Actor/AI/aiForSaleOrNot.h"

namespace uking::ai {

bool ForSaleOrNot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c06cu, 0x1048c070u, 0x100fa790u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fa780u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fa770u>>(type);
}

BOTW_EXPORT(0x02628cb0, (&constructAiZero<ForSaleOrNot, kAiCtor, 0x100fa7b8u>));
BOTW_EXPORT(0x02628d14, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02628e80, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02628ebc, &aiPostLeave);
BOTW_EXPORT(0x02628ec8, &ForSaleOrNot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
