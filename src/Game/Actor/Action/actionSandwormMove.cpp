// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwormMove.h"

namespace uking::action {

bool SandwormMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a3d4u, 0x1048a3d8u, 0x10097d24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489b48u, 0x10489b4cu, 0x10097d14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x10097d04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10097cf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10097ce4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10097cd4u>>(type);
}

void SandwormMove::leave_() { botw::abi::tail_call<void>(0x022fa2f8u, this); }

BOTW_EXPORT(0x02396368, &SandwormMove::leave_);
BOTW_EXPORT(0x023968f8, &SandwormMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
