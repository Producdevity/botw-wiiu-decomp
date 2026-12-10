// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKokkoThrown.h"

namespace uking::action {

bool KokkoThrown::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489858u, 0x1048985cu, 0x10075d1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048729cu, 0x104872a0u, 0x10075d0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10075cd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10075cc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10075cb4u>>(type);
}

void KokkoThrown::loadParams_() {
    botw::abi::call<void>(0x02425604u, this);
    getStaticParam(&mGravityScale_s, "GravityScale");
    getAITreeVariable(&mIsChangeableStateFreeFall_a, "IsChangeableStateFreeFall");
}

BOTW_EXPORT(0x022c80fc, &KokkoThrown::loadParams_);
BOTW_EXPORT(0x022c824c, &KokkoThrown::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
