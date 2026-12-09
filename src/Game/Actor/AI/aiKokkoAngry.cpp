#include "Game/Actor/AI/aiKokkoAngry.h"

namespace uking::ai {

bool KokkoAngry::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x025585ccu, this, heap); }

bool KokkoAngry::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c7b4u, 0x1048c7b8u, 0x10116fe4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b8fcu, 0x1048b8f8u, 0x10116fc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10116fb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10116fa4u>>(type);
}

void KokkoAngry::loadParams_() { botw::abi::call<void>(0x02558a1cu, this); }

BOTW_EXPORT(0x026e5b54, &KokkoAngry::init_);
BOTW_EXPORT(0x026e63a4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e63e0, &aiPostLeave);
BOTW_EXPORT(0x026e63ec, &KokkoAngry::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026e5d90, &KokkoAngry::loadParams_);

} // namespace uking::ai
