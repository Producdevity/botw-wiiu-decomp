// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOnetimeChangeableASPlay.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool OnetimeChangeableASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f7cu, 0x10489f80u, 0x1008a504u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x1008a4f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x1008a4e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1008a4d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1008a4c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008a4b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008a4a4u>>(type);
}

BOTW_EXPORT(0x02343bf0, &OnetimeChangeableASPlay::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02343a40,
            &constructActionWithPad<OnetimeChangeableASPlay, 0x1008a514u, 0x02344874u, 0x14u>);

} // namespace uking::action
