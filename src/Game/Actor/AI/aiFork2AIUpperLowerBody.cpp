#include "Game/Actor/AI/aiFork2AIUpperLowerBody.h"

namespace uking::ai {

bool Fork2AIUpperLowerBody::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0315a39cu, this, heap);
}

void Fork2AIUpperLowerBody::leave_() { botw::abi::call<void>(0x0315a5e0u, this); }

bool Fork2AIUpperLowerBody::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c054u, 0x1048c058u, 0x100fa378u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1e4u, 0x1048b1e8u, 0x100fa368u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fa358u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fa348u>>(type);
}

BOTW_EXPORT(0x02628358, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0315a098u>);
BOTW_EXPORT(0x026283ac, &Fork2AIUpperLowerBody::init_);
BOTW_EXPORT(0x026283b8, &Fork2AIUpperLowerBody::leave_);
BOTW_EXPORT(0x02628424, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02628460, &aiPostLeave);
BOTW_EXPORT(0x0262846c, &Fork2AIUpperLowerBody::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
