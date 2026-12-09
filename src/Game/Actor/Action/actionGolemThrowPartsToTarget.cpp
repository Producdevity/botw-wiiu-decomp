// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGolemThrowPartsToTarget.h"

namespace uking::action {

bool GolemThrowPartsToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104891d8u, 0x104891d4u, 0x10066078u>,
        sead::RuntimeTypeInfo::TypeNode<0x104891ccu, 0x104891d0u, 0x10066068u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x10066058u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10066048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10066038u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10066028u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10066018u>>(type);
}

BOTW_EXPORT(0x02265034, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02264050u>);
BOTW_EXPORT(0x022658d0, &GolemThrowPartsToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
