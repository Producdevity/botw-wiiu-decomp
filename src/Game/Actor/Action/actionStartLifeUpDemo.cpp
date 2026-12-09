// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStartLifeUpDemo.h"

namespace uking::action {

bool StartLifeUpDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a950u, 0x1048a954u, 0x100a8fc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a8fb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a8fa0u>>(type);
}

BOTW_EXPORT(0x023f8390, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023f871c, &StartLifeUpDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
