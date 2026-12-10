// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveWithAS.h"

namespace uking::action {

bool MoveWithAS::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489b48u, 0x10489b4cu, 0x1007e1b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x1007e1a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007e190u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007e180u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007e170u>>(type);
}

void MoveWithAS::loadParams_() {
    botw::abi::call<void>(0x022f9758u, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x02300868, &MoveWithAS::loadParams_);
BOTW_EXPORT(0x02300968, &MoveWithAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
