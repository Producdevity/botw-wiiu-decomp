// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaInOutSendMessage.h"

namespace uking::action {

void AreaInOutSendMessage::loadParams_() { getStaticParam(&mBufferNum_s, "BufferNum"); }

bool AreaInOutSendMessage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487654u, 0x10487658u, 0x1001c070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1001c050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001c040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001c030u>>(type);
}

BOTW_EXPORT(0x020deda0, &AreaInOutSendMessage::loadParams_);

BOTW_EXPORT(0x020deec0, &AreaInOutSendMessage::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
