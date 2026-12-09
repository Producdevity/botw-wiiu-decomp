// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSendMessageBroadCast.h"

namespace uking::action {

bool SendMessageBroadCast::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a42cu, 0x1048a430u, 0x10098dc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a41cu, 0x1048a420u, 0x10098d88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10098d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10098d58u>>(type);
}

BOTW_EXPORT(0x0239b12c, &SendMessageBroadCast::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
