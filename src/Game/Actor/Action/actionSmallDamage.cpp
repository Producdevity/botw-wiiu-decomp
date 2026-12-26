// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSmallDamage.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SmallDamage::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a868u, 0x1048a86cu, 0x100a73e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487528u, 0x1048752cu, 0x100a73d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x100a73c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a73b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a73a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a7398u>>(type);
}

bool SmallDamage::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u);
}

BOTW_EXPORT(0x023ebfd8, &SmallDamage::isFinished);
BOTW_EXPORT(0x023ebe58, &SmallDamage::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023ebc84, &constructActionWithPad<SmallDamage, 0x100a7410u, 0x022c5338u, 0x4cu>);

} // namespace uking::action
