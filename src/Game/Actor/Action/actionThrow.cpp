// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionThrow.h"

namespace uking::action {

bool Throw::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ac44u, 0x1048ac48u, 0x100b1400u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100b13f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b13e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b13d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b13c0u>>(type);
}

BOTW_EXPORT(0x02424e48, &Throw::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02424f88, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
